#include <iostream>
#include <iomanip>
#include <string>
#include "modified_engine.hpp"

static int g_passed = 0;
static int g_failed = 0;

static void check(const std::string& label, bool condition, const std::string& detail) {
    if (condition) {
        g_passed++;
        std::cout << "  [PASS] " << label << " -> " << detail << "\n";
    } else {
        g_failed++;
        std::cout << "  [FAIL] " << label << " -> " << detail << "\n";
    }
}

static void printCounters(const Game& g, const std::string& prefix) {
    std::cout << "  " << prefix
              << " | Black captures (side=0): " << g.getCapturedStones(0)
              << " | White captures (side=1): " << g.getCapturedStones(1)
              << " | history_size=" << g.previous_moves.size()
              << " | redo_size=" << g.future_moves.size() << "\n";
}

// TC-M1: Normal single-stone capture in center of board
static void testCase1_SingleStoneCapture() {
    std::cout << "\n=== TC-M1: Normal Single-Stone Capture ===\n";
    Game g;
    printCounters(g, "Initial");

    // White places at (5,5); Black surrounds (4,5), (6,5), (5,4), then captures with (5,6)
    bool r1 = g.placeStone({4, 5}, 0);
    bool r2 = g.placeStone({5, 5}, 1);
    bool r3 = g.placeStone({6, 5}, 0);
    bool r4 = g.placeStone({15, 15}, 1); // unrelated White move
    bool r5 = g.placeStone({5, 4}, 0);
    bool r6 = g.placeStone({15, 16}, 1); // unrelated White move

    printCounters(g, "Before capture move B(5,6)");
    bool rCap = g.placeStone({5, 6}, 0);
    printCounters(g, "After capture move  B(5,6)");

    bool allSetupOk = r1 && r2 && r3 && r4 && r5 && r6 && rCap;
    check("Setup and capturing move return true", allSetupOk,
          allSetupOk ? "all moves accepted" : "a valid move unexpectedly failed");
    check("Captured intersection (5,5) cleared to 0", g.currentBoard[5][5] == 0,
          "currentBoard[5][5] = " + std::to_string(g.currentBoard[5][5]));
    check("Black capture counter incremented to 1", g.getCapturedStones(0) == 1,
          "capturedStones[0] = " + std::to_string(g.getCapturedStones(0)));
    check("White capture counter remains 0", g.getCapturedStones(1) == 0,
          "capturedStones[1] = " + std::to_string(g.getCapturedStones(1)));
}

// TC-M2: Boundary simultaneous multi-group, multi-stone capture at top-left corner/edge
static void testCase2_BoundaryMultiGroupCapture() {
    std::cout << "\n=== TC-M2: Boundary Simultaneous Multi-Group Capture (Corner/Edge) ===\n";
    Game g;

    // Group A (Black, 2 stones): (1,1) and (1,2)
    // Group B (Black, 1 stone):  (3,2)
    // White stones surrounding both groups: (2,1), (1,3), (3,1), (4,2), (3,3)
    // Shared last liberty for both Group A and Group B: (2,2)
    bool ok = true;
    ok &= g.placeStone({1, 1}, 0); // Black A1
    ok &= g.placeStone({2, 1}, 1); // White
    ok &= g.placeStone({1, 2}, 0); // Black A2
    ok &= g.placeStone({1, 3}, 1); // White
    ok &= g.placeStone({3, 2}, 0); // Black B1
    ok &= g.placeStone({3, 1}, 1); // White
    ok &= g.placeStone({10, 10}, 0); // unrelated Black
    ok &= g.placeStone({4, 2}, 1); // White
    ok &= g.placeStone({10, 11}, 0); // unrelated Black
    ok &= g.placeStone({3, 3}, 1); // White
    ok &= g.placeStone({10, 12}, 0); // unrelated Black

    printCounters(g, "Before multi-group capture W(2,2)");
    bool capOk = g.placeStone({2, 2}, 1);
    printCounters(g, "After multi-group capture  W(2,2)");

    check("Setup and W(2,2) capture return true", ok && capOk,
          (ok && capOk) ? "all moves accepted" : "move failed");
    bool cleared = (g.currentBoard[1][1] == 0 && g.currentBoard[1][2] == 0 && g.currentBoard[3][2] == 0);
    check("All 3 Black stones in both groups removed", cleared,
          "(1,1)=" + std::to_string(g.currentBoard[1][1]) +
          " (1,2)=" + std::to_string(g.currentBoard[1][2]) +
          " (3,2)=" + std::to_string(g.currentBoard[3][2]));
    check("White capture counter incremented by 3 in one move", g.getCapturedStones(1) == 3,
          "capturedStones[1] = " + std::to_string(g.getCapturedStones(1)));
    check("Black capture counter remains 0", g.getCapturedStones(0) == 0,
          "capturedStones[0] = " + std::to_string(g.getCapturedStones(0)));
}

// TC-M3: Invalid moves (out-of-bounds, occupied, suicide, Ko) do not alter capture counters
static void testCase3_InvalidMovesAndKo() {
    std::cout << "\n=== TC-M3: Invalid Moves (Out-of-Bounds, Occupied, Suicide, Ko) ===\n";
    Game g;

    // Build a classic Ko at (10,10) / (10,11) and a suicide eye at (1,1)
    bool setup = true;
    // Suicide eye for Black at (1,1): White at (1,2) and (2,1)
    setup &= g.placeStone({15, 1}, 0);
    setup &= g.placeStone({1, 2}, 1);
    setup &= g.placeStone({15, 2}, 0);
    setup &= g.placeStone({2, 1}, 1);

    // Ko structure: Black at (9,11), (11,11), (10,12); White at (9,10), (11,10), (10,9), (10,11)
    setup &= g.placeStone({9, 11}, 0);
    setup &= g.placeStone({9, 10}, 1);
    setup &= g.placeStone({11, 11}, 0);
    setup &= g.placeStone({11, 10}, 1);
    setup &= g.placeStone({10, 12}, 0);
    setup &= g.placeStone({10, 9}, 1);
    setup &= g.placeStone({18, 18}, 0);
    setup &= g.placeStone({10, 11}, 1);

    // Invalid moves before Ko capture
    bool oobLow = g.placeStone({0, 5}, 0);
    bool oobHigh = g.placeStone({20, 5}, 0);
    bool occupied = g.placeStone({10, 11}, 0);
    bool suicide = g.placeStone({1, 1}, 0);
    printCounters(g, "After 4 invalid moves");

    check("Setup valid", setup, "all setup moves succeeded");
    check("Out-of-bounds (0,5) and (20,5) rejected", !oobLow && !oobHigh,
          "oobLow=" + std::to_string(oobLow) + ", oobHigh=" + std::to_string(oobHigh));
    check("Occupied (10,11) rejected", !occupied, "occupied=" + std::to_string(occupied));
    check("Corner suicide B(1,1) rejected", !suicide, "suicide=" + std::to_string(suicide));
    check("Counters remain (0, 0) after invalid moves",
          g.getCapturedStones(0) == 0 && g.getCapturedStones(1) == 0,
          "B=" + std::to_string(g.getCapturedStones(0)) + ", W=" + std::to_string(g.getCapturedStones(1)));

    // Legal Ko capture by Black at (10,10) capturing White (10,11)
    bool koCapture = g.placeStone({10, 10}, 0);
    printCounters(g, "After legal Ko capture B(10,10)");
    // Immediate illegal Ko recapture by White at (10,11)
    bool koViolation = g.placeStone({10, 11}, 1);
    printCounters(g, "After rejected Ko recapture W(10,11)");

    check("Legal Ko capture B(10,10) accepted & increments Black counter to 1",
          koCapture && g.getCapturedStones(0) == 1,
          "koCapture=" + std::to_string(koCapture) + ", B=" + std::to_string(g.getCapturedStones(0)));
    check("Immediate Ko recapture W(10,11) rejected & White counter stays 0",
          !koViolation && g.getCapturedStones(1) == 0,
          "koViolation=" + std::to_string(koViolation) + ", W=" + std::to_string(g.getCapturedStones(1)));
}

// TC-M4: Undo and Redo consistency across multiple captures and history underflow boundary
static void testCase4_UndoRedoConsistency() {
    std::cout << "\n=== TC-M4: Undo and Redo Consistency & History Boundary ===\n";
    Game g;

    // Move sequence:
    // 1. Setup 1-stone White group at (5,5) captured by Black at (5,6) -> B captures = 1
    // 2. Setup 2-stone White group at (1,1)-(1,2) captured by Black at (2,2) -> B captures = 3
    g.placeStone({4, 5}, 0);
    g.placeStone({5, 5}, 1);
    g.placeStone({6, 5}, 0);
    g.placeStone({1, 1}, 1);
    g.placeStone({5, 4}, 0);
    g.placeStone({1, 2}, 1);
    g.placeStone({2, 1}, 0);
    g.placeStone({15, 15}, 1);
    g.placeStone({1, 3}, 0);
    g.placeStone({15, 16}, 1);

    // Capture #1: Black captures White(5,5) -> +1
    g.placeStone({5, 6}, 0);
    printCounters(g, "After Capture #1 B(5,6) [+1]");
    int capAfter1 = g.getCapturedStones(0);

    // Non-capturing White move
    g.placeStone({16, 16}, 1);
    printCounters(g, "After non-capture W(16,16) [+0]");

    // Capture #2: Black captures White(1,1)+(1,2) -> +2 (total 3)
    g.placeStone({2, 2}, 0);
    printCounters(g, "After Capture #2 B(2,2) [+2]");
    int capAfter2 = g.getCapturedStones(0);

    // Undo 1 move (reverts Capture #2 -> back to 1)
    g.undoMove(1);
    printCounters(g, "After undoMove(1) [reverts +2]");
    int capAfterUndo1 = g.getCapturedStones(0);
    bool restoredGroup = (g.currentBoard[1][1] == 2 && g.currentBoard[1][2] == 2);

    // Undo 1 move (reverts non-capture W(16,16) -> still 1)
    g.undoMove(1);
    printCounters(g, "After undoMove(1) [reverts non-cap]");
    int capAfterUndo2 = g.getCapturedStones(0);

    // Undo 1 move (reverts Capture #1 -> back to 0)
    g.undoMove(1);
    printCounters(g, "After undoMove(1) [reverts +1]");
    int capAfterUndo3 = g.getCapturedStones(0);
    bool restoredSingle = (g.currentBoard[5][5] == 2);

    // Redo 3 moves -> restores back to 3
    g.redoMove(3);
    printCounters(g, "After redoMove(3) [restores all]");
    int capAfterRedo3 = g.getCapturedStones(0);
    bool clearedAgain = (g.currentBoard[5][5] == 0 && g.currentBoard[1][1] == 0 && g.currentBoard[1][2] == 0);

    // Undo past start of history (boundary check: must stop at sentinel & stay 0)
    g.undoMove(50);
    printCounters(g, "After undoMove(50) [past history start]");
    int capAfterFullUndo = g.getCapturedStones(0);

    check("Capture #1 sets Black captures = 1", capAfter1 == 1, "B=" + std::to_string(capAfter1));
    check("Capture #2 sets Black captures = 3", capAfter2 == 3, "B=" + std::to_string(capAfter2));
    check("Undo Capture #2 decrements Black captures to 1 and restores (1,1),(1,2)",
          capAfterUndo1 == 1 && restoredGroup,
          "B=" + std::to_string(capAfterUndo1) + ", restoredGroup=" + std::to_string(restoredGroup));
    check("Undo non-capture keeps Black captures = 1", capAfterUndo2 == 1, "B=" + std::to_string(capAfterUndo2));
    check("Undo Capture #1 decrements Black captures to 0 and restores (5,5)",
          capAfterUndo3 == 0 && restoredSingle,
          "B=" + std::to_string(capAfterUndo3) + ", restoredSingle=" + std::to_string(restoredSingle));
    check("Redo 3 moves restores Black captures = 3 and re-removes stones",
          capAfterRedo3 == 3 && clearedAgain,
          "B=" + std::to_string(capAfterRedo3) + ", clearedAgain=" + std::to_string(clearedAgain));
    check("Over-undoing (undoMove(50)) clamps cleanly at sentinel with B=0, W=0",
          capAfterFullUndo == 0 && g.getCapturedStones(1) == 0 && g.previous_moves.size() == 1,
          "B=" + std::to_string(capAfterFullUndo) + ", history_size=" + std::to_string(g.previous_moves.size()));
}

// TC-M5: Pass turn invariance & independent Black/White counters
static void testCase5_PassAndIndependentCounters() {
    std::cout << "\n=== TC-M5: Pass Turn Invariance & Independent Player Counters ===\n";
    Game g;

    // Black captures White(19,19) at bottom-right corner
    g.placeStone({18, 19}, 0);
    g.placeStone({19, 19}, 1);
    g.placeStone({19, 18}, 0); // Black captures 1 White stone
    printCounters(g, "After Black corner capture");

    // White passes turn -> counters unchanged
    g.passTurn(1);
    printCounters(g, "After White passTurn(1)");

    // White captures 2 Black stones at (1,19) and (2,19)
    g.placeStone({1, 19}, 0);
    g.placeStone({1, 18}, 1);
    g.placeStone({2, 19}, 0);
    g.placeStone({2, 18}, 1);
    g.passTurn(0); // Black passes
    g.placeStone({3, 19}, 1); // White captures 2 Black stones
    printCounters(g, "After White 2-stone capture");

    bool bothTracked = (g.getCapturedStones(0) == 1 && g.getCapturedStones(1) == 2);
    check("Both players' capture counters tracked independently (B=1, W=2)", bothTracked,
          "B=" + std::to_string(g.getCapturedStones(0)) + ", W=" + std::to_string(g.getCapturedStones(1)));

    // Undo White's capture -> only White's counter drops back to 0; Black stays 1
    g.undoMove(1);
    printCounters(g, "After undoMove(1) [undoes White's +2]");
    bool onlyWhiteReverted = (g.getCapturedStones(0) == 1 && g.getCapturedStones(1) == 0);
    check("Undoing White's capture reverts only White counter (B=1, W=0)", onlyWhiteReverted,
          "B=" + std::to_string(g.getCapturedStones(0)) + ", W=" + std::to_string(g.getCapturedStones(1)));
}

int main() {
    std::cout << "=================================================================\n";
    std::cout << " NoGoNoLife - Section 6 Code Modification Verification Harness\n";
    std::cout << " Feature: Per-Player Captured Stone Tracking (capturedStones[2])\n";
    std::cout << "=================================================================\n";

    testCase1_SingleStoneCapture();
    testCase2_BoundaryMultiGroupCapture();
    testCase3_InvalidMovesAndKo();
    testCase4_UndoRedoConsistency();
    testCase5_PassAndIndependentCounters();

    std::cout << "\n=================================================================\n";
    std::cout << " SUMMARY: " << g_passed << " assertions PASSED, " << g_failed << " FAILED\n";
    std::cout << "=================================================================\n";
    return (g_failed == 0) ? 0 : 1;
}
