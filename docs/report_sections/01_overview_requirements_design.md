# NoGoNoLife — C++ Go Game Application

---

## 1. Title Page

<div align="center">

### VIETNAM NATIONAL UNIVERSITY, HO CHI MINH CITY
### UNIVERSITY OF SCIENCE — FACULTY OF INFORMATION TECHNOLOGY
### DEPARTMENT OF SOFTWARE ENGINEERING

<br>

# FINAL PROJECT REPORT
## **NoGoNoLife — C++ Go Game Application**

<br>

**Course:** CS160 — Introduction to Computer Science  
**Department:** Department of Software Engineering — FIT-VNU-HCMUS  

<br>

| Role | Full Name | Student ID | GitHub Handle |
| :--- | :--- | :---: | :--- |
| Team Member | **Thai Bao Anh** | `26125005` | `TAB1540` |
| Team Member | **Phan Chung Nhan** | `26125055` | `phanchungnhan-rgb` |

<br>

**Date of Submission:** December 2, 2026 *(editable before final submission)*

</div>

---

### Table of Contents

1. [Title Page](#1-title-page)
2. [Project Overview](#2-project-overview)
   - 2.1 [Project Summary](#21-project-summary)
   - 2.2 [Objectives and Educational Goals](#22-objectives-and-educational-goals)
   - 2.3 [Technical Scope](#23-technical-scope)
3. [Requirements Specification](#3-requirements-specification)
   - 3.1 [Game Modes](#31-game-modes)
   - 3.2 [User Interface Requirements](#32-user-interface-requirements)
   - 3.3 [Board Representation Requirements](#33-board-representation-requirements)
   - 3.4 [Game Logic Requirements](#34-game-logic-requirements)
   - 3.5 [AI Opponent Requirements](#35-ai-opponent-requirements)
   - 3.6 [Game State Management Requirements](#36-game-state-management-requirements)
   - 3.7 [Save and Load Functionality](#37-save-and-load-functionality)
   - 3.8 [Optional Features and Customization](#38-optional-features-and-customization)
   - 3.9 [Technology Stack](#39-technology-stack)
   - 3.10 [Implementation Status Summary Matrix](#310-implementation-status-summary-matrix)
4. [Design Document](#4-design-document)
   - 4.1 [Program Structure](#41-program-structure)
   - 4.2 [Data Representation](#42-data-representation)
   - 4.3 [Program Flow](#43-program-flow)
   - 4.4 [Main Algorithms](#44-main-algorithms)
   - 4.5 [Function Explanation](#45-function-explanation)
   - 4.6 [Function Relationships](#46-function-relationships)
   - 4.7 [Worked Board Configuration Examples](#47-worked-board-configuration-examples)
5. *Game Development in C++ Tutorial* *(Section 5 — assembled from `02_cpp_gui_tutorial.md`)*
6. *Code Modification* *(Section 6 — assembled from `03_code_modification.md`)*
7. *Testing* *(Section 7 — assembled from `04_testing_and_bugs.md`)*
8. *Future Improvements* *(Section 8 — assembled from `05_future_improvements.md`)*

---

## 2. Project Overview

### 2.1 Project Summary

**NoGoNoLife** is a desktop implementation of the classical strategy board game **Go (Baduk / Weiqi)** developed in **C++** for the **CS160 — Introduction to Computer Science** final project. The application provides an interactive 19×19 graphical Go board built with **SFML 3.1.0** (Simple and Fast Multimedia Library) and managed through **CMake**.

Players can compete locally in **Player vs. Player (2-Player)** mode or challenge either of two built-in computer opponents: a **Monte Carlo Tree Search (MCTS)** agent (`MCTSBOT`) with random playouts and heuristic move scoring, or a **Minimax** agent (`MinimaxAI`). Beyond core move legality and capture rules, the application supports move passing, multi-step Undo/Redo history, file-based Save/Load game persistence, customizable stone and board textures, selectable background music tracks, sound effect (SFX) themes, volume sliders, and toast notifications.

### 2.2 Objectives and Educational Goals

The primary objectives of the **NoGoNoLife** project are:

1. **Core Algorithmic Mastery:** Design and implement the fundamental rules of Go—19×19 board modeling, connected stone group tracking, liberty counting, stone capture, suicide prevention, and the Simple Ko rule—using efficient data structures (Disjoint Set Union with bitmask liberty sets) rather than naive full-board recomputation on every move.
2. **Modular C++ Software Architecture:** Separate concerns cleanly across a core game rules and AI library (`Engine`), a graphical user interface and media asset layer (`ui/`), an application entry point and OS utility layer (`controller/`), and a timestamped console logging library (`DebugUtil`).
3. **Interactive GUI and Multimedia Programming:** Build a responsive 60 FPS desktop interface in C++ using **SFML 3.1.0**, including custom UI controls (buttons, dropdown selectors, sliders, text inputs, stencil-clipped scrollable lists, modal popups, ghost hover previews, and notification banners) as well as audio playback.
4. **AI Search Fundamentals:** Implement and compare two classical game-playing AI paradigms—time-bounded Monte Carlo Tree Search (`MCTSBOT`) and depth-limited Minimax search (`MinimaxAI`)—grounded in Go-specific tactical heuristics (captures, atari escape, self-atari penalties, and anti-eye-fill checks).
5. **Engineering Practice:** Build the project reproducibly with CMake, manage dependencies via vendored source (`vendored/SFML`), and verify functionality systematically through automated engine tests and version-controlled development.

### 2.3 Technical Scope

| Aspect | Specification in `NoGoNoLife` |
| :--- | :--- |
| **Language** | C++ (compiled with MSVC / Visual Studio 2026 or MinGW via CMake) |
| **Graphics, Window & Audio Library** | SFML 3.1.0 (vendored in `vendored/SFML`, linking `SFML::Graphics`, `SFML::Window`, `SFML::System`, `SFML::Audio`; `SFML::Network` disabled) |
| **Build System** | CMake ≥ 3.23 (`CMakeLists.txt`), producing static/object targets `DebugUtil`, `Engine`, custom target `copy_assets`, and executable `NoGoNoLife` |
| **Target Platform** | Windows (x64) — relies on MSVC intrinsics (`<intrin.h>`, `__popcnt`, `_BitScanForward`) and Win32 directory enumeration (`FindFirstFile` / `FindNextFile` in `controller/systemutil.cpp`) |
| **Board Size** | Fixed 19×19 standard Go board (`#define BOARDSIZE 19`) |
| **Window Resolution** | Fixed 1200×800 windowed mode at 60 FPS with an 8-bit stencil buffer (`sf::ContextSettings{0, 8}`) |

---

## 3. Requirements Specification

This section specifies the functional and technical requirements for **NoGoNoLife** against the CS160 Final Project specification, clearly distinguishing between features that are **fully implemented**, **partially implemented / implemented differently**, and **not implemented** in the current codebase.

### 3.1 Game Modes

- **Player vs. Player (2-Player Local Mode) — Implemented (`gamemode_flag = 0`):**  
  Two human players alternate turns on the same machine, clicking intersections on the 19×19 board. Black moves first (`side = 0`), followed by White (`side = 1`).
- **Player vs. AI Modes — Implemented (`gamemode_flag = 1` and `2`):**  
  Instead of traditional "Easy / Medium / Hard" difficulty presets, the sidebar `gamemodeSelector` dropdown lets the user switch between two distinct AI algorithms (both playing as White, `side = 1`, responding automatically after Black's turn):
  1. **`MCTS RandomSim` (`gamemode_flag = 1`):** Time-bounded Monte Carlo Tree Search (`MCTSBOT`, default `max_thinking_time = 2200` ms) using UCB1 + progressive heuristic bias and randomized playouts.
  2. **`Minimax AI` (`gamemode_flag = 2`):** Depth-limited Minimax tree search (`MinimaxAI`, 2-ply lookahead via `ourMove()` calling `treeSearch(1)`) combining tactical move rewards with `roughScoring()`.
- **Runtime Mode Switching — Implemented:**  
  Selecting a mode from `GameMenu::gamemodeSelector` invokes `switchGamemodeEvent(int index)`, updating `gamemode_flag` and synchronizing the active AI's internal `gameSession` with `mainGame` via `init()`.

### 3.2 User Interface Requirements

- **Graphical 19×19 Go Board — Implemented (`GameWindow::drawBoard`):**  
  Renders a textured 760×760 px board surface containing 19 horizontal and 19 vertical white grid lines spaced 40 px apart, textured black and white stones with subtle deterministic placement jitter, and a semi-transparent ghost preview stone (`alpha = 120`) under the mouse cursor. *(Note: Star points/hoshi markers and algebraic A–T / 1–19 coordinate labels are not drawn.)*
- **Sidebar Control Panel — Implemented (`GameMenu`):**  
  Positioned on the right (`x = 800`, width `380` px), providing interactive controls for `UNDO`, `REDO`, `PASS`, a game mode `DropdownSelector`, `SAVE`, `LOAD`, a configuration button (`[*]`), and a `TurnIndicator` aligned cleanly along the bottom margin.
- **Turn Indicator — Implemented (`TurnIndicator`):**  
  Displays `"Black turn"` or `"White turn"` dynamically derived from `!mainGame.previous_moves.back().owner`, accompanied by a circular preview rendered with the active player's current stone texture (`texture::Stone::black` or `texture::Stone::white`).
- **Toast Notification System — Implemented (`NotificationQueue`):**  
  Displays stacked blue notification banners in the top-left corner (`timeout = 1000` ms) with notification audio feedback (currently triggered by Save and Load popup events such as `"Game saved!"`, `"Name already existed"`, `"Game loaded"`, and `"Failed to load game"`).
- **Modal Popup Windows — Implemented (`PopupWindowLayer`):**
  - `SavePopupWindow`: Interactive text input (`Input`) with auto-suggested filename (`save1`–`save68`), duplicate check, and `save` button.
  - `LoadPopupWindow`: Scrollable, stencil-clipped list of saved `.txt` games from `.\saves`.
  - `ConfigurationPopupWindow`: Customization dialog (titled `"Settings"`, initialized hidden with `visible = false` until opened via `[*]`) for stone textures, background textures, music tracks, SFX themes, music volume slider, and SFX volume slider.
- **Scoreboard / Captured Stone Counter / New Game Button — Not Implemented in UI:**  
  No on-screen captured-stone counter, end-game score summary popup, or dedicated "New Game / Reset" button exists in `GameMenu`.

### 3.3 Board Representation Requirements

- **19×19 Grid with Sentinel Border — Implemented (`engine/engine.hpp`):**  
  Stored as a 21×21 integer matrix `int currentBoard[BOARDSIZE + 2][BOARDSIZE + 2]` where playable intersections occupy indices `1..19` in both `x` (column) and `y` (row), and the surrounding border (`0` and `20`) is filled with sentinel value `127`.
- **Board Size Flexibility (9×9, 13×13, 19×19) — Implemented Differently (Compile-Time Only):**  
  `BOARDSIZE` is a compile-time macro (`#define BOARDSIZE 19`). Changing to 9×9 or 13×13 requires modifying `BOARDSIZE` and recompiling; runtime board-size switching is not supported.
- **Dynamic Group & Liberty Tracking — Implemented:**  
  Alongside `currentBoard`, `Game` maintains Disjoint Set Union (DSU) arrays (`ancestor`, `rootChilds`, and bitmask-backed `rootLiberties`) for O(1)-amortized chain queries and fast liberty updates.

### 3.4 Game Logic Requirements

| Rule / Logic Requirement | Status | Actual Implementation Details |
| :--- | :---: | :--- |
| **Stone Placement** | Implemented | `Game::placeStone(go::Cord2i position, bool side)` validates the move, clears redo history, writes `side + 1` to `currentBoard`, updates opponent/friendly liberties, captures dead enemy groups, merges friendly adjacent groups, and appends a `Move` record to `previous_moves`. |
| **Bounds & Occupancy Validation** | Implemented | `Game::isValidMove` rejects out-of-range coordinates (`< 1` or `> BOARDSIZE`) and non-empty intersections (`currentBoard[x][y] != 0`). |
| **Connected Stone Detection & Liberty Counting** | Implemented | Maintained incrementally via DSU (`root`, `mergeDSU`, `recalculateDSU`) and 2D bitmask sets (`go::Set2i` with `__popcnt`). |
| **Stone Capturing** | Implemented | When placing a stone reduces an adjacent opponent group's `rootLiberties.size()` to `0`, `Game::removeDSU` removes every stone in `rootChilds`, restores liberties to all adjacent stones of the capturing color, and records removed coordinates in `thismove.removed`. |
| **Suicide Rule** | Implemented | `Game::isValidMove` computes `oursidetotallib` (empty neighbors + remaining liberties of adjacent friendly groups) and `theirsideminlib` (minimum liberties among adjacent enemy groups). If `theirsideminlib > 1 && oursidetotallib == 0`, the move is rejected as suicide; moves that capture at least one enemy group (`theirsideminlib == 1`) remain legal. |
| **Ko Rule** | Implemented (Simple Ko) | `Game::isValidMove` detects Simple Ko: if the candidate move would capture exactly one single-stone opponent group (`sus`) and `previous_moves.back()` placed `sus` and removed `position` (each of size 1), the immediate recapture is rejected. *(Superko / positional repetition across multi-move cycles is not checked.)* |
| **Passing a Turn** | Implemented | `Game::passTurn(bool side)` records a `Move({0, 0}, side)` with empty `placed`/`removed` vectors and clears `future_moves`. |
| **End-Game Scoring** | Partial (AI Internal Only) | `roughScoring(Game &gameSession)` in `engine/MCTSRandomAI.cpp` computes Chinese-style area scoring (stones + enclosed empty territory via iterative flood-fill, without Komi or dead-stone negotiation), returning a White-positive score (`-score`). It is used internally by `MCTSBOT` and `MinimaxAI`, but is **not exposed in the GUI**. |
| **Automatic Game End (Two Consecutive Passes)** | Partial (AI Internal Only) | `simulateRandomPlay` and `MinimaxAI::treeSearch` terminate search/playout upon two consecutive passes, but the main interactive loop in `GameWindow::run()` does **not** detect two consecutive passes to end a human match or display a winner. |

### 3.5 AI Opponent Requirements

- **MCTS AI (`MCTSBOT`) — Implemented (`engine/MCTSRandomAI.hpp/.cpp`):**  
  Executes time-bounded iterations (2,200 ms per move) of Selection (modified UCB1 with `MCTSHEAT = sqrt(2)` and progressive heuristic bias `MCTSBIAS = 67`), Expansion (pruned to `(i % 5 == 0 && j % 5 == 0)` anchors and 8-neighbors of existing stones), Random Playout (`simulateRandomPlay`, up to 180 plies with anti-eye-fill filtering and `roughScoring`), and Backpropagation. Selects the root child with the highest visit count `n` (or passes if none).
- **Minimax AI (`MinimaxAI`) — Implemented (`engine/MinimaxAI.hpp/.cpp`):**  
  Performs a depth-limited search (`ourMove()` calls `treeSearch(1)`, yielding a 2-ply lookahead without alpha-beta pruning) over the same pruned candidate set plus Pass, combining `moveWithScore()` immediate tactical heuristics with leaf `roughScoring()`.
- **AI Side Constraint:**  
  `AIMoveEvent()` checks `mainGame.previous_moves.back().owner != 0`, meaning both AI engines always play as **White (`side = 1`)** against a human playing Black (`side = 0`).

### 3.6 Game State Management Requirements

- **Turn Transitions — Implemented:**  
  Turn ownership is tracked through `previous_moves.back().owner`. Because `Game()` initializes `previous_moves` with sentinel `Move({0, 0}, 1)`, the next player to move is always `!mainGame.previous_moves.back().owner` (starting with `0` = Black).
- **Undo / Redo Stacks — Implemented (`engine/engine.cpp`, `engine/handler.cpp`):**  
  `previous_moves` (`std::deque<Move>`, capped at `UNDOSTSZ = 500`) stores move deltas (`placed` and `removed` stone coordinates), while `future_moves` (`std::vector<Move>`) stores undone moves for Redo. Calling `placeStone` or `passTurn` clears `future_moves`. In 2-Player mode, `undoEvent()` / `redoEvent()` step by 1 ply; in AI modes (1 and 2), they step by 2 plies (reverting/reapplying both AI and human moves) and re-initialize the AI session. Both `undoMove` and `redoMove` rebuild DSU state via `recalculateDSU()`.
- **Game Reset / Restart — Not Implemented as a UI Button:**  
  `Game` has a constructor that initializes an empty board, and `undoMove` can rewind up to 500 moves, but there is no `resetGame()` handler function or "Restart / New Game" button in `GameMenu`.

### 3.7 Save and Load Functionality

- **Text-Based Save/Load — Implemented (`Game::saveGame`, `Game::loadGame`, `handler.cpp`, `game_window.cpp`):**
  - Saves are stored as plain-text `.txt` files inside `./saves/` (`GameWindow::run()` automatically creates the directory on startup via `std::filesystem::create_directories("saves")`).
  - File format:
    1. Line 1: `gamemode_flag` (`0`, `1`, or `2`).
    2. Line 2: Last mover's `owner` (`0` or `1`, stored as `previous_moves.back().owner` on save and read into `turn` on load).
    3. Lines 3–21: 19×19 space-separated integer board matrix (`0`, `1`, or `2`).
  - On load, `previous_moves` is reset to a single sentinel `Move({0, 0}, turn)`, `future_moves` is cleared, `recalculateDSU()` reconstructs all groups and liberties, and `LoadPopupWindow` synchronizes `gameMenu.gamemodeSelector` with the loaded `gamemode_flag`. *(Note: Full move history is not serialized into save files, so Undo cannot step prior to the loaded position.)*

### 3.8 Optional Features and Customization

- **Board & Stone Themes — Implemented (`ui/assets.hpp/.cpp`, `ConfigurationPopupWindow`):**
  - Stone texture packs: All three selectable packs—Index `0` (`"Marble"`), Index `1` (`"Glitter"`), and Index `2` (`"Post apocalyptic"`)—are backed by `assets/textures/stone_{black,white}_{0,1,2}.png` and loaded atomically with smooth texture filtering (`setSmooth(true)`) via `texture::Stone::loadTexture(int index)`.
  - Background texture packs: Index `0` (`"Sandy"`) and Index `1` (`"Stone"`) swap board, sidebar, popup window, and wallpaper textures (`assets/textures/background_*_{0,1}.png`).
- **Audio & Music Customization — Implemented:**
  - Three looping background music tracks (`assets/audio/music/background_{0,1,2}.mp3`: `"Hotel California"`, `"Tiny lil adiantum"`, `"Cirno go go"`).
  - Two SFX themes (`assets/audio/sfx/{stone,button,slide,notification}_{0,1}.wav`: `"Half life"` and `東方Project`).
  - Continuous `Slider` controls for Music Volume and SFX Volume (`0.0` to `1.0`, mapped to SFML's `0`–`100` scale across `stone`, `button`, `slide`, and `notification` SFX channels).
- **UTF-8 Font Support — Implemented:**  
  Uses `assets/fonts/zpix.ttf` with `sf::String::fromUtf8(...)` in `Button::drawButton` to render Unicode labels such as `東方Project`.

### 3.9 Technology Stack

| Component | Technology / Version | Role in Project |
| :--- | :--- | :--- |
| **Core Language** | C++ (Standard Library `<vector>`, `<deque>`, `<stack>`, `<chrono>`, `<random>`, `<algorithm>`, `<cmath>`, `<cstdio>`) | Game rules engine, DSU data structures, AI algorithms, UI classes |
| **GUI & Multimedia** | SFML 3.1.0 (`SFML::Graphics`, `SFML::Window`, `SFML::System`, `SFML::Audio`) | Windowing, 2D rendering, stencil clipping, input events, font rendering, audio playback |
| **Build System** | CMake ≥ 3.23 | Multi-target build orchestration (`DebugUtil`, `Engine`, `NoGoNoLife`, `copy_assets`) |
| **Platform Intrinsics & OS API** | MSVC `<intrin.h>` (`__popcnt`, `_BitScanForward`) & Win32 API (`<windows.h>`, `<fileapi.h>`) | Hardware bit-counting for liberty set merges; enumerating save files in `.\saves` |
| **Typography & Assets** | Zpix pixel font (`zpix.ttf`, OFL), PNG textures, MP3 music, WAV SFX | Visual theming and audio feedback |

### 3.10 Implementation Status Summary Matrix

| Category | Feature | Status | Notes |
| :--- | :--- | :---: | :--- |
| **Game Modes** | 2-Player Local (PvP) | Implemented | `gamemode_flag = 0` |
| **Game Modes** | Player vs. AI (`MCTS` & `Minimax`) | Implemented | `gamemode_flag = 1, 2` (AI plays White) |
| **Board & UI** | 19×19 Graphical Board, Hover Ghost, Turn Indicator | Implemented | No hoshi markers or coordinate labels |
| **Board & UI** | Configurable Board Sizes (9×9 / 13×13) | Partial | Compile-time `#define BOARDSIZE` only |
| **Game Logic** | Placement, Validation, DSU Groups, Liberties, Capture | Implemented | O(1)-amortized DSU + bitmask liberties |
| **Game Logic** | Suicide Rule & Simple Ko Rule | Implemented | Superko not implemented |
| **Game Logic** | Pass Turn | Implemented | Recorded as `Move({0, 0}, side)` |
| **Game Logic** | End-Game Scoring & Auto-End | Partial | `roughScoring` & double-pass exist inside AI only; not shown in GUI |
| **State Mgmt** | Undo / Redo History | Implemented | Up to `UNDOSTSZ = 500` moves; 2-ply in AI mode |
| **State Mgmt** | New Game / Restart Button | Not Implemented | No UI reset button |
| **Persistence** | Save & Load Game (`.txt` files) | Implemented | Saves mode, turn, 19×19 board (no move history) |
| **Optional** | Stone/Board Themes, Music/SFX Themes, Volume Sliders, Toasts | Implemented | 3 stone themes + 2 bg themes + 3 songs + 2 SFX packs |

---

## 4. Design Document

### 4.1 Program Structure

The project is organized into four source directories (`controller/`, `engine/`, `ui/`, `debug/`), a build definition (`CMakeLists.txt`), and a media directory (`assets/`). The UI communicates with the game engine primarily through the event-dispatch facade in `engine/handler.hpp` while reading `mainGame.currentBoard` and `mainGame.previous_moves` directly for rendering.

| File Path | CMake Target | Key Classes / Structs / Functions | Purpose |
| :--- | :--- | :--- | :--- |
| `CMakeLists.txt` | Build Config | Targets `DebugUtil`, `Engine`, `NoGoNoLife`, `copy_assets` | Configures CMake ≥ 3.23, builds vendored SFML 3.1.0 (audio on, network off), links libraries, and copies `assets/` into build output. |
| `controller/main.hpp`, `controller/main.cpp` | `NoGoNoLife` | `main()` | Application entry point: instantiates `GameWindow`, initializes `mctsR.init()`, and launches `gameWindow.run()`. |
| `controller/systemutil.hpp`, `controller/systemutil.cpp` | `NoGoNoLife` | `utf82u32()`, `currentPath()`, `listFilesOnly()` | Utility helpers for UTF-8 to UTF-32 conversion and Win32 directory file listing (`FindFirstFile` / `FindNextFile`) used by Save/Load popups. |
| `debug/log.hpp`, `debug/log.cpp` | `DebugUtil` | `CONSOLE_LOG(const char *argtype, ...)` | Variadic console logger that prefixes diagnostic messages with a `UTC+0` timestamp via `gmtime` and `asctime`, using standard `va_arg` promotions and `va_end`. |
| `engine/engine.hpp`, `engine/engine.cpp` | `Engine` | `go::Cord2i`, `go::Set2i`, `struct Move`, `struct Game`, `mainGame`, `INVALID_MOVE()`, `root()`, `mergeDSU()`, `removeDSU()`, `recalculateDSU()`, `isValidMove()`, `placeStone()`, `passTurn()`, `undoMove()`, `redoMove()`, `saveGame()`, `loadGame()` | Core Go rules engine: 19×19 padded board, DSU connected-group manager, bitmask liberty sets, move validation (suicide + Simple Ko), captures, undo/redo stacks, and text file persistence. |
| `engine/handler.hpp`, `engine/handler.cpp` | `Engine` | `mctsR`, `minimaxAI`, `gamemode_flag`, `switchGamemodeEvent()`, `moveWithMCTSRandom()`, `moveWithMinimaxAI()`, `AIMoveEvent()`, `stonePlaceEvent()`, `turnPassEvent()`, `undoEvent()`, `redoEvent()`, `saveGame()`, `loadGame()` | Mediator/controller layer decoupling UI events from `mainGame` and the two AI engines; manages mode-specific turn dispatch and 1-ply vs. 2-ply Undo/Redo. |
| `engine/MCTSRandomAI.hpp`, `engine/MCTSRandomAI.cpp` | `Engine` | `struct MoveNode`, `struct MCTSBOT`, `normlizeScore()`, `moveWithScore()`, `roughScoring()`, `simulateRandomPlay()` | Monte Carlo Tree Search AI with UCB1 + heuristic bias, random playout simulator, tactical move evaluator, and iterative flood-fill area scorer. |
| `engine/MinimaxAI.hpp`, `engine/MinimaxAI.cpp` | `Engine` | `class MinimaxAI` (`init()`, `ourMove()`, `opponentMove()`, `opponentPass()`, `treeSearch()`) | Depth-limited Minimax AI opponent reusing `moveWithScore()` and `roughScoring()` from `MCTSRandomAI`. |
| `ui/assets.hpp`, `ui/assets.cpp` | `NoGoNoLife` | `class Font`, `font`, `texture::Stone`, `texture::Background`, `audio::Music`, `audio::SFX`, `audio::loadSound()` | Centralized loader and global storage for the Zpix font, stone/board/sidebar/window/wallpaper textures, looping background music, and sound effect buffers/players. |
| `ui/game_window.hpp`, `ui/game_window.cpp` | `NoGoNoLife` | `GameWindow`, `NotificationQueue`, `Button`, `Slider`, `Input`, `DropdownSelector`, `TurnIndicator`, `GameMenu`, `SavePopupWindow`, `LoadPopupWindow`, `ConfigurationPopupWindow`, `PopupWindowLayer`, `activeInput` | Complete SFML 3.1.0 GUI: 60 FPS main loop, event routing, pixel-to-board coordinate conversion, stone/board rendering, sidebar menu, toast notifications, and modal popups. |

---

### 4.2 Data Representation

All game state in `NoGoNoLife` is organized around explicit, compact C++ structures designed for fast move simulation and rollback.

#### 1. Board Representation (`Game::currentBoard`)
- **Declaration (`engine/engine.hpp:22, 115`):**
  ```cpp
  #define BOARDSIZE 19
  int currentBoard[BOARDSIZE + 2][BOARDSIZE + 2]; // 21 x 21 padded matrix
  ```
- **Coordinate System (`go::Cord2i`):**  
  `struct Cord2i { int x, y; };` uses **1-based indexing** for playable intersections: `1 <= x <= 19` (column, left-to-right on screen) and `1 <= y <= 19` (row, top-to-bottom on screen). Coordinate `{0, 0}` denotes a Pass or initial sentinel move.
- **Cell Encoding:**
  | Value | Meaning | Origin / Usage |
  | :---: | :--- | :--- |
  | `0` | Empty intersection | Default playable cell state |
  | `1` | Black stone | `side = false (0)` → stored as `side + 1 = 1` |
  | `2` | White stone | `side = true (1)` → stored as `side + 1 = 2` |
  | `127` | Out-of-bounds sentinel | Borders `x = 0`, `x = 20`, `y = 0`, `y = 20`; eliminates repeated bounds checks in neighbor loops |
  | `3` | Temporary flood-fill marker | Used transiently inside `roughScoring()` (`MCTSRandomAI.cpp:84, 96`) and restored to `0` before returning |

#### 2. Neighbor Direction Offsets (`engine/engine.hpp:25-29`)
- **4-Directional Orthogonal Neighbors:**  
  `const int8_t ADJCORD_X[4] = {1, 0, 0, -1};`  
  `const int8_t ADJCORD_Y[4] = {0, -1, 1, 0};`  
  Used for liberties, group adjacency, captures, suicide, Ko, and territory flood-fill.
- **8-Directional Moore Neighbors:**  
  `const int8_t PROCORD_X[8] = {1, 0, 0, -1, -1, 1, -1, 1};`  
  `const int8_t PROCORD_Y[8] = {0, -1, 1, 0, -1, -1, 1, 1};`  
  Used by AI candidate-move filtering and anti-eye-fill detection.

#### 3. Connected Groups & Bitmask Liberty Sets (DSU in `Game`)
To avoid rescanning the board on every liberty or capture query, `Game` maintains three parallel 21×21 DSU tables (`engine/engine.hpp:124-126`):
- `go::Cord2i ancestor[BOARDSIZE + 2][BOARDSIZE + 2];` — parent pointer of each cell in the DSU forest (`ancestor[x][y] == {x, y}` for a group root).
- `std::vector<go::Cord2i> rootChilds[BOARDSIZE + 2][BOARDSIZE + 2];` — list of all stone coordinates belonging to the group, stored at the group's root for O(|group|) removal in `removeDSU()`.
- `go::Set2i rootLiberties[BOARDSIZE + 2][BOARDSIZE + 2];` — custom bitmask 2D coordinate set storing every empty intersection adjacent to the group:
  - `unsigned long availability[BOARDSIZE + 2]` — bit `y` of `availability[x]` is `1` iff `{x, y}` is a liberty of the group.
  - `unsigned long rowavai` & `std::vector<int> rowlist` — tracks which `x` rows have non-zero masks so `clear()` and `mergeTo()` only touch active rows.
  - `int cnt` — cached liberty count returned in O(1) by `size()`.

#### 4. Turn Representation, Move History, Undo/Redo Stacks, Ko State & Captures
- **Move Delta Record (`struct Move`, `engine/engine.hpp:101-112`):**
  - `go::Cord2i position;` — played intersection (`{0, 0}` for Pass/sentinel).
  - `int owner = 0;` — player who made the move (`0` = Black, `1` = White).
  - `std::vector<go::Cord2i> placed;` — stones added on this move (1 element for placement, 0 for pass).
  - `std::vector<go::Cord2i> removed;` — opponent stones captured on this move.
- **Undo / Redo Containers (`engine/engine.hpp:23, 118-119`):**
  - `std::deque<Move> previous_moves;` — move history bounded to `UNDOSTSZ` (`500`) entries via `pop_front()`. Initialized in `Game::Game()` with sentinel `Move defaultMove({0, 0}, 1)`.
  - `std::vector<Move> future_moves;` — redo stack populated by `undoMove()` and cleared on any new move or pass.
- **Turn Tracking:**  
  While `Game` declares `bool turn = 0;` (used when reading the saved turn in `Game::loadGame()`), active turn determination across `handler.cpp` and `game_window.cpp` derives the next mover from `!mainGame.previous_moves.back().owner` (`0` = Black, `1` = White).
- **Ko State:**  
  No separate `koPoint` field is stored; Simple Ko is evaluated dynamically in `isValidMove()` from `previous_moves.back()` (`placed.size() == 1`, `removed.size() == 1`, matching `sus` and `position`).
- **Captured Stone Counts:**  
  No cumulative `blackCaptured` / `whiteCaptured` counters are stored on `Game`; per-move captures are stored in each `Move::removed` vector.

#### 5. AI State, Settings & Assets
- **MCTS State (`MCTSBOT` & `MoveNode`, `engine/MCTSRandomAI.hpp:37-122`):**  
  `MCTSBOT` owns a private copy `Game gameSession`, a tree pointer `MoveNode *root`, a Mersenne Twister PRNG `std::mt19937 rng`, `int max_thinking_time` (`2200` ms), and `bool side` (`1` = White). Each `MoveNode` stores `Move movement`, `std::vector<MoveNode *> childs`, `MoveNode *parent`, visit count `double n`, win sum `double w`, and heuristic prior `double bonus`.
- **Minimax State (`MinimaxAI`, `engine/MinimaxAI.hpp:27-41`):**  
  Stores `Game gameSession`, `std::mt19937 rng`, `int max_thinking_time` (`2200`), and `bool side` (`1` = White).
- **Mode & UI State:**  
  Global `int gamemode_flag` (`0`, `1`, `2`), `Game mainGame`, `MCTSBOT mctsR`, `MinimaxAI minimaxAI`, `GameMenu gameMenu`, `PopupWindowLayer popuplayer`, `NotificationQueue notifications`, and `Input *activeInput`.
- **Media Assets (`ui/assets.hpp`):**  
  Global `Font font` (`sf::Font zpix`), `texture::Stone::{black, white}`, `texture::Background::{board, sidebar, window, wallpaper}`, `audio::Music::background` (`sf::Music`), and `audio::SFX::{stone, button, slide, notification}` paired with four `sf::SoundBuffer` objects.

---

### 4.3 Program Flow

The following flowchart traces the complete execution lifecycle of **NoGoNoLife**, from `main()` startup through the 60 FPS SFML loop, user input handling, move validation, DSU capture updates, AI turn execution, and rendering.

```mermaid
flowchart TD
    Start(["Program Start: main()"]) --> Init["Instantiate GameWindow and call mctsR.init()"]
    Init --> RunWin["GameWindow::run(): Create 1200x800 SFML Window (60 FPS, 8-bit stencil)"]
    RunWin --> LoadAssets["Load Default Textures (index 0), Audio (index 0), Volumes (0.5), Position GameMenu"]
    LoadAssets --> LoopCheck{"window.isOpen()?"}

    LoopCheck -- "No" --> Exit(["Program Exit"])
    LoopCheck -- "Yes" --> AICheck{"AIMoveEvent(): gamemode_flag != 0 AND last owner == 0?"}

    AICheck -- "Yes (AI Turn as White)" --> ModeBranch{"gamemode_flag?"}
    ModeBranch -- "1: MCTS" --> RunMCTS["loca = mctsR.ourTurn() (2200 ms search + playouts + roughScoring)"]
    ModeBranch -- "2: Minimax" --> RunMinimax["loca = minimaxAI.ourMove() (2-ply treeSearch + roughScoring)"]
    RunMCTS --> AIApply{"loca is (0, 0)?"}
    RunMinimax --> AIApply
    AIApply -- "Yes (Pass)" --> AIPass["mainGame.passTurn(1) + play stone SFX"]
    AIApply -- "No (Place)" --> AIPlace["mainGame.placeStone(loca, 1) + play stone SFX"]
    AIPass --> PollEvents
    AIPlace --> PollEvents

    AICheck -- "No (Human Turn)" --> PollEvents["processEvents(window): Poll SFML Event Queue"]
    PollEvents --> EventType{"Event Type?"}
    EventType -- "Closed" --> CloseWin["window.close()"] --> Render
    EventType -- "TextEntered" --> TextIn["activeInput->characterInput(unicode)"] --> Render
    EventType -- "MouseMoved / Scrolled / Pressed" --> HoverPress["Update Popups, Hover Preview (stoneHoverX/Y), Sliders, Button SFX"] --> Render
    EventType -- "MouseButtonReleased (Left)" --> LayerCheck{"Handled by PopupWindowLayer or GameMenu?"}

    LayerCheck -- "Yes (Undo / Redo / Pass / Mode / Save / Load / Config)" --> UIAction["Execute Handler (undoEvent / redoEvent / turnPassEvent / switchGamemodeEvent / saveGame / loadGame / Asset Swap)"] --> Render
    LayerCheck -- "No (Board Area)" --> MapCoord{"pixelToBoardPosition() within 35% spacing?"}
    MapCoord -- "No" --> Render
    MapCoord -- "Yes" --> PlaceEvt["stonePlaceEvent(boardX, boardY)"]
    PlaceEvt --> ValidCheck{"mainGame.isValidMove(pos, side): Bounds, Empty, Not Suicide, Not Simple Ko?"}
    ValidCheck -- "Invalid" --> Render
    ValidCheck -- "Valid" --> ApplyMove["mainGame.placeStone(): Clear future_moves, Set Board, Update Liberties, removeDSU() Captures, mergeDSU() Friendly Chains, Push Move to previous_moves"]
    ApplyMove --> SyncAI["If AI Mode: Notify mctsR.opponentMove() or minimaxAI.opponentMove()"]
    SyncAI --> PlaySFX["audio::SFX::placeStone()"] --> Render

    Render["Render Frame: clear -> wallpaper -> drawBoard() -> gameMenu -> popuplayer -> notifications -> display()"] --> LoopCheck
```

*(Note on Game End & Scoring: As documented in Section 3.4, two consecutive passes and Chinese-style area scoring via `roughScoring()` are executed inside the AI simulation/search loops, whereas interactive human games continue running in the render loop until the user closes the window, loads another game, or uses Undo/Redo.)*

---

### 4.4 Main Algorithms

A key design guideline in `README.md` states: *"Just don't use recursion please"*. In line with this principle, all primary board operations (`isValidMove`, `placeStone`, `removeDSU`, `recalculateDSU`), the flood-fill territory scorer (`roughScoring`), and the MCTS loop (`ourTurn`, `simulateRandomPlay`) are implemented iteratively using loops, explicit `std::stack` / `std::deque` containers, and DSU tables. Only two small functions in the current repository retain recursion: `Game::root()` (DSU path compression with depth bounded by the inverse Ackermann function, practically ≤ 4) and `MinimaxAI::treeSearch(int depth)` (bounded to depth 1 from `ourMove()`).

#### 1. Placing Stones (`Game::placeStone` — `engine/engine.cpp:49-85`)
1. Validate legality with `isValidMove(position, side)`; return `false` immediately if invalid.
2. Clear the redo stack (`future_moves.clear()`).
3. Write `currentBoard[position.x][position.y] = side + 1` and create `Move thismove(position, side)` with `thismove.placed = {position}`.
4. **First 4-neighbor pass (liberties & captures):** For each orthogonal neighbor `adj` (skipping `127` border sentinels):
   - If `adj` is occupied, remove `position` from `rootLiberties[root(adj)]`. If `adj` belongs to the opponent (`!= side + 1`) and its liberty count drops to `0`, invoke `removeDSU(adj, &thismove.removed)` to capture the entire opponent group.
   - If `adj` is empty (`0`), insert `adj` into `rootLiberties[position]`.
5. **Second 4-neighbor pass (friendly merges):** For each orthogonal neighbor `adj` belonging to the current player (`== side + 1`), call `mergeDSU(position, adj)` to unite chains and merge liberty bitmasks.
6. Push `thismove` to `previous_moves`; if `previous_moves.size() > UNDOSTSZ` (`500`), drop the oldest entry with `pop_front()`.

#### 2. Checking Valid Moves, Suicide Rule, and Simple Ko Rule (`Game::isValidMove` — `engine/engine.cpp:8-47`)
```text
FUNCTION isValidMove(position, side):
    IF position.x < 1 OR position.x > 19 OR position.y < 1 OR position.y > 19:
        RETURN false
    IF currentBoard[position.x][position.y] != 0:
        RETURN false

    theirsideminlib <- 67
    oursidetotallib <- 0
    sus <- {0, 0}    // tracks a unique capturable single-stone enemy group (Ko suspect)

    FOR each orthogonal neighbor adj of position (4 directions):
        IF currentBoard[adj] == 127: CONTINUE
        adjroot <- root(adj)
        IF currentBoard[adj] == 0:
            oursidetotallib <- oursidetotallib + 1
        ELSE IF currentBoard[adj] == side + 1:           // friendly group
            // placing at position consumes 1 liberty of adjroot
            oursidetotallib <- oursidetotallib + (rootLiberties[adjroot].size() - 1)
        ELSE:                                            // opponent group
            lib <- rootLiberties[adjroot].size()
            theirsideminlib <- min(theirsideminlib, lib)
            IF lib == 1 AND rootChilds[adjroot].size() == 1 AND sus == {0, 0}:
                sus <- adjroot                           // single-stone capture candidate
            ELSE IF lib == 1:
                sus <- {-1, -1}                          // captures multiple stones/groups -> not Ko

    // Suicide Rule check: no capture occurs AND our resulting chain would have 0 liberties
    IF theirsideminlib > 1 AND oursidetotallib == 0:
        RETURN false

    // Simple Ko Rule check: would immediately recapture the single stone that just captured position
    last <- previous_moves.back()
    IF sus.x > 0 AND sus.y > 0
       AND last.placed.size() == 1 AND last.removed.size() == 1
       AND last.placed.back() == sus AND last.removed.back() == position:
        RETURN false

    RETURN true
```

#### 3. Finding Connected Stones & Counting Liberties (DSU + `go::Set2i` — `engine/engine.hpp:43-211`)
- **Connected Component Maintenance (Union-Find):**  
  Every intersection starts as its own singleton root (`ancestor[i][j] = {i, j}`, `rootChilds[i][j] = {{i, j}}`). `root(pos)` applies path compression so subsequent lookups take near-O(1) time. `mergeDSU(u, v)` applies **union by size** (comparing `rootChilds.size()`), re-parents the smaller root under the larger root, moves all stones from `rootChilds[v]` into `rootChilds[u]`, and merges `rootLiberties[v]` into `rootLiberties[u]`.
- **Exact Liberty Counting Without Duplicates (`go::Set2i::mergeTo`):**  
  Each group's liberties are stored as a 19-row bitmask (`unsigned long availability[21]`). When merging two groups that share an empty adjacent intersection, bitwise operations avoid double-counting:
  ```text
  FOR each active row x in source.rowlist:
      new_bits <- (~target.availability[x]) BITWISE_AND source.availability[x]
      target.cnt <- target.cnt + popcount(new_bits)
      target.availability[x] <- target.availability[x] BITWISE_OR source.availability[x]
  source.clear()
  ```
- **Full Rebuild (`recalculateDSU`):**  
  Used on initialization, Undo, Redo, and Load: resets every cell to a singleton, inserts adjacent empty cells into each stone's `rootLiberties`, and sweeps top-left to bottom-right merging every occupied cell with its upper `(i - 1, j)` and left `(i, j - 1)` same-color neighbors.

#### 4. Capturing Stones (`Game::removeDSU` — `engine/engine.hpp:151-177`)
1. Identify `color = currentBoard[u.x][u.y]` and the group root `u = root(u)`.
2. Iterate through every stone `v` in `rootChilds[u.x][u.y]`:
   - For each of `v`'s 4 orthogonal neighbors `adj` (skipping `127`): if `adj` holds a stone of the opposite color (`!= color && != 0`), insert `v` as a newly freed liberty into `rootLiberties[root(adj)]`.
   - Append `v` to `*removedStones` (if non-null).
   - For every non-root member `v != u`, reset `ancestor[v] = v`, `rootChilds[v] = {v}`, clear `rootLiberties[v]`, and set `currentBoard[v] = 0`.
3. Finally reset `u` itself (`ancestor[u] = u`, `rootChilds[u] = {u}`, `rootLiberties[u].clear()`, `currentBoard[u] = 0`).

#### 5. End-Game Area Scoring (`roughScoring` — `engine/MCTSRandomAI.cpp:71-116`)
Uses an **iterative DFS flood-fill** (with `std::stack<go::Cord2i>`) to evaluate Chinese-style area score (stones + enclosed empty regions, without Komi):
```text
FUNCTION roughScoring(gameSession):
    score <- 0
    FOR i = 1..19, j = 1..19:
        IF currentBoard[i][j] == 1: score <- score + 1      // Black stone
        ELSE IF currentBoard[i][j] == 2: score <- score - 1 // White stone
        ELSE IF currentBoard[i][j] == 0:                    // Unvisited empty region
            neigh[0] <- false; neigh[1] <- false; count <- 0
            stk.push({i, j}); currentBoard[i][j] <- 3       // Mark visited
            WHILE stk not empty:
                cur <- stk.pop(); count <- count + 1
                FOR each orthogonal neighbor adj of cur:
                    IF currentBoard[adj] > 2: CONTINUE      // Skip border (127) & visited (3)
                    IF currentBoard[adj] == 0:
                        currentBoard[adj] <- 3; stk.push(adj)
                    ELSE:
                        neigh[currentBoard[adj] - 1] <- true
            IF neigh[0] AND NOT neigh[1]: score <- score + count  // Black territory
            ELSE IF neigh[1] AND NOT neigh[0]: score <- score - count // White territory

    Restore all cells marked 3 back to 0
    RETURN -score   // Positive favors White (side = 1); negative favors Black (side = 0)
```

#### 6. AI Decision-Making Algorithms

**A. Monte Carlo Tree Search (`MCTSBOT::ourTurn`, `MoveNode::expandNode`, `simulateRandomPlay` — `engine/MCTSRandomAI.hpp/.cpp`):**
```text
FUNCTION MCTSBOT::ourTurn():
    time_begin <- steady_clock::now()
    LOOP:
        // 1. SELECTION: descend from root using UCB1 + progressive heuristic bias
        currentNode <- root; depth <- 0
        WHILE currentNode->childs is not empty:
            Pick child maximizing calculateWeight(side):
                sign = +1 if child.owner == side else -1
                weight = sign * (w / n) + sqrt(2) * sqrt(ln(parent.n) / n) + (67 * bonus / (n + 1))
            currentNode <- bestChild
            gameSession.placeStone(currentNode.position, currentNode.owner)
            depth <- depth + 1

        // 2. EXPANSION + 3. SIMULATION:
        // Consider empty cells where (i%5==0 && j%5==0) OR any 8-neighbor has a stone
        For each legal candidate (i, j):
            bonus <- moveWithScore(gameSession, {i, j}, !currentNode.owner)
            simscore <- simulateRandomPlay(gameSession, rng, extramoves=1)
                // Shuffles empty cells into moves[0], moves[1]; plays up to 180 random plies
                // skipping eye-fills (enemynear < 2 && bordercnt == 4); stops on 2 passes;
                // scores with roughScoring(); rolls back (moveMade + 1) moves
            child.w <- (simscore >= 0 ? 1 : 0); child.n <- 1

        // 4. BACKPROPAGATION:
        Walk parent pointers up to root, adding deltasim to n and wincnt to w
        gameSession.undoMove(depth)

        IF elapsed_ms > max_thinking_time (2200 ms): BREAK

    Choose root child with maximum visit count n (or return {0, 0} to pass)
    Advance root to chosen child and apply move to gameSession
    RETURN chosen position
```

**B. Depth-Limited Minimax (`MinimaxAI::ourMove` & `MinimaxAI::treeSearch` — `engine/MinimaxAI.cpp`):**
```text
FUNCTION MinimaxAI::ourMove():
    gameSession <- mainGame
    Evaluate Pass: ans <- {treeSearch(1), {0, 0}} (and undo)
    FOR each empty cell (i, j) matching the 5x5 anchor or 8-neighbor proximity filter:
        reward <- moveWithScore(gameSession, {i, j}, !prevowner)
        IF reward is finite:
            val <- treeSearch(1) + reward
            IF val > ans.first: ans <- {val, {i, j}}
            gameSession.undoMove(1)
    RETURN ans.second

FUNCTION MinimaxAI::treeSearch(depth):
    IF depth <= 0 OR last two moves were both passes (position.x == 0):
        RETURN roughScoring(gameSession)
    Evaluate Pass -> ans <- treeSearch(depth - 1) (and undo)
    FOR each candidate empty cell (i, j):
        reward <- moveWithScore(gameSession, {i, j}, !prevowner)
        IF reward is finite:
            IF gameSession.previous_moves.back().owner != side:
                ans <- max(ans, treeSearch(depth - 1) + reward)
            ELSE:
                ans <- min(ans, treeSearch(depth - 1) - reward)
            gameSession.undoMove(1)
    RETURN ans
```

---

### 4.5 Function Explanation

Below are detailed explanations of **8 core functions** spanning move validation, stone placement, DSU capture and merging, undo rollback, area scoring, MCTS search, and GUI coordinate mapping.

---

#### Function 1: `Game::isValidMove`
- **Signature & Location:** `bool Game::isValidMove(go::Cord2i position, bool side)` — `engine/engine.cpp` (lines 8–47)
- **Purpose:** Determines whether placing a stone of player `side` at 1-indexed coordinate `position` obeys Go's bounds, empty-cell, Suicide, and Simple Ko rules without mutating board state.
- **Input Parameters:**
  - `position` (`go::Cord2i`): Target 1-based board coordinates `{x, y}`.
  - `side` (`bool`): Active player (`false`/`0` = Black, `true`/`1` = White).
- **Return Value:** `bool` — `true` if legal, `false` if illegal.
- **Key C++ Statements:**
  ```cpp
  if (position.x < 1 || position.x > BOARDSIZE || position.y < 1 || position.y > BOARDSIZE) return false;
  if (currentBoard[position.x][position.y] != 0) return false;
  ```
  *Rejects out-of-bounds clicks and already occupied intersections.*
  ```cpp
  if (currentBoard[adj.x][adj.y] == side + 1) {
      oursidetotallib += rootLiberties[adjroot.x][adjroot.y].size() - 1;
  } else {
      theirsideminlib = std::min(
          theirsideminlib,
          rootLiberties[adjroot.x][adjroot.y].size()
      );
      if (
          rootLiberties[adjroot.x][adjroot.y].size() == 1 &&
          rootChilds[adjroot.x][adjroot.y].size() == 1 &&
          sus.x == 0 && sus.y == 0
      ) {
          sus = adjroot;
      } else if (rootLiberties[adjroot.x][adjroot.y].size() == 1) {
          sus = {-1, -1};
      }
  }
  ```
  *Accumulates friendly liberties remaining after `position` is filled (`size() - 1`), tracks the minimum liberty count of adjacent enemy groups, and records `sus` only if exactly one single-stone opponent group would be captured.*
  ```cpp
  if (theirsideminlib > 1 && oursidetotallib == 0) return false;
  if (
      sus.x > 0 && sus.y > 0 &&
      previous_moves.back().placed.size() == 1 && previous_moves.back().removed.size() == 1 &&
      previous_moves.back().placed.back() == sus && previous_moves.back().removed.back() == position
  ) return false;
  ```
  *First condition enforces the Suicide rule (illegal unless an enemy group is captured or our chain retains at least 1 liberty). Second condition enforces Simple Ko by blocking immediate recapture of the stone `sus` that captured `position` on the immediately preceding turn.*

---

#### Function 2: `Game::placeStone`
- **Signature & Location:** `bool Game::placeStone(go::Cord2i position, bool side)` — `engine/engine.cpp` (lines 49–85)
- **Purpose:** Executes a legal move on `currentBoard`, updates liberties, captures zero-liberty opponent chains, merges adjacent friendly chains, and records the move delta for Undo/Ko.
- **Input Parameters:**
  - `position` (`go::Cord2i`): Target 1-based board coordinate `{x, y}`.
  - `side` (`bool`): Player color (`0` = Black, `1` = White).
- **Return Value:** `bool` — `true` if placed successfully; `false` if rejected by `isValidMove()`.
- **Key C++ Statements:**
  ```cpp
  if (!isValidMove(position, side)) return false;
  future_moves.clear();
  currentBoard[position.x][position.y] = side + 1;
  ```
  *Guards board integrity, invalidates any pending Redo branch, and writes `1` (Black) or `2` (White) to the board.*
  ```cpp
  if (currentBoard[adj.x][adj.y] != 0) {
      rootLiberties[adjroot.x][adjroot.y].erase(position);
      if (currentBoard[adj.x][adj.y] != side + 1 && rootLiberties[adjroot.x][adjroot.y].size() == 0) {
          removeDSU(adj, &(thismove.removed));
      }
  } else {
      rootLiberties[position.x][position.y].insert(adj);
  }
  ```
  *Removes `position` from every adjacent group's liberty set, triggers capture via `removeDSU()` whenever an opponent group reaches zero liberties (capturing BEFORE merging friendly stones ensures newly freed cells are properly restored), and inserts empty neighbors as liberties of the new stone.*
  ```cpp
  if (currentBoard[adj.x][adj.y] == side + 1) {
      mergeDSU(position, adj);
  }
  ```
  *Unites the newly placed stone with all adjacent friendly chains in a second loop.*
  ```cpp
  previous_moves.push_back(thismove);
  if (previous_moves.size() > UNDOSTSZ) previous_moves.pop_front();
  ```
  *Appends the move delta (`placed` and `removed`) to the bounded history deque.*

---

#### Function 3: `Game::removeDSU`
- **Signature & Location:** `bool Game::removeDSU(go::Cord2i u, std::vector<go::Cord2i> *removedStones = nullptr)` — `engine/engine.hpp` (lines 151–177)
- **Purpose:** Removes an entire captured stone chain from `currentBoard`, restores newly vacated liberties to all bordering opponent chains, records removed coordinates, and resets each vacated cell's DSU state.
- **Input Parameters:**
  - `u` (`go::Cord2i`): Any stone coordinate belonging to the group to be captured.
  - `removedStones` (`std::vector<go::Cord2i>*`, optional): Output vector to receive every captured stone's coordinate.
- **Return Value:** `bool` — always returns `true`.
- **Key C++ Statements:**
  ```cpp
  int8_t color = currentBoard[u.x][u.y];
  u = root(u);
  for (go::Cord2i v : rootChilds[u.x][u.y]) {
      for (int _ = 0; _ < 4; _++) {
          go::Cord2i adj = {v.x + ADJCORD_X[_], v.y + ADJCORD_Y[_]};
          if (currentBoard[adj.x][adj.y] == 127) continue;
          go::Cord2i adjroot = root(adj);
          if (currentBoard[adj.x][adj.y] != color && currentBoard[adj.x][adj.y] != 0) {
              rootLiberties[adjroot.x][adjroot.y].insert(v);
          }
      }
      if (removedStones != nullptr) {
          removedStones->push_back(v);
      }
      if (v == u) continue;
      ancestor[v.x][v.y] = v;
      rootChilds[v.x][v.y].clear(); rootChilds[v.x][v.y].push_back(v);
      rootLiberties[v.x][v.y].clear();
      currentBoard[v.x][v.y] = 0;
  }
  ```
  *Iterates through every member stone `v` stored in `rootChilds[u]`, immediately grants `v` back as a liberty to adjacent chains of the opposite color, appends `v` to `removedStones`, and resets non-root cells before clearing the root `u` after the loop (preventing invalidation of the `rootChilds[u]` vector while iterating over it).*

---

#### Function 4: `Game::mergeDSU` (with `go::Set2i::mergeTo`)
- **Signature & Location:** `bool Game::mergeDSU(go::Cord2i u, go::Cord2i v)` — `engine/engine.hpp` (lines 134–149); `void go::Set2i::mergeTo(Set2i &otherset)` — `engine/engine.hpp` (lines 84–97)
- **Purpose:** Merges two connected same-color stone chains into a single DSU component and computes the exact union of their liberty sets without double-counting shared liberties.
- **Input Parameters:**
  - `u`, `v` (`go::Cord2i`): Coordinates of two adjacent same-color stones.
- **Return Value:** `bool` — `true` if two distinct components were merged, `false` if `u` and `v` already shared the same root.
- **Key C++ Statements:**
  ```cpp
  u = root(u); v = root(v);
  if (u == v) return false;
  if (rootChilds[u.x][u.y].size() < rootChilds[v.x][v.y].size()) std::swap(u, v);
  ancestor[v.x][v.y] = u;
  for (go::Cord2i &pos : rootChilds[v.x][v.y]) {
      rootChilds[u.x][u.y].push_back(pos);
  }
  rootChilds[v.x][v.y].clear();
  rootLiberties[v.x][v.y].mergeTo(rootLiberties[u.x][u.y]);
  ```
  *Applies union-by-size so the smaller member list is always copied into the larger root, then merges bitmask liberties via `mergeTo()`.*
  ```cpp
  otherset.cnt += __popcnt((~otherset.availability[x]) & availability[x]);
  otherset.availability[x] |= availability[x];
  ```
  *Inside `Set2i::mergeTo`, hardware instruction `__popcnt` counts only the liberty bits in row `x` that were NOT already present in `otherset`, guaranteeing exact liberty counts in O(active rows).*

---

#### Function 5: `Game::undoMove`
- **Signature & Location:** `bool Game::undoMove(int moves)` — `engine/engine.cpp` (lines 99–113)
- **Purpose:** Reverts up to `moves` plies from `previous_moves` onto `future_moves`, restoring the board and rebuilding DSU group/liberty tables.
- **Input Parameters:**
  - `moves` (`int`): Number of plies to undo (`1` in PvP mode, `2` in AI modes, or `depth` / `moveMade + extramoves` inside MCTS rollbacks).
- **Return Value:** `bool` — always returns `true`.
- **Key C++ Statements:**
  ```cpp
  while (moves-- && previous_moves.size() > 1) {
      int side = previous_moves.back().owner;
      for (go::Cord2i pos : previous_moves.back().placed) {
          currentBoard[pos.x][pos.y] = 0;
      }
      for (go::Cord2i pos : previous_moves.back().removed) {
          currentBoard[pos.x][pos.y] = (!side) + 1;
      }
      future_moves.push_back(previous_moves.back());
      previous_moves.pop_back();
  }
  recalculateDSU();
  ```
  *Preserves the initial sentinel at `previous_moves[0]` (`size() > 1`), clears placed stones, restores any captured opponent stones as `(!side) + 1`, transfers the `Move` record to `future_moves`, and calls `recalculateDSU()` once at the end to synchronize all DSU roots and liberties.*

---

#### Function 6: `roughScoring`
- **Signature & Location:** `double roughScoring(Game &gameSession)` — `engine/MCTSRandomAI.cpp` (lines 71–116)
- **Purpose:** Evaluates an area-based score of a board position (stones plus surrounded empty territory) without recursion, returning a White-favorable differential for AI evaluation.
- **Input Parameters:**
  - `gameSession` (`Game &`): Reference to the game state being scored (temporarily marks visited empty cells as `3` and restores them to `0` before returning).
- **Return Value:** `double` — negative of Black-minus-White area (`> 0` favors White, `< 0` favors Black, `0` is even).
- **Key C++ Statements:**
  ```cpp
  std::stack<go::Cord2i> stk;
  stk.push({i, j});
  gameSession.currentBoard[i][j] = 3;
  while (!stk.empty()) {
      go::Cord2i currentPosition = stk.top(); stk.pop();
      count++;
      for (int _ = 0; _ < 4; _++) {
          go::Cord2i adj = {currentPosition.x + ADJCORD_X[_], currentPosition.y + ADJCORD_Y[_]};
          if (gameSession.currentBoard[adj.x][adj.y] > 2) continue;
          if (gameSession.currentBoard[adj.x][adj.y] == 0) {
              gameSession.currentBoard[adj.x][adj.y] = 3;
              stk.push(adj);
          } else {
              neigh[gameSession.currentBoard[adj.x][adj.y] - 1] = 1;
          }
      }
  }
  ```
  *Performs an iterative DFS using `std::stack`, skipping borders (`127`) and already-visited empty cells (`3`) via the single check `> 2`, while flagging whether the connected empty region touches Black (`neigh[0]`) and/or White (`neigh[1]`).*
  ```cpp
  if (neigh[0] && !neigh[1]) {
      score += count;
  } else if (!neigh[0] && neigh[1]) {
      score -= count;
  }
  ```
  *Awards the empty region only if it is exclusively bordered by one color (dame / neutral intersections touching both colors add `0`). Finally restores all `3` cells to `0` and returns `-score`.*

---

#### Function 7: `MCTSBOT::ourTurn`
- **Signature & Location:** `go::Cord2i MCTSBOT::ourTurn()` — `engine/MCTSRandomAI.hpp` (lines 136–203)
- **Purpose:** Runs time-bounded Monte Carlo Tree Search from the current `root` node for `max_thinking_time` ms (default 2,200 ms) and returns the AI's selected board coordinate (or `{0, 0}` to pass).
- **Input Parameters:** None (operates on `this->gameSession`, `this->root`, `this->rng`, `this->side`, and `this->max_thinking_time`).
- **Return Value:** `go::Cord2i` — chosen 1-based intersection `{x, y}`, or `{0, 0}` if passing.
- **Key C++ Statements:**
  ```cpp
  while (!currentNode->childs.empty()) {
      int id = 0;
      for (int i = 0; i < currentNode->childs.size(); i++) {
          if (currentNode->childs[id]->calculateWeight(side) < currentNode->childs[i]->calculateWeight(side)) {
              id = i;
          }
      }
      currentNode = currentNode->childs[id];
      gameSession.placeStone(currentNode->movement.position, currentNode->movement.owner);
      depth++;
      idstack.push(id);
  }
  ```
  *Selection phase: traverses down to a leaf by greedily choosing the child with maximum UCB1 + progressive bias weight, replaying each move onto `gameSession`.*
  ```cpp
  double wincnt, deltasim;
  currentNode->expandNode(gameSession, rng, &wincnt);
  deltasim = currentNode->childs.size();
  simcnt += deltasim;
  while (currentNode->parent != nullptr) {
      currentNode->parent->n += deltasim;
      currentNode->parent->w += wincnt;
      idstack.pop();
      currentNode = currentNode->parent;
  }
  gameSession.undoMove(depth);
  ```
  *Expansion/Simulation + Backpropagation: expands all pruned legal children (each receiving one random playout via `simulateRandomPlay`), propagates total visits `deltasim` and wins `wincnt` back to `root`, and rolls back `gameSession` by `depth` plies.*
  ```cpp
  for (MoveNode * achild : root->childs) {
      if (achild != nullptr) if (achild->n > candidate_child->n) {
          candidate_child = achild;
      }
  }
  ```
  *After the time budget expires, selects the most-visited child (robust child criterion), advances `root` to reuse the subtree on future turns, applies the move to `gameSession`, and returns its coordinate.*

---

#### Function 8: `GameWindow::pixelToBoardPosition`
- **Signature & Location:** `bool GameWindow::pixelToBoardPosition(sf::Vector2i pixel, int& boardX, int& boardY) const` — `ui/game_window.cpp` (lines 68–100)
- **Purpose:** Converts an SFML window mouse pixel coordinate `(pixel.x, pixel.y)` into a valid 1-based Go board intersection `(boardX, boardY)` if the click falls within a snap tolerance around a grid crossing.
- **Input Parameters:**
  - `pixel` (`sf::Vector2i`): Cursor position in window pixels.
  - `boardX`, `boardY` (`int&`): Output references populated with 1-based column and row (`1..19`) when returning `true`.
- **Return Value:** `bool` — `true` if `pixel` snaps to a valid board intersection; `false` if outside the board or too far from any grid crossing.
- **Key C++ Statements:**
  ```cpp
  const float spacing = boardSpacing();

  const int column = static_cast<int>(
      std::lround((static_cast<float>(pixel.x) - boardMargin) / spacing)
  );
  const int row = static_cast<int>(
      std::lround((static_cast<float>(pixel.y) - boardMargin) / spacing)
  );

  if (column < 0 || column >= BOARDSIZE ||
      row < 0 || row >= BOARDSIZE) {
      return false;
  }
  ```
  *Computes nearest 0-based grid indices using `boardMargin = 40.f` and `spacing = (800 - 80) / 18 = 40.f`, rejecting points outside `0..18`.*
  ```cpp
  const float intersectionX = boardMargin + column * spacing;
  const float intersectionY = boardMargin + row * spacing;
  const float clickTolerance = spacing * 0.35f;
  if (std::abs(static_cast<float>(pixel.x) - intersectionX) > clickTolerance ||
      std::abs(static_cast<float>(pixel.y) - intersectionY) > clickTolerance) {
      return false;
  }
  boardX = column + 1;
  boardY = row + 1;
  return true;
  ```
  *Enforces a ±14 px Chebyshev snap zone (`0.35 * 40`) around the exact grid crossing so accidental clicks between intersections are ignored, then converts to the engine's 1-based coordinates (`1..19`).*

---

### 4.6 Function Relationships

The modules interact through clean, unidirectional call chains: **UI (`GameWindow` / Popups / `GameMenu`) → Handler (`engine/handler.cpp`) → Engine (`Game`) & AI (`MCTSBOT` / `MinimaxAI`)**, with the UI reading `mainGame` directly during the render pass.

#### 1. Human Click → Move Execution → AI Turn → Render Sequence

```mermaid
sequenceDiagram
    participant User
    participant GW as GameWindow (ui)
    participant H as Handler (engine/handler)
    participant G as mainGame (Game)
    participant AI as mctsR / minimaxAI
    participant Audio as audio::SFX (ui/assets)

    User->>GW: Left-click release on board
    GW->>GW: processEvents() -> MouseButtonReleasedEventHandler()
    GW->>GW: pixelToBoardPosition(pixel, boardX, boardY)
    GW->>H: stonePlaceEvent(boardX, boardY)
    H->>G: mainGame.placeStone({x, y}, !previous_moves.back().owner)
    G->>G: isValidMove() -> removeDSU() [if capture] -> mergeDSU()
    G-->>H: returns true / false
    opt gamemode_flag == 1 or 2 and move succeeded
        H->>AI: opponentMove(x, y)
    end
    GW->>Audio: audio::SFX::placeStone()
    GW->>GW: drawBoard() & gameMenu.drawMenu() & window.display()

    Note over GW,AI: Next iteration of while (window.isOpen())
    GW->>H: AIMoveEvent()
    H->>AI: mctsR.ourTurn() or minimaxAI.ourMove()
    AI->>AI: Tree Search + moveWithScore() + roughScoring()
    AI-->>H: returns loca (Cord2i)
    H->>G: mainGame.placeStone(loca, 1) or passTurn(1)
    GW->>Audio: audio::SFX::placeStone()
    GW->>GW: Re-render updated board & TurnIndicator
```

#### 2. Undo / Redo Call Chain
1. User clicks `UNDO` (or `REDO`) in `GameMenu` → `GameMenu::releasedHandler()` triggers `Button::releasedHandler()`, invoking the function pointer `undoButton.onClick = &undoEvent` (or `redoButton.onClick = &redoEvent`).
2. `undoEvent()` / `redoEvent()` in `engine/handler.cpp` checks `gamemode_flag`:
   - Mode `0` (PvP): calls `mainGame.undoMove(1)` (or `redoMove(1)`).
   - Mode `1` (`MCTS RandomSim`): calls `mainGame.undoMove(2)` (or `redoMove(2)`), then `mctsR.init()` to copy the rolled-back `mainGame` and reset the MCTS root.
   - Mode `2` (`Minimax AI`): calls `mainGame.undoMove(2)` (or `redoMove(2)`), then `minimaxAI.init()`.
3. `Game::undoMove()` / `Game::redoMove()` replays `placed`/`removed` vectors on `currentBoard`, moves records between `previous_moves` and `future_moves`, and calls `recalculateDSU()`.
4. On the next frame, `GameWindow::drawBoard()` and `TurnIndicator::drawIndicator()` automatically reflect the restored board and active player.

#### 3. Save / Load Game Call Chain
- **Save Flow:** `GameMenu::saveButton` → `SavePopupWindow::turnVisible()` → `listFilesOnly(".\\saves", namelist)` (`controller/systemutil.cpp`) suggests next free `saveN` → user types name via `sf::Event::TextEntered` → `Input::characterInput()` → clicking `saveButton` checks duplicates and calls `saveGame(textInput.innerText)` (`engine/handler.cpp`) → appends `".txt"` → `mainGame.saveGame(filename, gamemode_flag)` (`engine/engine.cpp`) writes `./saves/<name>.txt` → `notifications.requestNotification("Game saved!")` plays `audio::SFX::newNotification()`.
- **Load Flow:** `GameMenu::loadButton` → `LoadPopupWindow::turnVisible()` → `listFilesOnly(".\\saves", namelist)` populates list and strips `.txt` → user scrolls (`scrollHandler`) and clicks an entry → `LoadPopupWindow::releasedHandler()` calls `loadGame(namelist[index])` (`engine/handler.cpp`) → `mainGame.loadGame(filename, &gamemode_flag)` reads mode, turn, and 19×19 board, resets move stacks, and calls `recalculateDSU()` → `LoadPopupWindow` calls `gameMenu.gamemodeSelector.switchSelection(gamemode_flag)` (which triggers `switchGamemodeEvent()` and re-initializes the selected AI) and pushes `"Game loaded"` to `notifications`.

---

### 4.7 Worked Board Configuration Examples

All examples below use the exact **1-based coordinate system** of `Game::currentBoard[x][y]`, where `x` is the column (`1..19`, left to right), `y` is the row (`1..19`, top to bottom), `.` = `0` (empty), `B` = `1` (Black, `side = 0`), `W` = `2` (White, `side = 1`), and `#` = `127` (border sentinel at `x = 0` or `y = 0`). Only the relevant top-left 5×5 excerpt (`x = 1..5`, `y = 1..5`) is shown; all other intersections are `0`.

---

#### Example 1: Connected Group Merging & Deduplicated Liberty Counting (`mergeDSU` & `go::Set2i::mergeTo`)

**Scenario:** Black already has two separate single-stone groups at `(2, 3)` and `(3, 2)` that **share two empty liberties** at `(2, 2)` and `(3, 3)`. Black plays at `(3, 3)`, connecting them into one 3-stone chain. This demonstrates both DSU merging and how `go::Set2i::mergeTo` avoids double-counting the shared liberty `(2, 2)`.

**Initial Board State (Before `placeStone({3, 3}, 0)`):**
```text
    x=0  1  2  3  4  5
y=0  #   #  #  #  #  #
y=1  #   .  .  .  .  .
y=2  #   .  .  B  .  .    <- B at (3,2): root={3,2}, libs={(2,2),(4,2),(3,1),(3,3)}, cnt=4
y=3  #   .  B  .  .  .    <- B at (2,3): root={2,3}, libs={(1,3),(3,3),(2,2),(2,4)}, cnt=4
y=4  #   .  .  .  .  .
y=5  #   .  .  .  .  .
```

**Step-by-Step Execution Trace:**
1. **`Game::isValidMove({3, 3}, 0)`:**
   - Bounds (`1..19`) and occupancy (`currentBoard[3][3] == 0`) pass.
   - 4-neighbor scan (`ADJCORD` order: `{4,3}`, `{3,2}`, `{3,4}`, `{2,3}`):
     - `adj = {4, 3}` (`0`): `oursidetotallib` becomes `1`.
     - `adj = {3, 2}` (`1 == side + 1`): `oursidetotallib += (4 - 1)` → `4`.
     - `adj = {3, 4}` (`0`): `oursidetotallib` becomes `5`.
     - `adj = {2, 3}` (`1 == side + 1`): `oursidetotallib += (4 - 1)` → `8`.
   - `oursidetotallib == 8 > 0` (not suicide), `sus == {0, 0}` (not Ko) → returns `true`.
2. **`Game::placeStone({3, 3}, 0)` — First Neighbor Loop (Liberty Updates):**
   - `currentBoard[3][3] = 1`; `thismove.placed = {{3, 3}}`.
   - `adj = {4, 3}` (`0`): insert `{4, 3}` into `rootLiberties[3][3]`.
   - `adj = {3, 2}` (`1`): erase `{3, 3}` from `rootLiberties[3][2]` → remaining `{(2,2), (4,2), (3,1)}`, `cnt = 3`.
   - `adj = {3, 4}` (`0`): insert `{3, 4}` into `rootLiberties[3][3]` → now `{(4,3), (3,4)}`, `cnt = 2`.
   - `adj = {2, 3}` (`1`): erase `{3, 3}` from `rootLiberties[2][3]` → remaining `{(1,3), (2,2), (2,4)}`, `cnt = 3`.
3. **`Game::placeStone({3, 3}, 0)` — Second Neighbor Loop (Friendly DSU Merges):**
   - `adj = {3, 2}`: calls `mergeDSU({3, 3}, {3, 2})`. Both have `rootChilds.size() == 1`, so `u = {3, 3}` stays root and `ancestor[3][2] = {3, 3}`. `rootChilds[3][3]` becomes `{(3,3), (3,2)}`. `rootLiberties[3][2].mergeTo(rootLiberties[3][3])` yields `{(4,3), (3,4), (2,2), (4,2), (3,1)}`, `cnt = 5`.
   - `adj = {2, 3}`: calls `mergeDSU({3, 3}, {2, 3})`. `u = root({3,3}) = {3,3}` (size 2) absorbs `v = {2,3}` (size 1): `ancestor[2][3] = {3, 3}`, `rootChilds[3][3] = {(3,3), (3,2), (2,3)}`.
   - Inside `rootLiberties[2][3].mergeTo(rootLiberties[3][3])`:
     - Row `x = 1`: `availability[1]` has bit `3` (`(1,3)`). Not in `otherset` → `__popcnt` adds `1`.
     - Row `x = 2`: `availability[2]` has bits `2` and `4` (`(2,2), (2,4)`), while `otherset.availability[2]` **already has bit `2` (`(2,2)`) set**. Thus `(~otherset.availability[2]) & availability[2]` isolates **only bit `4`**, so `__popcnt` adds `1` (not `2`!), preventing double-counting of `(2, 2)`.
   - Final `rootLiberties[3][3].size()` = `5 + 1 + 1 = 7`.

**Resulting Board State (After `placeStone({3, 3}, 0)`):**
```text
    x=0  1  2  3  4  5
y=0  #   #  #  #  #  #
y=1  #   .  .  +  .  .    '+' marks the 7 distinct liberties of root {3,3}:
y=2  #   .  +  B  +  .    {(1,3), (2,2), (2,4), (3,1), (3,4), (4,2), (4,3)}
y=3  #   +  B  B  +  .    rootChilds[3][3] = {(3,3), (3,2), (2,3)}
y=4  #   .  +  +  .  .    ancestor[3][2] = ancestor[2][3] = {3,3}
y=5  #   .  .  .  .  .    previous_moves.back(): owner=0, placed={(3,3)}, removed={}
```

---

#### Example 2: Multi-Stone Capture on the Board Edge (`placeStone` & `removeDSU`)

**Scenario:** A connected 2-stone White chain at `{(2, 1), (3, 1)}` lies along the top edge (`y = 1`, bordered by sentinel `127` at `y = 0`) and is surrounded by Black stones at `(1, 1)`, `(2, 2)`, and `(3, 2)`. White has only one liberty left at `(4, 1)`. Black plays `(4, 1)` to capture both White stones simultaneously.

**Initial Board State (Before `placeStone({4, 1}, 0)`):**
```text
    x=0  1  2  3  4  5
y=0  #   #  #  #  #  #    <- Sentinel border (127); does NOT count as liberties
y=1  #   B  W  W  .  .    <- White root={2,1}, rootChilds={(2,1),(3,1)}, rootLiberties={(4,1)} (cnt=1)
y=2  #   .  B  B  .  .    <- Black chain {(2,2),(3,2)} has liberties {(1,2),(2,3),(3,3),(4,2)} (cnt=4)
y=3  #   .  .  .  .  .    <- Black stone (1,1) has liberty {(1,2)} (cnt=1)
y=4  #   .  .  .  .  .
```

**Step-by-Step Execution Trace:**
1. **`Game::isValidMove({4, 1}, 0)`:**
   - `adj = {5, 1}` (`0`): `oursidetotallib` = `1`.
   - `adj = {4, 0}` (`127`): skipped via sentinel check.
   - `adj = {4, 2}` (`0`): `oursidetotallib` = `2`.
   - `adj = {3, 1}` (`2`, `adjroot = {2, 1}`): `rootLiberties[2][1].size() == 1` → `theirsideminlib = 1`. Because `rootChilds[2][1].size() == 2 != 1`, the `else if` branch sets `sus = {-1, -1}` (a 2-stone capture can never be a Simple Ko).
   - Returns `true`.
2. **`Game::placeStone({4, 1}, 0)`:**
   - Sets `currentBoard[4][1] = 1`; `thismove.placed = {{4, 1}}`.
   - First neighbor loop:
     - `adj = {5, 1}` (`0`): inserts `{5, 1}` into `rootLiberties[4][1]`.
     - `adj = {4, 0}` (`127`): skipped.
     - `adj = {4, 2}` (`0`): inserts `{4, 2}` into `rootLiberties[4][1]`.
     - `adj = {3, 1}` (`2`, `adjroot = {2, 1}`): erases `{4, 1}` from `rootLiberties[2][1]`. Now `rootLiberties[2][1].size() == 0`! Triggers `removeDSU({3, 1}, &thismove.removed)`.
3. **`Game::removeDSU({3, 1}, &thismove.removed)`:**
   - `color = 2`, `u = root({3, 1}) = {2, 1}`.
   - Processes `v = {2, 1}`:
     - Neighbor `(3, 1)` is `color` (ignored); `(2, 0)` is `127` (ignored).
     - Neighbor `(2, 2)` is Black (`1 != 2`): inserts `{2, 1}` into `rootLiberties[root(2, 2)]`.
     - Neighbor `(1, 1)` is Black (`1 != 2`): inserts `{2, 1}` into `rootLiberties[1][1]` (restoring `(1, 1)` from 1 liberty to 2 liberties!).
     - Appends `{2, 1}` to `thismove.removed`. Skips resetting root `u` until loop exit.
   - Processes `v = {3, 1}`:
     - Neighbor `(4, 1)` is Black (`1 != 2`): inserts `{3, 1}` into `rootLiberties[4][1]` (now `{(5,1), (4,2), (3,1)}`, `cnt = 3`).
     - Neighbor `(3, 2)` is Black (`1 != 2`): inserts `{3, 1}` into `rootLiberties[root(3, 2)]`.
     - Appends `{3, 1}` to `thismove.removed`.
     - Resets `ancestor[3][1] = {3, 1}`, `rootChilds[3][1] = {{3, 1}}`, clears `rootLiberties[3][1]`, sets `currentBoard[3][1] = 0`.
   - After loop: resets root `{2, 1}` similarly and sets `currentBoard[2][1] = 0`.
4. Second neighbor loop finds no adjacent Black stones next to `(4, 1)` (diagonal `(3, 2)` is not orthogonal). Pushes `thismove` to `previous_moves`.

**Resulting Board State (After `placeStone({4, 1}, 0)`):**
```text
    x=0  1  2  3  4  5
y=0  #   #  #  #  #  #
y=1  #   B  .  .  B  .    <- (2,1) and (3,1) cleared to 0; B at (4,1) has 3 liberties: {(3,1),(4,2),(5,1)}
y=2  #   .  B  B  .  .    <- B chain {(2,2),(3,2)} gained (2,1) and (3,1) -> cnt = 6
y=3  #   .  .  .  .  .    <- B at (1,1) gained (2,1) -> liberties {(1,2),(2,1)}, cnt = 2
y=4  #   .  .  .  .  .    <- previous_moves.back(): owner=0, placed={(4,1)}, removed={(2,1),(3,1)}
```

---

#### Example 3: Suicide Rule Rejection & Simple Ko Rule Enforcement (`isValidMove`)

##### Part A — Suicide Rule Rejection in the Top-Left Corner

**Initial Board State:** White stones occupy `(2, 1)` and `(1, 2)`, each with 3 liberties. Black (`side = 0`) attempts to play inside the surrounded corner `(1, 1)`.
```text
    x=0  1  2  3  4
y=0  #   #  #  #  #
y=1  #   .  W  .  .    <- W at (2,1): liberties {(1,1),(3,1),(2,2)}, cnt=3
y=2  #   W  .  .  .    <- W at (1,2): liberties {(1,1),(2,2),(1,3)}, cnt=3
y=3  #   .  .  .  .
```
**Trace of `isValidMove({1, 1}, 0)`:**
- `adj = {2, 1}` (White, `cnt = 3`): `theirsideminlib = min(67, 3) = 3`.
- `adj = {1, 0}` (`127`): skipped.
- `adj = {1, 2}` (White, `cnt = 3`): `theirsideminlib = min(3, 3) = 3`.
- `adj = {0, 1}` (`127`): skipped.
- End of loop: `theirsideminlib = 3` (`> 1`) and `oursidetotallib = 0`.
- Condition `if (theirsideminlib > 1 && oursidetotallib == 0) return false;` triggers → **Move rejected as Suicide**. `currentBoard` and `previous_moves` remain completely unchanged.

##### Part B — Simple Ko Capture and Immediate Recapture Rejection

**Initial Board State (Before Black's Capture at `{3, 2}`):**
```text
    x=0  1  2  3  4  5
y=0  #   #  #  #  #  #
y=1  #   .  B  W  .  .    <- W at (2,2) is a single stone with 1 liberty: {(3,2)}
y=2  #   B  W  .  W  .    <- Black plays (3,2) to capture W at (2,2)
y=3  #   .  B  W  .  .
y=4  #   .  .  .  .  .
```

**Step 1 — Black plays `placeStone({3, 2}, 0)` (Legal Capture):**
- `isValidMove({3, 2}, 0)` finds `theirsideminlib = 1` (from White's `{2, 2}`), `oursidetotallib = 0`, and `sus = {2, 2}`. Assuming the preceding move was elsewhere, Ko does not trigger and `theirsideminlib > 1` is `false` → returns `true`.
- `placeStone({3, 2}, 0)` removes White `(2, 2)` via `removeDSU()`, restores `{2, 2}` as the sole liberty of Black's new stone `(3, 2)`, and pushes:
  `previous_moves.back() = { position: {3, 2}, owner: 0, placed: {{3, 2}}, removed: {{2, 2}} }`.

**Board State After Black's Move (Ko Shape Active):**
```text
    x=0  1  2  3  4  5
y=0  #   #  #  #  #  #
y=1  #   .  B  W  .  .
y=2  #   B  .  B  W  .    <- B at (3,2) is a single stone (rootChilds size=1) with 1 liberty {(2,2)}
y=3  #   .  B  W  .  .    <- White now attempts immediate recapture at (2,2)
y=4  #   .  .  .  .  .
```

**Step 2 — White attempts immediate recapture `placeStone({2, 2}, 1)`:**
- Calls `isValidMove({2, 2}, 1)`:
  - `adj = {3, 2}` (Black, `rootLiberties[3][2].size() == 1`, `rootChilds[3][2].size() == 1`): sets `theirsideminlib = 1` and `sus = {3, 2}`.
  - `adj = {2, 1}`, `{2, 3}`, `{1, 2}` (Black stones, each having ≥ 2 liberties): `theirsideminlib` stays `1`, `sus` stays `{3, 2}`.
  - `oursidetotallib == 0`, `theirsideminlib == 1` → passes the Suicide check (because it *would* capture `{3, 2}`).
  - Reaches the **Simple Ko check** (`engine/engine.cpp:41-45`):
    - `sus.x > 0 && sus.y > 0` (`{3, 2}`) → `true`
    - `previous_moves.back().placed.size() == 1` → `true`
    - `previous_moves.back().removed.size() == 1` → `true`
    - `previous_moves.back().placed.back() == sus` (`{3, 2} == {3, 2}`) → `true`
    - `previous_moves.back().removed.back() == position` (`{2, 2} == {2, 2}`) → `true`
  - **Returns `false`!** White's immediate recapture at `(2, 2)` is blocked, preserving the board state until at least one intervening move (a Ko threat) is played elsewhere.
