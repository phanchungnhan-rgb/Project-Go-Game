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
