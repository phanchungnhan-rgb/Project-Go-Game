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
5. [Game Development in C++ Tutorial](#5-game-development-in-c-tutorial)
   - 5.1 [Development Environment Setup](#51-development-environment-setup)
   - 5.2 [Overview of Useful C++ Game & GUI Libraries](#52-overview-of-useful-c-game--gui-libraries)
   - 5.3 [Structuring a C++ GUI Game Project with CMake](#53-structuring-a-c-gui-game-project-with-cmake)
   - 5.4 [Complete Starter Project Code (Minimal Interactive SFML 3.1.0 Go Board)](#54-complete-starter-project-code-minimal-interactive-sfml-310-go-board)
   - 5.5 [Detailed Line-by-Line Code Explanation](#55-detailed-line-by-line-code-explanation)
   - 5.6 [Step-by-Step Compilation, Execution, and Common Pitfalls](#56-step-by-step-compilation-execution-and-common-pitfalls)
6. [Code Modification](#6-code-modification)
   - 6.1 [Original Functions](#61-original-functions)
   - 6.2 [Proposed Modification](#62-proposed-modification)
   - 6.3 [Required Code Changes](#63-required-code-changes)
   - 6.4 [Modified Code](#64-modified-code)
   - 6.5 [Testing](#65-testing)
   - 6.6 [Explanation (Impact on Other Parts of the Program)](#66-explanation-impact-on-other-parts-of-the-program)
7. [Testing](#7-testing)
   - 7.1 [Testing Methodology & Environment](#71-testing-methodology--environment)
   - 7.2 [Detailed Test Case Tables](#72-detailed-test-case-tables)
   - 7.3 [Test Evidence](#73-test-evidence)
   - 7.4 [Bug Analysis](#74-bug-analysis)
   - 7.5 [Testing Summary](#75-testing-summary)
8. [Future Improvements](#8-future-improvements)
   - 8.1 [Complete End-Game Workflow, Scoring Display, and Match Reset](#81-complete-end-game-workflow-scoring-display-and-match-reset)
   - 8.2 [Configurable Board Sizes and Traditional Go Board Visuals](#82-configurable-board-sizes-and-traditional-go-board-visuals)
   - 8.3 [AI Algorithmic Upgrades, Asynchronous Execution, and Memory Safety](#83-ai-algorithmic-upgrades-asynchronous-execution-and-memory-safety)
   - 8.4 [Full Superko Enforcement, SGF Persistence, and Safe File I/O](#84-full-superko-enforcement-sgf-persistence-and-safe-file-io)
   - 8.5 [Cross-Platform Portability and UI/Audio Polish](#85-cross-platform-portability-and-uiaudio-polish)
   - 8.6 [Networked Multiplayer, Clocks, and Interactive Review Mode](#86-networked-multiplayer-clocks-and-interactive-review-mode)
   - 8.7 [Summary Roadmap](#87-summary-roadmap)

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
  Renders a textured 760×760 px board surface containing 19 horizontal and 19 vertical white grid lines spaced 40 px apart, textured black and white stones with subtle deterministic placement jitter, and a semi-transparent ghost preview stone (`alpha = 50`) under the mouse cursor. *(Note: Star points/hoshi markers and algebraic A–T / 1–19 coordinate labels are not drawn.)*
- **Sidebar Control Panel — Implemented (`GameMenu`):**  
  Positioned on the right (`x = 800`, width `380` px), providing interactive controls for `UNDO`, `REDO`, `PASS`, a game mode `DropdownSelector`, `SAVE`, `LOAD`, a configuration button (`[*]`), and a `TurnIndicator`.
- **Turn Indicator — Implemented (`TurnIndicator`):**  
  Displays `"Black turn"` or `"White turn"` dynamically derived from `!mainGame.previous_moves.back().owner`, accompanied by a translucent preview circle of the active player's color.
- **Toast Notification System — Implemented (`NotificationQueue`):**  
  Displays stacked blue notification banners in the top-left corner (`timeout = 1000` ms) with notification audio feedback (currently triggered by Save and Load popup events such as `"Game saved!"`, `"Name already existed"`, `"Game loaded"`, and `"Failed to load game"`).
- **Modal Popup Windows — Implemented (`PopupWindowLayer`):**
  - `SavePopupWindow`: Interactive text input (`Input`) with auto-suggested filename (`save1`–`save68`), duplicate check, and `save` button.
  - `LoadPopupWindow`: Scrollable, stencil-clipped list of saved `.txt` games from `.\saves`.
  - `ConfigurationPopupWindow`: Customization dialog for stone textures, background textures, music tracks, SFX themes, music volume slider, and SFX volume slider. *(Minor codebase quirk: `ConfigurationPopupWindow` initializes with `visible = true` so it opens at startup, and its `titleString` member defaults to `"Load"` rather than `"Settings"`.)*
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
  - Saves are stored as plain-text `.txt` files inside `./saves/` (the directory must exist prior to saving; `SavePopupWindow` notifies `"Can't open save folder"` if `.\saves` cannot be enumerated).
  - File format:
    1. Line 1: `gamemode_flag` (`0`, `1`, or `2`).
    2. Line 2: Last mover's `owner` (`0` or `1`, stored as `previous_moves.back().owner` on save and read into `turn` on load).
    3. Lines 3–21: 19×19 space-separated integer board matrix (`0`, `1`, or `2`).
  - On load, `previous_moves` is reset to a single sentinel `Move({0, 0}, turn)`, `future_moves` is cleared, `recalculateDSU()` reconstructs all groups and liberties, and `LoadPopupWindow` synchronizes `gameMenu.gamemodeSelector` with the loaded `gamemode_flag`. *(Note: Full move history is not serialized into save files, so Undo cannot step prior to the loaded position.)*

### 3.8 Optional Features and Customization

- **Board & Stone Themes — Implemented (`ui/assets.hpp/.cpp`, `ConfigurationPopupWindow`):**
  - Stone texture packs: Index `0` (`"Marble"`) and Index `1` (`"Gliter"`) exist in `assets/textures/stone_{black,white}_{0,1}.png`. *(Index `2`, `"Post apocalyptic"`, appears in the dropdown list but has no corresponding `.png` files in `assets/textures/`.)*
  - Background texture packs: Index `0` (`"Sandy"`) and Index `1` (`"Stone"`) swap board, sidebar, popup window, and wallpaper textures (`assets/textures/background_*_{0,1}.png`).
- **Audio & Music Customization — Implemented:**
  - Three looping background music tracks (`assets/audio/music/background_{0,1,2}.mp3`: `"Hotel California"`, `"Tiny lil adiantum"`, `"Cirno go go"`).
  - Two SFX themes (`assets/audio/sfx/{stone,button,slide,notification}_{0,1}.wav`: `"Half life"` and `東方Project`).
  - Continuous `Slider` controls for Music Volume and SFX Volume (`0.0` to `1.0`, mapped to SFML's `0`–`100` scale). *(Note: `audio::SFX::setVolume` adjusts `stone`, `button`, and `slide`, leaving `notification` at its default volume.)*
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
| **Optional** | Stone/Board Themes, Music/SFX Themes, Volume Sliders, Toasts | Implemented | 2 stone themes + 2 bg themes + 3 songs + 2 SFX packs |

---

## 4. Design Document

### 4.1 Program Structure

The project is organized into four source directories (`controller/`, `engine/`, `ui/`, `debug/`), a build definition (`CMakeLists.txt`), and a media directory (`assets/`). The UI communicates with the game engine primarily through the event-dispatch facade in `engine/handler.hpp` while reading `mainGame.currentBoard` and `mainGame.previous_moves` directly for rendering.

| File Path | CMake Target | Key Classes / Structs / Functions | Purpose |
| :--- | :--- | :--- | :--- |
| `CMakeLists.txt` | Build Config | Targets `DebugUtil`, `Engine`, `NoGoNoLife`, `copy_assets` | Configures CMake ≥ 3.23, builds vendored SFML 3.1.0 (audio on, network off), links libraries, and copies `assets/` into build output. |
| `controller/main.hpp`, `controller/main.cpp` | `NoGoNoLife` | `main()` | Application entry point: instantiates `GameWindow`, initializes `mctsR.init()`, and launches `gameWindow.run()`. |
| `controller/systemutil.hpp`, `controller/systemutil.cpp` | `NoGoNoLife` | `utf82u32()`, `currentPath()`, `listFilesOnly()` | Utility helpers for UTF-8 to UTF-32 conversion and Win32 directory file listing (`FindFirstFile` / `FindNextFile`) used by Save/Load popups. |
| `debug/log.hpp`, `debug/log.cpp` | `DebugUtil` | `CONSOLE_LOG(char *argtype, ...)` | Variadic console logger that prefixes diagnostic messages with a `UTC+0` timestamp via `gmtime` and `asctime`. |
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

---

## 5. Game Development in C++ Tutorial

Building a graphical desktop game in C++ is a substantial step up from writing console-based coursework programs. Beyond core algorithms and data structures, a graphical application must manage a cross-platform windowing system, process real-time mouse and keyboard events, render layered 2D geometry at a stable frame rate, play synchronized audio, and link external binary libraries reliably across compilers.

This section provides a complete, step-by-step engineering tutorial on setting up, architecting, writing, compiling, and debugging a C++ GUI game project using **CMake** and **SFML 3.1.0** — the exact technology stack powering **NoGoNoLife**. Every toolchain command, CMake directive, and API call in this guide is aligned with modern **C++17/C++20** and the **SFML 3.x** specification rather than legacy SFML 2.x conventions. By the end of this tutorial, a developer starting from a clean Windows workstation will be able to build and run a self-contained interactive 9x9 Go board prototype and understand how to scale it into a full-featured Go application.

---

### 5.1 Development Environment Setup

A reliable C++ GUI development workflow requires four foundational components: a standards-compliant C++17 (or newer) compiler, the CMake build-system generator, Git for source control and library vendoring, and an editor or IDE configured for CMake diagnostics. On Windows 10 and Windows 11 (64-bit), **NoGoNoLife** targets **Visual Studio 2026 (MSVC)** as its primary toolchain while maintaining compatibility with **MinGW-w64 (GCC)**.

#### 5.1.1 System Prerequisites

Before installing tools, ensure the development machine meets the following baseline requirements:

- **Operating System**: Windows 10 or Windows 11 (64-bit, x86_64).
- **Graphics Driver**: Any integrated or discrete GPU supporting OpenGL 3.3+ (SFML's `Graphics` module renders hardware-accelerated 2D primitives through OpenGL).
- **Disk Space**: At least 4–6 GB free for the MSVC C++ build tools, CMake, and the vendored SFML source tree plus build artifacts.
- **Audio Output**: A standard Windows WASAPI-compatible audio device (optional for headless builds, required at runtime for `SFML::Audio` playback).

#### 5.1.2 Step 1: Installing a Modern C++17/C++20 Compiler

Because **SFML 3.1.0** mandates **C++17** at minimum (making heavy use of `std::optional`, `std::variant`, `std::filesystem`, and `std::string_view`), an up-to-date compiler toolchain is required. Choose one of the two supported Windows toolchains below.

**Option A: Microsoft Visual Studio 2026 / MSVC (Primary Project Toolchain)**

1. Download and launch the **Visual Studio Installer** (Visual Studio 2026 Community Edition, major version `18`).
2. Under the **Workloads** tab, select **Desktop development with C++**.
3. In the **Installation details** pane on the right, confirm that the following components are checked:
   - *MSVC C++ x64/x86 build tools (latest)*
   - *Windows 11 SDK* (or Windows 10 SDK)
   - *C++ CMake tools for Windows*
4. Complete the installation. Whenever compiling from a standard Windows Command Prompt (`cmd.exe`), initialize the 64-bit MSVC compiler environment variables using `vcvars64.bat`:

```bat
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
```

> **Note for PowerShell Users:** Running `vcvars64.bat` directly inside PowerShell spawns a temporary `cmd` subshell whose environment variables do not persist after exit. Either launch the **x64 Native Tools Command Prompt for VS** from the Start Menu, or use the Visual Studio CMake generator (`cmake -B build`), which automatically locates the installed MSVC toolset without requiring manual `vcvars64.bat` invocation.

**Option B: MinGW-w64 / GCC (Lightweight Alternative)**

If a smaller footprint than Visual Studio is desired, install **MinGW-w64 (UCRT64)** via [MSYS2](https://www.msys2.org/) or a standalone **WinLibs** archive (GCC 13.2+ or 14+ with POSIX threads and UCRT runtime):

1. Install MSYS2 and open the **MSYS2 UCRT64** terminal.
2. Install the GCC compiler, `mingw32-make`, Ninja, and CMake:

```sh
pacman -Syu
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-ninja
```

3. Add `C:\msys64\ucrt64\bin` to your Windows `PATH` environment variable so `g++` and `mingw32-make` are accessible from any terminal.

> **Important ABI Rule:** Never mix libraries compiled with MSVC (`.lib` / `.dll`) and object files compiled with MinGW-w64 (`.a` / `.dll`), or even across incompatible MinGW exception models (SEH vs. Dwarf-2). Compiling SFML directly from source alongside your project via CMake completely eliminates ABI mismatch errors.

#### 5.1.3 Step 2: Installing CMake and Git

1. **CMake**: Download the Windows x64 installer from [cmake.org](https://cmake.org/download/) and select *"Add CMake to the system PATH for all users"* during setup.
   - **Version Requirement Note**: While `NoGoNoLife`'s root `CMakeLists.txt` declares `cmake_minimum_required(VERSION 3.23)`, the vendored `vendored/SFML/CMakeLists.txt` for **SFML 3.1.0** requires **CMake 3.28 or newer**. Installing **CMake 3.28+** (or 3.30+/4.x) ensures both the root project and the vendored SFML subproject configure cleanly without version errors.
2. **Git**: Install [Git for Windows](https://git-scm.com/download/win) with default options so `git` is available in Command Prompt and PowerShell.

#### 5.1.4 Step 3: Configuring the IDE (VS Code or Visual Studio)

- **Visual Studio Code (Recommended Lightweight IDE)**:
  1. Install the **C/C++** extension (`ms-vscode.cpptools`) for IntelliSense, code navigation, and debugging.
  2. Install the **CMake Tools** extension (`ms-vscode.cmake-tools`) to select compiler kits (Visual Studio 2026 amd64 or GCC UCRT64), configure `CMakeLists.txt` automatically, and launch targets with one click.
  3. Open the project root folder (`File -> Open Folder...`), press `Ctrl+Shift+P`, run **CMake: Select a Kit**, and pick your installed MSVC or MinGW-w64 toolchain.
- **Visual Studio 2026 IDE**:
  1. Select **Open a local folder** and choose the repository root containing `CMakeLists.txt`.
  2. Visual Studio parses `CMakeLists.txt` natively, populates the target dropdown (`NoGoNoLife.exe` or `GoStarter.exe`), and enables F5 visual debugging with breakpoints and memory inspection.

#### 5.1.5 Step 4: Vendoring SFML 3.1.0

Rather than requiring every team member to manually install prebuilt binaries and configure global `CMAKE_PREFIX_PATH` variables, `NoGoNoLife` **vendors** SFML 3.1.0 inside a local `vendored/SFML` directory and compiles it automatically as part of the CMake build. From the project root, clone SFML into `vendored/SFML` and pin it to the `3.1.0` release tag:

```sh
mkdir vendored
cd vendored
git clone --branch 3.1.0 --depth 1 https://github.com/SFML/SFML.git
cd ..
```

Vendoring provides three concrete engineering advantages for team coursework:
1. **Reproducible Builds**: Every teammate builds against the exact same SFML 3.1.0 commit.
2. **Zero ABI Friction**: CMake compiles SFML with the exact same compiler, C++ standard, and Debug/Release runtime library (`/MDd` vs. `/MD`) as the game executable.
3. **Self-Contained Submodules**: SFML 3.1.0 bundles its own low-level dependencies (FreeType for fonts, miniaudio for audio playback, stb_image for textures, and OpenGL headers), so no extra system libraries need to be installed on Windows.

#### 5.1.6 Verifying the Environment

Open a terminal (or the x64 Native Tools Command Prompt for MSVC) and confirm every required tool responds properly:

```sh
cmake --version      # Expected: cmake version 3.28.0 or higher
git --version        # Expected: git version 2.40+
cl                   # (MSVC) Expected: Microsoft (R) C/C++ Optimizing Compiler
g++ --version        # (MinGW) Expected: g++ (Rev..., Built by MSYS2...) 13.x / 14.x
```

If all checks succeed and `vendored/SFML/CMakeLists.txt` is present, the development environment is ready.

---

### 5.2 Overview of Useful C++ Game & GUI Libraries

C++ deliberately omits standard graphics, windowing, and audio APIs from its standard library (`std`). Consequently, every C++ graphical game relies on an external framework. Choosing the right library depends on whether the project is a custom-rendered 2D game, a traditional form-based desktop utility, or a hardware-intensive 3D engine.

#### 5.2.1 Library Comparison Matrix

The table below compares five widely adopted C++ game and GUI libraries evaluated during the design of `NoGoNoLife`:

| Library | Category | API Paradigm | Built-in Modules | Learning Curve | License | Best Fit |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **SFML 3.1.0** | 2D Multimedia / Game Framework | Modern Object-Oriented C++17 (`sf::RenderWindow`, `sf::Shape`, `sf::Text`, `sf::Sound`) | System, Window, Graphics (2D + Shaders), Audio, Network | **Low–Moderate** | zlib/png (permissive) | 2D board games, indie games, educational GUI projects |
| **SDL2 / SDL3** | Low-Level Multimedia Abstraction | C-style procedural API (`SDL_Window*`, `SDL_Renderer*`, manual resource cleanup) | Windowing, 2D Renderer, Input, Audio; separate add-ons (`SDL_image`, `SDL_ttf`, `SDL_mixer`) | **Moderate** | zlib (permissive) | Cross-platform commercial engines, console ports, custom Vulkan/OpenGL apps |
| **Qt 6** | Full Desktop Application Framework | Object-Oriented C++ + Meta-Object Compiler (MOC), Signals/Slots, QML | Rich native widgets, layouts, SQL, networking, multimedia, 2D/3D views | **High** | LGPLv3 / Commercial | Complex desktop productivity apps, enterprise GUIs, form-heavy editors |
| **Raylib 5** | Beginner-Friendly Game Library | Procedural C99 API (`InitWindow`, `DrawCircle`, `BeginDrawing`) with C++ compatibility | 2D & 3D Shapes, Textures, Fonts, Audio, Math, basic GUI (`raygui`) | **Very Low** | zlib/libpng (permissive) | Rapid prototyping, small 2D/3D arcade games, introductory workshops |
| **Dear ImGui** | Immediate-Mode GUI Library | Immediate-mode C++ (`ImGui::Button("Undo")`) layered over a host renderer (SFML/SDL/OpenGL) | Buttons, sliders, tables, popups, docking, plots (no windowing or audio of its own) | **Low** (for UI) + Backend Setup | MIT (permissive) | Game editors, debug overlays, settings panels, tool UIs |

#### 5.2.2 Detailed Evaluation of Each Library

1. **SFML (Simple and Fast Multimedia Library — Version 3.1.0)**:
   SFML offers a clean, idiomatic C++17 abstraction split into five cohesive modules: `System` (vectors, clocks, UTF strings), `Window` (OS windows, OpenGL contexts, type-safe events), `Graphics` (hardware-accelerated 2D shapes, sprites, textures, TrueType fonts, render targets), `Audio` (buffered `sf::Sound` effects and streamed `sf::Music` tracks), and `Network`. Because SFML ships image loading, font rendering, and audio decoding out of the box, developers do not have to hunt down and link four separate companion libraries.

2. **SDL2 / SDL3 (Simple DirectMedia Layer)**:
   SDL is the industry workhorse behind Valve's Steam client and thousands of commercial games. Its C API provides unmatched platform coverage (including consoles and mobile devices) and fine-grained hardware control. However, its C-style pointer management requires developers to write RAII wrappers (`std::unique_ptr` with custom deleters) to avoid memory leaks, and essential capabilities such as PNG decoding (`SDL_image`), TrueType fonts (`SDL_ttf`), and MP3/WAV mixing (`SDL_mixer`) must be fetched and configured as separate libraries.

3. **Qt 6**:
   Qt is the gold standard for conventional desktop GUI software (menus, file dialogs, tree views, accessibility). For a Go board game, however, Qt introduces significant build complexity: it requires a multi-gigabyte SDK installation, relies on a custom preprocessor (`moc`) for signals and slots, and enforces a strict event/widget architecture that makes custom animated game loops and pixel-level canvas rendering more verbose than necessary for an introductory CS160 project.

4. **Raylib 5**:
   Raylib excels at minimal setup and rapid prototyping, offering single-function drawing calls and built-in 3D helpers. Its primary trade-off in a C++ software-engineering course is its global-state procedural C design (e.g., implicit active window and global audio context), which teaches fewer C++ RAII, encapsulation, and type-safety habits than SFML 3's object-oriented design.

5. **Dear ImGui**:
   Dear ImGui is not a standalone multimedia framework—it cannot open an OS window, decode PNG files, or play audio by itself. Instead, it plugs into a backend such as SFML (`imgui-sfml`) or SDL to draw crisp developer panels and menus in immediate mode. It is an outstanding companion for debugging tools or settings dialogs, though rendering custom game boards and textured Go stones still requires an underlying 2D graphics library.

#### 5.2.3 Why SFML 3.1.0 Was Selected for `NoGoNoLife`

For a 2D strategy board game like Go, **SFML 3.1.0** hits the optimal balance between simplicity, performance, and modern C++ design:

- **Direct Geometric Mapping**: A Go board consists of layered 2D primitives — a wooden surface (`sf::RectangleShape`), orthogonal grid lines, star points (`sf::CircleShape`), textured black/white stones (`sf::Texture` applied to `sf::CircleShape`), translucent hover previews, and crisp sidebar typography (`sf::Text`). SFML maps every one of these concepts to a clean C++ class.
- **All-in-One Multimedia**: `NoGoNoLife` plays stone-placement and UI sound effects (`sf::SoundBuffer` + `sf::Sound`) alongside looping MP3 background music (`sf::Music`) and loads PNG textures and TrueType fonts (`zpix.ttf`) using a single vendored dependency (`vendored/SFML`).
- **Compile-Time Safety in SFML 3**: SFML 3.1.0 modernized its entire API to C++17, replacing error-prone raw event unions with `std::variant`/`std::optional`, deleting rvalue constructors on `sf::Text` and `sf::Sound` to prevent dangling pointers, and enforcing strongly typed vectors (`sf::Vector2u`, `sf::Vector2f`, `sf::Vector2i`).
- **Low Barrier to Onboarding**: New contributors can read `ui/game_window.cpp` and understand the full window lifecycle, event loop, and rendering pipeline in under an hour without fighting heavyweight IDE code generators.

---

### 5.3 Structuring a C++ GUI Game Project with CMake

Small C++ console programs can be compiled with a single command such as `g++ main.cpp -o app`. Once a project introduces multiple `.cpp`/`.hpp` modules, a third-party graphics library, and runtime assets (fonts, images, audio files), manual compiler invocations become fragile and unmaintainable. **CMake** solves this by describing targets, dependencies, include paths, and asset copy rules declaratively in a platform-independent `CMakeLists.txt`.

#### 5.3.1 Recommended Folder Hierarchy

A clean GUI game repository separates **framework-independent game logic** from **UI/rendering code**, **runtime assets**, and **vendored dependencies**:

```text
GoStarter/
├── CMakeLists.txt              # Top-level CMake build definition
├── include/
│   └── BoardModel.hpp          # Pure C++ game state & rules (no SFML headers)
├── src/
│   ├── BoardModel.cpp          # Game logic implementation
│   └── main.cpp                # SFML 3.1.0 window, event loop & renderer
├── assets/
│   ├── fonts/
│   │   └── zpix.ttf            # TrueType UI font (copied next to executable)
│   └── audio/
│       └── sfx/
│           └── stone_0.wav     # Optional stone placement sound effect
├── vendored/
│   └── SFML/                   # Vendored SFML 3.1.0 source tree
└── build/                      # Out-of-source build directory (git-ignored)
```

Notice how directly this starter layout scales into the full **NoGoNoLife** repository structure:

| Starter Directory | Equivalent in `NoGoNoLife` | Responsibility |
| :--- | :--- | :--- |
| `include/` & `src/BoardModel.*` | `engine/` (`engine.*`, `handler.*`, `MCTSRandomAI.*`, `MinimaxAI.*`) | Pure C++ board representation, rules, history, and AI |
| `src/main.cpp` | `controller/` (`main.*`, `systemutil.*`) & `ui/` (`game_window.*`, `assets.*`) | Entry point, SFML window, custom widgets, textures, and audio |
| `assets/` | `assets/` (`fonts/`, `textures/`, `audio/music/`, `audio/sfx/`) | Runtime media copied into the executable output directory |
| `vendored/SFML/` | `vendored/SFML/` | Vendored SFML 3.1.0 library built from source |
| *(optional logging)* | `debug/` (`log.hpp`, `log.cpp`) | Lightweight diagnostic logging macros |

#### 5.3.2 Complete Annotated `CMakeLists.txt`

Place the following `CMakeLists.txt` in the root of the starter project. It mirrors `NoGoNoLife`'s actual build architecture while adding explicit C++17 enforcement and an optional DLL copy step for dynamic builds:

```cmake
# SFML 3.1.0 requires CMake 3.28+ when built as a subdirectory.
cmake_minimum_required(VERSION 3.28)

project(GoStarter VERSION 1.0.0 LANGUAGES CXX)

# Enforce C++17 (minimum required by SFML 3.1.0) without compiler-specific extensions.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Place executables and shared libraries in a predictable per-configuration directory
# (e.g., build/Debug/ or build/Release/) so SFML DLLs sit alongside the executable.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Configure vendored SFML modules before calling add_subdirectory():
# enable Audio for stone SFX, and disable Network to speed up compilation.
set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

# Add vendored SFML 3.1.0. EXCLUDE_FROM_ALL ensures CMake only compiles the
# SFML targets actually linked by GoStarter (skipping SFML's own examples/tests).
add_subdirectory(vendored/SFML EXCLUDE_FROM_ALL)

# 1. Pure game-logic library (zero SFML dependency -> fast to compile and easy to unit-test).
add_library(GoCore STATIC
    include/BoardModel.hpp
    src/BoardModel.cpp
)
target_include_directories(GoCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 2. SFML GUI executable target.
add_executable(GoStarter
    src/main.cpp
)

# Link our core logic library and the four SFML 3 modules used by the GUI.
target_link_libraries(GoStarter
    PRIVATE
        GoCore
        SFML::Graphics
        SFML::Window
        SFML::System
        SFML::Audio
)

# 3. Custom build target that mirrors the assets/ folder into the executable directory.
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/assets"
    COMMENT "Copying runtime assets to build output directory..."
)
add_dependencies(GoStarter copy_assets)

# 4. On Windows shared builds, ensure any runtime DLLs (e.g. sfml-*-3.dll) are
#    copied next to GoStarter.exe automatically after linking.
if(WIN32)
    add_custom_command(TARGET GoStarter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:GoStarter>
            $<TARGET_FILE_DIR:GoStarter>
        COMMAND_EXPAND_LISTS
    )
endif()
```

#### 5.3.3 Key CMake Concepts Explained

- **Out-of-Source Builds (`-B build`)**: SFML 3.1.0 explicitly rejects in-source builds (`In-source builds are not permitted!`). Keeping all generated Makefiles, Visual Studio `.sln` files, and `.obj` files inside `build/` guarantees that deleting `build/` completely resets the build state without touching source code.
- **Target-Based Linking (`target_link_libraries`)**: Linking `SFML::Graphics` automatically propagates SFML's public header include directories, preprocessor defines (such as `SFML_STATIC` when built statically), and transitive dependencies (like OpenGL and FreeType). Avoid legacy global `include_directories()` or `link_libraries()` calls.
- **Generator Expressions (`$<CONFIGURATION>` and `$<TARGET_RUNTIME_DLLS:...>`)**: Multi-configuration generators like Visual Studio generate a single build tree capable of compiling both `Debug` and `Release` binaries. Generator expressions are evaluated at build time rather than configure time, ensuring `assets/` and DLLs are copied into `build/Debug/` for Debug builds and `build/Release/` for Release builds.
- **Dependency Ordering (`add_dependencies(GoStarter copy_assets)`)**: Declaring `copy_assets` as a dependency of `GoStarter` ensures that every build refreshes `assets/` in the output folder before execution, mirroring lines 18–20 and 54 of `NoGoNoLife`'s own `CMakeLists.txt`.

---

### 5.4 Complete Starter Project Code (Minimal Interactive SFML 3.1.0 Go Board)

This starter project implements a complete, compilable, interactive **9x9 Go board** using **C++17** and **SFML 3.1.0**. It demonstrates every foundational GUI game mechanic used in `NoGoNoLife`:

1. Opening an anti-aliased `sf::RenderWindow` with a 60 FPS frame cap.
2. Loading a TrueType font (`sf::Font::openFromFile`) and an optional stone-placement sound effect (`sf::SoundBuffer` + `std::optional<sf::Sound>`).
3. Running the canonical event-update-render game loop (`pollEvent` -> update -> `clear` -> `draw` -> `display`).
4. Drawing a wooden 9x9 Go board, grid lines, 5 star points (*hoshi*), placed black/white stones (`sf::CircleShape`), a translucent hover preview stone, and a sidebar status HUD (`sf::Text`).
5. Converting pixel mouse coordinates `(x, y)` into board intersections `(row, col)` with a snap-tolerance radius.
6. Supporting **Undo** (`U` key), **Reset** (`R` key), and clean exit (`Esc` key or window close button).

#### 5.4.1 Game Logic Header (`include/BoardModel.hpp`)

```cpp
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

// Represents the occupancy state of a single board intersection.
enum class Cell : std::uint8_t {
    Empty = 0,
    Black = 1,
    White = 2
};

// Stores a single placed move to support undo history and turn tracking.
struct MoveRecord {
    int  row;
    int  col;
    Cell stone;
};

// Pure C++ 9x9 Go board model (intentionally has ZERO SFML dependencies).
class BoardModel {
public:
    static constexpr int kSize = 9;

    BoardModel();

    // Clears the board, resets turn to Black, and empties move history.
    void reset();

    // Returns true if (row, col) lies within [0, kSize - 1].
    bool isInside(int row, int col) const;

    // Returns the cell state at (row, col), or Cell::Empty if out of bounds.
    Cell getCell(int row, int col) const;

    // Places the current player's stone if (row, col) is valid and empty.
    // Returns true on success and switches the active turn.
    bool tryPlaceStone(int row, int col);

    // Reverts the most recently placed stone and restores the previous turn.
    bool undoLastMove();

    bool isBlackTurn() const { return blackTurn_; }
    std::size_t moveCount() const { return history_.size(); }
    const std::vector<MoveRecord>& history() const { return history_; }

private:
    std::array<std::array<Cell, kSize>, kSize> grid_{};
    bool blackTurn_ = true;
    std::vector<MoveRecord> history_;
};
```

#### 5.4.2 Game Logic Implementation (`src/BoardModel.cpp`)

```cpp
#include "BoardModel.hpp"

BoardModel::BoardModel() {
    reset();
}

void BoardModel::reset() {
    for (auto& row : grid_) {
        row.fill(Cell::Empty);
    }
    blackTurn_ = true;
    history_.clear();
}

bool BoardModel::isInside(int row, int col) const {
    return row >= 0 && row < kSize && col >= 0 && col < kSize;
}

Cell BoardModel::getCell(int row, int col) const {
    if (!isInside(row, col)) {
        return Cell::Empty;
    }
    return grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
}

bool BoardModel::tryPlaceStone(int row, int col) {
    if (!isInside(row, col)) {
        return false;
    }

    auto& target = grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
    if (target != Cell::Empty) {
        return false; // Intersection already occupied.
    }

    const Cell placed = blackTurn_ ? Cell::Black : Cell::White;
    target = placed;
    history_.push_back(MoveRecord{row, col, placed});
    blackTurn_ = !blackTurn_;
    return true;
}

bool BoardModel::undoLastMove() {
    if (history_.empty()) {
        return false;
    }

    const MoveRecord last = history_.back();
    history_.pop_back();
    grid_[static_cast<std::size_t>(last.row)][static_cast<std::size_t>(last.col)] = Cell::Empty;
    blackTurn_ = (last.stone == Cell::Black);
    return true;
}
```

#### 5.4.3 SFML 3.1.0 GUI Application (`src/main.cpp`)

```cpp
#include "BoardModel.hpp"

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <utility>

namespace {

// --- Window & Board Layout Constants ---
constexpr unsigned int kWindowWidth  = 1020;
constexpr unsigned int kWindowHeight = 760;

constexpr float kBoardMargin  = 60.f;  // Distance from window edge to outer grid line
constexpr float kBoardApron   = 40.f;  // Wooden border outside the outer grid lines
constexpr float kBoardSpan    = static_cast<float>(kWindowHeight) - 2.f * kBoardMargin; // 640 px
constexpr float kGridSpacing  = kBoardSpan / static_cast<float>(BoardModel::kSize - 1); // 80 px
constexpr float kStoneRadius  = kGridSpacing * 0.43f;  // 34.4 px
constexpr float kSnapRadius   = kGridSpacing * 0.38f;  // 30.4 px click/hover tolerance

constexpr float kSidebarX      = 760.f;
constexpr float kSidebarY      = 20.f;
constexpr float kSidebarWidth  = 240.f;
constexpr float kSidebarHeight = 720.f;

// Standard 9x9 star points (hoshi) in 0-indexed (row, col) coordinates.
constexpr std::array<std::pair<int, int>, 5> kHoshiPoints = {{
    {2, 2}, {2, 6}, {4, 4}, {6, 2}, {6, 6}
}};

// Converts a 0-indexed (row, col) board intersection to window pixel coordinates.
sf::Vector2f boardToPixel(int row, int col) {
    return {
        kBoardMargin + static_cast<float>(col) * kGridSpacing,
        kBoardMargin + static_cast<float>(row) * kGridSpacing
    };
}

// Maps a window pixel coordinate to the nearest board intersection if within kSnapRadius.
bool pixelToBoard(sf::Vector2i pixel, int& outRow, int& outCol) {
    const float fx = static_cast<float>(pixel.x);
    const float fy = static_cast<float>(pixel.y);

    const int col = static_cast<int>(std::lround((fx - kBoardMargin) / kGridSpacing));
    const int row = static_cast<int>(std::lround((fy - kBoardMargin) / kGridSpacing));

    if (row < 0 || row >= BoardModel::kSize || col < 0 || col >= BoardModel::kSize) {
        return false;
    }

    const sf::Vector2f center = boardToPixel(row, col);
    const float dx = fx - center.x;
    const float dy = fy - center.y;
    if ((dx * dx + dy * dy) > (kSnapRadius * kSnapRadius)) {
        return false; // Cursor is too far from the intersection center.
    }

    outRow = row;
    outCol = col;
    return true;
}

// Draws either a solid placed stone or a translucent hover preview ("ghost") stone.
void drawStone(sf::RenderWindow& window, int row, int col, Cell color, bool isGhost) {
    const sf::Vector2f center = boardToPixel(row, col);

    if (!isGhost) {
        // Subtle drop shadow under placed stones for depth.
        sf::CircleShape shadow(kStoneRadius);
        shadow.setOrigin({kStoneRadius, kStoneRadius});
        shadow.setPosition({center.x + 3.f, center.y + 4.f});
        shadow.setFillColor(sf::Color(0, 0, 0, 65));
        window.draw(shadow);
    }

    sf::CircleShape stone(kStoneRadius);
    stone.setOrigin({kStoneRadius, kStoneRadius});
    stone.setPosition(center);

    const std::uint8_t alpha = isGhost ? 110 : 255;
    if (color == Cell::Black) {
        stone.setFillColor(sf::Color(28, 28, 32, alpha));
        stone.setOutlineColor(sf::Color(70, 70, 78, alpha));
    } else {
        stone.setFillColor(sf::Color(245, 245, 242, alpha));
        stone.setOutlineColor(sf::Color(150, 145, 138, alpha));
    }
    stone.setOutlineThickness(isGhost ? 1.f : 1.5f);

    window.draw(stone);
}

// Draws the wooden Go board, grid lines, star points, placed stones, and hover preview.
void renderBoard(
    sf::RenderWindow& window,
    const BoardModel& board,
    std::optional<std::pair<int, int>> hoverCell
) {
    // 1. Wooden board surface with a crisp border.
    const float boardOuterSize = kBoardSpan + 2.f * kBoardApron;
    sf::RectangleShape wood({boardOuterSize, boardOuterSize});
    wood.setPosition({kBoardMargin - kBoardApron, kBoardMargin - kBoardApron});
    wood.setFillColor(sf::Color(220, 179, 92));
    wood.setOutlineColor(sf::Color(135, 96, 42));
    wood.setOutlineThickness(3.f);
    window.draw(wood);

    // 2. Orthogonal 9x9 grid lines.
    const sf::Color lineColor(48, 34, 18);
    for (int i = 0; i < BoardModel::kSize; ++i) {
        const float offset = kBoardMargin + static_cast<float>(i) * kGridSpacing;
        const float thickness = (i == 0 || i == BoardModel::kSize - 1) ? 2.5f : 1.5f;

        sf::RectangleShape horizontal({kBoardSpan, thickness});
        horizontal.setOrigin({0.f, thickness * 0.5f});
        horizontal.setPosition({kBoardMargin, offset});
        horizontal.setFillColor(lineColor);
        window.draw(horizontal);

        sf::RectangleShape vertical({thickness, kBoardSpan});
        vertical.setOrigin({thickness * 0.5f, 0.f});
        vertical.setPosition({offset, kBoardMargin});
        vertical.setFillColor(lineColor);
        window.draw(vertical);
    }

    // 3. Star points (hoshi).
    constexpr float kHoshiRadius = 5.5f;
    for (const auto& [row, col] : kHoshiPoints) {
        sf::CircleShape dot(kHoshiRadius);
        dot.setOrigin({kHoshiRadius, kHoshiRadius});
        dot.setPosition(boardToPixel(row, col));
        dot.setFillColor(lineColor);
        window.draw(dot);
    }

    // 4. Placed stones.
    for (int row = 0; row < BoardModel::kSize; ++row) {
        for (int col = 0; col < BoardModel::kSize; ++col) {
            const Cell cell = board.getCell(row, col);
            if (cell != Cell::Empty) {
                drawStone(window, row, col, cell, false);
            }
        }
    }

    // 5. Highlight marker on the most recently placed stone.
    if (!board.history().empty()) {
        const MoveRecord& last = board.history().back();
        constexpr float kMarkerRadius = 8.f;
        sf::CircleShape marker(kMarkerRadius);
        marker.setOrigin({kMarkerRadius, kMarkerRadius});
        marker.setPosition(boardToPixel(last.row, last.col));
        marker.setFillColor(sf::Color::Transparent);
        marker.setOutlineThickness(2.5f);
        marker.setOutlineColor(last.stone == Cell::Black ? sf::Color(240, 240, 240)
                                                         : sf::Color(35, 35, 35));
        window.draw(marker);
    }

    // 6. Hover ghost preview stone (only on unoccupied intersections).
    if (hoverCell.has_value()) {
        const auto [hr, hc] = *hoverCell;
        if (board.getCell(hr, hc) == Cell::Empty) {
            const Cell nextColor = board.isBlackTurn() ? Cell::Black : Cell::White;
            drawStone(window, hr, hc, nextColor, true);
        }
    }
}

// Draws the right-hand HUD sidebar with turn badge, move counter, and shortcuts.
void renderSidebar(
    sf::RenderWindow& window,
    const BoardModel& board,
    const sf::Font* uiFont,
    const std::string& statusMessage
) {
    sf::RectangleShape panel({kSidebarWidth, kSidebarHeight});
    panel.setPosition({kSidebarX, kSidebarY});
    panel.setFillColor(sf::Color(44, 48, 56));
    panel.setOutlineColor(sf::Color(80, 86, 98));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    // Visual turn indicator badge (renders even if the font file is unavailable).
    sf::CircleShape badge(22.f);
    badge.setOrigin({22.f, 22.f});
    badge.setPosition({kSidebarX + 44.f, kSidebarY + 110.f});
    badge.setFillColor(board.isBlackTurn() ? sf::Color(24, 24, 28) : sf::Color(245, 245, 242));
    badge.setOutlineColor(sf::Color(170, 170, 175));
    badge.setOutlineThickness(2.f);
    window.draw(badge);

    if (uiFont == nullptr) {
        return; // Skip text rendering gracefully if font failed to load.
    }

    // Title centered horizontally in the sidebar using SFML 3's Rect::size member.
    sf::Text title(*uiFont, "GO STARTER (9x9)", 20);
    title.setFillColor(sf::Color(240, 210, 130));
    const sf::FloatRect titleBounds = title.getLocalBounds();
    title.setPosition({
        kSidebarX + (kSidebarWidth - titleBounds.size.x) * 0.5f - titleBounds.position.x,
        kSidebarY + 26.f
    });
    window.draw(title);

    // Active turn label.
    sf::Text turnLabel(*uiFont, board.isBlackTurn() ? "Black's Turn" : "White's Turn", 18);
    turnLabel.setFillColor(sf::Color::White);
    turnLabel.setPosition({kSidebarX + 80.f, kSidebarY + 98.f});
    window.draw(turnLabel);

    // Move count readout.
    sf::Text moveLabel(*uiFont, "Moves: " + std::to_string(board.moveCount()), 17);
    moveLabel.setFillColor(sf::Color(210, 215, 224));
    moveLabel.setPosition({kSidebarX + 24.f, kSidebarY + 170.f});
    window.draw(moveLabel);

    // Dynamic status message (e.g., last coordinate or reset notification).
    sf::Text statusLabel(*uiFont, statusMessage, 15);
    statusLabel.setFillColor(sf::Color(160, 220, 180));
    statusLabel.setPosition({kSidebarX + 24.f, kSidebarY + 215.f});
    window.draw(statusLabel);

    // Controls reference block.
    sf::Text controls(
        *uiFont,
        "Controls:\n\n"
        "[Left Click]\n  Place Stone\n\n"
        "[U] Undo Move\n"
        "[R] Reset Board\n"
        "[Esc] Quit",
        15
    );
    controls.setFillColor(sf::Color(185, 192, 205));
    controls.setPosition({kSidebarX + 24.f, kSidebarY + 320.f});
    window.draw(controls);
}

} // namespace

int main() {
    // 1. Create an anti-aliased SFML 3.1.0 window.
    sf::ContextSettings contextSettings;
    contextSettings.antiAliasingLevel = 8;

    sf::RenderWindow window(
        sf::VideoMode({kWindowWidth, kWindowHeight}),
        "GoStarter - SFML 3.1.0 Tutorial",
        sf::Style::Titlebar | sf::Style::Close,
        sf::State::Windowed,
        contextSettings
    );
    window.setFramerateLimit(60);

    // 2. Load runtime font (keep sf::Font alive for the entire program lifetime).
    sf::Font uiFont;
    const bool fontLoaded = uiFont.openFromFile("assets/fonts/zpix.ttf");
    if (!fontLoaded) {
        std::cerr << "[Warning] Could not open assets/fonts/zpix.ttf; HUD text disabled.\n";
    }

    // 3. Load optional stone placement SFX.
    //    In SFML 3, sf::Sound has no default constructor, so std::optional<sf::Sound>
    //    lets us construct it only if the SoundBuffer loads successfully.
    sf::SoundBuffer stoneBuffer;
    std::optional<sf::Sound> stoneSound;
    if (stoneBuffer.loadFromFile("assets/audio/sfx/stone_0.wav")) {
        stoneSound.emplace(stoneBuffer);
        stoneSound->setVolume(75.f);
    } else {
        std::cerr << "[Warning] Could not load assets/audio/sfx/stone_0.wav; audio muted.\n";
    }

    // 4. Initialize model and transient UI state.
    BoardModel board;
    std::optional<std::pair<int, int>> hoverCell;
    std::string statusMessage = "Click an intersection";

    // 5. Canonical SFML 3 Game Loop: Poll Events -> Update -> Clear -> Draw -> Display.
    while (window.isOpen()) {
        // --- Phase A: Event Processing ---
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::R) {
                    board.reset();
                    statusMessage = "Board reset";
                } else if (key->code == sf::Keyboard::Key::U) {
                    if (board.undoLastMove()) {
                        statusMessage = "Undid last move";
                    } else {
                        statusMessage = "Nothing to undo";
                    }
                }
            } else if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
                int row = 0;
                int col = 0;
                if (pixelToBoard(moved->position, row, col)) {
                    hoverCell = std::make_pair(row, col);
                } else {
                    hoverCell.reset();
                }
            } else if (const auto* pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (pressed->button == sf::Mouse::Button::Left) {
                    int row = 0;
                    int col = 0;
                    if (pixelToBoard(pressed->position, row, col)) {
                        if (board.tryPlaceStone(row, col)) {
                            statusMessage = "Placed at (" + std::to_string(row + 1) +
                                            ", " + std::to_string(col + 1) + ")";
                            if (stoneSound.has_value()) {
                                stoneSound->play();
                            }
                        } else {
                            statusMessage = "Intersection occupied";
                        }
                    }
                }
            }
        }

        // --- Phase B: Render Frame (Painter's Algorithm) ---
        window.clear(sf::Color(30, 33, 39));
        renderBoard(window, board, hoverCell);
        renderSidebar(window, board, fontLoaded ? &uiFont : nullptr, statusMessage);
        window.display();
    }

    return 0;
}
```

---

### 5.5 Detailed Line-by-Line Code Explanation

To apply SFML 3.1.0 confidently in a larger codebase like `NoGoNoLife`, it is essential to understand *why* each subsystem in the starter code is written the way it is. The architecture follows a strict one-way dependency between the UI layer and the model layer, driven by the canonical game loop shown below:

```mermaid
flowchart TD
    Init["Startup: Create sf::RenderWindow, Load sf::Font & sf::SoundBuffer, Init BoardModel"] --> LoopCheck{"window.isOpen()?"}
    LoopCheck -- "No" --> Exit["Destroy Resources & Exit main()"]
    LoopCheck -- "Yes" --> Poll["Drain Event Queue: while (window.pollEvent())"]
    Poll --> EventSwitch{"Event Subtype"}
    EventSwitch -- "Closed / Key Esc" --> CloseWin["window.close()"]
    EventSwitch -- "Key R / Key U" --> MutateModel["board.reset() / board.undoLastMove()"]
    EventSwitch -- "MouseMoved" --> HoverMap["pixelToBoard() -> Update hoverCell"]
    EventSwitch -- "MouseButtonPressed (Left)" --> PlaceMove["pixelToBoard() -> board.tryPlaceStone() -> stoneSound.play()"]
    CloseWin --> RenderClear
    MutateModel --> RenderClear
    HoverMap --> RenderClear
    PlaceMove --> RenderClear
    RenderClear["Render Pass: window.clear()"] --> DrawBoard["renderBoard() (Wood -> Grid -> Hoshi -> Stones -> Marker -> Ghost)"]
    DrawBoard --> DrawHUD["renderSidebar() (Panel -> Turn Badge -> sf::Text HUD)"]
    DrawHUD --> Display["window.display() (Swap Buffers & Cap at 60 FPS)"]
    Display --> LoopCheck
```

#### 5.5.1 SFML 3.1.0 Breaking Changes vs. SFML 2.x

Many online tutorials, textbooks, and forum posts still target SFML 2.5/2.6. Copying SFML 2 code verbatim into an SFML 3.1.0 project produces immediate compiler errors. The table below summarizes every major SFML 3.1.0 change demonstrated in the starter code and in `NoGoNoLife`:

| Feature | Legacy SFML 2.x Syntax | Modern SFML 3.1.0 Syntax | Why SFML 3 Changed It |
| :--- | :--- | :--- | :--- |
| **Window VideoMode** | `sf::VideoMode(1020, 760)` | `sf::VideoMode({1020, 760})` | Unifies dimensions around strongly typed `sf::Vector2u`. |
| **Event Polling** | `sf::Event e; while (win.pollEvent(e))` | `while (const std::optional e = win.pollEvent())` | Eliminates uninitialized event objects outside the loop. |
| **Event Dispatch** | `if (e.type == sf::Event::Closed)` | `if (e->is<sf::Event::Closed>())` | Backed by `std::variant`; prevents accessing the wrong union field. |
| **Mouse Coordinates** | `e.mouseButton.x`, `e.mouseButton.y` | `pressed->position.x`, `pressed->position.y` | Type-safe `sf::Vector2i` via `event->getIf<sf::Event::MouseButtonPressed>()`. |
| **Enum Scoping** | `sf::Keyboard::Escape`, `sf::Mouse::Left` | `sf::Keyboard::Key::Escape`, `sf::Mouse::Button::Left` | Uses `enum class` to prevent implicit integer conversions and name collisions. |
| **Font Loading** | `font.loadFromFile("...")` | `font.openFromFile("...")` | Accurately reflects that FreeType streams glyph data from the open file on demand. |
| **Text Construction** | `sf::Text t; t.setFont(font);` | `sf::Text t(font, "Label", 20);` | Enforces valid invariants at construction; deletes `Text(const Font&&)` to block dangling temps. |
| **Sound Construction** | `sf::Sound s; s.setBuffer(buf);` | `sf::Sound s(buf);` | Guarantees a sound always references a live `sf::SoundBuffer`; no unattached state. |
| **Music Looping** | `music.setLoop(true);` | `music.setLooping(true);` | Consistent naming with `isLooping()`. |
| **Rectangle Bounds** | `bounds.left`, `bounds.width` | `bounds.position.x`, `bounds.size.x` | Represents rectangles as two `sf::Vector2<T>` members (`position` and `size`). |
| **Transform Setters** | `shape.setPosition(x, y);` | `shape.setPosition({x, y});` | Single vector overload reduces API bloat and aligns with `getPosition()`. |
| **Context Settings** | `settings.antialiasingLevel = 8;` | `settings.antiAliasingLevel = 8;` | Consistent camelCase naming (`antiAliasingLevel`). |

#### 5.5.2 Window Initialization, Anti-Aliasing, and Frame Pacing

In `main()`, window creation configures five explicit parameters:

```cpp
sf::ContextSettings contextSettings;
contextSettings.antiAliasingLevel = 8;

sf::RenderWindow window(
    sf::VideoMode({kWindowWidth, kWindowHeight}),
    "GoStarter - SFML 3.1.0 Tutorial",
    sf::Style::Titlebar | sf::Style::Close,
    sf::State::Windowed,
    contextSettings
);
window.setFramerateLimit(60);
```

- **Anti-Aliasing (`antiAliasingLevel = 8`)**: Go stones are circular (`sf::CircleShape`). Without multisample anti-aliasing (MSAA), circular outlines exhibit jagged "staircase" edges on standard displays. Setting `antiAliasingLevel = 8` instructs the OpenGL driver to smooth curved polygon edges automatically. Note that in `NoGoNoLife`'s `ui/game_window.cpp`, `sf::ContextSettings{0, 8}` configures `depthBits = 0` and `stencilBits = 8` to support UI masking; initializing named fields explicitly as shown above avoids accidentally transposing field order.
- **Window Style (`sf::Style::Titlebar | sf::Style::Close`)**: Omitting `sf::Style::Resize` locks the window to `1020x760`, which guarantees our fixed pixel layout constants remain aligned without requiring a dynamic `sf::View` letterbox recalculation.
- **Frame Pacing (`setFramerateLimit(60)`)**: Without a frame cap or V-Sync (`setVerticalSyncEnabled(true)`), the `while (window.isOpen())` loop executes tens of thousands of iterations per second, pegging a CPU core at 100% and wasting laptop battery. Capping at 60 FPS keeps input latency below ~16.7 ms while keeping CPU utilization near 1–2%.
- **Double Buffering (`clear` -> `draw` -> `display`)**: Every frame starts by clearing the hidden *back buffer* with a solid background color (`window.clear(...)`), draws every visible primitive onto that back buffer, and finally swaps the back buffer onto the monitor atomically via `window.display()`. Skipping `window.clear()` leaves trails of old frames behind moving objects such as the hover ghost stone.

#### 5.5.3 Event-Driven Input Handling (`std::optional` & `std::variant`)

Operating systems deliver user actions (clicks, cursor movement, key presses, window close requests) into an asynchronous event queue. Inside each frame, our game loop drains **all** pending events using a `while` loop:

```cpp
while (const std::optional event = window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) { ... }
    else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) { ... }
    ...
}
```

Two subtleties are crucial here:
1. **Why `while`, not `if`?** During a single 16.7 ms frame, a fast mouse sweep can generate 5–10 `MouseMoved` events plus a `MouseButtonPressed` event. Using `if` instead of `while` would process only one event per frame, causing severe input lag and an unresponsive window.
2. **Type-Safe Inspection (`is<T>()` and `getIf<T>()`)**: Because `sf::Event` wraps a `std::variant` of strongly typed event structs, `event->getIf<sf::Event::KeyPressed>()` returns a valid pointer `const sf::Event::KeyPressed*` *only* when the active event truly is a key press, and `nullptr` otherwise. Attempting to read `key->code` on a mouse event is impossible at compile time. In `NoGoNoLife`'s `ui/game_window.cpp`, the exact same pattern dispatches `Closed`, `TextEntered`, `MouseMoved`, `MouseWheelScrolled`, `MouseButtonPressed`, and `MouseButtonReleased` events into dedicated handler methods.

#### 5.5.4 Coordinate Mapping Mathematics (Pixel Space <-> Board Grid Space)

The single most important mathematical component in any board game UI is bidirectional coordinate conversion between **logical grid space** `(row, col)` and **window pixel space** `(px, py)`.

**Forward Mapping (`boardToPixel`)**:
For an $N \times N$ Go board (here $N = 9$, with indices $0 \le \text{row}, \text{col} \le N - 1$) drawn inside a square span of $S = \text{kBoardSpan} = 640\text{ px}$ offset by margin $M = \text{kBoardMargin} = 60\text{ px}$, the distance between adjacent grid lines is:

$$\text{spacing} = \frac{S}{N - 1} = \frac{640}{8} = 80.0\text{ px}$$

Notice the denominator is $N - 1$ (the number of *gaps* between lines), **not** $N$. On a 9x9 Go board there are 9 intersections per axis separated by 8 intervals. Thus, intersection $(\text{row}, \text{col})$ lies at:

$$p_x = M + \text{col} \cdot \text{spacing}, \qquad p_y = M + \text{row} \cdot \text{spacing}$$

**Inverse Mapping (`pixelToBoard`)**:
Given a raw mouse click at pixel $(x, y)$, we invert the forward formula and round to the nearest integer intersection using `std::lround`:

$$\text{col} = \operatorname{round}\!\left(\frac{x - M}{\text{spacing}}\right), \qquad \text{row} = \operatorname{round}\!\left(\frac{y - M}{\text{spacing}}\right)$$

However, rounding alone is **not sufficient**: a click in the exact middle of four grid lines (equidistant from four intersections) would still round to some intersection, causing frustrating misclicks. To prevent accidental placements, `pixelToBoard` performs two guards:
1. **Bounds Guard**: Rejects any rounded `(row, col)` outside `[0, kSize - 1]`.
2. **Radial Snap Tolerance Guard**: Computes the Euclidean distance from the click `(x, y)` to the candidate intersection center `(cx, cy)` and checks:

$$(x - c_x)^2 + (y - c_y)^2 \le R_{\text{snap}}^2, \qquad R_{\text{snap}} = 0.38 \cdot \text{spacing} = 30.4\text{ px}$$

Using squared distances avoids an unnecessary `std::sqrt` call on every mouse-move event.

**Concrete Numerical Trace**:
Suppose the user clicks pixel `(308, 212)`:
- $\text{col} = \operatorname{round}((308 - 60) / 80) = \operatorname{round}(3.10) = 3$
- $\text{row} = \operatorname{round}((212 - 60) / 80) = \operatorname{round}(1.90) = 2$
- Candidate center: $c_x = 60 + 3 \times 80 = 300$, $c_y = 60 + 2 \times 80 = 220$.
- Squared distance: $(308 - 300)^2 + (212 - 220)^2 = 64 + 64 = 128 \le 30.4^2 = 924.16$.
- Result: Valid click on intersection `(row = 2, col = 3)`.

Now suppose the user clicks the midpoint `(260, 260)` between intersections `(2, 2)`, `(2, 3)`, `(3, 2)`, and `(3, 3)`:
- Nearest candidate center is `(220, 220)` or `(300, 300)`, giving $dx^2 + dy^2 = 40^2 + 40^2 = 3200 > 924.16$.
- Result: Rejected (`false`), preventing an unintended move.

*(In `NoGoNoLife`'s `ui/game_window.cpp`, `pixelToBoardPosition` uses the same `std::lround` approach with a square Chebyshev tolerance of `spacing * 0.35f` and outputs 1-based engine coordinates `boardX = column + 1`, `boardY = row + 1`.)*

#### 5.5.5 Rendering Order (Painter's Algorithm) and Origin Centering

In 2D graphics without a hardware depth buffer, objects drawn later paint directly over objects drawn earlier — a technique called the **Painter's Algorithm**. Our `renderBoard()` function strictly obeys this back-to-front ordering:

1. **Window Background (`window.clear`)** — dark neutral slate `#1E2127` so the warm wooden board stands out.
2. **Wooden Board Apron (`wood`)** — covers `[20, 740] x [20, 740]`.
3. **Grid Lines (`horizontal` & `vertical`)** — drawn on top of the wood; outer border lines are thickened (`2.5 px` vs. `1.5 px`) like a real Go *goban*.
4. **Star Points (*hoshi*)** — drawn directly over grid intersections at `(2,2)`, `(2,6)`, `(4,4)`, `(6,2)`, and `(6,6)`.
5. **Drop Shadows & Placed Stones** — drawn on top of the grid lines so intersections disappear cleanly underneath stones.
6. **Last-Move Marker** — a contrasting hollow ring drawn over the most recently played stone so both players immediately spot the latest move.
7. **Hover Ghost Stone** — drawn last on unoccupied intersections with `alpha = 110` (43% opacity), giving instant visual confirmation of which intersection will receive the click.

Notice how `setOrigin({kStoneRadius, kStoneRadius})` is called on every `sf::CircleShape` before `setPosition(center)`. By default, SFML positions all shapes by their **top-left bounding corner**. Shifting the local origin to the circle's center ensures that `stone.setPosition(boardToPixel(row, col))` places the stone's geometric center *directly* on the grid intersection rather than down-and-right by one radius.

Similarly, centering the sidebar title text uses SFML 3's `getLocalBounds()`:

```cpp
const sf::FloatRect titleBounds = title.getLocalBounds();
title.setPosition({
    kSidebarX + (kSidebarWidth - titleBounds.size.x) * 0.5f - titleBounds.position.x,
    kSidebarY + 26.f
});
```

Subtracting `titleBounds.position.x` compensates for small left-side glyph bearings that FreeType includes in `sf::Text` bounding boxes, achieving pixel-accurate centering.

#### 5.5.6 Resource Lifetime Management (`sf::Font`, `sf::Texture`, `sf::SoundBuffer`)

A classic C++ graphics bug is the **dangling resource pointer** (often called the *"White Square Problem"* in SFML). Heavy resources — `sf::Texture`, `sf::Font`, and `sf::SoundBuffer` — own GPU memory or decoded audio sample arrays. Lightweight drawable/playable handles — `sf::Sprite`, `sf::Text`, and `sf::Sound` — do **not** copy that heavy data; they store a non-owning pointer to it.

If a `sf::Font` or `sf::SoundBuffer` is declared as a local variable inside a helper function and destroyed when that function returns, any `sf::Text` or `sf::Sound` still pointing to it will exhibit undefined behavior (blank boxes, garbled glyphs, silence, or crashes).

SFML 3.1.0 mitigates this at compile time in two ways:
1. `sf::Text` and `sf::Sound` have **no default constructor** — you must pass an existing `sf::Font&` or `sf::SoundBuffer&` upon creation.
2. Their rvalue overloads are explicitly deleted (`Text(const Font&&) = delete;`, `Sound(const SoundBuffer&&) = delete;`), preventing code like `sf::Sound(sf::SoundBuffer("stone.wav"))` from compiling.

In our starter code:
- `uiFont` and `stoneBuffer` are declared at the top of `main()`, so they outlive the entire game loop and every `sf::Text` or `sf::Sound` that references them.
- Because audio is optional (the game should still run cleanly even if `stone_0.wav` is missing), we wrap `sf::Sound` in `std::optional<sf::Sound>` and call `stoneSound.emplace(stoneBuffer)` only after `stoneBuffer.loadFromFile(...)` succeeds.
- In `NoGoNoLife`, the same lifetime guarantee is achieved by storing all fonts, textures, sound buffers, and sounds in dedicated namespace-scoped globals inside `ui/assets.hpp` and `ui/assets.cpp` (e.g., `texture::Stone::black`, `audio::SFX::stoneBuffer`, `audio::SFX::stone`).

#### 5.5.7 Separating Game Logic from UI Rendering

Observe that `include/BoardModel.hpp` and `src/BoardModel.cpp` contain **zero** `#include <SFML/...>` directives. Keeping the game model decoupled from the rendering library provides four major engineering benefits:

1. **Automated Headless Testing**: You can compile `GoCore` into a standalone console test harness (without opening a window or loading OpenGL) and execute hundreds of automated rule assertions in milliseconds.
2. **High-Speed AI Simulation**: Algorithms like Monte Carlo Tree Search (`MCTSRandomAI`) and Minimax (`MinimaxAI`) clone and mutate board states thousands of times per second. Stripping all graphics state from the board struct keeps playouts fast and memory-compact.
3. **Independent UI Reskinning**: Swapping flat `sf::CircleShape` fills for marble or glitter stone textures (`stone.setTexture(&texture::Stone::black)` as in `NoGoNoLife`) requires editing only `drawStone()` in the UI layer — zero game-rule files change.
4. **Faster Incremental Compiles**: Modifying UI colors or sidebar layout recompiles only `main.cpp`, not the entire engine library.

---

### 5.6 Step-by-Step Compilation, Execution, and Common Pitfalls

With the project files (`CMakeLists.txt`, `include/BoardModel.hpp`, `src/BoardModel.cpp`, `src/main.cpp`), vendored SFML (`vendored/SFML/`), and assets (`assets/fonts/zpix.ttf`, `assets/audio/sfx/stone_0.wav`) in place, follow the workflow matching your chosen compiler.

#### 5.6.1 Compiling and Running with Visual Studio 2026 / MSVC

Visual Studio uses a **multi-configuration** CMake generator, meaning a single `cmake -B build` step generates solution files for both `Debug` and `Release` builds.

1. **Initialize the MSVC environment** (if using a plain Command Prompt):
   ```bat
   "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
   ```
2. **Configure the project** (creates the out-of-source `build/` folder and configures vendored SFML 3.1.0):
   ```sh
   cmake -B build
   ```
3. **Compile the project** (first build compiles SFML from source and takes ~1–3 minutes; subsequent builds take ~2 seconds):
   ```sh
   # Debug build (with symbols for breakpoints):
   cmake --build build --config Debug --parallel

   # Or optimized Release build (recommended for playtesting & AI performance):
   cmake --build build --config Release --parallel
   ```
4. **Run the executable from its output directory** so relative paths like `"assets/fonts/zpix.ttf"` resolve properly:
   ```sh
   cd build\Debug
   .\GoStarter.exe
   ```
   *(For the full `NoGoNoLife` project, the exact same commands produce `build\Debug\NoGoNoLife.exe` or `build\Release\NoGoNoLife.exe`.)*

#### 5.6.2 Compiling and Running with MinGW-w64 (GCC)

MinGW uses a **single-configuration** generator (`"MinGW Makefiles"` or `"Ninja"`), so the build type (`Debug` or `Release`) is specified at configure time via `-DCMAKE_BUILD_TYPE`.

1. **Configure with MinGW Makefiles**:
   ```sh
   cmake -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
   ```
2. **Compile in parallel**:
   ```sh
   cmake --build build --parallel
   ```
3. **Run the executable**:
   ```sh
   cd build\Release
   .\GoStarter.exe
   ```

> **Tip on Single-Config Output Paths:** When `-DCMAKE_BUILD_TYPE=Release` is supplied, `$<CONFIGURATION>` evaluates to `Release`, placing both `GoStarter.exe` and `assets/` inside `build/Release/`. If you omit `-DCMAKE_BUILD_TYPE` with MinGW Makefiles, `$<CONFIGURATION>` evaluates to an empty string and the binary lands directly in `build/GoStarter.exe`. Always pass `-DCMAKE_BUILD_TYPE=Debug` or `-DCMAKE_BUILD_TYPE=Release` explicitly on MinGW for predictable paths.

#### 5.6.3 Troubleshooting Common Build and Runtime Pitfalls

| Symptom / Error Message | Root Cause | Solution |
| :--- | :--- | :--- |
| **`0xc0000135` exit code** or *"The code execution cannot proceed because `sfml-graphics-d-3.dll` was not found"* | SFML was built as shared DLLs, but the `.dll` files are not in the same folder as the `.exe` or on `PATH`. | Ensure `CMAKE_RUNTIME_OUTPUT_DIRECTORY` is set before `add_subdirectory(vendored/SFML)` and keep the `POST_BUILD` `$<TARGET_RUNTIME_DLLS:...>` copy command in `CMakeLists.txt` (or build SFML statically with `-DBUILD_SHARED_LIBS=OFF`). |
| **`[Warning] Could not open assets/fonts/zpix.ttf`** and missing HUD text | The executable was launched from the repository root (`.\build\Debug\GoStarter.exe`) when `assets/` was copied into `build/Debug/assets`, or `copy_assets` did not run. | Always `cd` into the directory containing the `.exe` before launching (or set `"cwd": "${fileDirname}"` / Working Directory in VS Code `launch.json` or Visual Studio Debug Properties). |
| **`error: no matching constructor for initialization of 'sf::VideoMode'`** or **`'loadFromFile' is not a member of 'sf::Font'`** | Mixing legacy SFML 2.x tutorial code with SFML 3.1.0 headers. | Update to SFML 3.1.0 syntax: `sf::VideoMode({w, h})`, `font.openFromFile(...)`, `sf::Text(font, ...)`, `sf::Sound(buffer)`, and `std::optional` event polling (see Section 5.5.1). |
| **`CMake Error: CMake 3.28 or higher is required`** | An older system CMake (e.g., 3.23–3.27) cannot configure vendored SFML 3.1.0. | Upgrade CMake to **3.28+** (check `cmake --version` and ensure the newer CMake appears first in `PATH`). |
| **`In-source builds are not permitted!`** | Running `cmake .` directly inside the repository root. | Delete any stray `CMakeCache.txt` and `CMakeFiles/` from the root directory, then run `cmake -B build` instead. |
| **Stones or sprites render as solid white squares** | The `sf::Texture` object went out of scope or was moved in a reallocating `std::vector` while an `sf::Sprite`/`sf::Shape` still pointed to it. | Store `sf::Texture` instances in a long-lived asset manager (`assets.hpp`/`assets.cpp`) or `std::unordered_map` whose lifetime exceeds all draw calls. |
| **No sound plays even though `.wav` exists** | Either `SFML_BUILD_AUDIO` was left `OFF`, the `sf::SoundBuffer` was destroyed too early, or the audio file format is unsupported (e.g., corrupted codec). | Confirm `set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)`, keep `sf::SoundBuffer` alive alongside `sf::Sound`, and use standard PCM `.wav` (for SFX) or `.ogg`/`.mp3` (for `sf::Music`). |
| **Mouse clicks miss intersections slightly** | Confusing 0-indexed vs. 1-indexed board coordinates or dividing `kBoardSpan` by `kSize` instead of `kSize - 1`. | Verify `spacing = kBoardSpan / (kSize - 1)` and confirm whether the engine expects 0-based `[0..N-1]` or 1-based `[1..N]` indices (in `NoGoNoLife`, the engine uses 1-based `[1..19]`). |

#### 5.6.4 Extending the Starter into a Full Go Game (`NoGoNoLife`)

Once the 9x9 starter compiles and responds smoothly to clicks and keyboard commands, evolving it into a complete Go application like **NoGoNoLife** follows a clean, incremental roadmap:

1. **Scale the Board & Rule Engine**: Expand `kSize` from `9` to `19` (with 9 standard *hoshi* points at 4-4, 4-10, 4-16, etc.) and implement group/liberty tracking to execute multi-stone captures and enforce both the **Suicide** and **Ko** rules. While a simple prototype can start with iterative BFS/DFS flood-fill per move, **NoGoNoLife** (`engine/engine.hpp` and `engine/engine.cpp`) achieves high-speed incremental updates using a **Disjoint Set Union (DSU)** paired with bitset liberty sets (`go::Set2i`), reserving iterative stack-based DFS for territory evaluation in `roughScoring` (detailed in Section 4.4).
2. **Add Full State History**: Upgrade `MoveRecord` into per-move delta records storing placed and captured stone lists (like `Move::placed` and `Move::removed` in `NoGoNoLife`'s `previous_moves` / `future_moves` stacks) to support full **Undo** and **Redo**, consecutive **Pass** tracking, and end-game territory scoring.
3. **Build Reusable UI Widgets**: Encapsulate hit-testing (`sf::FloatRect::contains`) and hover/pressed/released state into reusable classes (`Button`, `Slider`, `DropdownSelector`, `Input`, `NotificationQueue`, and modal popup layers) as implemented in `ui/game_window.hpp`.
4. **Add Visual & Audio Customization**: Replace flat stone fills with `sf::Texture` assets (`stone.setTexture(...)`), add looping background music via `sf::Music` (`setLooping(true)`), and connect volume sliders to `setVolume(value * 100.f)`.
5. **Integrate Save/Load & AI Opponents**: Persist move histories to disk (using `FILE*` with `fprintf`/`fscanf` in `Game::saveGame` / `Game::loadGame`, paired with directory listing via `<filesystem>` or Win32 `FindFirstFile` in `controller/systemutil.cpp`), and connect the turn handler to AI modules (`MCTSRandomAI` and `MinimaxAI`) that evaluate board states through the same framework-independent engine interface.

---

## 6. Code Modification

This section presents a targeted, self-contained enhancement to the core Go game engine in `NoGoNoLife`: **Per-Player Captured Stone Tracking (Prisoner Counter)** with full Undo/Redo state consistency. All original source files in the repository are kept intact; the proposed modification was implemented and compiled in an isolated verification harness under `docs/test_data/mod_verification/` to produce real, reproducible execution results.

---

### 6.1 Original Functions

In `NoGoNoLife`, the entire Go board state, Disjoint Set Union (DSU) group/liberty structures, and move history live inside `struct Game` (`engine/engine.hpp` and `engine/engine.cpp`). Currently, when a move captures opponent stones, `Game::placeStone` records the captured coordinates inside the individual `Move::removed` vector for undo/redo playback, but `struct Game` does **not** maintain cumulative per-player capture totals across a match.

The modification centers on `struct Game` and three tightly coupled core state-transition functions:

| Symbol | File & Lines | Purpose |
| :--- | :--- | :--- |
| `struct Game` (fields & constructor) | `engine/engine.hpp` (lines 114–127, 213–234) | Holds `currentBoard`, `previous_moves`, `future_moves`, `turn`, and DSU structures; initializes an empty 19×19 board with sentinel borders (`127`) and a sentinel `defaultMove({0, 0}, 1)`. |
| `Game::placeStone(go::Cord2i position, bool side)` | `engine/engine.cpp` (lines 49–85) | Validates a move via `isValidMove`, places the stone on `currentBoard`, updates liberties of adjacent DSU groups, captures any adjacent opponent group whose liberties drop to `0` via `removeDSU(adj, &(thismove.removed))`, merges friendly groups via `mergeDSU`, and records `thismove` in `previous_moves`. |
| `Game::undoMove(int moves)` | `engine/engine.cpp` (lines 99–113) | Pops up to `moves` entries from `previous_moves` (preserving the initial sentinel), removes `placed` stones, restores `removed` opponent stones to `currentBoard`, pushes undone moves onto `future_moves`, and rebuilds DSU structures via `recalculateDSU()`. |
| `Game::redoMove(int moves)` | `engine/engine.cpp` (lines 115–129) | Re-applies up to `moves` entries from `future_moves`, re-places `placed` stones, re-clears `removed` opponent stones, pushes moves back onto `previous_moves`, and rebuilds DSU structures via `recalculateDSU()`. |

#### Original Code — `struct Game` (`engine/engine.hpp`, lines 114–127 and 213–234)

```cpp
struct Game {
    int currentBoard[BOARDSIZE + 2][BOARDSIZE + 2];

    // Game current_game, last_game;
    std::deque<Move> previous_moves;
    std::vector<Move> future_moves;

    bool turn = 0; // next player turn

    // DSU part 
    go::Cord2i ancestor[BOARDSIZE + 2][BOARDSIZE + 2];
    std::vector<go::Cord2i> rootChilds[BOARDSIZE + 2][BOARDSIZE + 2];
    go::Set2i rootLiberties[BOARDSIZE + 2][BOARDSIZE + 2];
    // ... DSU helper methods (root, mergeDSU, removeDSU, recalculateDSU) ...

    Game() {
        Move defaultMove({0, 0}, 1);
        previous_moves.push_back(defaultMove);
        for (int i = 1; i < BOARDSIZE + 1; i++) {
            for (int j = 1; j < BOARDSIZE + 1; j++) {
                currentBoard[i][j] = 0;
            }
        }
        for (int i = 0; i < BOARDSIZE + 2; i++) {
            currentBoard[0][i] = currentBoard[BOARDSIZE + 1][i] = currentBoard[i][0] = currentBoard[i][BOARDSIZE + 1] = 127;
        }
        recalculateDSU();
    }

    bool isValidMove(go::Cord2i position, bool side);
    bool placeStone(go::Cord2i position, bool side);
    bool passTurn(bool side);
    bool undoMove(int moves);
    bool redoMove(int moves);
    bool saveGame(char *file_name, int gamemode_flag = 0);
    bool loadGame(char *file_name, int *gamemode_flag = nullptr);
};
```

#### Original Code — `Game::placeStone`, `Game::undoMove`, and `Game::redoMove` (`engine/engine.cpp`, lines 49–85 and 99–129)

```cpp
bool Game::placeStone(go::Cord2i position, bool side) {
    if (!isValidMove(position, side)) return false;

    future_moves.clear();

    currentBoard[position.x][position.y] = side + 1;

    Move thismove(position, side);
    thismove.placed.push_back(position);

    for (int _ = 0; _ < 4; _++) {
        go::Cord2i adj = {position.x + ADJCORD_X[_], position.y + ADJCORD_Y[_]};
        if (currentBoard[adj.x][adj.y] == 127) continue;
        go::Cord2i adjroot = root(adj);
        if (currentBoard[adj.x][adj.y] != 0) {
            rootLiberties[adjroot.x][adjroot.y].erase(position);
            if (currentBoard[adj.x][adj.y] != side + 1 && rootLiberties[adjroot.x][adjroot.y].size() == 0) {
                removeDSU(adj, &(thismove.removed));
            }
        } else {
            rootLiberties[position.x][position.y].insert(adj);
        }
    }
    for (int _ = 0; _ < 4; _++) {
        go::Cord2i adj = {position.x + ADJCORD_X[_], position.y + ADJCORD_Y[_]};
        if (currentBoard[adj.x][adj.y] == 127) continue;
        if (currentBoard[adj.x][adj.y] == side + 1) {
            mergeDSU(position, adj);
        }
    }
    
    // record move
    previous_moves.push_back(thismove);
    if (previous_moves.size() > UNDOSTSZ) previous_moves.pop_front();

    return true;
}
```

```cpp
bool Game::undoMove(int moves) {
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
    return true;
} 

bool Game::redoMove(int moves) {
    while (moves-- && !future_moves.empty()) {
        int side = future_moves.back().owner;
        for (go::Cord2i pos : future_moves.back().placed) {
            currentBoard[pos.x][pos.y] = side + 1;
        }
        for (go::Cord2i pos : future_moves.back().removed) {
            currentBoard[pos.x][pos.y] = 0;
        }
        previous_moves.push_back(future_moves.back());
        future_moves.pop_back();
    }
    recalculateDSU();
    return true;
}
```

---

### 6.2 Proposed Modification

**Feature Name:** Per-Player Captured Stone Tracking (Prisoner Counter)

In Go, tracking the cumulative number of captured stones ("prisoners") for both Black (`side == 0`) and White (`side == 1`) is essential for real-time player feedback on the HUD and for territory-based (Japanese) scoring. Currently, `NoGoNoLife` computes captured stones transiently inside `thismove.removed` and discards older moves once `previous_moves.size() > UNDOSTSZ` (`500`, defined at `engine/engine.hpp:23`). As a result, the application neither tracks total captures nor exposes them to the UI.

**Proposed Design:**
1. Add a 2-element integer counter array `capturedStones[2]` to `struct Game`, indexed by player side (`capturedStones[0]` for Black, `capturedStones[1]` for White), initialized to `{0, 0}` on construction and reset to `{0, 0}` on `loadGame`.
2. Add a read-only `int getCapturedStones(bool side) const` accessor on `struct Game` so UI widgets (`TurnIndicator` / `GameMenu`) and scoring routines can query capture totals in `O(1)` time without scanning move history.
3. Update `capturedStones` incrementally in `Game::placeStone`, decrement it symmetrically in `Game::undoMove`, and re-increment it symmetrically in `Game::redoMove`.

**Expected Behavior After Modification:**
- **New game:** Both `getCapturedStones(0)` (Black) and `getCapturedStones(1)` (White) start at `0`.
- **Normal or multi-group capture:** When player `side` plays a legal move that removes `k >= 0` opponent stones across one or more disconnected enemy groups, `capturedStones[side]` increases by exactly `k`, while `capturedStones[!side]` remains unchanged.
- **Invalid moves (out-of-bounds, occupied intersection, suicide, or Ko violation):** `Game::placeStone` returns `false` early before any state mutation, leaving both capture counters untouched.
- **Pass turn (`Game::passTurn`):** Since a pass captures `0` stones, both capture counters remain unchanged.
- **Undo (`Game::undoMove`):** Each undone move subtracts `previous_moves.back().removed.size()` from `capturedStones[side]`, restoring the exact pre-move count. Undoing past the start of history stops safely at the sentinel move and never produces negative counts.
- **Redo (`Game::redoMove`):** Each redone move adds `future_moves.back().removed.size()` back to `capturedStones[side]`, matching the original post-capture count.
- **Long games exceeding `UNDOSTSZ` (500 moves):** Because `capturedStones` is maintained incrementally rather than recomputed by iterating `previous_moves`, captures from moves evicted by `previous_moves.pop_front()` are never lost.

---

### 6.3 Required Code Changes

| Location | Element Changed | Description of Change | Why It Is Necessary |
| :--- | :--- | :--- | :--- |
| `engine/engine.hpp` (`struct Game`) | Member variable `int capturedStones[2] = {0, 0};` | Add a fixed-size 2-element integer array to `struct Game`. | Stores cumulative opponent stones captured by Black (`index 0`) and White (`index 1`) in `O(1)` space/time, surviving history truncation past `UNDOSTSZ = 500` and copying cleanly when AI creates `Game gameSession = mainGame;`. |
| `engine/engine.hpp` (`Game::Game()`) | Constructor statements `capturedStones[0] = 0; capturedStones[1] = 0;` | Explicitly zero both counters in the `Game` constructor. | Guarantees deterministic zero initialization for any newly constructed or reset `Game` object. |
| `engine/engine.hpp` (`struct Game`) | Accessor `int getCapturedStones(bool side) const` | Return `capturedStones[side ? 1 : 0]`. | Provides a safe, read-only `const` API for UI rendering (`ui/game_window.cpp`), tests, and scoring functions without exposing direct mutation of internal state. |
| `engine/engine.cpp` (`Game::placeStone`) | Increment statement after the neighbor/capture loop | Add `capturedStones[side ? 1 : 0] += static_cast<int>(thismove.removed.size());` right after the capture/merge loops and before `previous_moves.push_back(thismove)`. | `removeDSU(adj, &(thismove.removed))` already appends every captured stone across all zero-liberty adjacent enemy groups without duplicates (once a group is removed, its cells become `0`, preventing re-entry on subsequent loop iterations). Summing `thismove.removed.size()` here guarantees exact per-move capture accounting only after `isValidMove` has succeeded. |
| `engine/engine.cpp` (`Game::undoMove`) | Decrement + guard inside `while` loop | Before `previous_moves.pop_back()`, verify `side` is `0` or `1`, subtract `static_cast<int>(previous_moves.back().removed.size())` from `capturedStones[side]`, and clamp at `0` if negative. | Keeps prisoner counts strictly synchronized with `currentBoard` during single or multi-step undo (including 2-ply AI undo in `undoEvent()`). Executing the subtraction *before* `pop_back()` is mandatory so `previous_moves.back()` is still valid. Clamping prevents underflow defensively. |
| `engine/engine.cpp` (`Game::redoMove`) | Increment + guard inside `while` loop | Before `future_moves.pop_back()`, verify `side` is `0` or `1` and add `static_cast<int>(future_moves.back().removed.size())` to `capturedStones[side]`. | Restores the exact capture total when previously undone moves are replayed via `redoEvent()`. Must execute *before* `future_moves.pop_back()`. |
| `engine/engine.cpp` (`Game::loadGame`) | Reset statements before `recalculateDSU()` | Set `capturedStones[0] = 0; capturedStones[1] = 0;` when loading a legacy save file. | Prevents stale prisoner counts from a previous match from leaking into a freshly loaded board position (existing `.txt` saves do not store capture metadata). |

---

### 6.4 Modified Code

#### Updated `struct Game` (`engine/engine.hpp`)

```cpp
struct Game {
    int currentBoard[BOARDSIZE + 2][BOARDSIZE + 2];

    // Game current_game, last_game;
    std::deque<Move> previous_moves;
    std::vector<Move> future_moves;

    bool turn = 0; // next player turn

    // [ADDED] Track total opponent stones captured by each player:
    // capturedStones[0] = stones captured by Black (side == 0)
    // capturedStones[1] = stones captured by White (side == 1)
    int capturedStones[2] = {0, 0};

    // DSU part
    go::Cord2i ancestor[BOARDSIZE + 2][BOARDSIZE + 2];
    std::vector<go::Cord2i> rootChilds[BOARDSIZE + 2][BOARDSIZE + 2];
    go::Set2i rootLiberties[BOARDSIZE + 2][BOARDSIZE + 2];

    // ... DSU helper methods unchanged ...

    Game() {
        Move defaultMove({0, 0}, 1);
        previous_moves.push_back(defaultMove);
        // [ADDED] Initialize per-player capture counters to zero
        capturedStones[0] = 0;
        capturedStones[1] = 0;
        for (int i = 1; i < BOARDSIZE + 1; i++) {
            for (int j = 1; j < BOARDSIZE + 1; j++) {
                currentBoard[i][j] = 0;
            }
        }
        for (int i = 0; i < BOARDSIZE + 2; i++) {
            currentBoard[0][i] = currentBoard[BOARDSIZE + 1][i] = currentBoard[i][0] = currentBoard[i][BOARDSIZE + 1] = 127;
        }
        recalculateDSU();
    }

    // [ADDED] Read-only getter for UI / scoring queries
    int getCapturedStones(bool side) const {
        return capturedStones[side ? 1 : 0];
    }

    bool isValidMove(go::Cord2i position, bool side);
    bool placeStone(go::Cord2i position, bool side);
    bool passTurn(bool side);
    bool undoMove(int moves);
    bool redoMove(int moves);
    bool saveGame(char *file_name, int gamemode_flag = 0);
    bool loadGame(char *file_name, int *gamemode_flag = nullptr);
};
```

#### Updated `Game::placeStone`, `Game::undoMove`, `Game::redoMove`, and `Game::loadGame` (`engine/engine.cpp`)

```cpp
bool Game::placeStone(go::Cord2i position, bool side) {
    if (!isValidMove(position, side)) return false;

    future_moves.clear();

    currentBoard[position.x][position.y] = side + 1;

    Move thismove(position, side);
    thismove.placed.push_back(position);

    for (int _ = 0; _ < 4; _++) {
        go::Cord2i adj = {position.x + ADJCORD_X[_], position.y + ADJCORD_Y[_]};
        if (currentBoard[adj.x][adj.y] == 127) continue;
        go::Cord2i adjroot = root(adj);
        if (currentBoard[adj.x][adj.y] != 0) {
            rootLiberties[adjroot.x][adjroot.y].erase(position);
            if (currentBoard[adj.x][adj.y] != side + 1 && rootLiberties[adjroot.x][adjroot.y].size() == 0) {
                removeDSU(adj, &(thismove.removed));
            }
        } else {
            rootLiberties[position.x][position.y].insert(adj);
        }
    }
    for (int _ = 0; _ < 4; _++) {
        go::Cord2i adj = {position.x + ADJCORD_X[_], position.y + ADJCORD_Y[_]};
        if (currentBoard[adj.x][adj.y] == 127) continue;
        if (currentBoard[adj.x][adj.y] == side + 1) {
            mergeDSU(position, adj);
        }
    }

    // [ADDED] Accumulate captured opponent stones for the active player
    capturedStones[side ? 1 : 0] += static_cast<int>(thismove.removed.size());

    // record move
    previous_moves.push_back(thismove);
    if (previous_moves.size() > UNDOSTSZ) previous_moves.pop_front();

    return true;
}

bool Game::undoMove(int moves) {
    while (moves-- && previous_moves.size() > 1) {
        int side = previous_moves.back().owner;
        for (go::Cord2i pos : previous_moves.back().placed) {
            currentBoard[pos.x][pos.y] = 0;
        }
        for (go::Cord2i pos : previous_moves.back().removed) {
            currentBoard[pos.x][pos.y] = (!side) + 1;
        }
        // [ADDED] Revert the captured stones recorded by the undone move
        if (side == 0 || side == 1) {
            capturedStones[side] -= static_cast<int>(previous_moves.back().removed.size());
            if (capturedStones[side] < 0) capturedStones[side] = 0;
        }
        future_moves.push_back(previous_moves.back());
        previous_moves.pop_back();
    }
    recalculateDSU();
    return true;
}

bool Game::redoMove(int moves) {
    while (moves-- && !future_moves.empty()) {
        int side = future_moves.back().owner;
        for (go::Cord2i pos : future_moves.back().placed) {
            currentBoard[pos.x][pos.y] = side + 1;
        }
        for (go::Cord2i pos : future_moves.back().removed) {
            currentBoard[pos.x][pos.y] = 0;
        }
        // [ADDED] Re-apply the captured stones recorded by the redone move
        if (side == 0 || side == 1) {
            capturedStones[side] += static_cast<int>(future_moves.back().removed.size());
        }
        previous_moves.push_back(future_moves.back());
        future_moves.pop_back();
    }
    recalculateDSU();
    return true;
}
```

#### Unified Diff Summary

```diff
--- a/engine/engine.hpp
+++ b/engine/engine.hpp
@@ -119,6 +119,10 @@ struct Game {
     std::vector<Move> future_moves;
 
     bool turn = 0; // next player turn
+
+    // [ADDED] Track total opponent stones captured by each player:
+    // capturedStones[0] = Black captures, capturedStones[1] = White captures
+    int capturedStones[2] = {0, 0};
 
     // DSU part
@@ -213,6 +217,8 @@ struct Game {
     Game() {
         Move defaultMove({0, 0}, 1);
         previous_moves.push_back(defaultMove);
+        capturedStones[0] = 0;
+        capturedStones[1] = 0;
         for (int i = 1; i < BOARDSIZE + 1; i++) {
             for (int j = 1; j < BOARDSIZE + 1; j++) {
                 currentBoard[i][j] = 0;
@@ -224,6 +230,10 @@ struct Game {
         recalculateDSU();
     }
 
+    int getCapturedStones(bool side) const {
+        return capturedStones[side ? 1 : 0];
+    }
+
     bool isValidMove(go::Cord2i position, bool side);
--- a/engine/engine.cpp
+++ b/engine/engine.cpp
@@ -77,6 +77,9 @@ bool Game::placeStone(go::Cord2i position, bool side) {
         }
     }
+
+    // [ADDED] Accumulate captured opponent stones for the active player
+    capturedStones[side ? 1 : 0] += static_cast<int>(thismove.removed.size());
     
     // record move
     previous_moves.push_back(thismove);
@@ -105,6 +108,11 @@ bool Game::undoMove(int moves) {
         for (go::Cord2i pos : previous_moves.back().removed) {
             currentBoard[pos.x][pos.y] = (!side) + 1;
         }
+        // [ADDED] Revert the captured stones recorded by the undone move
+        if (side == 0 || side == 1) {
+            capturedStones[side] -= static_cast<int>(previous_moves.back().removed.size());
+            if (capturedStones[side] < 0) capturedStones[side] = 0;
+        }
         future_moves.push_back(previous_moves.back());
         previous_moves.pop_back();
     }
@@ -121,6 +129,10 @@ bool Game::redoMove(int moves) {
         for (go::Cord2i pos : future_moves.back().removed) {
             currentBoard[pos.x][pos.y] = 0;
         }
+        // [ADDED] Re-apply the captured stones recorded by the redone move
+        if (side == 0 || side == 1) {
+            capturedStones[side] += static_cast<int>(future_moves.back().removed.size());
+        }
         previous_moves.push_back(future_moves.back());
         future_moves.pop_back();
     }
@@ -190,6 +202,8 @@ bool Game::loadGame(char *file_name, int *gamemode_flag) {
     previous_moves.clear();
     previous_moves.push_back(defaultMove);
     future_moves.clear();
+    capturedStones[0] = 0;
+    capturedStones[1] = 0;
     recalculateDSU();
```

---

### 6.5 Testing

To verify the modification empirically without altering the repository's original source tree, an isolated test harness was built in `docs/test_data/mod_verification/`:
- `docs/test_data/mod_verification/modified_engine.hpp` (modified copy of `engine/engine.hpp`)
- `docs/test_data/mod_verification/modified_engine.cpp` (modified copy of `engine/engine.cpp`)
- `docs/test_data/mod_verification/test_captured_stones.cpp` (5 test suites, 24 assertions)
- `docs/test_data/mod_verification/verification_output.txt` (captured console output)

**Build & Execution Command (GCC 16.2.0 / MSYS2 UCRT64 on Windows):**

```powershell
g++ -std=c++17 -mpopcnt -I . `
  docs/test_data/mod_verification/test_captured_stones.cpp `
  docs/test_data/mod_verification/modified_engine.cpp `
  debug/log.cpp `
  -o docs/test_data/mod_verification/test_captured_stones.exe
.\docs\test_data\mod_verification\test_captured_stones.exe
```

#### Test Case Matrix

| Test ID | Category | Inputs & Move Sequence | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-M1** | Normal (Single-Stone Capture) | White at `(5,5)`; Black surrounds at `(4,5)`, `(6,5)`, `(5,4)` (with unrelated White moves at `(15,15)`, `(15,16)`); Black plays capturing move `placeStone({5,6}, 0)`. | `placeStone` returns `true`; `currentBoard[5][5] == 0`; `getCapturedStones(0) == 1`; `getCapturedStones(1) == 0`. | All setup and capture moves returned `true`; `currentBoard[5][5] = 0`; `capturedStones[0] = 1`; `capturedStones[1] = 0`. | **PASS** |
| **TC-M2** | Boundary (Simultaneous Multi-Group Corner/Edge Capture) | Top-left corner/edge: Black Group A = `{(1,1), (1,2)}` (2 stones) and separate Black Group B = `{(3,2)}` (1 stone); White surrounds at `(2,1)`, `(1,3)`, `(3,1)`, `(4,2)`, `(3,3)`; White plays shared last liberty `placeStone({2,2}, 1)`. | `placeStone` returns `true`; all 3 Black stones `(1,1)`, `(1,2)`, `(3,2)` cleared to `0`; `getCapturedStones(1) == 3`; `getCapturedStones(0) == 0`. | `W(2,2)` returned `true`; `(1,1)=0`, `(1,2)=0`, `(3,2)=0`; `capturedStones[1] = 3`; `capturedStones[0] = 0`. | **PASS** |
| **TC-M3** | Invalid Moves (Out-of-Bounds, Occupied, Suicide, & Ko) | 1. Out-of-bounds `(0,5)` and `(20,5)`<br>2. Occupied `(10,11)`<br>3. Corner suicide `B(1,1)` surrounded by `W(1,2)` & `W(2,1)`<br>4. Legal Ko capture `B(10,10)` taking `W(10,11)`, followed immediately by illegal Ko recapture `W(10,11)`. | Invalid moves 1–3 return `false` with counters `(0, 0)`; legal Ko capture `B(10,10)` returns `true` and sets `B=1, W=0`; illegal Ko recapture `W(10,11)` returns `false` and leaves `B=1, W=0`. | `oobLow=0`, `oobHigh=0`, `occupied=0`, `suicide=0`, counters `(0, 0)`; `koCapture=1` (`B=1`); `koViolation=0` (`W=0`). | **PASS** |
| **TC-M4** | State Transition (Undo, Redo, & Underflow Boundary) | Black executes Capture #1 (`+1` at `(5,6)`), White plays non-capture `(16,16)`, Black executes Capture #2 (`+2` at `(2,2)`, total `B=3`). Then run `undoMove(1)` three times, `redoMove(3)`, and `undoMove(50)` (past start of history). | Counters transition `1 -> 1 -> 3 -> 1 -> 1 -> 0 -> 3 -> 0`; stones restore on undo and re-clear on redo; `undoMove(50)` stops at sentinel (`history_size == 1`) with `B=0, W=0`. | Exact sequence matched (`1 -> 1 -> 3 -> 1 -> 1 -> 0 -> 3 -> 0`); stones restored/re-cleared properly; `undoMove(50)` clamped at `history_size=1`, `B=0, W=0`. | **PASS** |
| **TC-M5** | Special (Pass Invariance & Independent Counters) | Black captures `W(19,19)` at bottom-right corner (`B=1, W=0`); White calls `passTurn(1)`; White captures 2 Black stones `(1,19),(2,19)` via `W(3,19)` (`B=1, W=2`); call `undoMove(1)`. | `passTurn` leaves `(1, 0)` unchanged; after White capture `(1, 2)`; after `undoMove(1)` only White decrements -> `(1, 0)`. | `passTurn` kept `(1, 0)`; after White capture `B=1, W=2`; after `undoMove(1)` `B=1, W=0`. | **PASS** |

#### Board Illustration for TC-M2 (Simultaneous Multi-Group Boundary Capture)

```text
Before W(2,2) [rows x=1..4, cols y=1..4]:      After W(2,2) [capturedStones[1]: 0 -> 3]:
    y=1 y=2 y=3 y=4                                y=1 y=2 y=3 y=4
x=1  B   B   W   .                             x=1  .   .   W   .
x=2  W   *   .   .   (* = shared last liberty) x=2  W   W   .   .
x=3  W   B   W   .                             x=3  W   .   W   .
x=4  .   W   .   .                             x=4  .   W   .   .
```
*Legend:* `B` = Black (`1`), `W` = White (`2`), `.` = Empty (`0`). Playing White at `(2,2)` simultaneously captures Black Group A `{(1,1), (1,2)}` and Black Group B `{(3,2)}`, incrementing `capturedStones[1]` by `3` in a single call to `Game::placeStone`.

#### Real Program Verification Output (`docs/test_data/mod_verification/verification_output.txt`)

```text
=================================================================
 NoGoNoLife - Section 6 Code Modification Verification Harness
 Feature: Per-Player Captured Stone Tracking (capturedStones[2])
=================================================================

=== TC-M1: Normal Single-Stone Capture ===
  Initial | Black captures (side=0): 0 | White captures (side=1): 0 | history_size=1 | redo_size=0
  Before capture move B(5,6) | Black captures (side=0): 0 | White captures (side=1): 0 | history_size=7 | redo_size=0
  After capture move  B(5,6) | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=8 | redo_size=0
  [PASS] Setup and capturing move return true -> all moves accepted
  [PASS] Captured intersection (5,5) cleared to 0 -> currentBoard[5][5] = 0
  [PASS] Black capture counter incremented to 1 -> capturedStones[0] = 1
  [PASS] White capture counter remains 0 -> capturedStones[1] = 0

=== TC-M2: Boundary Simultaneous Multi-Group Capture (Corner/Edge) ===
  Before multi-group capture W(2,2) | Black captures (side=0): 0 | White captures (side=1): 0 | history_size=12 | redo_size=0
  After multi-group capture  W(2,2) | Black captures (side=0): 0 | White captures (side=1): 3 | history_size=13 | redo_size=0
  [PASS] Setup and W(2,2) capture return true -> all moves accepted
  [PASS] All 3 Black stones in both groups removed -> (1,1)=0 (1,2)=0 (3,2)=0
  [PASS] White capture counter incremented by 3 in one move -> capturedStones[1] = 3
  [PASS] Black capture counter remains 0 -> capturedStones[0] = 0

=== TC-M3: Invalid Moves (Out-of-Bounds, Occupied, Suicide, Ko) ===
  After 4 invalid moves | Black captures (side=0): 0 | White captures (side=1): 0 | history_size=13 | redo_size=0
  [PASS] Setup valid -> all setup moves succeeded
  [PASS] Out-of-bounds (0,5) and (20,5) rejected -> oobLow=0, oobHigh=0
  [PASS] Occupied (10,11) rejected -> occupied=0
  [PASS] Corner suicide B(1,1) rejected -> suicide=0
  [PASS] Counters remain (0, 0) after invalid moves -> B=0, W=0
  After legal Ko capture B(10,10) | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=14 | redo_size=0
  After rejected Ko recapture W(10,11) | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=14 | redo_size=0
  [PASS] Legal Ko capture B(10,10) accepted & increments Black counter to 1 -> koCapture=1, B=1
  [PASS] Immediate Ko recapture W(10,11) rejected & White counter stays 0 -> koViolation=0, W=0

=== TC-M4: Undo and Redo Consistency & History Boundary ===
  After Capture #1 B(5,6) [+1] | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=12 | redo_size=0
  After non-capture W(16,16) [+0] | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=13 | redo_size=0
  After Capture #2 B(2,2) [+2] | Black captures (side=0): 3 | White captures (side=1): 0 | history_size=14 | redo_size=0
  After undoMove(1) [reverts +2] | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=13 | redo_size=1
  After undoMove(1) [reverts non-cap] | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=12 | redo_size=2
  After undoMove(1) [reverts +1] | Black captures (side=0): 0 | White captures (side=1): 0 | history_size=11 | redo_size=3
  After redoMove(3) [restores all] | Black captures (side=0): 3 | White captures (side=1): 0 | history_size=14 | redo_size=0
  After undoMove(50) [past history start] | Black captures (side=0): 0 | White captures (side=1): 0 | history_size=1 | redo_size=13
  [PASS] Capture #1 sets Black captures = 1 -> B=1
  [PASS] Capture #2 sets Black captures = 3 -> B=3
  [PASS] Undo Capture #2 decrements Black captures to 1 and restores (1,1),(1,2) -> B=1, restoredGroup=1
  [PASS] Undo non-capture keeps Black captures = 1 -> B=1
  [PASS] Undo Capture #1 decrements Black captures to 0 and restores (5,5) -> B=0, restoredSingle=1
  [PASS] Redo 3 moves restores Black captures = 3 and re-removes stones -> B=3, clearedAgain=1
  [PASS] Over-undoing (undoMove(50)) clamps cleanly at sentinel with B=0, W=0 -> B=0, history_size=1

=== TC-M5: Pass Turn Invariance & Independent Player Counters ===
  After Black corner capture | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=4 | redo_size=0
  After White passTurn(1) | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=5 | redo_size=0
  After White 2-stone capture | Black captures (side=0): 1 | White captures (side=1): 2 | history_size=11 | redo_size=0
  [PASS] Both players' capture counters tracked independently (B=1, W=2) -> B=1, W=2
  After undoMove(1) [undoes White's +2] | Black captures (side=0): 1 | White captures (side=1): 0 | history_size=10 | redo_size=1
  [PASS] Undoing White's capture reverts only White counter (B=1, W=0) -> B=1, W=0

=================================================================
 SUMMARY: 24 assertions PASSED, 0 FAILED
=================================================================
```

---

### 6.6 Explanation (Impact on Other Parts of the Program)

Because `struct Game` is the single source of truth shared across the engine, event handler, AI agents, and SFML UI, adding `capturedStones[2]` has clean, well-bounded effects on the rest of `NoGoNoLife`:

1. **Event Handler (`engine/handler.cpp`) — Zero Changes Required:**
   All gameplay entry points—`stonePlaceEvent` (lines 54–64), `moveWithMCTSRandom` (lines 24–29), `moveWithMinimaxAI` (lines 31–36), `AIMoveEvent` (lines 38–52), `undoEvent` (lines 76–86), and `redoEvent` (lines 88–98)—delegate directly to `mainGame.placeStone`, `mainGame.undoMove`, and `mainGame.redoMove`. Consequently, captures performed by either human players or AI bots (`MCTSBOT` and `MinimaxAI`) and 2-ply AI undo/redo operations automatically keep `mainGame.capturedStones` accurate without modifying a single line in `handler.cpp`.

2. **User Interface (`ui/game_window.cpp`) — Direct `O(1)` HUD Integration:**
   `GameMenu::drawMenu` (`ui/game_window.cpp:680–699`) and `TurnIndicator::drawIndicator` (`ui/game_window.cpp:621–654`) already read directly from the global `mainGame` instance every frame. To display prisoner counts on the right sidebar (`x = 800..1180`), a single `sf::Text` label can be drawn inside `GameMenu::drawMenu` with zero extra computation:
   ```cpp
   sf::Text captureLabel(font.zpix);
   captureLabel.setString(
       "Captured - B: " + std::to_string(mainGame.getCapturedStones(0)) +
       "  W: " + std::to_string(mainGame.getCapturedStones(1))
   );
   captureLabel.setCharacterSize(20);
   captureLabel.setPosition({position.x + menuMargin, 480.f});
   captureLabel.setFillColor(sf::Color::White);
   window.draw(captureLabel);
   ```
   Because `getCapturedStones` is a constant-time array read, rendering at 60 FPS incurs zero performance overhead.

3. **Save / Load System (`engine/engine.cpp:131–198`) — Reset & Backward-Compatible Extension:**
   - The current text save format in `./saves/<name>.txt` stores 21 lines: `gamemode_flag` (line 1), `previous_moves.back().owner` (line 2), and the 19×19 `currentBoard` matrix (lines 3–21).
   - Resetting `capturedStones[0] = capturedStones[1] = 0;` inside `Game::loadGame` ensures that loading an existing save file never retains stale capture counts from the previous session.
   - If full persistence of capture totals across sessions is desired later, `Game::saveGame` can append one extra line (`fprintf(save_file, "%d %d\n", capturedStones[0], capturedStones[1]);`), and `Game::loadGame` can remain backward-compatible with legacy 21-line save files by checking `if (fscanf(save_file, "%d %d", &capturedStones[0], &capturedStones[1]) != 2) { capturedStones[0] = 0; capturedStones[1] = 0; }`.

4. **AI Opponents (`engine/MCTSRandomAI.hpp`/`.cpp` and `engine/MinimaxAI.hpp`/`.cpp`):**
   - Both AI bots copy the live game state into an internal `Game gameSession` via default copy assignment (`gameSession = mainGame;` in `MinimaxAI::init()` at `MinimaxAI.hpp:44` and `MinimaxAI::ourMove()` at `MinimaxAI.cpp:6`). Because `capturedStones[2]` is a trivial 8-byte POD array, copy assignment handles it automatically with negligible memory and CPU overhead.
   - `MinimaxAI::treeSearch` (`MinimaxAI.cpp:43–78`) simulates candidate moves via `moveWithScore` (which invokes `gameSession.placeStone`) and rolls each branch back via `gameSession.undoMove(1)`. Because our `placeStone` and `undoMove` updates are strictly symmetric, recursive tree search never corrupts `gameSession.capturedStones`.
   - Furthermore, `roughScoring(Game &gameSession)` (`MCTSRandomAI.cpp:71–116`) currently estimates Chinese-style area score (stones on board + enclosed empty territory). Having exact `capturedStones[0]` and `capturedStones[1]` inside `Game` unlocks optional Japanese territory scoring (`territory_diff + capturedStones[0] - capturedStones[1] - komi`) in future revisions.

5. **Undo History Capacity (`UNDOSTSZ = 500`, `engine/engine.hpp:23`):**
   When a match exceeds 500 moves, `Game::placeStone` evicts the oldest entry (`previous_moves.pop_front()`). Had capture totals been calculated on demand by iterating over `previous_moves`, early captures would silently vanish after move 500. Maintaining `capturedStones[2]` incrementally preserves exact match-long prisoner counts regardless of game length.

---

## 7. Testing

This section documents the systematic verification of the **NoGoNoLife** Go engine (`engine/` and `debug/`) against commit `c05ffaf` (repository HEAD). Rather than relying solely on ad-hoc manual clicking, all core rules, state transitions, AI routines, and persistence logic were verified through a standalone, reproducible C++ test executable compiled directly against the project's actual engine implementation.

---

### 7.1 Testing Methodology & Environment

#### Test Harness Architecture
To verify the real game logic without modifying any existing project source files, an automated test suite was implemented in `tests/go_test_suite.cpp` (with companion build scripts `tests/CMakeLists.txt` and `tests/build_and_run.ps1`). The harness compiles and links directly against the production C++ engine translation units:

- `engine/engine.cpp` (`Game::Game`, `Game::isValidMove`, `Game::placeStone`, `Game::passTurn`, `Game::undoMove`, `Game::redoMove`, `Game::saveGame`, `Game::loadGame`, `Game::root`, `Game::mergeDSU`, `Game::removeDSU`, `Game::recalculateDSU`, `go::Set2i`)
- `engine/handler.cpp` (`switchGamemodeEvent`, `stonePlaceEvent`, `moveWithMCTSRandom`, `moveWithMinimaxAI`, `AIMoveEvent`, `turnPassEvent`, `undoEvent`, `redoEvent`, `saveGame`, `loadGame`)
- `engine/MCTSRandomAI.cpp` (`roughScoring`, `moveWithScore`, `normlizeScore`, `simulateRandomPlay`, `MCTSBOT`, `MoveNode`)
- `engine/MinimaxAI.cpp` (`MinimaxAI::ourMove`, `MinimaxAI::treeSearch`, `MinimaxAI::opponentMove`, `MinimaxAI::opponentPass`)
- `debug/log.cpp` (`CONSOLE_LOG`)

#### Build & Execution Environment
- **Operating System:** Windows (x86_64)
- **Compiler:** `g++ 16.2.0` (`-std=c++17 -O2 -Wno-write-strings`) invoked via `tests/build_and_run.ps1` (portable CMake target also defined in `tests/CMakeLists.txt`)
- **Command Executed:** `powershell -ExecutionPolicy Bypass -File tests/build_and_run.ps1`
- **Target Codebase State:** `c05ffaf` (zero modifications to existing `engine/`, `ui/`, `controller/`, or `debug/` files)
- **Reproducible Artifacts & Raw Evidence:**
  - `tests/go_test_suite.cpp` — Complete C++ test driver (134 independent test cases)
  - `tests/saves/` — Temporary save files generated during Save/Load test execution
  - `docs/test_data/test_results.txt` — Machine-generated structured log of all 134 test cases and pass/fail counts
  - `docs/test_data/core_evidence.txt` — 21 verbatim BEFORE/AFTER ASCII board traces (3 per Core Game Logic feature)
  - `docs/test_data/git_bug_evidence.txt` — Historical bug diffs mined from `git log` plus live defects uncovered by the test suite

#### Test Case Design Strategy
Every feature is tested across four distinct test categories to prevent superficial coordinate-only duplication:
1. **Normal:** Typical valid gameplay actions (e.g., interior placements, alternating turns, standard single-stone captures, mid-game save/load).
2. **Invalid:** Illegal inputs and rule violations (e.g., occupied intersections, negative/out-of-bounds indices, suicide attempts, immediate Ko recapture, missing or empty save files).
3. **Boundary:** Extreme grid limits and capacity edges (e.g., corners `(1,1)`/`(19,19)`, edges, sentinel border indices `0`/`20`, empty redo stack, `UNDOSTSZ = 500` deque cap, completely full 361-stone board).
4. **Special:** Complex multi-step interactions (e.g., cross-bridge 4-way DSU merge, shared-liberty bitmask deduplication in a U-shape, simultaneous multi-group capture, snapback vs. Ko distinction, Triple Ko superko, AI atari defense, and AI state synchronization across undo/load).

All 134 test cases were run honestly without suppressing failures: **128 passed and 6 failed (95.5% pass rate)**. Each failure exposes a real, reproducible defect or design limitation in the current HEAD implementation, documented transparently in Sections 7.2, 7.4, and 7.5.

---

### 7.2 Detailed Test Case Tables

All actual results and pass/fail statuses below correspond verbatim to `docs/test_data/test_results.txt`. Playable board coordinates use the engine's 1-based indexing `(x, y)` in `1..19`, where `0` = empty, `1` = Black (`side = 0`), `2` = White (`side = 1`), and `127` = border sentinel (indices `0` and `20`).

#### Simple Features

##### 7.2.1 Board Initialization (8 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `BI-01` | Board Initialization | Normal | Verify all 361 playable intersections `(1..19, 1..19)` initialize to `0` (empty). | Newly constructed `Game` object | `Game g;` | `nonZeroCount == 0` across all 361 playable cells | `nonZeroCount == 0` | **Pass** | `Game::Game()` |
| `BI-02` | Board Initialization | Boundary | Verify all 80 outer sentinel border cells (rows/cols `0` and `20`) equal `127`. | Newly constructed `Game` object | Inspect indices `0` and `20` on both axes | All border sentinels `== 127` (`badSentinels == 0`) | `badSentinels == 0, corners=(127,127,127,127)` | **Pass** | `Game::Game()` |
| `BI-03` | Board Initialization | Normal | Verify `previous_moves` initializes with 1 sentinel `Move({0,0}, owner=1)` so Black (`!1 == 0`) moves first. | Newly constructed `Game` object | Check `previous_moves.size()` and `back()` | `size==1`, `pos==(0,0)`, `owner==1` (`next=!owner==0` Black) | `size==1, pos==(0,0), owner==1` | **Pass** | `Game::Game()`, `Move::Move()` |
| `BI-04` | Board Initialization | Normal | Verify `future_moves` (redo history) starts empty on initialization. | Newly constructed `Game` object | Check `future_moves.empty()` | `future_moves.empty() == true` (`size == 0`) | `future_moves.empty() == true (size == 0)` | **Pass** | `Game::Game()` |
| `BI-05` | Board Initialization | Normal | Verify `Game::turn` member defaults to `0` (Black). | Newly constructed `Game` object | Check `g.turn` | `g.turn == 0` | `g.turn == 0` | **Pass** | `Game::Game()` |
| `BI-06` | Board Initialization | Special | Verify DSU self-parent `ancestor[i][j]=={i,j}` and `rootChilds[i][j]=={{i,j}}` for all 361 cells. | Newly constructed `Game` object | Inspect `ancestor` and `rootChilds` across `1..19 x 1..19` | `badAncestor == 0` and `badChild == 0` | `badAncestor == 0, badChild == 0` | **Pass** | `Game::Game()`, `Game::recalculateDSU()` |
| `BI-07` | Board Initialization | Special | Verify DSU `rootLiberties[i][j].size() == 0` for every empty cell on an empty board. | Newly constructed `Game` object | Check `rootLiberties[i][j].size()` for all 361 cells | `nonZeroLib == 0` | `nonZeroLib == 0` | **Pass** | `Game::recalculateDSU()`, `go::Set2i::clear()` |
| `BI-08` | Board Initialization | Boundary | Verify independent `Game` instances maintain isolated board and DSU states from `mainGame`. | Fresh `g1`, `g2`, and global `mainGame` | `g1.placeStone({10,10}, 0)` | `g1[10][10]==1`, `g2[10][10]==0`, `mainGame[10][10]==0` | `g1[10][10]==1, g2[10][10]==0, mainGame[10][10]==0` | **Pass** | `Game::Game()`, `Game::placeStone()` |

##### 7.2.2 Player Turn Switching (8 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `TS-01` | Player Turn Switching | Normal | Verify first PvP move places Black (`1`) and switches next active turn to White (`1`). | Empty board, `gamemode_flag=0` (PvP), Black to move | `stonePlaceEvent(10, 10)` | `placed==true`, `board[10][10]==1` (Black), `nextSide==1` (White) | `placed==true, board[10][10]==1, nextSide==1` | **Pass** | `stonePlaceEvent()`, `Game::placeStone()` |
| `TS-02` | Player Turn Switching | Normal | Verify second PvP move places White (`2`) and switches active turn back to Black (`0`). | Black stone at `(10,10)`, White to move | `stonePlaceEvent(4, 4)` | `placed==true`, `board[4][4]==2` (White), `nextSide==0` (Black) | `placed==true, board[4][4]==2, nextSide==0` | **Pass** | `stonePlaceEvent()`, `Game::placeStone()` |
| `TS-03` | Player Turn Switching | Normal | Verify 5 consecutive legal PvP moves alternate colors `B-W-B-W-B` and leave White to move. | Empty board, PvP mode | `stonePlaceEvent` at `(3,3),(16,16),(3,16),(16,3),(10,10)` | `Sequence == BWBWB`, `nextSide == 1` (White) | `Sequence == BWBWB, nextSide == 1` | **Pass** | `stonePlaceEvent()`, `Game::placeStone()` |
| `TS-04` | Player Turn Switching | Invalid | Verify attempting to place on an occupied intersection does NOT advance player turn. | Black stone at `(10,10)`, White to move | `stonePlaceEvent(10, 10)` | `placed==false`, `nextSide` remains `1` (White), history size remains `2` | `placed==false, nextSide==1, historySize==2` | **Pass** | `stonePlaceEvent()`, `Game::placeStone()`, `Game::isValidMove()` |
| `TS-05` | Player Turn Switching | Invalid | Verify an out-of-bounds move does NOT switch the turn away from Black. | Empty board, Black to move | `stonePlaceEvent(0, 10)` | `placed==false`, `nextSide` remains `0` (Black), history size remains `1` | `placed==false, nextSide==0, historySize==1` | **Pass** | `stonePlaceEvent()`, `Game::isValidMove()` |
| `TS-06` | Player Turn Switching | Special | Verify `turnPassEvent()` switches turn from Black to White and logs pass move `{0,0}` without placing a stone. | Empty board, Black to move | `turnPassEvent()` | `nextSide==1` (White), `totalStones==0`, `lastPos==(0,0)` | `nextSide==1, totalStones==0, lastPos==(0,0)` | **Pass** | `turnPassEvent()`, `Game::passTurn()` |
| `TS-07` | Player Turn Switching | Special | Verify two consecutive passes alternate owners (`0` then `1`) and return active turn to Black. | Empty board, Black to move | `turnPassEvent(); turnPassEvent();` | `historySize==3` with pass owners `0` and `1`, `nextSide==0` (Black) | `historySize==3, owners=(0,1), nextSide==0` | **Pass** | `turnPassEvent()`, `Game::passTurn()` |
| `TS-08` | Player Turn Switching | Special | Verify `Game::turn` member stays synchronized with active turn (`!previous_moves.back().owner`) after `placeStone`. | Empty board (`Game::turn==0`, Black to move) | `stonePlaceEvent(10, 10)` then inspect `mainGame.turn` vs `!previous_moves.back().owner` | `mainGame.turn == 1` (White), matching `derivedTurn == 1` | `mainGame.turn == 0` while `derivedTurn (!previous_moves.back().owner) == 1` [DEFECT: `Game::placeStone`/`passTurn` never updates `Game::turn`] | **Fail** | `Game::placeStone()`, `Game::passTurn()`, `Game::turn` |

##### 7.2.3 Restarting / Resetting Game (8 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `RS-01` | Restarting / Resetting Game | Normal | Verify resetting via `mainGame = Game()` clears all mid-game stones and preserves border sentinels. | Mid-game board with 3 stones at `(10,10)`, `(10,11)`, `(1,1)` | `mainGame = Game();` | `totalStones == 0` and sentinel borders `== 127` | `totalStones == 0, borderOk == true` | **Pass** | `Game::Game()` |
| `RS-02` | Restarting / Resetting Game | Normal | Verify resetting while it is White's turn restores Black (`0`) as the starting player. | 1 Black stone played; White to move | `mainGame = Game();` | `nextSide == 0` (Black), `previous_moves.size() == 1` | `nextSide == 0, previous_moves.size() == 1` | **Pass** | `Game::Game()` |
| `RS-03` | Restarting / Resetting Game | Normal | Verify resetting clears both `previous_moves` (back to sentinel) and `future_moves` redo stack. | 3 moves played, 2 undone (`previous=2`, `future=2`) | `mainGame = Game();` | `previous_moves.size()==1`, `future_moves.size()==0` | `previous_moves.size()==1, future_moves.size()==0` | **Pass** | `Game::Game()` |
| `RS-04` | Restarting / Resetting Game | Special | Verify resetting after a capture completely clears DSU groups/liberties so new stones get fresh 4 liberties. | Board after capturing White stone at `(10,10)` | `mainGame = Game(); mainGame.placeStone({10,10}, 0);` | `placed==true`, `groupSize==1`, `liberties==4` | `placed==true, groupSize==1, liberties==4` | **Pass** | `Game::Game()`, `Game::recalculateDSU()`, `Game::placeStone()` |
| `RS-05` | Restarting / Resetting Game | Special | Verify resetting immediately after a Ko capture clears Ko restriction at the captured intersection. | Active Ko blocking White at `(10,10)` | `mainGame = Game(); mainGame.isValidMove({10,10}, 1);` | `blockedBefore==true`, `allowedAfter==true` | `blockedBefore==true, allowedAfter==true` | **Pass** | `Game::Game()`, `Game::isValidMove()` |
| `RS-06` | Restarting / Resetting Game | Boundary | Verify resetting an already-empty board is idempotent and preserves all initial invariants. | Fresh empty `Game` | `mainGame = Game();` | Board identical to initial state, history `size==1`, future empty | `boardsEqual==true, historySize==1` | **Pass** | `Game::Game()` |
| `RS-07` | Restarting / Resetting Game | Normal | Verify full-history `undoMove(10)` acts as a reversible reset restoring empty board while keeping redo stack. | 3 moves played including a corner capture at `(1,1)` | `mainGame.undoMove(10);` | `stones==0`, `previous_moves.size()==1`, `future_moves.size()==3` | `stones==0, previous_moves.size()==1, future_moves.size()==3` | **Pass** | `Game::undoMove()`, `Game::recalculateDSU()` |
| `RS-08` | Restarting / Resetting Game | Special | Verify resetting `mainGame` and calling `switchGamemodeEvent(1)/(2)` synchronizes MCTS and Minimax internal `gameSession`s. | MCTS game with Black stone at `(10,10)` | `mainGame = Game(); switchGamemodeEvent(1); switchGamemodeEvent(2);` | `mctsSynced==true` and `miniSynced==true` | `mctsSynced==true, miniSynced==true` | **Pass** | `Game::Game()`, `switchGamemodeEvent()`, `MCTSBOT::init()`, `MinimaxAI::init()` |

##### 7.2.4 Undo / Redo & Game State History (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `UR-01` | Undo / Redo & Game State History | Normal | Verify `undoMove(1)` removes last White stone, keeps Black stone, restores White's turn, and populates `future_moves`. | Black `(10,10)`, White `(10,11)`; Black to move | `mainGame.undoMove(1);` | `board[10][11]==0`, `board[10][10]==1`, `nextTurn==1` (White), `future_moves.size()==1` | `board[10][11]==0, board[10][10]==1, nextTurn==1, future==1` | **Pass** | `Game::undoMove()`, `Game::recalculateDSU()` |
| `UR-02` | Undo / Redo & Game State History | Normal | Verify `redoMove(1)` restores the undone White stone at `(10,11)`, restores Black's turn, and empties `future_moves`. | Black `(10,10)` on board, White `(10,11)` in `future_moves` | `mainGame.redoMove(1);` | `board[10][11]==2`, `nextTurn==0` (Black), `future_moves` empty | `board[10][11]==2, nextTurn==0, future==0` | **Pass** | `Game::redoMove()`, `Game::recalculateDSU()` |
| `UR-03` | Undo / Redo & Game State History | Special | Verify undoing a capturing move restores the captured corner stone and recalculates its exact DSU liberty (`1`). | Black captured White at `(1,1)` by playing `(2,1)` | `mainGame.undoMove(1);` | `board[1][1]==2` (restored), `board[2][1]==0`, White`(1,1)` liberties`==1` | `board[1][1]==2, board[2][1]==0, White(1,1) libs==1` | **Pass** | `Game::undoMove()`, `Game::recalculateDSU()` |
| `UR-04` | Undo / Redo & Game State History | Special | Verify redoing a capturing move re-removes White`(1,1)`, restores Black`(2,1)`, and recalculates liberties (`3`). | Capturing move `(2,1)` sitting in `future_moves` | `mainGame.redoMove(1);` | `board[1][1]==0`, `board[2][1]==1`, Black`(2,1)` liberties`==3` | `board[1][1]==0, board[2][1]==1, Black(2,1) libs==3` | **Pass** | `Game::redoMove()`, `Game::recalculateDSU()` |
| `UR-05` | Undo / Redo & Game State History | Normal | Verify placing a new stone after undo clears `future_moves` so old timeline cannot be redone. | Black `(4,4)`, White `(16,16)` undone into `future_moves` | `stonePlaceEvent(15, 15);` | `future_moves` cleared (`size==0`), `board[15][15]==2`, `board[16][16]==0` | `hadFuture==true, futureSize==0, board[15][15]==2` | **Pass** | `Game::placeStone()`, `Game::undoMove()` |
| `UR-06` | Undo / Redo & Game State History | Normal | Verify undo and redo of a pass move cleanly revert and restore turn without altering board stones. | Black `(10,10)`, then White passes | `undoMove(1)` then `redoMove(1)` | `turnAfterUndo==1` (White), `turnAfterRedo==0` (Black), only Black`(10,10)` on board | `turnAfterUndo==1, turnAfterRedo==0, B=1, W=0` | **Pass** | `Game::passTurn()`, `Game::undoMove()`, `Game::redoMove()` |
| `UR-07` | Undo / Redo & Game State History | Boundary | Verify requesting more undos than moves played stops cleanly at sentinel (`size==1`) without underflow. | 2 moves played on board | `mainGame.undoMove(10);` | `previous_moves.size()==1`, `future_moves.size()==2`, board empty | `previous_moves.size()==1, future_moves.size()==2, stones==0` | **Pass** | `Game::undoMove()` |
| `UR-08` | Undo / Redo & Game State History | Boundary | Verify `redoMove(5)` when `future_moves` is empty leaves board and history completely unchanged. | 1 Black stone at `(8,8)`, empty `future_moves` | `mainGame.redoMove(5);` | Board unchanged, `previous_moves.size()==2`, `future_moves` empty | `boardsEqual==true, previous_moves.size()==2` | **Pass** | `Game::redoMove()` |
| `UR-09` | Undo / Redo & Game State History | Boundary | Verify `previous_moves` deque caps at `UNDOSTSZ` (`500`) via `pop_front` when >500 moves are recorded. | Fresh `Game` | 520 alternating `passTurn()` calls | `previous_moves.size() == 500` (`UNDOSTSZ`) | `previous_moves.size() == 500` | **Pass** | `Game::passTurn()`, `UNDOSTSZ` |
| `UR-10` | Undo / Redo & Game State History | Special | Verify `undoEvent()` and `redoEvent()` in MCTS AI mode (`gamemode_flag==1`) step 2 plies and sync `mctsR`. | AI mode with Black `(10,10)` and White `(10,11)` | `undoEvent();` then `redoEvent();` | Undo removes both stones & syncs `mctsR`; redo restores both stones & syncs `mctsR` | `afterUndo==true, afterRedo==true` | **Pass** | `undoEvent()`, `redoEvent()`, `Game::undoMove()`, `Game::redoMove()`, `MCTSBOT::init()` |

---

#### Core Game Logic Features

##### 7.2.5 Stone Placement (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `SP-01` | Stone Placement | Normal | Place Black stone at center `(10,10)` on empty board. | Empty 19x19 board | `g.placeStone({10, 10}, 0)` | Returns `true`, `board[10][10]==1`, `liberties==4`, move recorded | `returned=true, board[10][10]=1, libs=4, lastMove=({10,10}, owner=0)` | **Pass** | `Game::placeStone()`, `Game::isValidMove()` |
| `SP-02` | Stone Placement | Normal | Place White stone at star point `(4,4)` on empty board. | Empty 19x19 board | `g.placeStone({4, 4}, 1)` | Returns `true`, `board[4][4]==2`, `liberties==4`, `owner==1` | `returned=true, board[4][4]=2, libs=4` | **Pass** | `Game::placeStone()` |
| `SP-03` | Stone Placement | Boundary | Place stones on all four extreme corners `(1,1)`, `(1,19)`, `(19,1)`, `(19,19)`. | Empty 19x19 board | `placeStone` at `(1,1)[B]`, `(1,19)[W]`, `(19,1)[B]`, `(19,19)[W]` | All 4 succeed, each with exactly 2 liberties | `placed=(1,1,1,1), libs=(2,2,2,2)` | **Pass** | `Game::placeStone()`, `Game::isValidMove()` |
| `SP-04` | Stone Placement | Boundary | Place stones on all four board edges `(1,10)`, `(19,10)`, `(10,1)`, `(10,19)`. | Empty 19x19 board | `placeStone` on all 4 edges | All 4 succeed, each with exactly 3 liberties | `placed=(1,1,1,1), libs=(3,3,3,3)` | **Pass** | `Game::placeStone()` |
| `SP-05` | Stone Placement | Invalid | Reject placing a Black stone on an intersection already occupied by Black. | Black stone at `(10,10)` | `g.placeStone({10, 10}, 0)` | Returns `false`, `board[10][10]` remains `1`, `historySize` remains `2` | `returned=false, board[10][10]=1, historySize=2` | **Pass** | `Game::placeStone()`, `Game::isValidMove()` |
| `SP-06` | Stone Placement | Invalid | Reject placing a White stone on an intersection occupied by Black. | Black stone at `(10,10)` | `g.placeStone({10, 10}, 1)` | Returns `false`, `board[10][10]` remains `1` (Black) | `returned=false, board[10][10]=1` | **Pass** | `Game::placeStone()`, `Game::isValidMove()` |
| `SP-07` | Stone Placement | Invalid | Reject placements on sentinel border coordinates `(0,5)` and `(20,10)` without corrupting sentinels. | Empty 19x19 board | `g.placeStone({0,5}, 0); g.placeStone({20,10}, 1);` | Both return `false`, sentinels remain `127` | `r1=false, r2=false, sentinels=(127,127)` | **Pass** | `Game::placeStone()`, `Game::isValidMove()` |
| `SP-08` | Stone Placement | Invalid | Reject negative `(-3,5)` and far out-of-bounds `(10,99)` coordinates safely without crash. | Empty 19x19 board | `g.placeStone({-3,5}, 0); g.placeStone({10,99}, 1);` | Both return `false`, `historySize==1` | `r1=false, r2=false, historySize=1` | **Pass** | `Game::placeStone()`, `Game::isValidMove()` |
| `SP-09` | Stone Placement | Special | Verify placing a friendly stone adjacent to an existing stone merges them into 1 group with 6 liberties. | Black stone at `(10,10)` (4 liberties) | `g.placeStone({10, 11}, 0)` | Same DSU root, `groupSize==2`, `liberties==6` | `sameRoot=true, groupSize=2, liberties=6` | **Pass** | `Game::placeStone()`, `Game::mergeDSU()` |
| `SP-10` | Stone Placement | Special | Verify `stonePlaceEvent` returns `false` when attempting an occupied-cell move in MCTS AI mode. | `gamemode_flag=1` (MCTS), Black stone at `(10,10)` | `stonePlaceEvent(10, 10)` [duplicate occupied cell] | Returns `false` and leaves board unchanged | `returned=true, boardUnchanged=true` [DEFECT: `moveWithMCTSRandom()` in `handler.cpp:28` unconditionally returns `1`] | **Fail** | `stonePlaceEvent()`, `moveWithMCTSRandom()`, `Game::placeStone()` |

##### 7.2.6 Move Validation (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `MV-01` | Move Validation | Normal | Verify empty interior cell `(10,10)` is valid for both Black and White. | Empty 19x19 board | `isValidMove({10,10}, 0)` and `isValidMove({10,10}, 1)` | Both return `true` | `isValid(Black)=true, isValid(White)=true` | **Pass** | `Game::isValidMove()` |
| `MV-02` | Move Validation | Boundary | Verify all 4 corners and sample edges return `true` when empty. | Empty 19x19 board | `isValidMove` at `(1,1),(1,19),(19,1),(19,19),(1,10),(19,10)` | All return `true` | `allValid=true` | **Pass** | `Game::isValidMove()` |
| `MV-03` | Move Validation | Invalid | Verify all four sentinel border edges `(0,1)`, `(20,19)`, `(1,0)`, `(19,20)` are rejected. | Empty 19x19 board | `isValidMove` on sentinel indices `0` and `20` | All 4 return `false` | `results=(0,0,0,0)` | **Pass** | `Game::isValidMove()` |
| `MV-04` | Move Validation | Invalid | Verify negative `(-1,-1)` and out-of-bounds `(100,100)` coordinates return `false`. | Empty 19x19 board | `isValidMove({-1,-1},0)`, `isValidMove({100,100},1)` | Both return `false` | `r1=0, r2=0` | **Pass** | `Game::isValidMove()` |
| `MV-05` | Move Validation | Invalid | Verify occupied intersection `(7,7)` returns `false` for both Black and White. | Black stone at `(7,7)` | `isValidMove({7,7}, 0)` and `isValidMove({7,7}, 1)` | Both return `false` | `rB=0, rW=0` | **Pass** | `Game::isValidMove()` |
| `MV-06` | Move Validation | Invalid | Verify single-stone suicide into 4 surrounding White stones with >=2 liberties returns `false`. | White stones at `(9,10),(11,10),(10,9),(10,11)` | `g.isValidMove({10,10}, 0)` | Returns `false` | `isValidMove({10,10}, Black) = false` | **Pass** | `Game::isValidMove()` |
| `MV-07` | Move Validation | Special | Verify playing into a 0-direct-liberty cell that connects to a friendly group with >=2 liberties is valid. | White at `(9,10),(11,10),(10,9)`; Black at `(10,11)` with 4 liberties | `g.isValidMove({10,10}, 0)` | Returns `true` (`oursidetotallib > 0`) | `returned=true` | **Pass** | `Game::isValidMove()` |
| `MV-08` | Move Validation | Special | Verify zero-direct-liberty point that captures an adjacent enemy stone in atari is validated as legal. | White`(10,11)` in atari at `(10,10)`; White also at `(9,10),(11,10),(10,9)` | `g.isValidMove({10,10}, 0)` | Returns `true` (`theirsideminlib == 1`) | `isValid=true, after place: board[10][10]=1, captured board[10][11]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `MV-09` | Move Validation | Invalid | Verify `isValidMove` rejects immediate single-stone Ko recapture. | Black just captured White at `(10,10)` by playing `(10,11)` | `g.isValidMove({10,10}, 1)` | Returns `false` | `returned=false` | **Pass** | `Game::isValidMove()` |
| `MV-10` | Move Validation | Special | Verify calling `isValidMove` on legal, suicidal, and out-of-bounds points never mutates board or history. | 4 White stones around `(10,10)` | Call `isValidMove` on `(10,10)`, `(5,5)`, `(0,0)` | Board and `previous_moves` identical before and after | `boardsEqual=true, historyEqual=true` | **Pass** | `Game::isValidMove()` |

##### 7.2.7 Connected Stone Detection (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `CS-01` | Connected Stone Detection | Normal | Verify an isolated stone is its own DSU root with `rootChilds` size `== 1`. | Empty board | `g.placeStone({10,10}, 0)` | `root==(10,10)`, `groupSize==1` | `root==(10,10), groupSize==1` | **Pass** | `Game::root()`, `Game::placeStone()` |
| `CS-02` | Connected Stone Detection | Normal | Verify horizontally adjacent same-color stones `(10,10)` and `(10,11)` merge into 1 group. | Empty board | `placeStone({10,10},0); placeStone({10,11},0);` | `root(10,10)==root(10,11)`, `groupSize==2` | `sameRoot=true, groupSize=2` | **Pass** | `Game::mergeDSU()`, `Game::root()` |
| `CS-03` | Connected Stone Detection | Normal | Verify vertically adjacent same-color stones `(10,10)` and `(11,10)` merge into 1 group. | Empty board | `placeStone({10,10},1); placeStone({11,10},1);` | `root(10,10)==root(11,10)`, `groupSize==2` | `sameRoot=true, groupSize=2` | **Pass** | `Game::mergeDSU()`, `Game::root()` |
| `CS-04` | Connected Stone Detection | Invalid | Verify diagonally adjacent same-color stones `(10,10)` and `(11,11)` remain separate groups (4-connectivity only). | Black stone at `(10,10)` | `g.placeStone({11,11}, 0)` | Distinct roots, each `groupSize==1` | `root(10,10)=(10,10)[sz=1], root(11,11)=(11,11)[sz=1]` | **Pass** | `Game::placeStone()`, `Game::root()` |
| `CS-05` | Connected Stone Detection | Invalid | Verify orthogonally adjacent Black `(10,10)` and White `(10,11)` stones do NOT merge. | Black stone at `(10,10)` | `g.placeStone({10,11}, 1)` | Distinct roots, size 1 each | `sameRoot=false, sizes=(1,1)` | **Pass** | `Game::placeStone()`, `Game::root()` |
| `CS-06` | Connected Stone Detection | Special | Verify placing a bridge stone at `(10,10)` unifies two separate 2-stone groups into one 5-stone group. | `Group1={(10,8),(10,9)}`, `Group2={(10,11),(10,12)}` | `g.placeStone({10,10}, 0)` | `separateBefore==true`, merged `groupSize==5`, single root | `separateBefore=true, mergedSize=5` | **Pass** | `Game::mergeDSU()`, `Game::root()` |
| `CS-07` | Connected Stone Detection | Special | Verify placing a center bridge at `(10,10)` simultaneously merges 4 orthogonal friendly groups into 1 group of size 5. | 4 isolated Black stones at `(9,10),(11,10),(10,9),(10,11)` | `g.placeStone({10,10}, 0)` | `allSameRoot==true`, `groupSize==5`, `liberties==8` | `allSameRoot=true, root=(10,10), groupSize=5, libs=8` | **Pass** | `Game::placeStone()`, `Game::mergeDSU()`, `Game::root()` |
| `CS-08` | Connected Stone Detection | Normal | Verify a 7-stone C-shaped White chain shares a single DSU root across all stones. | 6 connected White stones forming partial C-shape | `g.placeStone({7,5}, 1)` | `allMatchRoot==true`, `groupSize==7` | `allMatchRoot=true, root=(5,6), groupSize=7` | **Pass** | `Game::mergeDSU()`, `Game::root()` |
| `CS-09` | Connected Stone Detection | Boundary | Verify edge/corner-wrapping group `{(1,1),(1,2),(1,3),(1,4),(2,1)}` merges cleanly without touching sentinels. | Empty board | `placeStone` along corner/edge `(1,1)-(1,4)` and `(2,1)` | `allMatch==true`, `groupSize==5`, border sentinels intact | `allMatch=true, groupSize=5` | **Pass** | `Game::mergeDSU()`, `Game::root()` |
| `CS-10` | Connected Stone Detection | Special | Verify `recalculateDSU()` reconstructs identical group memberships and sizes for adjacent Black and White groups. | 3-stone Black group adjacent to 2-stone White group | `g.recalculateDSU()` | Black `size==3`, White `size==2`, same-color roots match, opposite roots differ | `B=(3->3), W=(2->2)` | **Pass** | `Game::recalculateDSU()`, `Game::mergeDSU()`, `Game::root()` |

##### 7.2.8 Liberty Counting (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `LC-01` | Liberty Counting | Normal | Verify a single interior stone `(10,10)` has exactly 4 liberties. | Empty board | `g.placeStone({10,10}, 0)` | `liberties == 4` | `liberties == 4` | **Pass** | `Game::placeStone()`, `go::Set2i::size()` |
| `LC-02` | Liberty Counting | Boundary | Verify a single edge stone `(1,10)` has exactly 3 liberties (sentinel excluded). | Empty board | `g.placeStone({1,10}, 0)` | `liberties == 3` | `liberties == 3` | **Pass** | `Game::placeStone()`, `go::Set2i::size()` |
| `LC-03` | Liberty Counting | Boundary | Verify a single corner stone `(1,1)` has exactly 2 liberties. | Empty board | `g.placeStone({1,1}, 0)` | `liberties == 2` | `liberties == 2` | **Pass** | `Game::placeStone()`, `go::Set2i::size()` |
| `LC-04` | Liberty Counting | Normal | Verify two adjacent interior stones `(10,10)-(10,11)` have exactly 6 liberties (not 8). | Black stone at `(10,10)` with 4 liberties | `g.placeStone({10,11}, 0)` | `liberties == 6` | `groupSize=2, liberties=6` | **Pass** | `Game::mergeDSU()`, `go::Set2i::mergeTo()` |
| `LC-05` | Liberty Counting | Special | Verify a 2x2 solid Black block has exactly 8 exterior liberties with no internal double-counting. | Empty board | `placeStone` at `(10,10),(10,11),(11,10),(11,11)` | `liberties == 8` | `liberties == 8` | **Pass** | `Game::mergeDSU()`, `go::Set2i::mergeTo()` |
| `LC-06` | Liberty Counting | Special | Verify a 5-stone U-shape touching `(10,10)` from 3 sides counts `(10,10)` exactly once via `Set2i` bitmask (10 total). | 4-stone L-shape `{(9,10),(9,11),(10,11),(11,11)}` | `g.placeStone({11,10}, 0)` | `uniqueLiberties == 10`, `contains(10,10) == true` | `groupSize=5, uniqueLiberties=10, contains(10,10)=true` | **Pass** | `go::Set2i::mergeTo()`, `go::Set2i::find()` |
| `LC-07` | Liberty Counting | Normal | Verify placing 3 adjacent opponent stones decrements liberties strictly `4 -> 3 -> 2 -> 1` (atari). | Single Black stone at `(10,10)` | White plays `(9,10)`, `(11,10)`, `(10,9)` | `liberties sequence == 4->3->2->1` | `liberties sequence == 4->3->2->1` | **Pass** | `Game::placeStone()`, `go::Set2i::erase()` |
| `LC-08` | Liberty Counting | Boundary | Verify corner stone `(1,1)` with 1 White neighbor `(1,2)` is immediately in atari with sole liberty `(2,1)`. | Black stone at `(1,1)` | `g.placeStone({1,2}, 1)` | `liberties==1`, sole liberty`==(2,1)` | `liberties==1, find(2,1)==true` | **Pass** | `Game::placeStone()`, `go::Set2i::erase()` |
| `LC-09` | Liberty Counting | Special | Verify `removeDSU` restores vacated cell `(10,10)` as a liberty to all adjacent Black groups after capture. | White`(10,10)` surrounded on 3 sides by Black `(9,10),(11,10),(10,9)` | `g.placeStone({10,11}, 0)` [captures `W(10,10)`] | `B(9,10)` libs `3->4`, `B(10,11)` libs`==4` | `B(9,10) libs: 3 -> 4; capturing B(10,11) libs: 4` | **Pass** | `Game::removeDSU()`, `go::Set2i::insert()` |
| `LC-10` | Liberty Counting | Boundary | Verify 5-stone edge chain `(1,1)-(1,5)` walled off at row 2 has exactly 1 liberty at `(1,6)`. | Black at `(1,1..5)`, White at `(2,1..5)` | Inspect `rootLiberties` of Black edge chain | `liberties==1`, sole liberty`==(1,6)` | `liberties==1, find(1,6)==true` | **Pass** | `Game::mergeDSU()`, `go::Set2i::size()` |

##### 7.2.9 Stone Capturing (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `SC-01` | Stone Capturing | Normal | Capture a single interior White stone at `(10,10)` by filling its 4th liberty `(10,11)`. | White`(10,10)` surrounded on 3 sides by Black | `g.placeStone({10,11}, 0)` | Returns `true`, `board[10][10]==0`, `removedCount==1` | `placed=true, board[10][10]=0, removedCount=1` | **Pass** | `Game::placeStone()`, `Game::removeDSU()` |
| `SC-02` | Stone Capturing | Boundary | Capture a single corner White stone `(1,1)` using only 2 surrounding Black stones. | White`(1,1)`, Black`(1,2)` | `g.placeStone({2,1}, 0)` | `board[1][1]==0`, `removedCount==1` | `board[1][1]=0, removedCount=1` | **Pass** | `Game::placeStone()`, `Game::removeDSU()` |
| `SC-03` | Stone Capturing | Boundary | Capture a single edge White stone `(1,10)` using 3 surrounding Black stones. | White`(1,10)`, Black`(1,9),(1,11)` | `g.placeStone({2,10}, 0)` | `board[1][10]==0`, `removedCount==1` | `board[1][10]=0, removedCount=1` | **Pass** | `Game::placeStone()`, `Game::removeDSU()` |
| `SC-04` | Stone Capturing | Special | Capture a connected 3-stone White chain `{(10,9),(10,10),(10,11)}` simultaneously on last liberty. | 3-stone White chain in atari at `(10,12)` | `g.placeStone({10,12}, 0)` | All 3 stones removed, `removedCount==3` | `cleared=true, removedCount=3` | **Pass** | `Game::placeStone()`, `Game::removeDSU()` |
| `SC-05` | Stone Capturing | Special | Capture an enclosed 2x2 White block (4 stones) simultaneously when its 8th perimeter point is filled. | 2x2 White block with 7 perimeter points occupied by Black | `g.placeStone({11,12}, 0)` | White stones remaining`==0`, `removedCount==4` | `whiteRemaining=0, removedCount=4` | **Pass** | `Game::placeStone()`, `Game::removeDSU()` |
| `SC-06` | Stone Capturing | Special | Single Black move at `(10,10)` simultaneously captures TWO separate White groups (1-stone + 2-stone = 3 stones). | `GroupA={W(10,9)}` and `GroupB={W(10,11),W(10,12)}` both in atari at `(10,10)` | `g.placeStone({10,10}, 0)` | `whiteRemaining==0`, `removedCount==3` | `placed=true, whiteRemaining=0, removedCount=3` | **Pass** | `Game::placeStone()`, `Game::removeDSU()` |
| `SC-07` | Stone Capturing | Special | Verify capturing inside a zero-direct-liberty eye succeeds and grants the capturing stone the vacated liberty. | White`(10,11)` in atari at `(10,10)`; `(10,10)` surrounded on all 4 sides by White | `g.placeStone({10,10}, 0)` | Returns `true`, `W(10,11)` removed, `B(10,10)` survives with 1 liberty at `(10,11)` | `placed=true, board[10][11]=0, B(10,10) libs=1` | **Pass** | `Game::isValidMove()`, `Game::placeStone()`, `Game::removeDSU()` |
| `SC-08` | Stone Capturing | Invalid | Verify putting an enemy stone into atari (1 remaining liberty) does NOT prematurely capture it. | White`(10,10)` with Black at `(9,10)` and `(11,10)` | `g.placeStone({10,9}, 0)` | `W(10,10)` stays on board (`2`), `removedCount==0`, `liberties==1` | `board[10][10]=2, removedCount=0, W(10,10) libs=1` | **Pass** | `Game::placeStone()` |
| `SC-09` | Stone Capturing | Special | Verify `removeDSU` resets `ancestor`/`rootChilds`/`rootLiberties` on vacated cells so they can be legally replayed. | 2-stone White group captured at `(10,10)-(10,11)` | Inspect DSU at `(10,10)`, then `g.placeStone({10,10}, 1)` | Vacated DSU clean, replay returns `true`, `board[10][10]==2` | `cleanDSU=true, replay=true, board[10][10]=2` | **Pass** | `Game::removeDSU()`, `Game::placeStone()` |
| `SC-10` | Stone Capturing | Special | Verify Snapback: Black plays `(10,11)` capturing 1 White stone, then White immediately recaptures 5 Black stones at `(10,10)`. | Snapback configuration around `(10,10)/(10,11)` | `g.placeStone({10,11}, 0); g.placeStone({10,10}, 1);` | `step1==true (rem==1)`, `step2==true (rem==5)` | `step1=true (rem=1), step2=true (rem=5)` | **Pass** | `Game::isValidMove()`, `Game::placeStone()`, `Game::removeDSU()` |

##### 7.2.10 Suicide Rule (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `SR-01` | Suicide Rule | Invalid | Reject single-stone center suicide into 4 surrounding opponent stones. | White at `(9,10),(11,10),(10,9),(10,11)` | `g.placeStone({10,10}, 0)` | Returns `false`, `board[10][10]` remains `0` | `placeStone({10,10}, Black)=false, board[10][10]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-02` | Suicide Rule | Boundary | Reject single-stone corner suicide at `(1,1)` surrounded by White at `(1,2)` and `(2,1)`. | White at `(1,2),(2,1)` | `g.placeStone({1,1}, 0)` | Returns `false`, `board[1][1]==0` | `returned=false, board[1][1]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-03` | Suicide Rule | Boundary | Reject single-stone edge suicide at `(1,10)` surrounded on 3 playable sides by White. | White at `(1,9),(1,11),(2,10)` | `g.placeStone({1,10}, 0)` | Returns `false`, `board[1][10]==0` | `returned=false, board[1][10]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-04` | Suicide Rule | Special | Reject multi-stone suicide where Black`(1,2)` connects to Black`(1,1)` leaving the 2-stone group with 0 liberties. | Black`(1,1)`; White`(2,1),(2,2),(1,3)` | `g.placeStone({1,2}, 0)` | Returns `false`, `board[1][2]==0`, `B(1,1)` unchanged | `placeStone({1,2}, Black)=false, board[1][2]=0, B(1,1) intact=true` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-05` | Suicide Rule | Special | Reject suicide move at `(10,10)` that merges two separate 1-liberty Black stones into a 0-liberty 3-stone group. | Black`(10,9)` and Black`(10,11)` each sharing sole liberty `(10,10)`, enclosed by White | `g.placeStone({10,10}, 0)` | Returns `false`, `board[10][10]==0` | `returned=false, board[10][10]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-06` | Suicide Rule | Normal | Allow apparent suicide at `(10,10)` because it captures adjacent White stone `(10,11)` in atari. | White`(10,11)` in atari at `(10,10)`, surrounded by White on other 3 sides | `g.placeStone({10,10}, 0)` | Returns `true`, `B(10,10)` placed, `W(10,11)` captured | `placeStone({10,10}, Black)=true, board[10][10]=1, captured board[10][11]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()`, `Game::removeDSU()` |
| `SR-07` | Suicide Rule | Boundary | Allow corner placement at `(1,1)` surrounded by White because it captures White`(1,2)` in atari. | White`(1,2)` in atari at `(1,1)`; White`(2,1)` alive | `g.placeStone({1,1}, 0)` | Returns `true`, `B(1,1)` placed, `W(1,2)` captured | `placed=true, board[1][2]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-08` | Suicide Rule | Normal | Allow zero-direct-liberty placement at `(10,10)` that merges into live friendly stone `(10,11)` (resulting in 3 libs). | White at `(9,10),(11,10),(10,9)`; Black at `(10,11)` | `g.placeStone({10,10}, 0)` | Returns `true`, merged group `liberties==3` | `placed=true, libs=3` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `SR-09` | Suicide Rule | Special | Allow move at `(10,10)` that rescues a 1-liberty friendly stone by connecting it to a 3-liberty friendly stone. | Black`(10,9)` in atari at `(10,10)`, Black`(10,11)` alive, White at `(9,10),(11,10)` | `g.placeStone({10,10}, 0)` | Returns `true`, 3-stone merged group has 3 liberties | `placed=true, size=3, libs=3` | **Pass** | `Game::isValidMove()`, `Game::placeStone()`, `Game::mergeDSU()` |
| `SR-10` | Suicide Rule | Invalid | Verify rejected suicide move does not mutate board, `previous_moves`, or surrounding enemy DSU liberties. | 4 White stones around `(10,10)` | `g.placeStone({10,10}, 0)` | Returns `false`, board/history/liberties unchanged | `placed=false, libs=(4->4), hist=(5->5)` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |

##### 7.2.11 Ko Rule (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `KO-01` | Ko Rule | Invalid | Reject immediate single-stone interior Ko recapture at `(10,10)` right after Black captures it at `(10,11)`. | Interior Ko shape; Black captures White`(10,10)` by playing `(10,11)` | `g.placeStone({10,10}, 1)` | Returns `false`, `board[10][10]==0`, `B(10,11)` remains | `capture=true, immediateRecapture=false, board[10][10]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `KO-02` | Ko Rule | Normal | Allow Ko recapture at `(10,10)` after intervening ko-threat move `(3,3)` and response `(3,4)`. | Active Ko at `(10,10)`, followed by `W(3,3)` and `B(3,4)` | `g.placeStone({10,10}, 1)` | Returns `true`, `W(10,10)` placed, `B(10,11)` captured | `recapture=true, board[10][10]=2, board[10][11]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()`, `Game::removeDSU()` |
| `KO-03` | Ko Rule | Special | Allow Ko recapture after intervening `passTurn` moves clear `previous_moves.back()` capture record. | Active Ko at `(10,10)`, followed by `passTurn(1)` and `passTurn(0)` | `g.placeStone({10,10}, 1)` | Returns `true`, `W(10,10)` captures `B(10,11)` | `recapture=true, board[10][11]=0` | **Pass** | `Game::passTurn()`, `Game::isValidMove()`, `Game::placeStone()` |
| `KO-04` | Ko Rule | Boundary | Reject immediate edge Ko recapture at `(1,10)` along top border row 1. | Edge Ko shape at `(1,9..12)`; Black captures `W(1,10)` at `(1,11)` | `g.placeStone({1,10}, 1)` | Returns `false`, `board[1][10]==0` | `capture=true, immediateRecapture=false` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `KO-05` | Ko Rule | Boundary | Reject immediate corner Ko recapture at `(1,1)` after Black captures `W(1,1)` by playing `(1,2)`. | Corner Ko: `B(2,1)`, `W(1,1),(2,2),(1,3)`; Black plays `(1,2)` | `g.placeStone({1,1}, 1)` | Returns `false`, `board[1][1]==0` | `capture=true, immediateRecapture=false, board[1][1]=0` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `KO-06` | Ko Rule | Special | Verify Snapback (immediate recapture of a >1 stone group after a 1-stone capture) is NOT falsely blocked as Ko. | Snapback position; Black captures `W(10,10)` forming 5-stone group | `g.placeStone({10,10}, 1)` | Returns `true` and captures 5 Black stones | `snapback=true, removed=5` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `KO-07` | Ko Rule | Special | Verify playing immediately into a cell vacated by a 2-stone capture is allowed (not falsely blocked as Ko). | Black just captured 2 White stones at `(10,10)-(10,11)` | `g.placeStone({10,10}, 1)` | Returns `true`, `board[10][10]==2` | `returned=true, board[10][10]=2` | **Pass** | `Game::isValidMove()`, `Game::placeStone()` |
| `KO-08` | Ko Rule | Special | Verify Ko restriction remains enforced after undoing and redoing the Ko-capturing move. | Black captures Ko at `(10,11)`, `undoMove(1)`, `redoMove(1)` | `g.placeStone({10,10}, 1)` | Returns `false` (Ko still enforced) | `immediateRecapture=false` | **Pass** | `Game::undoMove()`, `Game::redoMove()`, `Game::isValidMove()` |
| `KO-09` | Ko Rule | Special | Check whether active Ko restriction persists after `saveGame()` and `loadGame()`. | Active Ko at `(10,10)` saved to file and loaded into new `Game` | `loaded.isValidMove({10,10}, 1)` | Returns `false` (Ko preserved across Save/Load) | `blockedAfterLoad=false` [LIMITATION: `loadGame()` resets `previous_moves` to a single `defaultMove({0,0}, turn)`, dropping Ko history] | **Fail** | `Game::saveGame()`, `Game::loadGame()`, `Game::isValidMove()` |
| `KO-10` | Ko Rule | Special | Check whether Positional Superko blocks Move 6 of a Triple Ko cycle that recreates board state `S0`. | Triple Ko configuration `S0` (rows 5, 10, 15) | 6 alternating captures: `B(5,11), W(10,10), B(15,11), W(5,10), B(10,11), W(15,10)` | Move 6 rejected (returns `false`) to prevent infinite board cycle | `m1..m5=all true, m6=true, boardRepeatedS0=true` [LIMITATION: Engine checks simple 1-move Ko only, not Positional Superko] | **Fail** | `Game::isValidMove()`, `Game::placeStone()` |

---

#### Advanced Features

##### 7.2.12 End-game Scoring (10 Test Cases)

*Note: `roughScoring(Game &gameSession)` returns Chinese-style area score from White's perspective (`White area - Black area`): negative values favor Black, positive values favor White, and `0.0` indicates a tie.*

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `ES-01` | End-game Scoring | Normal | Verify `roughScoring()` on an empty 19x19 board returns `0.0`. | Empty 19x19 board | `roughScoring(g)` | `0.0` | `-0.000000` | **Pass** | `roughScoring()` |
| `ES-02` | End-game Scoring | Boundary | Verify a single Black stone on an empty board scores `-361.0` (Black 361 area, White 0; negative favors Black). | Single Black stone at `(10,10)` | `roughScoring(g)` | `-361.0` | `-361.000000` | **Pass** | `roughScoring()` |
| `ES-03` | End-game Scoring | Boundary | Verify a single White stone on an empty board scores `+361.0` (White 361 area, Black 0; positive favors White). | Single White stone at `(10,10)` | `roughScoring(g)` | `+361.0` | `361.000000` | **Pass** | `roughScoring()` |
| `ES-04` | End-game Scoring | Normal | Verify symmetric 1 Black + 1 White board treats remaining 359 connected empty cells as neutral (`0.0`). | Black at `(4,4)`, White at `(16,16)` | `roughScoring(g)` | `0.0` | `-0.000000` | **Pass** | `roughScoring()` |
| `ES-05` | End-game Scoring | Normal | Verify Black enclosing a 2x2 top-left corner (5 stones + 4 empty = 9) vs 1 White stone returns `-8.0`. | Black wall `(1,3)-(3,3)-(3,1)` enclosing 2x2 corner; White at `(19,19)` | `roughScoring(g)` | `-8.0` | `-8.000000` | **Pass** | `roughScoring()` |
| `ES-06` | End-game Scoring | Normal | Verify White enclosing a 3x3 bottom-right corner (7 stones + 9 empty = 16) vs 1 Black stone returns `+15.0`. | White wall enclosing 3x3 corner at `(17..19,17..19)`; Black at `(1,1)` | `roughScoring(g)` | `+15.0` | `15.000000` | **Pass** | `roughScoring()` |
| `ES-07` | End-game Scoring | Special | Verify full board partition (Black wall col 10 -> 190 pts, White wall col 11 -> 171 pts) scores `-19.0`. | Full Black wall on column 10, full White wall on column 11 | `roughScoring(g)` | `-19.0` | `-19.000000` | **Pass** | `roughScoring()` |
| `ES-08` | End-game Scoring | Special | Verify an enclosed 1-point eye at `(10,10)` inside 4 Black stones adds +1 to Black (5 vs 1 => `-4.0`). | Black diamond around `(10,10)`; White at `(1,1)` | `roughScoring(g)` | `-4.0` | `-4.000000` | **Pass** | `roughScoring()` |
| `ES-09` | End-game Scoring | Special | Verify `roughScoring()` restores all temporary flood-fill markers (`3 -> 0`) and leaves board unchanged. | Board with enclosed corner territory and neutral empty region | `roughScoring(g)` | `boardsEqual==true`, `lingeringMarker3==0` | `boardsEqual=true, lingering3=0` | **Pass** | `roughScoring()` |
| `ES-10` | End-game Scoring | Boundary | Verify completely full 19x19 checkerboard (181 Black, 180 White, 0 empty) returns `-1.0`. | All 361 intersections filled (181 Black, 180 White) | `roughScoring(g)` | `-1.0` | `-1.000000` | **Pass** | `roughScoring()` |

##### 7.2.13 AI Opponent (MCTS & Minimax) (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `AI-01` | AI Opponent (MCTS & Minimax) | Normal | Verify MCTS AI mode (`gamemode_flag==1`) initializes and generates a legal White stone via `AIMoveEvent()`. | Empty board, `switchGamemodeEvent(1)`, Black plays `(10,10)` | `AIMoveEvent()` [`MCTSBOT` with 250ms budget] | `moved==true`, valid White stone placed on board | `moved=true, aiPos=(5,5)` | **Pass** | `switchGamemodeEvent()`, `stonePlaceEvent()`, `AIMoveEvent()`, `MCTSBOT::ourTurn()` |
| `AI-02` | AI Opponent (MCTS & Minimax) | Normal | Verify Minimax AI mode (`gamemode_flag==2`) initializes and generates a legal White stone via `AIMoveEvent()`. | Empty board, `switchGamemodeEvent(2)`, Black plays `(10,10)` | `AIMoveEvent()` [`MinimaxAI`] | `moved==true`, valid White stone placed on board | `moved=true, aiPos=(9,9)` | **Pass** | `switchGamemodeEvent()`, `AIMoveEvent()`, `MinimaxAI::ourMove()` |
| `AI-03` | AI Opponent (MCTS & Minimax) | Invalid | Verify `AIMoveEvent()` returns `false` in PvP mode (`flag==0`) and when it is still Black's turn. | 1) PvP with White to move; 2) MCTS mode with Black to move | `AIMoveEvent()` in both states | `rPvP==false`, `rBlackTurn==false` | `rPvP=false, rBlackTurn=false` | **Pass** | `AIMoveEvent()` |
| `AI-04` | AI Opponent (MCTS & Minimax) | Invalid | Verify `moveWithScore()` returns `NaN` (`INVALID_SIM`) for occupied and out-of-bounds moves. | Black stone at `(10,10)` | `moveWithScore(g, {10,10}, 1)` and `moveWithScore(g, {0,0}, 1)` | Both return `NaN` | `isnan(occupied)=true, isnan(oob)=true` | **Pass** | `moveWithScore()` |
| `AI-05` | AI Opponent (MCTS & Minimax) | Special | Verify `moveWithScore()` gives positive bonus for capturing and clamps eye-filling penalty to `-1.0`. | 1) `B(10,10)` in atari; 2) White 4-stone diamond around own eye `(10,10)` | `moveWithScore` for capture vs eye-fill | `capScore > 0.0` and `eyeScore == -1.0` | `capScore=0.300000, eyeScore=-1.000000` | **Pass** | `moveWithScore()`, `normlizeScore()` |
| `AI-06` | AI Opponent (MCTS & Minimax) | Special | Verify `moveWithScore()` rewards escaping atari positively and penalizes self-atari negatively. | 1) `W(10,10)` in atari escaping at `(10,11)`; 2) `W(1,1)` self-atari next to `B(1,2)` | `moveWithScore(gEsc, {10,11}, 1)` vs `moveWithScore(gSelf, {1,1}, 1)` | `escScore > 0.0` and `selfScore < 0.0` | `escScore=0.400000, selfScore=-0.200000` | **Pass** | `moveWithScore()`, `normlizeScore()` |
| `AI-07` | AI Opponent (MCTS & Minimax) | Special | Verify `MCTSBOT(1, 150)` terminates cleanly near its thinking budget and returns a legal move. | Black stone at `(10,10)`; `MCTSBOT` with 150ms budget | `bot.ourTurn()` | Legal move returned within bounded time (`<2000ms`) | `move=(9,9), legal=true, elapsedMs=151` | **Pass** | `MCTSBOT::init()`, `MCTSBOT::ourTurn()`, `MoveNode::expandNode()`, `simulateRandomPlay()` |
| `AI-08` | AI Opponent (MCTS & Minimax) | Special | Verify `turnPassEvent()` in MCTS mode calls `opponentPass()` and allows `MCTSBOT` to respond legally. | Empty board, `gamemode_flag=1` (MCTS) | `turnPassEvent(); AIMoveEvent();` | `aiMoved==true` and valid move or pass returned | `aiMoved=true, mv=(10,15)` | **Pass** | `turnPassEvent()`, `MCTSBOT::opponentPass()`, `AIMoveEvent()` |
| `AI-09` | AI Opponent (MCTS & Minimax) | Boundary | Verify `MinimaxAI::ourMove()` safely returns `{0,0}` (PASS) on a completely full board with no legal moves. | Completely full 19x19 board, White (AI) to move | `minimaxAI.ourMove()` | Returns `{0, 0}` (PASS) | `returned=(0,0)` | **Pass** | `MinimaxAI::ourMove()`, `MinimaxAI::treeSearch()` |
| `AI-10` | AI Opponent (MCTS & Minimax) | Special | Verify `MinimaxAI::ourMove()` defends a 4-stone White group in atari at `(10,14)` under adversarial opponent reply. | 4-stone White chain `(10,10)-(10,13)` in atari with sole liberty `(10,14)`; Black just played `(10,9)` | `minimaxAI.ourMove()` | AI plays `(10,14)` to save the 4-stone group from immediate capture | `AI chose=(10,14), savedGroup=true, blackCanStillCapture4=false` | **Pass** | `MinimaxAI::ourMove()`, `MinimaxAI::treeSearch()` |

##### 7.2.14 Save and Load Game (10 Test Cases)

| Test Case ID | Feature Name | Category | Test Objective | Initial State | Test Input | Expected Result | Actual Result | Test Status | Related Function(s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `SL-01` | Save and Load Game | Normal | Verify saving and loading a mid-game board reproduces all 361 intersections identically. | 4 stones placed at `(4,4),(16,16),(10,10),(10,11)` | `g1.saveGame("test_sl01.txt", 0); g2.loadGame("test_sl01.txt", &flagOut);` | `saved==true`, `loaded==true`, `boardsEqual==true`, `flagOut==0` | `saved=true, loaded=true, boardsEqual=true, flagOut=0` | **Pass** | `Game::saveGame()`, `Game::loadGame()` |
| `SL-02` | Save and Load Game | Normal | Verify `gamemode_flag` values `0` (PvP), `1` (MCTS), and `2` (Minimax) round-trip accurately through save/load. | Empty board saved with flags `0`, `1`, and `2` | `saveGame(..., mode)` then `loadGame(..., &outFlag)` for `mode=0,1,2` | `0->0`, `1->1`, `2->2` | `0->0 1->1 2->2` | **Pass** | `Game::saveGame()`, `Game::loadGame()` |
| `SL-03` | Save and Load Game | Normal | Verify active player turn (White to move after 1 Black stone) is preserved across save/load. | 1 Black stone at `(10,10)`; White to move | `saveGame("test_sl03.txt")` then `loadGame("test_sl03.txt")` | `nextBefore==1` (White), `nextAfter==1` (White) | `nextBefore=1, nextAfter=1` | **Pass** | `Game::saveGame()`, `Game::loadGame()` |
| `SL-04` | Save and Load Game | Boundary | Regression test: verify all 4 corners and row 19 / col 19 stones survive save/load without truncation. | Stones at `(1,1),(1,19),(19,1),(19,19),(19,10),(10,19)` | `saveGame("test_sl04.txt")` then `loadGame("test_sl04.txt")` | All boundary cells including `(19,19)` preserved identically | `boardsEqual=true, (19,19)=2, (19,10)=1, (10,19)=2` | **Pass** | `Game::saveGame()`, `Game::loadGame()` |
| `SL-05` | Save and Load Game | Special | Verify `loadGame()` invokes `recalculateDSU()` so loaded atari group has 1 liberty and is immediately capturable. | Saved board with White`(10,10)` in atari at `(10,11)` | `g2.loadGame("test_sl05.txt"); g2.placeStone({10,11}, 0);` | `wLibsLoaded==1`, `capture==true`, `board[10][10]==0` | `wLibsLoaded=1, capture=true, board[10][10]=0` | **Pass** | `Game::loadGame()`, `Game::recalculateDSU()`, `Game::placeStone()` |
| `SL-06` | Save and Load Game | Normal | Verify handler `saveGame(string)`/`loadGame(string)` appends `.txt`, restores `mainGame`, `gamemode_flag=1`, and syncs `mctsR`. | MCTS mode with Black`(7,7)`; reset to PvP with Black`(2,2)` before loading | `saveGame("test_sl06_handler")` then `loadGame("test_sl06_handler")` | `saved==true`, `loaded==true`, `flag==1`, `board[7][7]==1`, `mctsR` synced | `saved=true, loaded=true, flag=1, board[7][7]=1, mctsSynced=true` | **Pass** | `saveGame(std::string&)`, `loadGame(std::string&)`, `MCTSBOT::init()` |
| `SL-07` | Save and Load Game | Invalid | Verify `loadGame()` on a non-existent filename returns `false` without altering current `mainGame`. | Black stone at `(5,5)` | `loadGame("does_not_exist_xyz_999")` | Returns `false`, board unchanged | `loaded=false, boardUnchanged=true` | **Pass** | `loadGame(std::string&)`, `Game::loadGame()` |
| `SL-08` | Save and Load Game | Invalid | Verify `saveGame()` targeting a non-existent subdirectory returns `false` cleanly without crashing. | Empty board | `g.saveGame("nonexistent_subdir/test.txt", 0)` | Returns `false` | `saved=false` | **Pass** | `Game::saveGame()` |
| `SL-09` | Save and Load Game | Invalid | Verify `loadGame()` rejects a 0-byte empty/corrupted save file by returning `false`. | 0-byte file `./saves/test_sl09_empty.txt` | `g.loadGame("test_sl09_empty.txt")` | Returns `false` (malformed file rejected) | `loaded=true` [DEFECT: `Game::loadGame()` never checks `fscanf` return values, returning `true` on empty/corrupted files] | **Fail** | `Game::loadGame()` |
| `SL-10` | Save and Load Game | Special | Verify handler `loadGame()` immediately synchronizes `minimaxAI.gameSession` when loading a `gamemode_flag==2` save. | Saved `gamemode_flag=2` board with Black`(6,6)`; `minimaxAI` currently holds Black`(15,15)` | `loadGame("test_sl10_minimax")` | `loaded==true`, `gamemode_flag==2`, `minimaxAI.gameSession` matches `mainGame` | `loaded=true, flag=2, miniSynced=false` [DEFECT: `handler.cpp:111-115` only calls `mctsR.init()` for mode 1, omitting `minimaxAI.init()` for mode 2] | **Fail** | `loadGame(std::string&)`, `MinimaxAI::init()` |

---

### 7.3 Test Evidence

This section provides verbatim executable program outputs captured in `docs/test_data/core_evidence.txt` for all **7 Core Game Logic features**, showing **3 representative test cases per feature** (21 board traces total) spanning Normal, Invalid, and Boundary/Special scenarios.

**Legend:** `B` = Black (`1`), `W` = White (`2`), `.` = Empty (`0`), `#` = Border Sentinel (`127`). Coordinates are 1-based `(x, y)` matching `currentBoard[x][y]` and `go::Cord2i{x, y}` (row `x`, column `y`).

#### 7.3.1 Stone Placement Evidence (`SP-01`, `SP-03`, `SP-05`)

```text
================================================================================
[Stone Placement] SP-01 (Normal): Place Black stone at center (10,10)
--------------------------------------------------------------------------------
Initial Setup: Empty 19x19 board
Test Input:    g.placeStone({10, 10}, 0) [Black]

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  .  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  B  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Engine Output: returned=true, board[10][10]=1, libs=4, lastMove=({10,10}, owner=0)
Expected:      returns true, board[10][10]==1, liberties==4
Actual:        returned=true, board[10][10]=1, libs=4, lastMove=({10,10}, owner=0)
Status:        PASS

================================================================================
[Stone Placement] SP-03 (Boundary): Corner stone placements (1,1), (1,19), (19,1), (19,19)
--------------------------------------------------------------------------------
Initial Setup: Empty 19x19 board
Test Input:    placeStone({1,1},0), placeStone({1,19},1), placeStone({19,1},0), placeStone({19,19},1)

Top-left corner x=1..3, y=1..3 (BEFORE):
      1  2  3
    ---------
 1 |  .  .  .
 2 |  .  .  .
 3 |  .  .  .

Top-left corner x=1..3, y=1..3 (AFTER):
      1  2  3
    ---------
 1 |  B  .  .
 2 |  .  .  .
 3 |  .  .  .
Bottom-right corner x=17..19, y=17..19 (AFTER):
     17 18 19
    ---------
17 |  .  .  .
18 |  .  .  .
19 |  .  .  W

Engine Output: placed=(1,1,1,1), libs=(2,2,2,2)
Expected:      All 4 succeed with 2 liberties each
Actual:        placed=(1,1,1,1), libs=(2,2,2,2)
Status:        PASS

================================================================================
[Stone Placement] SP-05 (Invalid): Attempt placement on occupied intersection (10,10)
--------------------------------------------------------------------------------
Initial Setup: Black stone already occupies (10,10)
Test Input:    g.placeStone({10, 10}, 0)

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  B  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  B  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Engine Output: returned=false, board[10][10]=1, historySize=2
Expected:      returns false, board unchanged
Actual:        returned=false, board[10][10]=1, historySize=2
Status:        PASS
```

#### 7.3.2 Move Validation Evidence (`MV-01`, `MV-06`, `MV-08`)

```text
================================================================================
[Move Validation] MV-01 (Normal): Validate empty interior intersection (10,10)
--------------------------------------------------------------------------------
Initial Setup: Empty 19x19 board
Test Input:    isValidMove({10,10}, 0) and isValidMove({10,10}, 1)

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  .  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER isValidMove - read-only):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  .  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Engine Output: isValid(Black)=true, isValid(White)=true
Expected:      both return true; board unmutated
Actual:        isValid(Black)=true, isValid(White)=true
Status:        PASS

================================================================================
[Move Validation] MV-06 (Invalid): Reject suicidal move into enemy-surrounded eye (10,10)
--------------------------------------------------------------------------------
Initial Setup: White stones at (9,10),(11,10),(10,9),(10,11); (10,10) empty
Test Input:    g.isValidMove({10,10}, 0) [Black]

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  W  .  .
10 |  .  W  .  W  .
11 |  .  .  W  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  W  .  .
10 |  .  W  .  W  .
11 |  .  .  W  .  .
12 |  .  .  .  .  .

Engine Output: isValidMove({10,10}, Black) = false
Expected:      returns false
Actual:        isValidMove({10,10}, Black) = false
Status:        PASS

================================================================================
[Move Validation] MV-08 (Special): Validate legal capturing move inside enemy-surrounded point
--------------------------------------------------------------------------------
Initial Setup: White(10,11) has 1 liberty at (10,10); (10,10) surrounded on all 4 sides by White
Test Input:    g.isValidMove({10,10}, 0) followed by g.placeStone({10,10}, 0)

Board region x=8..12, y=8..13 (BEFORE):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  W  B  .  .
10 |  .  W  .  W  B  .
11 |  .  .  W  B  .  .
12 |  .  .  .  .  .  .

Board region x=8..12, y=8..13 (AFTER placing validated move):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  W  B  .  .
10 |  .  W  B  .  B  .
11 |  .  .  W  B  .  .
12 |  .  .  .  .  .  .

Engine Output: isValid=true, after place: board[10][10]=1, captured board[10][11]=0
Expected:      isValid==true; W(10,11) captured, B(10,10) placed
Actual:        isValid=true, after place: board[10][10]=1, captured board[10][11]=0
Status:        PASS
```

#### 7.3.3 Connected Stone Detection Evidence (`CS-04`, `CS-07`, `CS-08`)

```text
================================================================================
[Connected Stone Detection] CS-04 (Invalid): Diagonal same-color stones do NOT connect
--------------------------------------------------------------------------------
Initial Setup: Black stone at (10,10)
Test Input:    g.placeStone({11,11}, 0)

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  B  .  .
11 |  .  .  .  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  .  .  .
10 |  .  .  B  .  .
11 |  .  .  .  B  .
12 |  .  .  .  .  .

Engine Output: root(10,10)=(10,10)[sz=1], root(11,11)=(11,11)[sz=1]
Expected:      distinct roots, size 1 each
Actual:        root(10,10)=(10,10)[sz=1], root(11,11)=(11,11)[sz=1]
Status:        PASS

================================================================================
[Connected Stone Detection] CS-07 (Special): Cross-bridge merges 4 separate friendly groups into 1
--------------------------------------------------------------------------------
Initial Setup: 4 isolated Black stones at N/S/E/W of (10,10)
Test Input:    g.placeStone({10,10}, 0)

Board region x=8..12, y=8..12 (BEFORE - 4 separate groups):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  .  B  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER - 1 unified 5-stone cross):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  B  B  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Engine Output: allSameRoot=true, root=(10,10), groupSize=5, libs=8
Expected:      allSameRoot==true, groupSize==5, libs==8
Actual:        allSameRoot=true, root=(10,10), groupSize=5, libs=8
Status:        PASS

================================================================================
[Connected Stone Detection] CS-08 (Normal): 7-stone C-shaped connected group detection
--------------------------------------------------------------------------------
Initial Setup: 6 connected White stones (5,5)-(5,6)-(5,7)-(6,7)-(7,7)-(7,6)
Test Input:    g.placeStone({7,5}, 1)

Board region x=4..8, y=4..8 (BEFORE 7th stone):
      4  5  6  7  8
    ---------------
 4 |  .  .  .  .  .
 5 |  .  W  W  W  .
 6 |  .  .  .  W  .
 7 |  .  .  W  W  .
 8 |  .  .  .  .  .

Board region x=4..8, y=4..8 (AFTER 7th stone at (7,5)):
      4  5  6  7  8
    ---------------
 4 |  .  .  .  .  .
 5 |  .  W  W  W  .
 6 |  .  .  .  W  .
 7 |  .  W  W  W  .
 8 |  .  .  .  .  .

Engine Output: allMatchRoot=true, root=(5,6), groupSize=7
Expected:      allMatchRoot==true, groupSize==7
Actual:        allMatchRoot=true, root=(5,6), groupSize=7
Status:        PASS
```

#### 7.3.4 Liberty Counting Evidence (`LC-04`, `LC-06`, `LC-09`)

```text
================================================================================
[Liberty Counting] LC-04 (Normal): Two connected stones liberty merging (4 -> 6)
--------------------------------------------------------------------------------
Initial Setup: Single Black stone at (10,10) with 4 liberties
Test Input:    g.placeStone({10,11}, 0)

Board region x=8..12, y=8..13 (BEFORE - 4 liberties):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  .  .  .  .
10 |  .  .  B  .  .  .
11 |  .  .  .  .  .  .
12 |  .  .  .  .  .  .

Board region x=8..12, y=8..13 (AFTER - 6 liberties):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  .  .  .  .
10 |  .  .  B  B  .  .
11 |  .  .  .  .  .  .
12 |  .  .  .  .  .  .

Engine Output: groupSize=2, liberties=6
Expected:      groupSize==2, liberties==6
Actual:        groupSize=2, liberties=6
Status:        PASS

================================================================================
[Liberty Counting] LC-06 (Special): Shared liberty deduplication in U-shape via Set2i bitmask
--------------------------------------------------------------------------------
Initial Setup: 4-stone L-shape {(9,10),(9,11),(10,11),(11,11)}
Test Input:    g.placeStone({11,10}, 0) creating 3-sided shared liberty at (10,10)

Board region x=8..12, y=8..13 (BEFORE closing U-shape):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  B  B  .  .
10 |  .  .  .  B  .  .
11 |  .  .  .  B  .  .
12 |  .  .  .  .  .  .

Board region x=8..12, y=8..13 (AFTER - (10,10) touched by 3 stones):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  B  B  .  .
10 |  .  .  .  B  .  .
11 |  .  .  B  B  .  .
12 |  .  .  .  .  .  .

Engine Output: groupSize=5, uniqueLiberties=10, contains(10,10)=true
Expected:      uniqueLiberties==10 (no double count of (10,10))
Actual:        groupSize=5, uniqueLiberties=10, contains(10,10)=true
Status:        PASS

================================================================================
[Liberty Counting] LC-09 (Special): Liberty restoration after capturing an enemy stone
--------------------------------------------------------------------------------
Initial Setup: White(10,10) in atari; Black at (9,10),(11,10),(10,9) each with 3 libs
Test Input:    g.placeStone({10,11}, 0)

Board region x=8..12, y=8..12 (BEFORE capture - B(9,10) has 3 libs):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  W  .  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER capture - B(9,10) regains (10,10) -> 4 libs):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  .  B  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Engine Output: B(9,10) libs: 3 -> 4; capturing B(10,11) libs: 4
Expected:      B(9,10) libs 3->4, B(10,11) libs==4
Actual:        B(9,10) libs: 3 -> 4; capturing B(10,11) libs: 4
Status:        PASS
```

#### 7.3.5 Stone Capturing Evidence (`SC-01`, `SC-06`, `SC-08`)

```text
================================================================================
[Stone Capturing] SC-01 (Normal): Single interior stone capture at (10,10)
--------------------------------------------------------------------------------
Initial Setup: White(10,10) surrounded by Black at (9,10),(11,10),(10,9)
Test Input:    g.placeStone({10,11}, 0)

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  W  .  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  .  B  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Engine Output: placed=true, board[10][10]=0, removedCount=1
Expected:      board[10][10]==0, removedCount==1
Actual:        placed=true, board[10][10]=0, removedCount=1
Status:        PASS

================================================================================
[Stone Capturing] SC-06 (Special): Simultaneous multi-group capture (2 groups, 3 stones)
--------------------------------------------------------------------------------
Initial Setup: Two separate White groups {(10,9)} and {(10,11),(10,12)} share sole liberty (10,10)
Test Input:    g.placeStone({10,10}, 0)

Board region x=8..12, y=7..14 (BEFORE - 2 separate W groups share last lib (10,10)):
      7  8  9 10 11 12 13 14
    ------------------------
 8 |  .  .  .  .  .  .  .  .
 9 |  .  .  B  .  B  B  .  .
10 |  .  B  W  .  W  W  B  .
11 |  .  .  B  .  B  B  .  .
12 |  .  .  .  .  .  .  .  .

Board region x=8..12, y=7..14 (AFTER - both groups captured):
      7  8  9 10 11 12 13 14
    ------------------------
 8 |  .  .  .  .  .  .  .  .
 9 |  .  .  B  .  B  B  .  .
10 |  .  B  .  B  .  .  B  .
11 |  .  .  B  .  B  B  .  .
12 |  .  .  .  .  .  .  .  .

Engine Output: placed=true, whiteRemaining=0, removedCount=3
Expected:      whiteRemaining==0, removedCount==3
Actual:        placed=true, whiteRemaining=0, removedCount=3
Status:        PASS

================================================================================
[Stone Capturing] SC-08 (Invalid): Atari (1 remaining liberty) does NOT capture prematurely
--------------------------------------------------------------------------------
Initial Setup: White(10,10) with Black at (9,10),(11,10) (2 liberties)
Test Input:    g.placeStone({10,9}, 0)

Board region x=8..12, y=8..12 (BEFORE - W(10,10) has 2 libs):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  .  W  .  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER - W(10,10) in atari, survives):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  B  .  .
10 |  .  B  W  .  .
11 |  .  .  B  .  .
12 |  .  .  .  .  .

Engine Output: board[10][10]=2, removedCount=0, W(10,10) libs=1
Expected:      W(10,10) survives with 1 liberty, removedCount==0
Actual:        board[10][10]=2, removedCount=0, W(10,10) libs=1
Status:        PASS
```

#### 7.3.6 Suicide Rule Evidence (`SR-01`, `SR-04`, `SR-06`)

```text
================================================================================
[Suicide Rule] SR-01 (Invalid): Reject single-stone center suicide at (10,10)
--------------------------------------------------------------------------------
Initial Setup: White at (9,10),(11,10),(10,9),(10,11)
Test Input:    g.placeStone({10,10}, 0)

Board region x=8..12, y=8..12 (BEFORE):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  W  .  .
10 |  .  W  .  W  .
11 |  .  .  W  .  .
12 |  .  .  .  .  .

Board region x=8..12, y=8..12 (AFTER - rejected):
      8  9 10 11 12
    ---------------
 8 |  .  .  .  .  .
 9 |  .  .  W  .  .
10 |  .  W  .  W  .
11 |  .  .  W  .  .
12 |  .  .  .  .  .

Engine Output: placeStone({10,10}, Black)=false, board[10][10]=0
Expected:      returns false, board[10][10]==0
Actual:        placeStone({10,10}, Black)=false, board[10][10]=0
Status:        PASS

================================================================================
[Suicide Rule] SR-04 (Special): Reject multi-stone corner group suicide at (1,2)
--------------------------------------------------------------------------------
Initial Setup: Black(1,1) with sole liberty (1,2); White at (2,1),(2,2),(1,3)
Test Input:    g.placeStone({1,2}, 0)

Corner x=1..3, y=1..4 (BEFORE - B(1,1) has sole lib (1,2)):
      1  2  3  4
    ------------
 1 |  B  .  W  .
 2 |  W  W  .  .
 3 |  .  .  .  .

Corner x=1..3, y=1..4 (AFTER - multi-stone suicide rejected):
      1  2  3  4
    ------------
 1 |  B  .  W  .
 2 |  W  W  .  .
 3 |  .  .  .  .

Engine Output: placeStone({1,2}, Black)=false, board[1][2]=0, B(1,1) intact=true
Expected:      returns false, board unchanged
Actual:        placeStone({1,2}, Black)=false, board[1][2]=0, B(1,1) intact=true
Status:        PASS

================================================================================
[Suicide Rule] SR-06 (Normal): Apparent suicide allowed when capturing an enemy stone
--------------------------------------------------------------------------------
Initial Setup: White(10,11) in atari at (10,10); (10,10) surrounded on all 4 sides by White
Test Input:    g.placeStone({10,10}, 0)

Board region x=8..12, y=8..13 (BEFORE - apparent suicide at (10,10)):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  W  B  .  .
10 |  .  W  .  W  B  .
11 |  .  .  W  B  .  .
12 |  .  .  .  .  .  .

Board region x=8..12, y=8..13 (AFTER - legal capture of W(10,11)):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  W  B  .  .
10 |  .  W  B  .  B  .
11 |  .  .  W  B  .  .
12 |  .  .  .  .  .  .

Engine Output: placeStone({10,10}, Black)=true, board[10][10]=1, captured board[10][11]=0
Expected:      returns true, W(10,11) captured
Actual:        placeStone({10,10}, Black)=true, board[10][10]=1, captured board[10][11]=0
Status:        PASS
```

#### 7.3.7 Ko Rule Evidence (`KO-01`, `KO-02`, `KO-05`)

```text
================================================================================
[Ko Rule] KO-01 (Invalid): Classic interior single-stone Ko recapture blocked
--------------------------------------------------------------------------------
Initial Setup: Black just captured White(10,10) with move (10,11)
Test Input:    g.placeStone({10,10}, 1) [White immediate recapture]

Board region x=8..12, y=8..13 (BEFORE - Black just captured W(10,10) at (10,11)):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  B  W  .  .
10 |  .  B  .  B  W  .
11 |  .  .  B  W  .  .
12 |  .  .  .  .  .  .

Board region x=8..12, y=8..13 (AFTER - White recapture at (10,10) REJECTED):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  B  W  .  .
10 |  .  B  .  B  W  .
11 |  .  .  B  W  .  .
12 |  .  .  .  .  .  .

Engine Output: capture=true, immediateRecapture=false, board[10][10]=0
Expected:      returns false (Ko violation), board unchanged
Actual:        capture=true, immediateRecapture=false, board[10][10]=0
Status:        PASS

================================================================================
[Ko Rule] KO-02 (Normal): Ko recapture allowed after intervening ko-threat sequence
--------------------------------------------------------------------------------
Initial Setup: Ko at (10,10) followed by intervening moves W(3,3) and B(3,4)
Test Input:    g.placeStone({10,10}, 1)

Board region x=8..12, y=8..13 (BEFORE - after ko threat (3,3) & response (3,4)):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  B  W  .  .
10 |  .  B  .  B  W  .
11 |  .  .  B  W  .  .
12 |  .  .  .  .  .  .

Board region x=8..12, y=8..13 (AFTER - White legally recaptures B(10,11)):
      8  9 10 11 12 13
    ------------------
 8 |  .  .  .  .  .  .
 9 |  .  .  B  W  .  .
10 |  .  B  W  .  W  .
11 |  .  .  B  W  .  .
12 |  .  .  .  .  .  .

Engine Output: recapture=true, board[10][10]=2, board[10][11]=0
Expected:      returns true, W(10,10) placed, B(10,11) captured
Actual:        recapture=true, board[10][10]=2, board[10][11]=0
Status:        PASS

================================================================================
[Ko Rule] KO-05 (Boundary): Corner Ko recapture blocked at (1,1)
--------------------------------------------------------------------------------
Initial Setup: Black just captured White(1,1) by playing (1,2)
Test Input:    g.placeStone({1,1}, 1)

Corner x=1..3, y=1..4 (BEFORE - Black captured W(1,1) at (1,2)):
      1  2  3  4
    ------------
 1 |  .  B  W  .
 2 |  B  W  .  .
 3 |  .  .  .  .

Corner x=1..3, y=1..4 (AFTER - White recapture at (1,1) REJECTED):
      1  2  3  4
    ------------
 1 |  .  B  W  .
 2 |  B  W  .  .
 3 |  .  .  .  .

Engine Output: capture=true, immediateRecapture=false, board[1][1]=0
Expected:      returns false (corner Ko), board unchanged
Actual:        capture=true, immediateRecapture=false, board[1][1]=0
Status:        PASS
```

#### 7.3.8 GUI / Visual Verification Checklist (For Final PDF Export)

While the console traces above provide exact deterministic proof of every engine invariant, the team may optionally insert SFML runtime screenshots in the exported PDF to illustrate the graphical interface (`ui/game_window.cpp`):
1. **Board Startup & Ghost Hover:** Launch `NoGoNoLife.exe`, close the initial `ConfigurationPopupWindow`, and hover over `(10,10)` to verify the translucent hover stone and `"Black turn"` indicator.
2. **Capture & Undo/Redo in GUI:** Surround an enemy stone on the 19x19 board, capture it, then click `UNDO` and `REDO` on `GameMenu` to confirm visual stone restoration.
3. **AI Opponent Selection:** Switch `gamemodeSelector` from `"Player vs Player"` to `"MCTS RandomSim"` and `"Minimax AI"` and verify White replies automatically after Black places a stone.
4. **Save/Load & Customization Modals:** Open `SAVE`, `LOAD`, and `[*]` (Configuration) popups to verify filename text entry, scrollable save list, stone/background texture swapping, and audio sliders.

---

### 7.4 Bug Analysis

This section documents **6 real bugs** grounded in the project's actual git history (`docs/test_data/git_bug_evidence.txt`) and automated test execution (`docs/test_data/test_results.txt`). Bugs 1–4 are **historical development bugs that were fixed in git**; Bugs 5–6 are **live defects discovered in HEAD (`c05ffaf`)** by `tests/go_test_suite.cpp` and remain unresolved in the current release.

---

#### Bug 1 [Historical — Fixed in `9fb0f86`]: Territory Scoring Always Returning 0 in `roughScoring()`

##### 1. Problem Description
During initial Monte Carlo rollout development (commit `aecc677`: *"monte calos simulation done, no tree yet, scoring still 0 idk why"*), empty intersections enclosed by a single player were never counted as territory. As a result, `roughScoring()` undercounted territory and produced incorrect/zero evaluations, leaving the AI blind to territorial advantage.

##### 2. Steps to Reproduce
1. Check out commit `aecc677b37b2b190cabddd68049c3dd7f255d3ca`.
2. Construct a board where Black encloses an empty corner or a 1-point eye (e.g., 4 Black stones around `(10,10)`) and place 4 White stones elsewhere without enclosed territory.
3. Call `roughScoring(game)`.
4. Observe that the score evaluates to `0` instead of awarding `+1` for Black's enclosed empty intersection.

##### 3. Related Function
- `double roughScoring(Game &game)` in `engine/AI.cpp` (later refactored and moved to `engine/MCTSRandomAI.cpp`).

##### 4. Cause
Two simultaneous coding defects occurred inside `roughScoring()`:
1. The single assignment operator `=` was written instead of equality `==` in `else if (game.current[i][j] = 0)`. In C++, assigning `0` evaluates to `false`, so the entire empty-cell territory branch **never executed**.
2. Inside the 4-neighbor loop, the code checked `game.current[i][j]` (the empty cell itself, always `0`) instead of `game.current[adjx][adjy]`, so neighbor counters `b` and `w` remained `0` even if the branch were entered.

##### 5. Solution
Fix the conditional operator from `=` to `==` and inspect the neighbor coordinates `(adjx, adjy)` instead of `(i, j)` (and later upgrade to full iterative stack flood-fill in commit `fa7b7ab` to handle multi-cell enclosed regions).

**BEFORE (`engine/AI.cpp`, commit `aecc677`):**
```cpp
// point for black (0);
double roughScoring(Game &game) {
    double score = 0;
    for (int i = 1; i <= BOARDSIZE; i++) {
        for (int j = 1; j <= BOARDSIZE; j++) {
            if (game.current[i][j] == 1) score += 1;
            else if (game.current[i][j] == 2) {
                score -= 1;
            } else if (game.current[i][j] = 0) {
                int b = 0, w = 0;
                for (int _ = 0; _ < 4; _++) {
                    int adjx = i + ADJCORD_X[_];
                    int adjy = j + ADJCORD_Y[_];

                    if (game.current[i][j] == 0 || game.current[i][j] == 127) continue;
                    if (game.current[i][j] == 1) b++;
                    else if (game.current[i][j] == 2) w++;
                }
                if (b > 0 && w == 0) score += 1;
                else if (b == 0 && w > 0) score -= 1;
            }
        }
    }
    return score;
}
```

**AFTER (`engine/AI.cpp`, commit `9fb0f86`, later extended to iterative flood-fill in `engine/MCTSRandomAI.cpp` at `fa7b7ab`):**
```cpp
// point for not black (0);
double roughScoring(Game &game) {
    double score = 0;
    for (int i = 1; i <= BOARDSIZE; i++) {
        for (int j = 1; j <= BOARDSIZE; j++) {
            if (game.current[i][j] == 1) {
                score += 1;
            } else if (game.current[i][j] == 2) {
                score -= 1;
            } else if (game.current[i][j] == 0) {
                int b = 0, w = 0;
                for (int _ = 0; _ < 4; _++) {
                    int adjx = i + ADJCORD_X[_];
                    int adjy = j + ADJCORD_Y[_];

                    if (game.current[adjx][adjy] == 0 || game.current[adjx][adjy] == 127) continue;
                    if (game.current[adjx][adjy] == 1) b++;
                    else if (game.current[adjx][adjy] == 2) w++;
                }
                if (b > 0 && w == 0) score += 1;
                else if (b == 0 && w > 0) score -= 1;
            }
        }
    }
    return -score;
}
```

##### 6. Verification
Verified in `tests/go_test_suite.cpp` by all 10 End-game Scoring tests (`ES-01` through `ES-10`, **10/10 Pass**), specifically:
- `ES-05`: Black enclosing a 2x2 corner scores `-8.0` (5 stones + 4 empty vs. 1 White stone).
- `ES-06`: White enclosing a 3x3 corner scores `+15.0` (7 stones + 9 empty vs. 1 Black stone).
- `ES-07`: Full vertical partition scores `-19.0` (190 Black vs. 171 White).
- `ES-08`: Single enclosed eye at `(10,10)` adds `+1` to Black (`-4.0`).

---

#### Bug 2 [Historical — Fixed in `9fb0f86`]: Save/Load Off-By-One Loop Truncating Row 19 and Column 19

##### 1. Problem Description
When saving and reloading a 19x19 game in commit `8e395a3` (*"added load and saving game"*), all stones placed on row `19` or column `19` (including corner `(19,19)` and edges `(19,10)` / `(10,19)`) were silently omitted from the saved file and disappeared upon reload.

##### 2. Steps to Reproduce
1. Check out commit `8e395a353d64ad7c0ffc43e7cfc6f791330d35d6`.
2. Place stones on `(19,19)`, `(19,10)`, and `(10,19)`.
3. Call `saveGame("boundary.txt")` and inspect the file: only 18 rows of 18 integers are written.
4. Reload the file with `loadGame("boundary.txt")`: row `19` and column `19` are empty (`0`).

##### 3. Related Function
- `saveGame(char *file_name)` and `loadGame(char *file_name)` in `engine/engine.cpp` (now `Game::saveGame` and `Game::loadGame`).

##### 4. Cause
Because playable intersections are 1-indexed (`1..19` with `BOARDSIZE = 19`), the loop bounds `i < BOARDSIZE` and `j < BOARDSIZE` only iterated from `1` to `18` inclusive, missing the final row and column (`19`).

##### 5. Solution
Change the upper loop bounds in both serialization and deserialization loops from `BOARDSIZE` to `BOARDSIZE + 1`.

**BEFORE (`engine/engine.cpp`, commit `8e395a3`):**
```cpp
for (int i = 1; i < BOARDSIZE; i++) {
    for (int j = 1; j < BOARDSIZE; j++) {
        fprintf(save_file, "%d ", game.current[i][j]);
    }
    fprintf(save_file, "\n");
}
```

**AFTER (`engine/engine.cpp`, commit `9fb0f86` and HEAD `c05ffaf`):**
```cpp
for (int i = 1; i < BOARDSIZE + 1; i++) {
    for (int j = 1; j < BOARDSIZE + 1; j++) {
        fprintf(save_file, "%d ", currentBoard[i][j]);
    }
    fprintf(save_file, "\n");
}
```

##### 6. Verification
Confirmed by regression test `SL-04` (**Pass**): saving and loading stones at `(1,1)`, `(1,19)`, `(19,1)`, `(19,19)`, `(19,10)`, and `(10,19)` preserves all 361 intersections identically (`boardsEqual=true, (19,19)=2, (19,10)=1, (10,19)=2`).

---

#### Bug 3 [Historical — Fixed in `5481eb1`]: Memory Corruption in `Game::loadGame()` via `fscanf("%d")` into `int8_t` Board

##### 1. Problem Description
After the engine redesign in commit `fa7b7ab`, loading a saved game corrupted adjacent intersections and border sentinel values in memory, producing missing stones and invalid DSU structures after `loadGame()`.

##### 2. Steps to Reproduce
1. Check out commit `fa7b7ab9109c28909555ec763a271ffa3657d342`.
2. Save a board containing stones across interior and right-edge intersections.
3. Call `Game::loadGame()` on the saved file.
4. Observe that writing a 4-byte integer for cell `(i, j)` overwrites the following 3 bytes (`currentBoard[i][j+1..j+3]` and, at `j == 19`, overwrites sentinel `currentBoard[i][20] = 127` with `0`).

##### 3. Related Function
- `struct Game` (`engine/engine.hpp`) and `bool Game::loadGame(char *file_name, int *gamemode_flag)` (`engine/engine.cpp`).

##### 4. Cause
`Game::currentBoard` was declared as `int8_t currentBoard[BOARDSIZE + 2][BOARDSIZE + 2]` (1 byte per element), whereas `Game::loadGame()` passed `&currentBoard[i][j]` directly to `fscanf(save_file, "%d ", ...)`. The `%d` specifier writes a 4-byte `int`, causing a 3-byte out-of-type buffer overwrite on every cell read.

##### 5. Solution
Widen `currentBoard` from `int8_t` to `int` in `engine/engine.hpp` so the element size matches `%d` cleanly.

**BEFORE (`engine/engine.hpp`, commit `fa7b7ab`):**
```cpp
struct Game {
    int8_t currentBoard[BOARDSIZE + 2][BOARDSIZE + 2];
```
paired with `engine/engine.cpp`:
```cpp
    for (int i = 1; i < BOARDSIZE + 1; i++) {
        for (int j = 1; j < BOARDSIZE + 1; j++) {
            fscanf(save_file, "%d ", &currentBoard[i][j]);
        }
    }
```

**AFTER (`engine/engine.hpp`, commit `5481eb1`):**
```cpp
struct Game {
    int currentBoard[BOARDSIZE + 2][BOARDSIZE + 2];
```
*(Static code-inspection note: `fscanf(save_file, "%d", &turn)` on the 1-byte `bool turn` field at `engine/engine.cpp:179` remains a latent type-mismatch undefined behavior, currently masked only by 3 bytes of struct alignment padding before `go::Cord2i ancestor[21][21]`, and should read into a temporary `int` before assigning to `turn`.)*

##### 6. Verification
Verified by `SL-01` (**Pass**: exact 361-cell round-trip), `SL-04` (**Pass**: corner/edge cells and sentinels intact), and `SL-05` (**Pass**: DSU liberties recalculated cleanly after load so an atari group is immediately capturable).

---

#### Bug 4 [Historical — Fixed in `1c7c2c0` & `fa7b7ab`]: Unbounded Undo/Redo History Growth & Fragile Index Truncation

##### 1. Problem Description
In the initial undo/redo implementation (commit `8138bda`), every move appended a full copy of `Game` onto an unbounded `std::vector<Game> games(2)` indexed by a manual integer `current_game_index`. Long matches or repeated AI rollouts risked excessive memory growth/stack overflow, and branching after an undo required manually popping elements from the vector tail.

##### 2. Steps to Reproduce
1. Check out commit `8138bda83807b921d4d69e809a07a111d1302579`.
2. Play >500 consecutive moves or perform repeated MCTS rollouts while retaining full board history.
3. Observe unbounded `games.size()` growth with no capacity ceiling and fragile index arithmetic around `current_game_index`.

##### 3. Related Function
- `placeStone()`, `undoMove()`, and `redoMove()` in `engine/engine.hpp` and `engine/engine.cpp`.

##### 4. Cause
History was stored in an unbounded `std::vector<Game>` without a maximum size constant or a separate redo container.

##### 5. Solution
Introduce a bounded `std::deque` capped at `UNDOSTSZ` (originally `69` in commit `1c7c2c0`, later raised to `500` and refactored from full `Game` snapshots to lightweight delta `Move` records in `previous_moves` + `future_moves` in commit `fa7b7ab`).

**BEFORE (`engine/engine.cpp`, commit `8138bda`):**
```cpp
std::vector<Game> games(2);
int current_game_index = 1;
...
while (games.size() > current_game_index + 1) {
    games.pop_back();
}
current_game_index++;
games.push_back(newgame);
```

**AFTER (`engine/engine.hpp` & `engine/engine.cpp`, commit `1c7c2c0` -> redesigned in `fa7b7ab`):**
```cpp
// engine/engine.hpp
#define UNDOSTSZ 500
std::deque<Move> previous_moves;
std::vector<Move> future_moves;

// engine/engine.cpp (Game::placeStone & Game::passTurn)
future_moves.clear();
...
previous_moves.push_back(thismove);
if (previous_moves.size() > UNDOSTSZ) previous_moves.pop_front();
```

##### 6. Verification
Verified by all 10 Undo/Redo tests (`UR-01` through `UR-10`, **10/10 Pass**), specifically `UR-05` (new move after undo clears `future_moves`), `UR-07` (excessive undo stops safely at sentinel `size == 1`), and `UR-09` (520 moves cap cleanly at `previous_moves.size() == 500`).

---

#### Bug 5 [Live Defect in HEAD `c05ffaf` — Unresolved]: AI-Mode Placement Wrappers Return `true` on Invalid Moves

##### 1. Problem Description
In MCTS AI mode (`gamemode_flag == 1`) and Minimax AI mode (`gamemode_flag == 2`), calling `stonePlaceEvent(x, y)` on an invalid intersection (occupied, out-of-bounds, suicide, or Ko) leaves the board unchanged as expected, **but falsely returns `true` (`1`)** instead of `false`. This breaks caller-side error handling and prevents the UI from distinguishing legal placements from rejected clicks.

##### 2. Steps to Reproduce
1. Switch to MCTS AI mode via `switchGamemodeEvent(1)`.
2. Place a legal Black stone at `(10, 10)` via `stonePlaceEvent(10, 10)`.
3. Attempt to place another stone on the already-occupied intersection `(10, 10)` via `stonePlaceEvent(10, 10)`.
4. Observe that `stonePlaceEvent(10, 10)` returns `true` even though `mainGame.placeStone(...)` rejected the move.

##### 3. Related Function
- `bool moveWithMCTSRandom(int x, int y)` (`engine/handler.cpp`, lines 24–29)
- `bool moveWithMinimaxAI(int x, int y)` (`engine/handler.cpp`, lines 31–36)
- Called by `bool stonePlaceEvent(int x, int y)` (`engine/handler.cpp`, lines 54–64)

##### 4. Cause
Both wrapper functions check `if (mainGame.placeStone(...))` solely to guard the AI notification (`opponentMove(x, y)`), and then fall through to an unconditional `return 1;` regardless of whether `placeStone()` succeeded or failed.

##### 5. Solution (Proposed Fix — Not Yet Applied to HEAD)
Propagate the boolean result of `mainGame.placeStone(...)` directly to the caller.

**BEFORE (`engine/handler.cpp`, lines 24–36 in HEAD `c05ffaf`):**
```cpp
bool moveWithMCTSRandom(int x, int y) {
    if (mainGame.placeStone({x, y}, !mainGame.previous_moves.back().owner)) {
        mctsR.opponentMove(x, y);
    }
    return 1;
}

bool moveWithMinimaxAI(int x, int y) {
    if (mainGame.placeStone({x, y}, !mainGame.previous_moves.back().owner)) {
        minimaxAI.opponentMove(x, y);
    }
    return 1;
}
```

**AFTER (Proposed Fix):**
```cpp
bool moveWithMCTSRandom(int x, int y) {
    if (mainGame.placeStone({x, y}, !mainGame.previous_moves.back().owner)) {
        mctsR.opponentMove(x, y);
        return true;
    }
    return false;
}

bool moveWithMinimaxAI(int x, int y) {
    if (mainGame.placeStone({x, y}, !mainGame.previous_moves.back().owner)) {
        minimaxAI.opponentMove(x, y);
        return true;
    }
    return false;
}
```

##### 6. Verification
Directly reproduced by automated test `SP-10` (**Fail** in HEAD `c05ffaf`: `returned=true, boardUnchanged=true`). Applying the proposed fix and re-running `tests/build_and_run.ps1` will flip `SP-10` to **Pass** and also allow `GameWindow::MouseButtonReleasedEventHandler()` (`ui/game_window.cpp:147`) to gate `audio::SFX::placeStone()` on valid moves only.

---

#### Bug 6 [Live Defect in HEAD `c05ffaf` — Unresolved]: Unvalidated `fscanf` Reads and Missing `minimaxAI.init()` on Load

##### 1. Problem Description
Two related persistence defects were detected during Save/Load testing:
1. `Game::loadGame()` returns `true` even when given a 0-byte empty or truncated/corrupted save file, silently leaving stale board data in memory.
2. `loadGame(std::string &filename)` in `engine/handler.cpp` calls `mctsR.init()` when loading a Mode 1 (MCTS) save, but forgets to call `minimaxAI.init()` when loading a Mode 2 (Minimax) save, leaving `minimaxAI.gameSession` desynchronized immediately after load.

##### 2. Steps to Reproduce
1. **Empty file (`SL-09`):** Create an empty 0-byte file `./saves/test_sl09_empty.txt` and call `g.loadGame("test_sl09_empty.txt")`. Observe it returns `true` instead of `false`.
2. **Mode 2 sync (`SL-10`):** Save a `gamemode_flag == 2` board containing Black`(6,6)`. Modify `mainGame` and `minimaxAI` to hold Black`(15,15)`. Call `loadGame("test_sl10_minimax")` and compare `minimaxAI.gameSession.currentBoard` with `mainGame.currentBoard`. Observe they do not match.

##### 3. Related Function
- `bool Game::loadGame(char *file_name, int *gamemode_flag)` (`engine/engine.cpp`, lines 162–198)
- `bool loadGame(std::string &filename)` (`engine/handler.cpp`, lines 106–117)

##### 4. Cause
- In `engine/engine.cpp`, return values from every `fscanf(...)` call are ignored, and reads write directly into `currentBoard` and `turn` without validating EOF or cell value ranges (`0..2`).
- In `engine/handler.cpp`, the mode dispatch only handles `gamemode_flag == 0` and `gamemode_flag == 1`, omitting an `else if (gamemode_flag == 2)` branch for `minimaxAI.init()`.

##### 5. Solution (Proposed Fix — Not Yet Applied to HEAD)
Validate all `fscanf` counts into temporary buffers before committing to `Game` state, and add `minimaxAI.init()` in `handler.cpp`.

**BEFORE (`engine/engine.cpp` lines 174–187 & `engine/handler.cpp` lines 111–116 in HEAD `c05ffaf`):**
```cpp
// engine/engine.cpp
    int gmf;
    fscanf(save_file, "%d", &gmf);
    if (gamemode_flag != nullptr) *gamemode_flag = gmf;
    
    // player turn
    fscanf(save_file, "%d", &turn);

    // board
    for (int i = 1; i < BOARDSIZE + 1; i++) {
        for (int j = 1; j < BOARDSIZE + 1; j++) {
            fscanf(save_file, "%d ", &currentBoard[i][j]);
        }
    }
    fclose(save_file);

// engine/handler.cpp
    if (gamemode_flag == 0) {

    } if (gamemode_flag == 1) {
        mctsR.init();
    }
    return true;
```

**AFTER (Proposed Fix):**
```cpp
// engine/engine.cpp
    int gmf = 0, loadedTurn = 0;
    int tempBoard[BOARDSIZE + 2][BOARDSIZE + 2];
    if (fscanf(save_file, "%d %d", &gmf, &loadedTurn) != 2) {
        fclose(save_file);
        return false;
    }
    for (int i = 1; i < BOARDSIZE + 1; i++) {
        for (int j = 1; j < BOARDSIZE + 1; j++) {
            if (fscanf(save_file, "%d", &tempBoard[i][j]) != 1 ||
                tempBoard[i][j] < 0 || tempBoard[i][j] > 2) {
                fclose(save_file);
                return false;
            }
        }
    }
    fclose(save_file);
    if (gamemode_flag != nullptr) *gamemode_flag = gmf;
    turn = (loadedTurn != 0);
    for (int i = 1; i < BOARDSIZE + 1; i++) {
        for (int j = 1; j < BOARDSIZE + 1; j++) {
            currentBoard[i][j] = tempBoard[i][j];
        }
    }

// engine/handler.cpp
    if (gamemode_flag == 1) {
        mctsR.init();
    } else if (gamemode_flag == 2) {
        minimaxAI.init();
    }
    return true;
```

##### 6. Verification
Directly reproduced by `SL-09` (**Fail**: `loaded=true` on 0-byte file) and `SL-10` (**Fail**: `miniSynced=false` after loading Mode 2 save). Applying the proposed fix and re-running `tests/build_and_run.ps1` will resolve both failures while keeping `SL-01` through `SL-08` passing.

---

### 7.5 Testing Summary

#### Summary Table

| Feature Name | Category | Total Test Cases | Passed | Failed | Known Issues or Limitations |
| :--- | :--- | :---: | :---: | :---: | :--- |
| Board Initialization | Simple | 8 | 8 | 0 | None |
| Player Turn Switching | Simple | 8 | 7 | 1 | `TS-08`: `Game::turn` member is never updated during play (`!previous_moves.back().owner` is used instead); consecutive passes do not auto-end match |
| Restarting / Resetting Game | Simple | 8 | 8 | 0 | Works via `Game()` reconstruction or full `undoMove`, though no dedicated `reset()` API or GUI Restart button exists yet |
| Undo / Redo & Game State History | Simple | 10 | 10 | 0 | History deque caps at `UNDOSTSZ = 500` (expected by design) |
| Stone Placement | Core Game Logic | 10 | 9 | 1 | `SP-10`: `moveWithMCTSRandom()` / `moveWithMinimaxAI()` in `handler.cpp` always return `1` even on rejected moves |
| Move Validation | Core Game Logic | 10 | 10 | 0 | None for simple-Ko validation |
| Connected Stone Detection | Core Game Logic | 10 | 10 | 0 | None (4-connectivity & DSU merging fully verified) |
| Liberty Counting | Core Game Logic | 10 | 10 | 0 | None (`go::Set2i` bitmask accurately deduplicates shared liberties) |
| Stone Capturing | Core Game Logic | 10 | 10 | 0 | None (single, multi-stone, multi-group, corner/edge, and snapback verified) |
| Suicide Rule | Core Game Logic | 10 | 10 | 0 | None (single/multi-stone suicide blocked; capture & live-connection exceptions allowed) |
| Ko Rule | Core Game Logic | 10 | 8 | 2 | `KO-09`: Active Ko state lost across Save/Load because move history is not serialized; `KO-10`: Only simple 1-move Ko is enforced (no Positional Superko for Triple Ko) |
| End-game Scoring | Advanced | 10 | 10 | 0 | `roughScoring()` accurately computes Chinese area score, but lacks Komi and is not yet surfaced in a GUI end-game overlay |
| AI Opponent (MCTS & Minimax) | Advanced | 10 | 10 | 0 | All functional tests pass; static inspection notes `MinimaxAI::treeSearch` line 66 min/max condition sign inversion and raw-pointer `MoveNode` allocations in `MCTSBOT` |
| Save and Load Game | Advanced | 10 | 8 | 2 | `SL-09`: `Game::loadGame()` ignores `fscanf` return values and accepts 0-byte/malformed files; `SL-10`: `handler.cpp::loadGame()` omits `minimaxAI.init()` for Mode 2 |
| **TOTAL** | **All Categories** | **134** | **128** | **6** | **95.5% Pass Rate — 6 unresolved defects/limitations in HEAD (`c05ffaf`)** |

#### Explanation of Failed Test Cases (All Unresolved in HEAD `c05ffaf`)

All **6 failed test cases** reflect genuine, reproducible issues in the unmodified repository HEAD (`c05ffaf`) rather than test-harness errors:

1. **`TS-08` (Player Turn Switching — Unresolved Defect):** `Game::placeStone()` and `Game::passTurn()` never update the `Game::turn` boolean field (it remains `0` after Black moves while the UI and handler derive the active player from `!previous_moves.back().owner`). Any caller reading `Game::turn` directly receives stale turn information.
2. **`SP-10` (Stone Placement — Unresolved Defect):** `moveWithMCTSRandom()` and `moveWithMinimaxAI()` in `engine/handler.cpp` unconditionally `return 1;` even when `mainGame.placeStone(...)` returns `false`, causing `stonePlaceEvent(x, y)` to report success on illegal clicks in AI modes (analyzed in detail in Bug 5).
3. **`KO-09` (Ko Rule — Unresolved Limitation):** `Game::saveGame()` only writes the board matrix, `gamemode_flag`, and last-mover `owner`, and `Game::loadGame()` resets `previous_moves` to a single sentinel `Move({0,0}, turn)`. Consequently, an active Ko prohibition is forgotten if a game is saved and reloaded mid-Ko.
4. **`KO-10` (Ko Rule — Unresolved Limitation):** `Game::isValidMove()` implements the standard simple 1-move Ko check against `previous_moves.back()` only, rather than full Positional Superko. A 6-move Triple Ko cycle is therefore permitted to repeat board state `S0`.
5. **`SL-09` (Save and Load Game — Unresolved Defect):** `Game::loadGame()` never checks `fscanf` return codes or cell bounds, returning `true` even on an empty 0-byte file (analyzed in detail in Bug 6).
6. **`SL-10` (Save and Load Game — Unresolved Defect):** `loadGame(std::string &filename)` in `engine/handler.cpp` calls `mctsR.init()` for `gamemode_flag == 1` but omits `minimaxAI.init()` for `gamemode_flag == 2`, leaving `minimaxAI.gameSession` stale until the next `ourMove()` call (analyzed in detail in Bug 6).

Each of these unresolved items is directly addressed in the engineering roadmap in **Section 8 (Future Improvements)**.

---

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
