## 8. Future Improvements

While **NoGoNoLife** delivers a functional 19x19 Go game with a DSU-backed rule engine, dual AI opponents (Monte Carlo Tree Search and Minimax), undo/redo history, file-based save/load, and an SFML 3.1.0 GUI with customizable audio and textures, a systematic review of the current codebase reveals clear opportunities to elevate correctness, usability, playing strength, and portability. The improvements below are organized by priority and grounded directly in the existing architecture.

---

### 8.1 Complete End-Game Workflow, Scoring Display, and Match Reset

**Current Limitation:**  
Area scoring is already implemented in `roughScoring(Game &gameSession)` inside `engine/MCTSRandomAI.cpp`, and `MinimaxAI::treeSearch()` checks for two consecutive passes (`position.x == 0`). However, the interactive gameplay loop in `engine/handler.cpp` and `ui/game_window.cpp` does not yet automatically end the match after two consecutive passes, display the final Black vs. White score breakdown, or provide a dedicated **Restart / New Game** button in `GameMenu`. In addition, `roughScoring()` does not currently account for **Komi** (typically 6.5 or 7.5 points for White to offset Black's first-move advantage) or interactive dead-stone removal.

**Proposed Enhancement:**
- **Automatic End-Game Detection:** Update `turnPassEvent()` and `AIMoveEvent()` in `engine/handler.cpp` to detect two consecutive pass moves (`previous_moves` tail entries both having `position == {0, 0}`) and transition the game into a scoring/review state.
- **Scoring Rulesets & Komi:** Extract `roughScoring()` into a dedicated scoring module in `engine/` supporting configurable Komi and both Chinese (area) and Japanese (territory + captured prisoners) scoring, alongside a live captured-stone counter on the `GameMenu` sidebar.
- **Dead-Stone Marking & End-Game Popup:** Allow players to toggle dead stones before finalizing the score, then display a clear winner summary modal with a **New Game / Restart** button that cleanly resets `mainGame`, `mctsR`, and `minimaxAI`.

---

### 8.2 Configurable Board Sizes and Traditional Go Board Visuals

**Current Limitation:**  
The board dimension is hardcoded at compile time via `#define BOARDSIZE 19` in `engine/engine.hpp`. Furthermore, `GameWindow::drawBoard()` in `ui/game_window.cpp` renders plain white grid lines without traditional star points (*hoshi*), algebraic coordinates, or a last-move indicator.

**Proposed Enhancement:**
- **Runtime Board Sizes (9x9, 13x13, 19x19):** Convert `BOARDSIZE` from a preprocessor macro into a configurable member field on `Game` (and adjust `Set2i` bitmasks and `GameWindow::boardSpacing()` accordingly). Supporting 9x9 and 13x13 boards makes the application far more approachable for beginners and allows much deeper AI search within the same thinking time.
- **Board Ergonomics:** Render *hoshi* star points (e.g., intersections `(4, 4)`, `(4, 10)`, `(4, 16)`, `(10, 10)`, etc. on 19x19), border coordinate labels (`A`–`T` skipping `I`, and `1`–`19`), and a subtle contrast marker on the most recently played stone (`mainGame.previous_moves.back().position`) so players can immediately track the AI's latest response.

---

### 8.3 AI Algorithmic Upgrades, Asynchronous Execution, and Memory Safety

**Current Limitation:**  
1. **Synchronous Blocking UI:** `GameWindow::run()` invokes `AIMoveEvent()` directly on the main render thread. Because `MCTSBOT::ourTurn()` searches for `max_thinking_time = 2200` ms, the SFML window freezes and stops processing OS events during every AI turn.
2. **Minimax Search Depth, Pruning & Min/Max Sign Fix:** `MinimaxAI::treeSearch()` in `engine/MinimaxAI.cpp` performs a shallow fixed search (`depth = 1` from `MinimaxAI::ourMove()`) without alpha-beta pruning, iterative deepening, or move ordering, and line 66 contains an inverted min/max branch condition (`if (gameSession.previous_moves.back().owner != side)` takes `std::max` after the opponent moves because `moveWithScore()` already pushed the mover onto `previous_moves.back()`).
3. **MCTS Memory Management & Playout Quality:** `MoveNode::expandNode()` in `engine/MCTSRandomAI.hpp` dynamically allocates nodes with raw `new MoveNode`, and `MCTSBOT::ourTurn()` re-roots `root = candidate_child` without freeing pruned sibling subtrees, leading to unbounded memory growth across long matches. Additionally, random playouts (`simulateRandomPlay()`) rely on uniform random selection rather than tactical heuristics (e.g., ladder/atari response or local 3x3 patterns), and `ourTurn()` does not guard against an empty `root->childs` vector before dereferencing `*(--(root->childs.end()))`.

**Proposed Enhancement:**
- **Background AI Threading:** Execute `AIMoveEvent()` asynchronously using `std::async` / `std::thread` with an atomic busy flag and a non-blocking "AI Thinking..." status indicator on `TurnIndicator`, keeping the GUI responsive at 60 FPS.
- **Alpha-Beta Pruning & Transposition Tables:** Add alpha-beta cutoffs, heuristic move ordering (captures and atari escapes first), and a Zobrist-hashed transposition table to `MinimaxAI` to search significantly deeper within the time budget.
- **RAII Tree Management & RAVE/Pattern Playouts:** Replace raw `MoveNode*` pointers with `std::unique_ptr<MoveNode>` (or a pooled node arena) so discarded branches are freed automatically on every move and reset, add an empty-children guard that falls back to passing, and incorporate heavy playout heuristics or Rapid Action Value Estimation (RAVE) to strengthen `MCTSBOT`.
- **Configurable Difficulty & Color Selection:** Expose AI thinking time (`max_thinking_time`), search depth, and player color choice (play as Black or White) inside `ConfigurationPopupWindow`.

---

### 8.4 Full Superko Enforcement, SGF Persistence, and Safe File I/O

**Current Limitation:**  
- `Game::isValidMove()` currently enforces the basic **simple Ko** rule by comparing against only the immediately preceding single-stone capture in `previous_moves.back()`, which cannot detect longer multi-move cycles such as triple Ko (positional superko).
- `Game::saveGame()` and `Game::loadGame()` in `engine/engine.cpp` use fixed-size C buffers (`char file_path[50] = "./saves/"; strcat(...)`) and `fscanf` without bounds or format validation, discard the move history upon loading (`previous_moves.clear()`), and rely on the `./saves` directory already existing. Furthermore, `handler.cpp::loadGame()` only reinitializes `mctsR.init()` for `gamemode_flag == 1`, omitting `minimaxAI.init()` when loading a `gamemode_flag == 2` save file.

**Proposed Enhancement:**
- **Zobrist Hashing & Positional Superko:** Maintain an incrementally updated 64-bit Zobrist hash of the board state inside `Game` and store visited hashes in an `std::unordered_set<uint64_t>` to detect any repeated board position in `O(1)` time.
- **Standard SGF (Smart Game Format) Support:** Save and load matches in standard `.sgf` format so games can be exported to and imported from external Go tools (e.g., Sabaki, KataGo, GNU Go), while preserving the full move sequence, player metadata, and undo/redo history.
- **Safe Modern File Handling:** Replace `char[50]`/`strcat`/`fopen`/`fscanf` with `std::filesystem::path`, automatic creation of `./saves` via `std::filesystem::create_directories`, strict parse error checking, and complete AI state resynchronization (`minimaxAI.init()` as well as `mctsR.init()`) in `handler.cpp::loadGame()`.

---

### 8.5 Cross-Platform Portability and UI/Audio Polish

**Current Limitation:**  
- `engine/engine.hpp` includes MSVC/x86-specific intrinsics (`<intrin.h>`, `_BitScanForward`, `__popcnt`), and `controller/systemutil.cpp` only implements `listFilesOnly()` under `#elif _WIN32` using Win32 `FindFirstFile`/`FindNextFile` (leaving `#ifdef __linux__` and `#elif __APPLE__` empty).
- Several small UI and asset-loading quirks exist in `ui/game_window.cpp` and `ui/assets.cpp`:
  - `ConfigurationPopupWindow` initializes with `visible = true` and `titleString = "Load"` instead of `visible = false` and `"Settings"`.
  - `MouseButtonReleasedEventHandler()` plays `audio::SFX::placeStone()` even when `stonePlaceEvent(boardX, boardY)` returns `false` for an invalid move, `moveWithMCTSRandom()` / `moveWithMinimaxAI()` always return `1` regardless of whether `mainGame.placeStone()` succeeded (Section 7, `SP-10`), and `Game::placeStone()` / `Game::passTurn()` never update the `Game::turn` field (Section 7, `TS-08`).
  - `LoadPopupWindow::releasedHandler()` computes a list `index` without verifying `0 <= index < namelist.size()` before indexing `namelist[index]`, and `LoadPopupWindow::turnVisible()` strips 4 characters (`pop_back()` x 4) without checking filename length or `.txt` suffix.
  - `texture::Stone::loadTexture()` calls `setSmooth(true)` inside the load-failure branch rather than on success, and `audio::SFX::setVolume()` updates `stone`, `button`, and `slide` but omits `notification`.
  - The game window uses a fixed `1200x800` `sf::Style::Titlebar` layout without resize support or invalid-move feedback notifications.

**Proposed Enhancement:**
- **Standard C++20 Portability:** Replace `__popcnt` with `std::popcount` (`<bit>`) and replace Win32 directory enumeration with `std::filesystem::directory_iterator` so `NoGoNoLife` builds cleanly with MSVC, GCC, and Clang on Windows, Linux, and macOS.
- **UI Robustness & User Feedback:** Fix the popup initialization, bounds checks, texture smoothing, and SFX gating above; trigger `notifications.requestNotification(...)` with specific reasons when a move is rejected (e.g., *"Occupied intersection"*, *"Suicide move forbidden"*, or *"Ko rule violation"*); and support resizable windows with dynamic viewport scaling.

---

### 8.6 Networked Multiplayer, Clocks, and Interactive Review Mode

**Current Limitation:**  
Currently `CMakeLists.txt` disables SFML networking (`set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)`), limiting human-vs-human play to local pass-and-play on a single machine without match timers.

**Proposed Enhancement:**
- **LAN / Online Play:** Re-enable `SFML::Network` to implement a lightweight TCP host/client protocol exchanging move coordinates, passes, undo requests, and resignations across two machines.
- **Game Clocks:** Add optional main time and *Byo-yomi* (overtime period) countdown timers for competitive matches.
- **Move Review & Win-Rate Graph:** Leverage `MCTSBOT`'s node statistics (`w / n`) to offer a post-game analysis mode that highlights blunders and visualizes estimated territory and win probability across the move timeline.

---

### 8.7 Summary Roadmap

| Priority | Improvement Area | Primary Target Files | Expected Impact |
| :--- | :--- | :--- | :--- |
| **High** | End-game two-pass detection, Komi scoring popup, and Restart button | `engine/handler.cpp`, `engine/MCTSRandomAI.cpp`, `ui/game_window.cpp` | Completes the full Go match lifecycle from start to final score |
| **High** | Asynchronous AI thread + RAII memory management for `MoveNode` | `engine/MCTSRandomAI.hpp`, `ui/game_window.cpp` | Eliminates 2.2 s UI freezes and prevents heap memory leaks |
| **High** | UI/save-load bug fixes (bounds checks, SFX gating, `minimaxAI.init()`, safe I/O) | `engine/engine.cpp`, `engine/handler.cpp`, `ui/game_window.cpp`, `ui/assets.cpp` | Eliminates crashes/edge-case bugs and improves user feedback |
| **Medium** | Alpha-beta pruning for `MinimaxAI` & pattern/RAVE playouts for `MCTSBOT` | `engine/MinimaxAI.cpp`, `engine/MCTSRandomAI.cpp` | Substantially stronger and more strategic AI opponent |
| **Medium** | Runtime 9x9 / 13x13 / 19x19 board sizes, star points, last-move marker | `engine/engine.hpp`, `ui/game_window.cpp` | Better accessibility for beginners and clearer board readability |
| **Medium** | Zobrist hashing (Positional Superko) & standard SGF import/export | `engine/engine.hpp`, `engine/engine.cpp` | Tournament-accurate rules and interoperability with external Go tools |
| **Low** | Standard C++20 portability (`std::popcount`, `std::filesystem`) & LAN play | `engine/engine.hpp`, `controller/systemutil.cpp`, `CMakeLists.txt` | Cross-platform support and remote two-player matches |
