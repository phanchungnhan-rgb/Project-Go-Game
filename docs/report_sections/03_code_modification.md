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
