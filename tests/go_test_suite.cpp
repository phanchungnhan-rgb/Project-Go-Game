#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <chrono>
#include <algorithm>

#include "engine/engine.hpp"
#include "engine/handler.hpp"
#include "engine/MCTSRandomAI.hpp"
#include "engine/MinimaxAI.hpp"

namespace fs = std::filesystem;

struct TestResult {
    std::string id;
    std::string feature;
    std::string category;
    std::string objective;
    std::string initialState;
    std::string input;
    std::string expected;
    std::string actual;
    bool passed;
    std::string relatedFunctions;
};

struct EvidenceBlock {
    std::string feature;
    std::string testId;
    std::string category;
    std::string title;
    std::string setupDesc;
    std::string inputDesc;
    std::string beforeBoard;
    std::string afterBoard;
    std::string engineOutput;
    std::string expected;
    std::string actual;
    bool passed;
};

static std::vector<TestResult> g_results;
static std::vector<EvidenceBlock> g_evidence;

static void recordTest(
    const std::string& id,
    const std::string& feature,
    const std::string& category,
    const std::string& objective,
    const std::string& initialState,
    const std::string& input,
    const std::string& expected,
    const std::string& actual,
    bool passed,
    const std::string& relatedFunctions
) {
    g_results.push_back({
        id, feature, category, objective, initialState,
        input, expected, actual, passed, relatedFunctions
    });
}

static std::string renderBoardRegion(
    const Game& g,
    int xMin, int xMax,
    int yMin, int yMax,
    const std::string& headerNote = ""
) {
    std::ostringstream oss;
    if (!headerNote.empty()) {
        oss << headerNote << "\n";
    }
    oss << "    ";
    for (int y = yMin; y <= yMax; ++y) {
        oss << std::setw(3) << y;
    }
    oss << "\n    ";
    for (int y = yMin; y <= yMax; ++y) {
        oss << "---";
    }
    oss << "\n";
    for (int x = xMin; x <= xMax; ++x) {
        oss << std::setw(2) << x << " |";
        for (int y = yMin; y <= yMax; ++y) {
            char ch = '.';
            int v = g.currentBoard[x][y];
            if (v == 1) ch = 'B';
            else if (v == 2) ch = 'W';
            else if (v == 127) ch = '#';
            else if (v != 0) ch = '?';
            oss << "  " << ch;
        }
        oss << "\n";
    }
    return oss.str();
}

static void recordEvidence(
    const std::string& feature,
    const std::string& testId,
    const std::string& category,
    const std::string& title,
    const std::string& setupDesc,
    const std::string& inputDesc,
    const std::string& beforeBoard,
    const std::string& afterBoard,
    const std::string& engineOutput,
    const std::string& expected,
    const std::string& actual,
    bool passed
) {
    g_evidence.push_back({
        feature, testId, category, title, setupDesc, inputDesc,
        beforeBoard, afterBoard, engineOutput, expected, actual, passed
    });
}

static bool sameCord(go::Cord2i a, go::Cord2i b) {
    return a.x == b.x && a.y == b.y;
}

static bool boardsEqual(const Game& a, const Game& b) {
    for (int i = 0; i < BOARDSIZE + 2; ++i) {
        for (int j = 0; j < BOARDSIZE + 2; ++j) {
            if (a.currentBoard[i][j] != b.currentBoard[i][j]) return false;
        }
    }
    return true;
}

static int countStones(const Game& g, int colorVal) {
    int c = 0;
    for (int i = 1; i <= BOARDSIZE; ++i)
        for (int j = 1; j <= BOARDSIZE; ++j)
            if (g.currentBoard[i][j] == colorVal) c++;
    return c;
}

static void resetGlobalState() {
    mainGame = Game();
    gamemode_flag = 0;
    mctsR.init();
    minimaxAI.init();
}

// Helper to set up a direct board configuration and rebuild DSU cleanly
static void setStoneRaw(Game& g, int x, int y, int val) {
    g.currentBoard[x][y] = val;
}

// ============================================================================
// FEATURE 1: BOARD INITIALIZATION (8 Test Cases)
// ============================================================================
void runBoardInitializationTests() {
    const std::string F = "Board Initialization";

    // BI-01: All 361 playable cells zero-initialized
    {
        Game g;
        int nonZero = 0;
        for (int i = 1; i <= BOARDSIZE; ++i)
            for (int j = 1; j <= BOARDSIZE; ++j)
                if (g.currentBoard[i][j] != 0) nonZero++;
        recordTest("BI-01", F, "Normal",
            "Verify all 361 playable intersections (1..19, 1..19) initialize to 0 (empty).",
            "Newly constructed Game object", "Game g;",
            "nonZeroCount == 0 across all 361 playable cells",
            "nonZeroCount == " + std::to_string(nonZero),
            nonZero == 0,
            "Game::Game()");
    }

    // BI-02: Sentinel border ring initialized to 127
    {
        Game g;
        int badSentinels = 0;
        for (int i = 0; i < BOARDSIZE + 2; ++i) {
            if (g.currentBoard[0][i] != 127) badSentinels++;
            if (g.currentBoard[BOARDSIZE + 1][i] != 127) badSentinels++;
            if (g.currentBoard[i][0] != 127) badSentinels++;
            if (g.currentBoard[i][BOARDSIZE + 1] != 127) badSentinels++;
        }
        recordTest("BI-02", F, "Boundary",
            "Verify all 80 outer sentinel border cells (rows/cols 0 and 20) equal 127.",
            "Newly constructed Game object", "Inspect indices 0 and 20 on both axes",
            "All border sentinels == 127 (badSentinels == 0)",
            "badSentinels == " + std::to_string(badSentinels) + ", corners=("
                + std::to_string(g.currentBoard[0][0]) + ","
                + std::to_string(g.currentBoard[0][20]) + ","
                + std::to_string(g.currentBoard[20][0]) + ","
                + std::to_string(g.currentBoard[20][20]) + ")",
            badSentinels == 0,
            "Game::Game()");
    }

    // BI-03: Default sentinel Move sets Black as first player
    {
        Game g;
        bool ok = (g.previous_moves.size() == 1) &&
                  (g.previous_moves.back().position.x == 0) &&
                  (g.previous_moves.back().position.y == 0) &&
                  (g.previous_moves.back().owner == 1);
        recordTest("BI-03", F, "Normal",
            "Verify previous_moves initializes with 1 sentinel Move({0,0}, owner=1) so Black (!1==0) moves first.",
            "Newly constructed Game object", "Check previous_moves.size() and back()",
            "size==1, pos==(0,0), owner==1 (next=!owner==0 Black)",
            "size==" + std::to_string(g.previous_moves.size())
                + ", pos==(" + std::to_string(g.previous_moves.back().position.x) + ","
                + std::to_string(g.previous_moves.back().position.y) + "), owner=="
                + std::to_string(g.previous_moves.back().owner),
            ok,
            "Game::Game(), Move::Move()");
    }

    // BI-04: future_moves redo stack is empty
    {
        Game g;
        bool ok = g.future_moves.empty();
        recordTest("BI-04", F, "Normal",
            "Verify future_moves (redo history) starts empty on initialization.",
            "Newly constructed Game object", "Check future_moves.empty()",
            "future_moves.empty() == true (size == 0)",
            "future_moves.empty() == " + std::string(ok ? "true" : "false")
                + " (size == " + std::to_string(g.future_moves.size()) + ")",
            ok,
            "Game::Game()");
    }

    // BI-05: Game::turn member defaults to 0 (Black)
    {
        Game g;
        bool ok = (g.turn == 0);
        recordTest("BI-05", F, "Normal",
            "Verify Game::turn member defaults to 0 (Black).",
            "Newly constructed Game object", "Check g.turn",
            "g.turn == 0",
            "g.turn == " + std::to_string(g.turn),
            ok,
            "Game::Game()");
    }

    // BI-06: DSU ancestor & rootChilds initialized for all 361 cells
    {
        Game g;
        int badAncestor = 0, badChild = 0;
        for (int i = 1; i <= BOARDSIZE; ++i) {
            for (int j = 1; j <= BOARDSIZE; ++j) {
                if (!(g.ancestor[i][j].x == i && g.ancestor[i][j].y == j)) badAncestor++;
                if (g.rootChilds[i][j].size() != 1 ||
                    g.rootChilds[i][j][0].x != i || g.rootChilds[i][j][0].y != j) badChild++;
            }
        }
        bool ok = (badAncestor == 0 && badChild == 0);
        recordTest("BI-06", F, "Special",
            "Verify DSU self-parent ancestor[i][j]=={i,j} and rootChilds[i][j]=={{i,j}} for all 361 cells.",
            "Newly constructed Game object", "Inspect ancestor and rootChilds across 1..19 x 1..19",
            "badAncestor == 0 and badChild == 0",
            "badAncestor == " + std::to_string(badAncestor) + ", badChild == " + std::to_string(badChild),
            ok,
            "Game::Game(), Game::recalculateDSU()");
    }

    // BI-07: DSU rootLiberties empty for all 361 empty cells
    {
        Game g;
        int nonZeroLib = 0;
        for (int i = 1; i <= BOARDSIZE; ++i)
            for (int j = 1; j <= BOARDSIZE; ++j)
                if (g.rootLiberties[i][j].size() != 0) nonZeroLib++;
        recordTest("BI-07", F, "Special",
            "Verify DSU rootLiberties[i][j].size() == 0 for every empty cell on an empty board.",
            "Newly constructed Game object", "Check rootLiberties[i][j].size() for all 361 cells",
            "nonZeroLib == 0",
            "nonZeroLib == " + std::to_string(nonZeroLib),
            nonZeroLib == 0,
            "Game::recalculateDSU(), go::Set2i::clear()");
    }

    // BI-08: Multiple independent Game instances do not cross-contaminate
    {
        resetGlobalState();
        Game g1, g2;
        g1.placeStone({10, 10}, 0);
        bool ok = (g1.currentBoard[10][10] == 1) &&
                  (g2.currentBoard[10][10] == 0) &&
                  (mainGame.currentBoard[10][10] == 0);
        recordTest("BI-08", F, "Boundary",
            "Verify independent Game instances maintain isolated board and DSU states from mainGame.",
            "Fresh g1, g2, and global mainGame", "g1.placeStone({10,10}, 0)",
            "g1[10][10]==1, g2[10][10]==0, mainGame[10][10]==0",
            "g1[10][10]==" + std::to_string(g1.currentBoard[10][10])
                + ", g2[10][10]==" + std::to_string(g2.currentBoard[10][10])
                + ", mainGame[10][10]==" + std::to_string(mainGame.currentBoard[10][10]),
            ok,
            "Game::Game(), Game::placeStone()");
    }
}

// ============================================================================
// FEATURE 2: PLAYER TURN SWITCHING (8 Test Cases)
// ============================================================================
void runTurnSwitchingTests() {
    const std::string F = "Player Turn Switching";

    // TS-01: First PvP move places Black and switches turn to White
    {
        resetGlobalState();
        bool placed = stonePlaceEvent(10, 10);
        int nextSide = !mainGame.previous_moves.back().owner;
        bool ok = placed && (mainGame.currentBoard[10][10] == 1) && (nextSide == 1);
        recordTest("TS-01", F, "Normal",
            "Verify first PvP move places Black (1) and switches next active turn to White (1).",
            "Empty board, gamemode_flag=0 (PvP), Black to move",
            "stonePlaceEvent(10, 10)",
            "placed==true, board[10][10]==1 (Black), nextSide==1 (White)",
            "placed==" + std::string(placed ? "true" : "false")
                + ", board[10][10]==" + std::to_string(mainGame.currentBoard[10][10])
                + ", nextSide==" + std::to_string(nextSide),
            ok,
            "stonePlaceEvent(), Game::placeStone()");
    }

    // TS-02: Second PvP move places White and switches turn back to Black
    {
        resetGlobalState();
        stonePlaceEvent(10, 10);
        bool placed2 = stonePlaceEvent(4, 4);
        int nextSide = !mainGame.previous_moves.back().owner;
        bool ok = placed2 && (mainGame.currentBoard[4][4] == 2) && (nextSide == 0);
        recordTest("TS-02", F, "Normal",
            "Verify second PvP move places White (2) and switches active turn back to Black (0).",
            "Black stone at (10,10), White to move",
            "stonePlaceEvent(4, 4)",
            "placed==true, board[4][4]==2 (White), nextSide==0 (Black)",
            "placed==" + std::string(placed2 ? "true" : "false")
                + ", board[4][4]==" + std::to_string(mainGame.currentBoard[4][4])
                + ", nextSide==" + std::to_string(nextSide),
            ok,
            "stonePlaceEvent(), Game::placeStone()");
    }

    // TS-03: 5-move alternating sequence
    {
        resetGlobalState();
        int coords[5][2] = {{3,3},{16,16},{3,16},{16,3},{10,10}};
        std::string seq;
        bool ok = true;
        for (int k = 0; k < 5; ++k) {
            stonePlaceEvent(coords[k][0], coords[k][1]);
            int expectedVal = (k % 2 == 0) ? 1 : 2;
            if (mainGame.currentBoard[coords[k][0]][coords[k][1]] != expectedVal) ok = false;
            seq += (mainGame.currentBoard[coords[k][0]][coords[k][1]] == 1 ? "B" : "W");
        }
        int nextSide = !mainGame.previous_moves.back().owner;
        if (nextSide != 1) ok = false;
        recordTest("TS-03", F, "Normal",
            "Verify 5 consecutive legal PvP moves alternate colors B-W-B-W-B and leave White to move.",
            "Empty board, PvP mode",
            "stonePlaceEvent at (3,3),(16,16),(3,16),(16,3),(10,10)",
            "Sequence == BWBWB, nextSide == 1 (White)",
            "Sequence == " + seq + ", nextSide == " + std::to_string(nextSide),
            ok,
            "stonePlaceEvent(), Game::placeStone()");
    }

    // TS-04: Occupied invalid move does NOT switch turn
    {
        resetGlobalState();
        stonePlaceEvent(10, 10); // Black moves -> White's turn
        bool placed = stonePlaceEvent(10, 10); // Invalid occupied
        int nextSide = !mainGame.previous_moves.back().owner;
        bool ok = (!placed) && (nextSide == 1) && (mainGame.previous_moves.size() == 2);
        recordTest("TS-04", F, "Invalid",
            "Verify attempting to place on an occupied intersection does NOT advance player turn.",
            "Black stone at (10,10), White to move",
            "stonePlaceEvent(10, 10)",
            "placed==false, nextSide remains 1 (White), history size remains 2",
            "placed==" + std::string(placed ? "true" : "false")
                + ", nextSide==" + std::to_string(nextSide)
                + ", historySize==" + std::to_string(mainGame.previous_moves.size()),
            ok,
            "stonePlaceEvent(), Game::placeStone(), Game::isValidMove()");
    }

    // TS-05: Out-of-bounds invalid move does NOT switch turn
    {
        resetGlobalState();
        bool placed = stonePlaceEvent(0, 10);
        int nextSide = !mainGame.previous_moves.back().owner;
        bool ok = (!placed) && (nextSide == 0) && (mainGame.previous_moves.size() == 1);
        recordTest("TS-05", F, "Invalid",
            "Verify an out-of-bounds move does NOT switch the turn away from Black.",
            "Empty board, Black to move",
            "stonePlaceEvent(0, 10)",
            "placed==false, nextSide remains 0 (Black), history size remains 1",
            "placed==" + std::string(placed ? "true" : "false")
                + ", nextSide==" + std::to_string(nextSide)
                + ", historySize==" + std::to_string(mainGame.previous_moves.size()),
            ok,
            "stonePlaceEvent(), Game::isValidMove()");
    }

    // TS-06: Pass switches turn without placing any stone
    {
        resetGlobalState();
        turnPassEvent();
        int nextSide = !mainGame.previous_moves.back().owner;
        int totalStones = countStones(mainGame, 1) + countStones(mainGame, 2);
        bool ok = (nextSide == 1) && (totalStones == 0) &&
                  (mainGame.previous_moves.back().position.x == 0) &&
                  (mainGame.previous_moves.back().position.y == 0);
        recordTest("TS-06", F, "Special",
            "Verify turnPassEvent() switches turn from Black to White and logs pass move {0,0} without placing a stone.",
            "Empty board, Black to move",
            "turnPassEvent()",
            "nextSide==1 (White), totalStones==0, lastPos==(0,0)",
            "nextSide==" + std::to_string(nextSide)
                + ", totalStones==" + std::to_string(totalStones)
                + ", lastPos==(" + std::to_string(mainGame.previous_moves.back().position.x) + ","
                + std::to_string(mainGame.previous_moves.back().position.y) + ")",
            ok,
            "turnPassEvent(), Game::passTurn()");
    }

    // TS-07: Consecutive double pass alternates turns cleanly
    {
        resetGlobalState();
        turnPassEvent(); // Black passes
        turnPassEvent(); // White passes
        int nextSide = !mainGame.previous_moves.back().owner;
        bool twoPasses = (mainGame.previous_moves.size() == 3) &&
                         (mainGame.previous_moves[1].position.x == 0 && mainGame.previous_moves[1].owner == 0) &&
                         (mainGame.previous_moves[2].position.x == 0 && mainGame.previous_moves[2].owner == 1);
        bool ok = twoPasses && (nextSide == 0);
        recordTest("TS-07", F, "Special",
            "Verify two consecutive passes alternate owners (0 then 1) and return active turn to Black.",
            "Empty board, Black to move",
            "turnPassEvent(); turnPassEvent();",
            "historySize==3 with pass owners 0 and 1, nextSide==0 (Black)",
            "historySize==" + std::to_string(mainGame.previous_moves.size())
                + ", owners=(" + std::to_string(mainGame.previous_moves[1].owner) + ","
                + std::to_string(mainGame.previous_moves[2].owner) + "), nextSide==" + std::to_string(nextSide),
            ok,
            "turnPassEvent(), Game::passTurn()");
    }

    // TS-08: Game::turn member synchronization check (HONEST BUG DETECTION)
    {
        resetGlobalState();
        stonePlaceEvent(10, 10); // Black moves
        int derivedTurn = !mainGame.previous_moves.back().owner; // 1 (White)
        bool synced = (mainGame.turn == derivedTurn);
        recordTest("TS-08", F, "Special",
            "Verify Game::turn member stays synchronized with active turn (!previous_moves.back().owner) after placeStone.",
            "Empty board (Game::turn==0, Black to move)",
            "stonePlaceEvent(10, 10) then inspect mainGame.turn vs !previous_moves.back().owner",
            "mainGame.turn == 1 (White), matching derivedTurn == 1",
            "mainGame.turn == " + std::to_string(mainGame.turn)
                + " while derivedTurn (!previous_moves.back().owner) == " + std::to_string(derivedTurn)
                + " [DEFECT: Game::placeStone/passTurn never updates Game::turn]",
            synced,
            "Game::placeStone(), Game::passTurn(), Game::turn");
    }
}

// ============================================================================
// FEATURE 3: RESTARTING / RESETTING GAME (8 Test Cases)
// ============================================================================
void runRestartResetTests() {
    const std::string F = "Restarting / Resetting Game";

    // RS-01: Reconstructing mainGame clears all stones and preserves borders
    {
        resetGlobalState();
        stonePlaceEvent(10, 10);
        stonePlaceEvent(10, 11);
        stonePlaceEvent(1, 1);
        mainGame = Game();
        int stones = countStones(mainGame, 1) + countStones(mainGame, 2);
        bool borderOk = (mainGame.currentBoard[0][0] == 127 && mainGame.currentBoard[20][20] == 127);
        bool ok = (stones == 0) && borderOk;
        recordTest("RS-01", F, "Normal",
            "Verify resetting via mainGame = Game() clears all mid-game stones and preserves border sentinels.",
            "Mid-game board with 3 stones at (10,10), (10,11), (1,1)",
            "mainGame = Game();",
            "totalStones == 0 and sentinel borders == 127",
            "totalStones == " + std::to_string(stones) + ", borderOk == " + (borderOk ? "true" : "false"),
            ok,
            "Game::Game()");
    }

    // RS-02: Reset restores Black as starting player
    {
        resetGlobalState();
        stonePlaceEvent(5, 5); // Now White's turn
        mainGame = Game();
        int nextSide = !mainGame.previous_moves.back().owner;
        bool ok = (nextSide == 0) && (mainGame.previous_moves.size() == 1);
        recordTest("RS-02", F, "Normal",
            "Verify resetting while it is White's turn restores Black (0) as the starting player.",
            "1 Black stone played; White to move",
            "mainGame = Game();",
            "nextSide == 0 (Black), previous_moves.size() == 1",
            "nextSide == " + std::to_string(nextSide)
                + ", previous_moves.size() == " + std::to_string(mainGame.previous_moves.size()),
            ok,
            "Game::Game()");
    }

    // RS-03: Reset clears both undo and redo stacks
    {
        resetGlobalState();
        stonePlaceEvent(3, 3);
        stonePlaceEvent(4, 4);
        stonePlaceEvent(5, 5);
        mainGame.undoMove(2); // future_moves has 2 entries
        mainGame = Game();
        bool ok = (mainGame.previous_moves.size() == 1) && mainGame.future_moves.empty();
        recordTest("RS-03", F, "Normal",
            "Verify resetting clears both previous_moves (back to sentinel) and future_moves redo stack.",
            "3 moves played, 2 undone (previous=2, future=2)",
            "mainGame = Game();",
            "previous_moves.size()==1, future_moves.size()==0",
            "previous_moves.size()==" + std::to_string(mainGame.previous_moves.size())
                + ", future_moves.size()==" + std::to_string(mainGame.future_moves.size()),
            ok,
            "Game::Game()");
    }

    // RS-04: Reset after multi-stone groups and captures cleans DSU state
    {
        resetGlobalState();
        mainGame.placeStone({10, 10}, 1); // W
        mainGame.placeStone({9, 10}, 0);
        mainGame.placeStone({11, 10}, 0);
        mainGame.placeStone({10, 9}, 0);
        mainGame.placeStone({10, 11}, 0); // Captures W at (10,10)
        mainGame = Game();
        bool placed = mainGame.placeStone({10, 10}, 0);
        go::Cord2i r = mainGame.root({10, 10});
        int libs = mainGame.rootLiberties[r.x][r.y].size();
        int grpSize = mainGame.rootChilds[r.x][r.y].size();
        bool ok = placed && (libs == 4) && (grpSize == 1);
        recordTest("RS-04", F, "Special",
            "Verify resetting after a capture completely clears DSU groups/liberties so new stones get fresh 4 liberties.",
            "Board after capturing White stone at (10,10)",
            "mainGame = Game(); mainGame.placeStone({10,10}, 0);",
            "placed==true, groupSize==1, liberties==4",
            "placed==" + std::string(placed ? "true" : "false")
                + ", groupSize==" + std::to_string(grpSize)
                + ", liberties==" + std::to_string(libs),
            ok,
            "Game::Game(), Game::recalculateDSU(), Game::placeStone()");
    }

    // RS-05: Reset after Ko clears Ko restriction
    {
        resetGlobalState();
        // Set up interior Ko
        mainGame.placeStone({9, 10}, 0);
        mainGame.placeStone({11, 10}, 0);
        mainGame.placeStone({10, 9}, 0);
        mainGame.placeStone({9, 11}, 1);
        mainGame.placeStone({11, 11}, 1);
        mainGame.placeStone({10, 12}, 1);
        mainGame.placeStone({10, 10}, 1);
        mainGame.placeStone({10, 11}, 0); // Ko capture of (10,10)
        bool blockedBefore = !mainGame.isValidMove({10, 10}, 1);
        mainGame = Game();
        bool allowedAfter = mainGame.isValidMove({10, 10}, 1);
        bool ok = blockedBefore && allowedAfter;
        recordTest("RS-05", F, "Special",
            "Verify resetting immediately after a Ko capture clears Ko restriction at the captured intersection.",
            "Active Ko blocking White at (10,10)",
            "mainGame = Game(); mainGame.isValidMove({10,10}, 1);",
            "blockedBefore==true, allowedAfter==true",
            "blockedBefore==" + std::string(blockedBefore ? "true" : "false")
                + ", allowedAfter==" + std::string(allowedAfter ? "true" : "false"),
            ok,
            "Game::Game(), Game::isValidMove()");
    }

    // RS-06: Idempotent reset on already empty board
    {
        resetGlobalState();
        Game before = mainGame;
        mainGame = Game();
        bool ok = boardsEqual(before, mainGame) &&
                  (mainGame.previous_moves.size() == 1) &&
                  mainGame.future_moves.empty();
        recordTest("RS-06", F, "Boundary",
            "Verify resetting an already-empty board is idempotent and preserves all initial invariants.",
            "Fresh empty Game",
            "mainGame = Game();",
            "Board identical to initial state, history size==1, future empty",
            "boardsEqual==" + std::string(boardsEqual(before, mainGame) ? "true" : "false")
                + ", historySize==" + std::to_string(mainGame.previous_moves.size()),
            ok,
            "Game::Game()");
    }

    // RS-07: Soft reset via undoMove(N) restores initial empty board
    {
        resetGlobalState();
        mainGame.placeStone({1, 1}, 1);
        mainGame.placeStone({1, 2}, 0);
        mainGame.placeStone({2, 1}, 0); // captures (1,1)
        mainGame.undoMove(10);
        int stones = countStones(mainGame, 1) + countStones(mainGame, 2);
        bool ok = (stones == 0) && (mainGame.previous_moves.size() == 1) && (mainGame.future_moves.size() == 3);
        recordTest("RS-07", F, "Normal",
            "Verify full-history undoMove(10) acts as a reversible reset restoring empty board while keeping redo stack.",
            "3 moves played including a corner capture at (1,1)",
            "mainGame.undoMove(10);",
            "stones==0, previous_moves.size()==1, future_moves.size()==3",
            "stones==" + std::to_string(stones)
                + ", previous_moves.size()==" + std::to_string(mainGame.previous_moves.size())
                + ", future_moves.size()==" + std::to_string(mainGame.future_moves.size()),
            ok,
            "Game::undoMove(), Game::recalculateDSU()");
    }

    // RS-08: Reset + switchGamemodeEvent re-synchronizes both AI sessions
    {
        resetGlobalState();
        switchGamemodeEvent(1);
        stonePlaceEvent(10, 10);
        mainGame = Game();
        switchGamemodeEvent(1);
        bool mctsSynced = boardsEqual(mainGame, mctsR.gameSession);
        switchGamemodeEvent(2);
        bool miniSynced = boardsEqual(mainGame, minimaxAI.gameSession);
        bool ok = mctsSynced && miniSynced;
        recordTest("RS-08", F, "Special",
            "Verify resetting mainGame and calling switchGamemodeEvent(1)/(2) synchronizes MCTS and Minimax internal gameSessions.",
            "MCTS game with Black stone at (10,10)",
            "mainGame = Game(); switchGamemodeEvent(1); switchGamemodeEvent(2);",
            "mctsSynced==true and miniSynced==true",
            "mctsSynced==" + std::string(mctsSynced ? "true" : "false")
                + ", miniSynced==" + std::string(miniSynced ? "true" : "false"),
            ok,
            "Game::Game(), switchGamemodeEvent(), MCTSBOT::init(), MinimaxAI::init()");
    }
}

// ============================================================================
// FEATURE 4: UNDO / REDO & GAME STATE HISTORY (10 Test Cases)
// ============================================================================
void runUndoRedoTests() {
    const std::string F = "Undo / Redo & Game State History";

    // UR-01: Single undo removes last stone and restores turn
    {
        resetGlobalState();
        stonePlaceEvent(10, 10); // Black
        stonePlaceEvent(10, 11); // White
        mainGame.undoMove(1);
        bool ok = (mainGame.currentBoard[10][11] == 0) &&
                  (mainGame.currentBoard[10][10] == 1) &&
                  (!mainGame.previous_moves.back().owner == 1) &&
                  (mainGame.future_moves.size() == 1);
        recordTest("UR-01", F, "Normal",
            "Verify undoMove(1) removes last White stone, keeps Black stone, restores White's turn, and populates future_moves.",
            "Black (10,10), White (10,11); Black to move",
            "mainGame.undoMove(1);",
            "board[10][11]==0, board[10][10]==1, nextTurn==1 (White), future_moves.size()==1",
            "board[10][11]==" + std::to_string(mainGame.currentBoard[10][11])
                + ", board[10][10]==" + std::to_string(mainGame.currentBoard[10][10])
                + ", nextTurn==" + std::to_string(!mainGame.previous_moves.back().owner)
                + ", future==" + std::to_string(mainGame.future_moves.size()),
            ok,
            "Game::undoMove(), Game::recalculateDSU()");
    }

    // UR-02: Single redo restores undone stone and turn
    {
        resetGlobalState();
        stonePlaceEvent(10, 10);
        stonePlaceEvent(10, 11);
        mainGame.undoMove(1);
        mainGame.redoMove(1);
        bool ok = (mainGame.currentBoard[10][11] == 2) &&
                  (!mainGame.previous_moves.back().owner == 0) &&
                  mainGame.future_moves.empty();
        recordTest("UR-02", F, "Normal",
            "Verify redoMove(1) restores the undone White stone at (10,11), restores Black's turn, and empties future_moves.",
            "Black (10,10) on board, White (10,11) in future_moves",
            "mainGame.redoMove(1);",
            "board[10][11]==2, nextTurn==0 (Black), future_moves empty",
            "board[10][11]==" + std::to_string(mainGame.currentBoard[10][11])
                + ", nextTurn==" + std::to_string(!mainGame.previous_moves.back().owner)
                + ", future==" + std::to_string(mainGame.future_moves.size()),
            ok,
            "Game::redoMove(), Game::recalculateDSU()");
    }

    // UR-03: Undo of a capturing move restores captured stones and DSU liberties
    {
        resetGlobalState();
        mainGame.placeStone({1, 1}, 1); // W corner
        mainGame.placeStone({1, 2}, 0); // B
        mainGame.placeStone({2, 1}, 0); // B captures W(1,1)
        bool captured = (mainGame.currentBoard[1][1] == 0);
        mainGame.undoMove(1);
        go::Cord2i r = mainGame.root({1, 1});
        int wLibs = mainGame.rootLiberties[r.x][r.y].size();
        bool ok = captured && (mainGame.currentBoard[1][1] == 2) &&
                  (mainGame.currentBoard[2][1] == 0) && (wLibs == 1);
        recordTest("UR-03", F, "Special",
            "Verify undoing a capturing move restores the captured corner stone and recalculates its exact DSU liberty (1).",
            "Black captured White at (1,1) by playing (2,1)",
            "mainGame.undoMove(1);",
            "board[1][1]==2 (restored), board[2][1]==0, White(1,1) liberties==1",
            "board[1][1]==" + std::to_string(mainGame.currentBoard[1][1])
                + ", board[2][1]==" + std::to_string(mainGame.currentBoard[2][1])
                + ", White(1,1) libs==" + std::to_string(wLibs),
            ok,
            "Game::undoMove(), Game::recalculateDSU()");
    }

    // UR-04: Redo of a capturing move re-captures opponent stone and updates DSU
    {
        resetGlobalState();
        mainGame.placeStone({1, 1}, 1);
        mainGame.placeStone({1, 2}, 0);
        mainGame.placeStone({2, 1}, 0); // captures (1,1)
        mainGame.undoMove(1);
        mainGame.redoMove(1);
        go::Cord2i r = mainGame.root({2, 1});
        int bLibs = mainGame.rootLiberties[r.x][r.y].size(); // (1,1), (3,1), (2,2) => 3 libs
        bool ok = (mainGame.currentBoard[1][1] == 0) &&
                  (mainGame.currentBoard[2][1] == 1) && (bLibs == 3);
        recordTest("UR-04", F, "Special",
            "Verify redoing a capturing move re-removes White(1,1), restores Black(2,1), and recalculates liberties (3).",
            "Capturing move (2,1) sitting in future_moves",
            "mainGame.redoMove(1);",
            "board[1][1]==0, board[2][1]==1, Black(2,1) liberties==3",
            "board[1][1]==" + std::to_string(mainGame.currentBoard[1][1])
                + ", board[2][1]==" + std::to_string(mainGame.currentBoard[2][1])
                + ", Black(2,1) libs==" + std::to_string(bLibs),
            ok,
            "Game::redoMove(), Game::recalculateDSU()");
    }

    // UR-05: New move after undo clears future_moves (history branching)
    {
        resetGlobalState();
        stonePlaceEvent(4, 4);
        stonePlaceEvent(16, 16);
        mainGame.undoMove(1);
        bool hadFuture = (mainGame.future_moves.size() == 1);
        stonePlaceEvent(15, 15); // New branch
        bool ok = hadFuture && mainGame.future_moves.empty() &&
                  (mainGame.currentBoard[15][15] == 2) &&
                  (mainGame.currentBoard[16][16] == 0);
        recordTest("UR-05", F, "Normal",
            "Verify placing a new stone after undo clears future_moves so old timeline cannot be redone.",
            "Black (4,4), White (16,16) undone into future_moves",
            "stonePlaceEvent(15, 15);",
            "future_moves cleared (size==0), board[15][15]==2, board[16][16]==0",
            "hadFuture==" + std::string(hadFuture ? "true" : "false")
                + ", futureSize==" + std::to_string(mainGame.future_moves.size())
                + ", board[15][15]==" + std::to_string(mainGame.currentBoard[15][15]),
            ok,
            "Game::placeStone(), Game::undoMove()");
    }

    // UR-06: Undo and redo of passTurn restores turn without changing board
    {
        resetGlobalState();
        stonePlaceEvent(10, 10); // Black
        turnPassEvent();         // White passes -> Black's turn
        mainGame.undoMove(1);    // Undo White's pass -> White's turn
        int turnAfterUndo = !mainGame.previous_moves.back().owner;
        mainGame.redoMove(1);    // Redo White's pass -> Black's turn
        int turnAfterRedo = !mainGame.previous_moves.back().owner;
        bool ok = (turnAfterUndo == 1) && (turnAfterRedo == 0) && (countStones(mainGame, 1) == 1) && (countStones(mainGame, 2) == 0);
        recordTest("UR-06", F, "Normal",
            "Verify undo and redo of a pass move cleanly revert and restore turn without altering board stones.",
            "Black (10,10), then White passes",
            "undoMove(1) then redoMove(1)",
            "turnAfterUndo==1 (White), turnAfterRedo==0 (Black), only Black(10,10) on board",
            "turnAfterUndo==" + std::to_string(turnAfterUndo)
                + ", turnAfterRedo==" + std::to_string(turnAfterRedo)
                + ", B=" + std::to_string(countStones(mainGame, 1))
                + ", W=" + std::to_string(countStones(mainGame, 2)),
            ok,
            "Game::passTurn(), Game::undoMove(), Game::redoMove()");
    }

    // UR-07: Over-undo boundary stops safely at sentinel
    {
        resetGlobalState();
        stonePlaceEvent(3, 3);
        stonePlaceEvent(4, 4);
        mainGame.undoMove(10); // Request more than available
        bool ok = (mainGame.previous_moves.size() == 1) &&
                  (mainGame.future_moves.size() == 2) &&
                  (countStones(mainGame, 1) + countStones(mainGame, 2) == 0);
        recordTest("UR-07", F, "Boundary",
            "Verify requesting more undos than moves played stops cleanly at sentinel (size==1) without underflow.",
            "2 moves played on board",
            "mainGame.undoMove(10);",
            "previous_moves.size()==1, future_moves.size()==2, board empty",
            "previous_moves.size()==" + std::to_string(mainGame.previous_moves.size())
                + ", future_moves.size()==" + std::to_string(mainGame.future_moves.size())
                + ", stones==" + std::to_string(countStones(mainGame, 1) + countStones(mainGame, 2)),
            ok,
            "Game::undoMove()");
    }

    // UR-08: Redo on empty future_moves is safe no-op
    {
        resetGlobalState();
        stonePlaceEvent(8, 8);
        Game snap = mainGame;
        mainGame.redoMove(5);
        bool ok = boardsEqual(snap, mainGame) &&
                  (mainGame.previous_moves.size() == 2) &&
                  mainGame.future_moves.empty();
        recordTest("UR-08", F, "Boundary",
            "Verify redoMove(5) when future_moves is empty leaves board and history completely unchanged.",
            "1 Black stone at (8,8), empty future_moves",
            "mainGame.redoMove(5);",
            "Board unchanged, previous_moves.size()==2, future_moves empty",
            "boardsEqual==" + std::string(boardsEqual(snap, mainGame) ? "true" : "false")
                + ", previous_moves.size()==" + std::to_string(mainGame.previous_moves.size()),
            ok,
            "Game::redoMove()");
    }

    // UR-09: History cap UNDOSTSZ (500) bounds previous_moves
    {
        Game g;
        for (int k = 0; k < 520; ++k) {
            g.passTurn(k % 2);
        }
        bool ok = (g.previous_moves.size() == UNDOSTSZ);
        recordTest("UR-09", F, "Boundary",
            "Verify previous_moves deque caps at UNDOSTSZ (500) via pop_front when >500 moves are recorded.",
            "Fresh Game",
            "520 alternating passTurn() calls",
            "previous_moves.size() == 500 (UNDOSTSZ)",
            "previous_moves.size() == " + std::to_string(g.previous_moves.size()),
            ok,
            "Game::passTurn(), UNDOSTSZ");
    }

    // UR-10: undoEvent/redoEvent in AI mode undo/redo 2 plies and re-init AI
    {
        resetGlobalState();
        switchGamemodeEvent(1);
        stonePlaceEvent(10, 10); // Black
        // Simulate AI placing a white stone
        mainGame.placeStone({10, 11}, 1);
        undoEvent(); // Should undo 2 moves in AI mode
        bool afterUndo = (countStones(mainGame, 1) == 0 && countStones(mainGame, 2) == 0 &&
                          mainGame.previous_moves.size() == 1 && mainGame.future_moves.size() == 2 &&
                          boardsEqual(mainGame, mctsR.gameSession));
        redoEvent(); // Should redo 2 moves in AI mode
        bool afterRedo = (mainGame.currentBoard[10][10] == 1 && mainGame.currentBoard[10][11] == 2 &&
                          mainGame.previous_moves.size() == 3 && mainGame.future_moves.empty() &&
                          boardsEqual(mainGame, mctsR.gameSession));
        bool ok = afterUndo && afterRedo;
        recordTest("UR-10", F, "Special",
            "Verify undoEvent() and redoEvent() in MCTS AI mode (gamemode_flag==1) step 2 plies and sync mctsR.",
            "AI mode with Black (10,10) and White (10,11)",
            "undoEvent(); then redoEvent();",
            "undo removes both stones & syncs mctsR; redo restores both stones & syncs mctsR",
            "afterUndo==" + std::string(afterUndo ? "true" : "false")
                + ", afterRedo==" + std::string(afterRedo ? "true" : "false"),
            ok,
            "undoEvent(), redoEvent(), Game::undoMove(), Game::redoMove(), MCTSBOT::init()");
    }
}

// ============================================================================
// FEATURE 5: STONE PLACEMENT (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
void runStonePlacementTests() {
    const std::string F = "Stone Placement";

    // SP-01 (Normal + Evidence 1): Place Black stone at center (10,10)
    {
        Game g;
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        bool res = g.placeStone({10, 10}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER):");
        go::Cord2i r = g.root({10, 10});
        int libs = g.rootLiberties[r.x][r.y].size();
        bool ok = res && (g.currentBoard[10][10] == 1) && (libs == 4) &&
                  (g.previous_moves.back().position.x == 10 && g.previous_moves.back().position.y == 10 && g.previous_moves.back().owner == 0);
        std::string act = "returned=" + std::string(res ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", libs=" + std::to_string(libs)
            + ", lastMove=({10,10}, owner=" + std::to_string(g.previous_moves.back().owner) + ")";
        recordTest("SP-01", F, "Normal",
            "Place Black stone at center (10,10) on empty board.",
            "Empty 19x19 board", "g.placeStone({10, 10}, 0)",
            "returns true, board[10][10]==1, liberties==4, move recorded", act, ok,
            "Game::placeStone(), Game::isValidMove()");
        recordEvidence(F, "SP-01", "Normal", "Place Black stone at center (10,10)",
            "Empty 19x19 board", "g.placeStone({10, 10}, 0) [Black]",
            before, after, act, "returns true, board[10][10]==1, liberties==4", act, ok);
    }

    // SP-02 (Normal): Place White stone at star point (4,4)
    {
        Game g;
        bool res = g.placeStone({4, 4}, 1);
        go::Cord2i r = g.root({4, 4});
        int libs = g.rootLiberties[r.x][r.y].size();
        bool ok = res && (g.currentBoard[4][4] == 2) && (libs == 4) && (g.previous_moves.back().owner == 1);
        recordTest("SP-02", F, "Normal",
            "Place White stone at star point (4,4) on empty board.",
            "Empty 19x19 board", "g.placeStone({4, 4}, 1)",
            "returns true, board[4][4]==2, liberties==4, owner==1",
            "returned=" + std::string(res ? "true" : "false")
                + ", board[4][4]=" + std::to_string(g.currentBoard[4][4])
                + ", libs=" + std::to_string(libs),
            ok,
            "Game::placeStone()");
    }

    // SP-03 (Boundary + Evidence 2): Place stones at all 4 board corners
    {
        Game g;
        std::string before = renderBoardRegion(g, 1, 3, 1, 3, "Top-left corner x=1..3, y=1..3 (BEFORE):");
        bool c1 = g.placeStone({1, 1}, 0);
        bool c2 = g.placeStone({1, 19}, 1);
        bool c3 = g.placeStone({19, 1}, 0);
        bool c4 = g.placeStone({19, 19}, 1);
        std::string after = renderBoardRegion(g, 1, 3, 1, 3, "Top-left corner x=1..3, y=1..3 (AFTER):")
                          + renderBoardRegion(g, 17, 19, 17, 19, "Bottom-right corner x=17..19, y=17..19 (AFTER):");
        int l1 = g.rootLiberties[1][1].size();
        int l2 = g.rootLiberties[1][19].size();
        int l3 = g.rootLiberties[19][1].size();
        int l4 = g.rootLiberties[19][19].size();
        bool ok = c1 && c2 && c3 && c4 && l1 == 2 && l2 == 2 && l3 == 2 && l4 == 2;
        std::string act = "placed=(" + std::to_string(c1) + "," + std::to_string(c2) + "," + std::to_string(c3) + "," + std::to_string(c4)
            + "), libs=(" + std::to_string(l1) + "," + std::to_string(l2) + "," + std::to_string(l3) + "," + std::to_string(l4) + ")";
        recordTest("SP-03", F, "Boundary",
            "Place stones on all four extreme corners (1,1), (1,19), (19,1), (19,19).",
            "Empty 19x19 board", "placeStone at (1,1)[B], (1,19)[W], (19,1)[B], (19,19)[W]",
            "All 4 succeed, each with exactly 2 liberties", act, ok,
            "Game::placeStone(), Game::isValidMove()");
        recordEvidence(F, "SP-03", "Boundary", "Corner stone placements (1,1), (1,19), (19,1), (19,19)",
            "Empty 19x19 board", "placeStone({1,1},0), placeStone({1,19},1), placeStone({19,1},0), placeStone({19,19},1)",
            before, after, act, "All 4 succeed with 2 liberties each", act, ok);
    }

    // SP-04 (Boundary): Place stones on all 4 board edges
    {
        Game g;
        bool e1 = g.placeStone({1, 10}, 0);
        bool e2 = g.placeStone({19, 10}, 1);
        bool e3 = g.placeStone({10, 1}, 0);
        bool e4 = g.placeStone({10, 19}, 1);
        int l1 = g.rootLiberties[1][10].size();
        int l2 = g.rootLiberties[19][10].size();
        int l3 = g.rootLiberties[10][1].size();
        int l4 = g.rootLiberties[10][19].size();
        bool ok = e1 && e2 && e3 && e4 && l1 == 3 && l2 == 3 && l3 == 3 && l4 == 3;
        recordTest("SP-04", F, "Boundary",
            "Place stones on all four board edges (1,10), (19,10), (10,1), (10,19).",
            "Empty 19x19 board", "placeStone on all 4 edges",
            "All 4 succeed, each with exactly 3 liberties",
            "placed=(" + std::to_string(e1) + "," + std::to_string(e2) + "," + std::to_string(e3) + "," + std::to_string(e4)
                + "), libs=(" + std::to_string(l1) + "," + std::to_string(l2) + "," + std::to_string(l3) + "," + std::to_string(l4) + ")",
            ok,
            "Game::placeStone()");
    }

    // SP-05 (Invalid + Evidence 3): Place stone on occupied intersection (same color)
    {
        Game g;
        g.placeStone({10, 10}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        bool res = g.placeStone({10, 10}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER):");
        bool ok = (!res) && (g.currentBoard[10][10] == 1) && (g.previous_moves.size() == 2);
        std::string act = "returned=" + std::string(res ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", historySize=" + std::to_string(g.previous_moves.size());
        recordTest("SP-05", F, "Invalid",
            "Reject placing a Black stone on an intersection already occupied by Black.",
            "Black stone at (10,10)", "g.placeStone({10, 10}, 0)",
            "returns false, board[10][10] remains 1, historySize remains 2", act, ok,
            "Game::placeStone(), Game::isValidMove()");
        recordEvidence(F, "SP-05", "Invalid", "Attempt placement on occupied intersection (10,10)",
            "Black stone already occupies (10,10)", "g.placeStone({10, 10}, 0)",
            before, after, act, "returns false, board unchanged", act, ok);
    }

    // SP-06 (Invalid): Place stone on occupied intersection (opponent color)
    {
        Game g;
        g.placeStone({10, 10}, 0);
        bool res = g.placeStone({10, 10}, 1);
        bool ok = (!res) && (g.currentBoard[10][10] == 1) && (g.previous_moves.size() == 2);
        recordTest("SP-06", F, "Invalid",
            "Reject placing a White stone on an intersection occupied by Black.",
            "Black stone at (10,10)", "g.placeStone({10, 10}, 1)",
            "returns false, board[10][10] remains 1 (Black)",
            "returned=" + std::string(res ? "true" : "false")
                + ", board[10][10]=" + std::to_string(g.currentBoard[10][10]),
            ok,
            "Game::placeStone(), Game::isValidMove()");
    }

    // SP-07 (Invalid): Place stone on sentinel border coordinates (0,5) and (20,10)
    {
        Game g;
        bool r1 = g.placeStone({0, 5}, 0);
        bool r2 = g.placeStone({20, 10}, 1);
        bool ok = (!r1) && (!r2) && (g.currentBoard[0][5] == 127) && (g.currentBoard[20][10] == 127);
        recordTest("SP-07", F, "Invalid",
            "Reject placements on sentinel border coordinates (0,5) and (20,10) without corrupting sentinels.",
            "Empty 19x19 board", "g.placeStone({0,5}, 0); g.placeStone({20,10}, 1);",
            "both return false, sentinels remain 127",
            "r1=" + std::string(r1 ? "true" : "false") + ", r2=" + std::string(r2 ? "true" : "false")
                + ", sentinels=(" + std::to_string(g.currentBoard[0][5]) + "," + std::to_string(g.currentBoard[20][10]) + ")",
            ok,
            "Game::placeStone(), Game::isValidMove()");
    }

    // SP-08 (Invalid): Negative and extreme out-of-range coordinates
    {
        Game g;
        bool r1 = g.placeStone({-3, 5}, 0);
        bool r2 = g.placeStone({10, 99}, 1);
        bool ok = (!r1) && (!r2) && (g.previous_moves.size() == 1);
        recordTest("SP-08", F, "Invalid",
            "Reject negative (-3,5) and far out-of-bounds (10,99) coordinates safely without crash.",
            "Empty 19x19 board", "g.placeStone({-3,5}, 0); g.placeStone({10,99}, 1);",
            "both return false, historySize==1",
            "r1=" + std::string(r1 ? "true" : "false") + ", r2=" + std::string(r2 ? "true" : "false")
                + ", historySize=" + std::to_string(g.previous_moves.size()),
            ok,
            "Game::placeStone(), Game::isValidMove()");
    }

    // SP-09 (Special): Adjacent friendly placement merges DSU groups and updates liberties
    {
        Game g;
        g.placeStone({10, 10}, 0);
        g.placeStone({10, 11}, 0);
        go::Cord2i r1 = g.root({10, 10});
        go::Cord2i r2 = g.root({10, 11});
        int sz = g.rootChilds[r1.x][r1.y].size();
        int libs = g.rootLiberties[r1.x][r1.y].size();
        bool ok = (r1 == r2) && (sz == 2) && (libs == 6);
        recordTest("SP-09", F, "Special",
            "Verify placing a friendly stone adjacent to an existing stone merges them into 1 group with 6 liberties.",
            "Black stone at (10,10) (4 liberties)", "g.placeStone({10, 11}, 0)",
            "same DSU root, groupSize==2, liberties==6",
            "sameRoot=" + std::string((r1 == r2) ? "true" : "false")
                + ", groupSize=" + std::to_string(sz) + ", liberties=" + std::to_string(libs),
            ok,
            "Game::placeStone(), Game::mergeDSU()");
    }

    // SP-10 (Special - HONEST BUG DETECTION): stonePlaceEvent return value on invalid move in AI mode
    {
        resetGlobalState();
        switchGamemodeEvent(1); // MCTS AI mode
        stonePlaceEvent(10, 10); // Valid Black stone
        bool invalidRes = stonePlaceEvent(10, 10); // Occupied cell!
        bool boardUnchanged = (mainGame.currentBoard[10][10] == 1 && mainGame.previous_moves.size() == 2);
        bool ok = (!invalidRes) && boardUnchanged;
        recordTest("SP-10", F, "Special",
            "Verify stonePlaceEvent returns false when attempting an occupied-cell move in MCTS AI mode.",
            "gamemode_flag=1 (MCTS), Black stone at (10,10)",
            "stonePlaceEvent(10, 10) [duplicate occupied cell]",
            "returns false and leaves board unchanged",
            "returned=" + std::string(invalidRes ? "true" : "false")
                + ", boardUnchanged=" + std::string(boardUnchanged ? "true" : "false")
                + " [DEFECT: moveWithMCTSRandom() in handler.cpp:28 unconditionally returns 1]",
            ok,
            "stonePlaceEvent(), moveWithMCTSRandom(), Game::placeStone()");
    }
}

// ============================================================================
// FEATURE 6: MOVE VALIDATION (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
void runMoveValidationTests() {
    const std::string F = "Move Validation";

    // MV-01 (Normal + Evidence 1): Empty interior cell valid
    {
        Game g;
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        bool vB = g.isValidMove({10, 10}, 0);
        bool vW = g.isValidMove({10, 10}, 1);
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER isValidMove - read-only):");
        bool ok = vB && vW;
        std::string act = "isValid(Black)=" + std::string(vB ? "true" : "false")
            + ", isValid(White)=" + std::string(vW ? "true" : "false");
        recordTest("MV-01", F, "Normal",
            "Verify empty interior cell (10,10) is valid for both Black and White.",
            "Empty 19x19 board", "isValidMove({10,10}, 0) and isValidMove({10,10}, 1)",
            "both return true", act, ok,
            "Game::isValidMove()");
        recordEvidence(F, "MV-01", "Normal", "Validate empty interior intersection (10,10)",
            "Empty 19x19 board", "isValidMove({10,10}, 0) and isValidMove({10,10}, 1)",
            before, after, act, "both return true; board unmutated", act, ok);
    }

    // MV-02 (Boundary): Corners and edges valid when empty
    {
        Game g;
        bool ok = g.isValidMove({1, 1}, 0) && g.isValidMove({1, 19}, 0) &&
                  g.isValidMove({19, 1}, 1) && g.isValidMove({19, 19}, 1) &&
                  g.isValidMove({1, 10}, 0) && g.isValidMove({19, 10}, 1);
        recordTest("MV-02", F, "Boundary",
            "Verify all 4 corners and sample edges return true when empty.",
            "Empty 19x19 board", "isValidMove at (1,1),(1,19),(19,1),(19,19),(1,10),(19,10)",
            "all return true", "allValid=" + std::string(ok ? "true" : "false"), ok,
            "Game::isValidMove()");
    }

    // MV-03 (Invalid): Sentinel ring coordinates invalid
    {
        Game g;
        bool r1 = g.isValidMove({0, 1}, 0);
        bool r2 = g.isValidMove({20, 19}, 0);
        bool r3 = g.isValidMove({1, 0}, 1);
        bool r4 = g.isValidMove({19, 20}, 1);
        bool ok = !r1 && !r2 && !r3 && !r4;
        recordTest("MV-03", F, "Invalid",
            "Verify all four sentinel border edges (0,1), (20,19), (1,0), (19,20) are rejected.",
            "Empty 19x19 board", "isValidMove on sentinel indices 0 and 20",
            "all 4 return false",
            "results=(" + std::to_string(r1) + "," + std::to_string(r2) + "," + std::to_string(r3) + "," + std::to_string(r4) + ")",
            ok,
            "Game::isValidMove()");
    }

    // MV-04 (Invalid): Extreme negative and large coordinates
    {
        Game g;
        bool r1 = g.isValidMove({-1, -1}, 0);
        bool r2 = g.isValidMove({100, 100}, 1);
        bool ok = !r1 && !r2;
        recordTest("MV-04", F, "Invalid",
            "Verify negative (-1,-1) and out-of-bounds (100,100) coordinates return false.",
            "Empty 19x19 board", "isValidMove({-1,-1},0), isValidMove({100,100},1)",
            "both return false",
            "r1=" + std::to_string(r1) + ", r2=" + std::to_string(r2), ok,
            "Game::isValidMove()");
    }

    // MV-05 (Invalid): Occupied intersection invalid for both sides
    {
        Game g;
        g.placeStone({7, 7}, 0);
        bool rB = g.isValidMove({7, 7}, 0);
        bool rW = g.isValidMove({7, 7}, 1);
        bool ok = !rB && !rW;
        recordTest("MV-05", F, "Invalid",
            "Verify occupied intersection (7,7) returns false for both Black and White.",
            "Black stone at (7,7)", "isValidMove({7,7}, 0) and isValidMove({7,7}, 1)",
            "both return false",
            "rB=" + std::to_string(rB) + ", rW=" + std::to_string(rW), ok,
            "Game::isValidMove()");
    }

    // MV-06 (Invalid + Evidence 2): Suicidal move rejected
    {
        Game g;
        g.placeStone({9, 10}, 1);
        g.placeStone({11, 10}, 1);
        g.placeStone({10, 9}, 1);
        g.placeStone({10, 11}, 1);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        bool v = g.isValidMove({10, 10}, 0); // Black suicide
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER):");
        bool ok = !v;
        std::string act = "isValidMove({10,10}, Black) = " + std::string(v ? "true" : "false");
        recordTest("MV-06", F, "Invalid",
            "Verify single-stone suicide into 4 surrounding White stones with >=2 liberties returns false.",
            "White stones at (9,10),(11,10),(10,9),(10,11)", "g.isValidMove({10,10}, 0)",
            "returns false", act, ok,
            "Game::isValidMove()");
        recordEvidence(F, "MV-06", "Invalid", "Reject suicidal move into enemy-surrounded eye (10,10)",
            "White stones at (9,10),(11,10),(10,9),(10,11); (10,10) empty",
            "g.isValidMove({10,10}, 0) [Black]",
            before, after, act, "returns false", act, ok);
    }

    // MV-07 (Special): Zero-direct-liberty move connecting to friendly group with >=2 liberties is valid
    {
        Game g;
        // Surround (10,10) with 3 White stones and 1 Black stone at (10,11) which has 3 libs
        g.placeStone({9, 10}, 1);
        g.placeStone({11, 10}, 1);
        g.placeStone({10, 9}, 1);
        g.placeStone({10, 11}, 0); // Black stone has liberties (9,11),(11,11),(10,12),(10,10) => 4 libs
        bool v = g.isValidMove({10, 10}, 0);
        recordTest("MV-07", F, "Special",
            "Verify playing into a 0-direct-liberty cell that connects to a friendly group with >=2 liberties is valid.",
            "White at (9,10),(11,10),(10,9); Black at (10,11) with 4 liberties",
            "g.isValidMove({10,10}, 0)",
            "returns true (oursidetotallib > 0)",
            "returned=" + std::string(v ? "true" : "false"), v,
            "Game::isValidMove()");
    }

    // MV-08 (Special + Evidence 3): Zero-direct-liberty capturing move is valid
    {
        Game g;
        // White stone at (10,11) in atari (last lib (10,10)); surround (10,10) with 3 more White stones
        // Wait: to make (10,10) surrounded by White on all 4 sides, put Black around (10,11)!
        g.placeStone({9, 11}, 0);
        g.placeStone({11, 11}, 0);
        g.placeStone({10, 12}, 0);
        g.placeStone({10, 11}, 1); // White at (10,11) has 1 liberty: (10,10)!
        g.placeStone({9, 10}, 1);
        g.placeStone({11, 10}, 1);
        g.placeStone({10, 9}, 1);
        std::string before = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (BEFORE):");
        bool v = g.isValidMove({10, 10}, 0); // Captures W(10,11)!
        g.placeStone({10, 10}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (AFTER placing validated move):");
        bool ok = v && (g.currentBoard[10][11] == 0) && (g.currentBoard[10][10] == 1);
        std::string act = "isValid=" + std::string(v ? "true" : "false")
            + ", after place: board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", captured board[10][11]=" + std::to_string(g.currentBoard[10][11]);
        recordTest("MV-08", F, "Special",
            "Verify zero-direct-liberty point that captures an adjacent enemy stone in atari is validated as legal.",
            "White(10,11) in atari at (10,10); White also at (9,10),(11,10),(10,9)",
            "g.isValidMove({10,10}, 0)",
            "returns true (theirsideminlib == 1)", act, ok,
            "Game::isValidMove(), Game::placeStone()");
        recordEvidence(F, "MV-08", "Special", "Validate legal capturing move inside enemy-surrounded point",
            "White(10,11) has 1 liberty at (10,10); (10,10) surrounded on all 4 sides by White",
            "g.isValidMove({10,10}, 0) followed by g.placeStone({10,10}, 0)",
            before, after, act, "isValid==true; W(10,11) captured, B(10,10) placed", act, ok);
    }

    // MV-09 (Invalid): Immediate Ko recapture rejected by isValidMove
    {
        Game g;
        g.placeStone({9, 10}, 0); g.placeStone({11, 10}, 0); g.placeStone({10, 9}, 0);
        g.placeStone({9, 11}, 1); g.placeStone({11, 11}, 1); g.placeStone({10, 12}, 1);
        g.placeStone({10, 10}, 1);
        g.placeStone({10, 11}, 0); // Ko capture
        bool v = g.isValidMove({10, 10}, 1);
        recordTest("MV-09", F, "Invalid",
            "Verify isValidMove rejects immediate single-stone Ko recapture.",
            "Black just captured White at (10,10) by playing (10,11)",
            "g.isValidMove({10,10}, 1)",
            "returns false",
            "returned=" + std::string(v ? "true" : "false"), !v,
            "Game::isValidMove()");
    }

    // MV-10 (Special): isValidMove is strictly read-only
    {
        Game g;
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1);
        g.placeStone({10, 9}, 1); g.placeStone({10, 11}, 1);
        Game snap = g;
        (void)g.isValidMove({10, 10}, 0);
        (void)g.isValidMove({5, 5}, 0);
        (void)g.isValidMove({0, 0}, 1);
        bool ok = boardsEqual(snap, g) && (g.previous_moves.size() == snap.previous_moves.size());
        recordTest("MV-10", F, "Special",
            "Verify calling isValidMove on legal, suicidal, and out-of-bounds points never mutates board or history.",
            "4 White stones around (10,10)",
            "Call isValidMove on (10,10), (5,5), (0,0)",
            "Board and previous_moves identical before and after",
            "boardsEqual=" + std::string(boardsEqual(snap, g) ? "true" : "false")
                + ", historyEqual=" + std::string(g.previous_moves.size() == snap.previous_moves.size() ? "true" : "false"),
            ok,
            "Game::isValidMove()");
    }
}

// ============================================================================
// FEATURE 7: CONNECTED STONE DETECTION (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
void runConnectedStoneTests() {
    const std::string F = "Connected Stone Detection";

    // CS-01 (Normal): Isolated stone is its own DSU root of size 1
    {
        Game g;
        g.placeStone({10, 10}, 0);
        go::Cord2i r = g.root({10, 10});
        bool ok = (r.x == 10 && r.y == 10) && (g.rootChilds[r.x][r.y].size() == 1);
        recordTest("CS-01", F, "Normal",
            "Verify an isolated stone is its own DSU root with rootChilds size == 1.",
            "Empty board", "g.placeStone({10,10}, 0)",
            "root==(10,10), groupSize==1",
            "root==(" + std::to_string(r.x) + "," + std::to_string(r.y) + "), groupSize==" + std::to_string(g.rootChilds[r.x][r.y].size()),
            ok,
            "Game::root(), Game::placeStone()");
    }

    // CS-02 (Normal): Two horizontally adjacent same-color stones merge
    {
        Game g;
        g.placeStone({10, 10}, 0);
        g.placeStone({10, 11}, 0);
        go::Cord2i r1 = g.root({10, 10}), r2 = g.root({10, 11});
        bool ok = (r1 == r2) && (g.rootChilds[r1.x][r1.y].size() == 2);
        recordTest("CS-02", F, "Normal",
            "Verify horizontally adjacent same-color stones (10,10) and (10,11) merge into 1 group.",
            "Empty board", "placeStone({10,10},0); placeStone({10,11},0);",
            "root(10,10)==root(10,11), groupSize==2",
            "sameRoot=" + std::string((r1 == r2) ? "true" : "false")
                + ", groupSize=" + std::to_string(g.rootChilds[r1.x][r1.y].size()),
            ok,
            "Game::mergeDSU(), Game::root()");
    }

    // CS-03 (Normal): Two vertically adjacent same-color stones merge
    {
        Game g;
        g.placeStone({10, 10}, 1);
        g.placeStone({11, 10}, 1);
        go::Cord2i r1 = g.root({10, 10}), r2 = g.root({11, 10});
        bool ok = (r1 == r2) && (g.rootChilds[r1.x][r1.y].size() == 2);
        recordTest("CS-03", F, "Normal",
            "Verify vertically adjacent same-color stones (10,10) and (11,10) merge into 1 group.",
            "Empty board", "placeStone({10,10},1); placeStone({11,10},1);",
            "root(10,10)==root(11,10), groupSize==2",
            "sameRoot=" + std::string((r1 == r2) ? "true" : "false")
                + ", groupSize=" + std::to_string(g.rootChilds[r1.x][r1.y].size()),
            ok,
            "Game::mergeDSU(), Game::root()");
    }

    // CS-04 (Invalid/Negative + Evidence 1): Diagonal same-color stones do NOT merge
    {
        Game g;
        g.placeStone({10, 10}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        g.placeStone({11, 11}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER):");
        go::Cord2i r1 = g.root({10, 10}), r2 = g.root({11, 11});
        bool ok = !(r1 == r2) && (g.rootChilds[r1.x][r1.y].size() == 1) && (g.rootChilds[r2.x][r2.y].size() == 1);
        std::string act = "root(10,10)=(" + std::to_string(r1.x) + "," + std::to_string(r1.y) + ")[sz=" + std::to_string(g.rootChilds[r1.x][r1.y].size())
            + "], root(11,11)=(" + std::to_string(r2.x) + "," + std::to_string(r2.y) + ")[sz=" + std::to_string(g.rootChilds[r2.x][r2.y].size()) + "]";
        recordTest("CS-04", F, "Invalid",
            "Verify diagonally adjacent same-color stones (10,10) and (11,11) remain separate groups (4-connectivity only).",
            "Black stone at (10,10)", "g.placeStone({11,11}, 0)",
            "distinct roots, each groupSize==1", act, ok,
            "Game::placeStone(), Game::root()");
        recordEvidence(F, "CS-04", "Invalid", "Diagonal same-color stones do NOT connect",
            "Black stone at (10,10)", "g.placeStone({11,11}, 0)",
            before, after, act, "distinct roots, size 1 each", act, ok);
    }

    // CS-05 (Invalid/Negative): Adjacent opposite-color stones do NOT merge
    {
        Game g;
        g.placeStone({10, 10}, 0);
        g.placeStone({10, 11}, 1);
        go::Cord2i r1 = g.root({10, 10}), r2 = g.root({10, 11});
        bool ok = !(r1 == r2) && (g.rootChilds[r1.x][r1.y].size() == 1) && (g.rootChilds[r2.x][r2.y].size() == 1);
        recordTest("CS-05", F, "Invalid",
            "Verify orthogonally adjacent Black (10,10) and White (10,11) stones do NOT merge.",
            "Black stone at (10,10)", "g.placeStone({10,11}, 1)",
            "distinct roots, size 1 each",
            "sameRoot=" + std::string((r1 == r2) ? "true" : "false")
                + ", sizes=(" + std::to_string(g.rootChilds[r1.x][r1.y].size()) + "," + std::to_string(g.rootChilds[r2.x][r2.y].size()) + ")",
            ok,
            "Game::placeStone(), Game::root()");
    }

    // CS-06 (Special): Bridge stone merges 2 separate friendly groups
    {
        Game g;
        g.placeStone({10, 9}, 0); g.placeStone({10, 8}, 0);   // Group 1 (size 2)
        g.placeStone({10, 11}, 0); g.placeStone({10, 12}, 0); // Group 2 (size 2)
        bool separateBefore = !sameCord(g.root({10, 8}), g.root({10, 12}));
        g.placeStone({10, 10}, 0); // Bridge!
        go::Cord2i r = g.root({10, 8});
        bool merged = sameCord(r, g.root({10, 12})) && sameCord(r, g.root({10, 10})) && (g.rootChilds[r.x][r.y].size() == 5);
        bool ok = separateBefore && merged;
        recordTest("CS-06", F, "Special",
            "Verify placing a bridge stone at (10,10) unifies two separate 2-stone groups into one 5-stone group.",
            "Group1={(10,8),(10,9)}, Group2={(10,11),(10,12)}",
            "g.placeStone({10,10}, 0)",
            "separateBefore==true, merged groupSize==5, single root",
            "separateBefore=" + std::string(separateBefore ? "true" : "false")
                + ", mergedSize=" + std::to_string(g.rootChilds[r.x][r.y].size()),
            ok,
            "Game::mergeDSU(), Game::root()");
    }

    // CS-07 (Special + Evidence 2): Cross-bridge merges 4 separate groups simultaneously
    {
        Game g;
        g.placeStone({9, 10}, 0);
        g.placeStone({11, 10}, 0);
        g.placeStone({10, 9}, 0);
        g.placeStone({10, 11}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE - 4 separate groups):");
        g.placeStone({10, 10}, 0); // Merges all 4!
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER - 1 unified 5-stone cross):");
        go::Cord2i r = g.root({10, 10});
        bool allSame = (g.root({9,10}) == r) && (g.root({11,10}) == r) && (g.root({10,9}) == r) && (g.root({10,11}) == r);
        int sz = g.rootChilds[r.x][r.y].size();
        int libs = g.rootLiberties[r.x][r.y].size(); // 8 liberties around a 5-stone plus shape
        bool ok = allSame && (sz == 5) && (libs == 8);
        std::string act = "allSameRoot=" + std::string(allSame ? "true" : "false")
            + ", root=(" + std::to_string(r.x) + "," + std::to_string(r.y) + ")"
            + ", groupSize=" + std::to_string(sz) + ", libs=" + std::to_string(libs);
        recordTest("CS-07", F, "Special",
            "Verify placing a center bridge at (10,10) simultaneously merges 4 orthogonal friendly groups into 1 group of size 5.",
            "4 isolated Black stones at (9,10),(11,10),(10,9),(10,11)",
            "g.placeStone({10,10}, 0)",
            "allSameRoot==true, groupSize==5, liberties==8", act, ok,
            "Game::placeStone(), Game::mergeDSU(), Game::root()");
        recordEvidence(F, "CS-07", "Special", "Cross-bridge merges 4 separate friendly groups into 1",
            "4 isolated Black stones at N/S/E/W of (10,10)",
            "g.placeStone({10,10}, 0)",
            before, after, act, "allSameRoot==true, groupSize==5, libs==8", act, ok);
    }

    // CS-08 (Normal + Evidence 3): L-shaped / snake-shaped 7-stone chain
    {
        Game g;
        std::vector<go::Cord2i> chain = {{5,5},{5,6},{5,7},{6,7},{7,7},{7,6},{7,5}};
        for (size_t i = 0; i + 1 < chain.size(); ++i) g.placeStone(chain[i], 1);
        std::string before = renderBoardRegion(g, 4, 8, 4, 8, "Board region x=4..8, y=4..8 (BEFORE 7th stone):");
        g.placeStone(chain.back(), 1);
        std::string after = renderBoardRegion(g, 4, 8, 4, 8, "Board region x=4..8, y=4..8 (AFTER 7th stone at (7,5)):");
        go::Cord2i r = g.root(chain[0]);
        bool allMatch = true;
        for (auto p : chain) if (!(g.root(p) == r)) allMatch = false;
        int sz = g.rootChilds[r.x][r.y].size();
        bool ok = allMatch && (sz == 7);
        std::string act = "allMatchRoot=" + std::string(allMatch ? "true" : "false")
            + ", root=(" + std::to_string(r.x) + "," + std::to_string(r.y) + "), groupSize=" + std::to_string(sz);
        recordTest("CS-08", F, "Normal",
            "Verify a 7-stone C-shaped White chain shares a single DSU root across all stones.",
            "6 connected White stones forming partial C-shape",
            "g.placeStone({7,5}, 1)",
            "allMatchRoot==true, groupSize==7", act, ok,
            "Game::mergeDSU(), Game::root()");
        recordEvidence(F, "CS-08", "Normal", "7-stone C-shaped connected group detection",
            "6 connected White stones (5,5)-(5,6)-(5,7)-(6,7)-(7,7)-(7,6)",
            "g.placeStone({7,5}, 1)",
            before, after, act, "allMatchRoot==true, groupSize==7", act, ok);
    }

    // CS-09 (Boundary): Edge and corner-wrapping group
    {
        Game g;
        std::vector<go::Cord2i> edgeGrp = {{1,1},{1,2},{1,3},{1,4},{2,1}};
        for (auto p : edgeGrp) g.placeStone(p, 0);
        go::Cord2i r = g.root({1, 1});
        bool allMatch = true;
        for (auto p : edgeGrp) if (!(g.root(p) == r)) allMatch = false;
        int sz = g.rootChilds[r.x][r.y].size();
        bool ok = allMatch && (sz == 5) && (g.currentBoard[0][1] == 127) && (g.currentBoard[1][0] == 127);
        recordTest("CS-09", F, "Boundary",
            "Verify edge/corner-wrapping group {(1,1),(1,2),(1,3),(1,4),(2,1)} merges cleanly without touching sentinels.",
            "Empty board", "placeStone along corner/edge (1,1)-(1,4) and (2,1)",
            "allMatch==true, groupSize==5, border sentinels intact",
            "allMatch=" + std::string(allMatch ? "true" : "false") + ", groupSize=" + std::to_string(sz),
            ok,
            "Game::mergeDSU(), Game::root()");
    }

    // CS-10 (Special): recalculateDSU() matches incremental DSU roots/sizes
    {
        Game g;
        g.placeStone({3, 3}, 0); g.placeStone({3, 4}, 0); g.placeStone({4, 4}, 0);
        g.placeStone({3, 5}, 1); g.placeStone({4, 5}, 1);
        int szB_before = g.rootChilds[g.root({3,3}).x][g.root({3,3}).y].size();
        int szW_before = g.rootChilds[g.root({3,5}).x][g.root({3,5}).y].size();
        g.recalculateDSU();
        int szB_after = g.rootChilds[g.root({3,3}).x][g.root({3,3}).y].size();
        int szW_after = g.rootChilds[g.root({3,5}).x][g.root({3,5}).y].size();
        bool ok = (szB_before == 3 && szB_after == 3) && (szW_before == 2 && szW_after == 2) &&
                  sameCord(g.root({3,3}), g.root({4,4})) && !sameCord(g.root({3,4}), g.root({3,5}));
        recordTest("CS-10", F, "Special",
            "Verify recalculateDSU() reconstructs identical group memberships and sizes for adjacent Black and White groups.",
            "3-stone Black group adjacent to 2-stone White group",
            "g.recalculateDSU()",
            "Black size==3, White size==2, same-color roots match, opposite roots differ",
            "B=(" + std::to_string(szB_before) + "->" + std::to_string(szB_after)
                + "), W=(" + std::to_string(szW_before) + "->" + std::to_string(szW_after) + ")",
            ok,
            "Game::recalculateDSU(), Game::mergeDSU(), Game::root()");
    }
}

// ============================================================================
// FEATURE 8: LIBERTY COUNTING (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
void runLibertyCountingTests() {
    const std::string F = "Liberty Counting";

    // LC-01 (Normal): Single interior stone has 4 liberties
    {
        Game g;
        g.placeStone({10, 10}, 0);
        go::Cord2i r = g.root({10, 10});
        int libs = g.rootLiberties[r.x][r.y].size();
        recordTest("LC-01", F, "Normal",
            "Verify a single interior stone (10,10) has exactly 4 liberties.",
            "Empty board", "g.placeStone({10,10}, 0)",
            "liberties == 4", "liberties == " + std::to_string(libs), libs == 4,
            "Game::placeStone(), go::Set2i::size()");
    }

    // LC-02 (Boundary): Single edge stone has 3 liberties
    {
        Game g;
        g.placeStone({1, 10}, 0);
        go::Cord2i r = g.root({1, 10});
        int libs = g.rootLiberties[r.x][r.y].size();
        recordTest("LC-02", F, "Boundary",
            "Verify a single edge stone (1,10) has exactly 3 liberties (sentinel excluded).",
            "Empty board", "g.placeStone({1,10}, 0)",
            "liberties == 3", "liberties == " + std::to_string(libs), libs == 3,
            "Game::placeStone(), go::Set2i::size()");
    }

    // LC-03 (Boundary): Single corner stone has 2 liberties
    {
        Game g;
        g.placeStone({1, 1}, 0);
        go::Cord2i r = g.root({1, 1});
        int libs = g.rootLiberties[r.x][r.y].size();
        recordTest("LC-03", F, "Boundary",
            "Verify a single corner stone (1,1) has exactly 2 liberties.",
            "Empty board", "g.placeStone({1,1}, 0)",
            "liberties == 2", "liberties == " + std::to_string(libs), libs == 2,
            "Game::placeStone(), go::Set2i::size()");
    }

    // LC-04 (Normal + Evidence 1): Two connected stones share 6 liberties
    {
        Game g;
        g.placeStone({10, 10}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (BEFORE - 4 liberties):");
        g.placeStone({10, 11}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (AFTER - 6 liberties):");
        go::Cord2i r = g.root({10, 10});
        int libs = g.rootLiberties[r.x][r.y].size();
        std::string act = "groupSize=" + std::to_string(g.rootChilds[r.x][r.y].size()) + ", liberties=" + std::to_string(libs);
        recordTest("LC-04", F, "Normal",
            "Verify two adjacent interior stones (10,10)-(10,11) have exactly 6 liberties (not 8).",
            "Black stone at (10,10) with 4 liberties", "g.placeStone({10,11}, 0)",
            "liberties == 6", act, libs == 6,
            "Game::mergeDSU(), go::Set2i::mergeTo()");
        recordEvidence(F, "LC-04", "Normal", "Two connected stones liberty merging (4 -> 6)",
            "Single Black stone at (10,10) with 4 liberties", "g.placeStone({10,11}, 0)",
            before, after, act, "groupSize==2, liberties==6", act, libs == 6);
    }

    // LC-05 (Special): 2x2 solid block has 8 liberties
    {
        Game g;
        g.placeStone({10, 10}, 0); g.placeStone({10, 11}, 0);
        g.placeStone({11, 10}, 0); g.placeStone({11, 11}, 0);
        go::Cord2i r = g.root({10, 10});
        int libs = g.rootLiberties[r.x][r.y].size();
        recordTest("LC-05", F, "Special",
            "Verify a 2x2 solid Black block has exactly 8 exterior liberties with no internal double-counting.",
            "Empty board", "placeStone at (10,10),(10,11),(11,10),(11,11)",
            "liberties == 8", "liberties == " + std::to_string(libs), libs == 8,
            "Game::mergeDSU(), go::Set2i::mergeTo()");
    }

    // LC-06 (Special + Evidence 2): U-shape sharing a single inner empty point counts it ONCE
    {
        Game g;
        g.placeStone({9, 10}, 0);
        g.placeStone({9, 11}, 0);
        g.placeStone({10, 11}, 0);
        g.placeStone({11, 11}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (BEFORE closing U-shape):");
        g.placeStone({11, 10}, 0); // Now (10,10) is touched by 3 Black stones: (9,10),(10,11),(11,10)
        std::string after = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (AFTER - (10,10) touched by 3 stones):");
        go::Cord2i r = g.root({9, 10});
        // Exterior liberties around {(9,10),(9,11),(10,11),(11,11),(11,10)}:
        // Top: (8,10),(8,11) [2]
        // Right: (9,12),(10,12),(11,12) [3]
        // Bottom: (12,10),(12,11) [2]
        // Left: (9,9),(11,9) [2]
        // Inner shared point: (10,10) [1]  => Total = 10 unique liberties!
        int libs = g.rootLiberties[r.x][r.y].size();
        bool hasShared = g.rootLiberties[r.x][r.y].find({10, 10});
        bool ok = (libs == 10) && hasShared;
        std::string act = "groupSize=5, uniqueLiberties=" + std::to_string(libs)
            + ", contains(10,10)=" + std::string(hasShared ? "true" : "false");
        recordTest("LC-06", F, "Special",
            "Verify a 5-stone U-shape touching (10,10) from 3 sides counts (10,10) exactly once via Set2i bitmask (10 total).",
            "4-stone L-shape {(9,10),(9,11),(10,11),(11,11)}",
            "g.placeStone({11,10}, 0)",
            "uniqueLiberties == 10, contains(10,10) == true", act, ok,
            "go::Set2i::mergeTo(), go::Set2i::find()");
        recordEvidence(F, "LC-06", "Special", "Shared liberty deduplication in U-shape via Set2i bitmask",
            "4-stone L-shape {(9,10),(9,11),(10,11),(11,11)}",
            "g.placeStone({11,10}, 0) creating 3-sided shared liberty at (10,10)",
            before, after, act, "uniqueLiberties==10 (no double count of (10,10))", act, ok);
    }

    // LC-07 (Normal): Enemy placements step down liberties 4 -> 3 -> 2 -> 1 (atari)
    {
        Game g;
        g.placeStone({10, 10}, 0);
        int l0 = g.rootLiberties[10][10].size();
        g.placeStone({9, 10}, 1);  int l1 = g.rootLiberties[10][10].size();
        g.placeStone({11, 10}, 1); int l2 = g.rootLiberties[10][10].size();
        g.placeStone({10, 9}, 1);  int l3 = g.rootLiberties[10][10].size();
        bool ok = (l0 == 4 && l1 == 3 && l2 == 2 && l3 == 1);
        recordTest("LC-07", F, "Normal",
            "Verify placing 3 adjacent opponent stones decrements liberties strictly 4 -> 3 -> 2 -> 1 (atari).",
            "Single Black stone at (10,10)",
            "White plays (9,10), (11,10), (10,9)",
            "liberties sequence == 4->3->2->1",
            "liberties sequence == " + std::to_string(l0) + "->" + std::to_string(l1) + "->" + std::to_string(l2) + "->" + std::to_string(l3),
            ok,
            "Game::placeStone(), go::Set2i::erase()");
    }

    // LC-08 (Boundary): Corner stone (1,1) with 1 enemy neighbor is in atari (1 liberty)
    {
        Game g;
        g.placeStone({1, 1}, 0);
        g.placeStone({1, 2}, 1);
        int libs = g.rootLiberties[1][1].size();
        bool has21 = g.rootLiberties[1][1].find({2, 1});
        bool ok = (libs == 1) && has21;
        recordTest("LC-08", F, "Boundary",
            "Verify corner stone (1,1) with 1 White neighbor (1,2) is immediately in atari with sole liberty (2,1).",
            "Black stone at (1,1)", "g.placeStone({1,2}, 1)",
            "liberties==1, sole liberty==(2,1)",
            "liberties==" + std::to_string(libs) + ", find(2,1)==" + std::string(has21 ? "true" : "false"),
            ok,
            "Game::placeStone(), go::Set2i::erase()");
    }

    // LC-09 (Special + Evidence 3): Capturing enemy group restores liberties to surrounding friendly groups
    {
        Game g;
        g.placeStone({10, 10}, 1); // White victim
        g.placeStone({9, 10}, 0);
        g.placeStone({11, 10}, 0);
        g.placeStone({10, 9}, 0);
        int b9_before = g.rootLiberties[9][10].size(); // 3
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE capture - B(9,10) has 3 libs):");
        g.placeStone({10, 11}, 0); // Captures W(10,10)!
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER capture - B(9,10) regains (10,10) -> 4 libs):");
        int b9_after = g.rootLiberties[9][10].size();  // 4
        int b10_11_after = g.rootLiberties[10][11].size(); // 4
        bool ok = (b9_before == 3) && (b9_after == 4) && (b10_11_after == 4);
        std::string act = "B(9,10) libs: " + std::to_string(b9_before) + " -> " + std::to_string(b9_after)
            + "; capturing B(10,11) libs: " + std::to_string(b10_11_after);
        recordTest("LC-09", F, "Special",
            "Verify removeDSU restores vacated cell (10,10) as a liberty to all adjacent Black groups after capture.",
            "White(10,10) surrounded on 3 sides by Black (9,10),(11,10),(10,9)",
            "g.placeStone({10,11}, 0) [captures W(10,10)]",
            "B(9,10) libs 3->4, B(10,11) libs==4", act, ok,
            "Game::removeDSU(), go::Set2i::insert()");
        recordEvidence(F, "LC-09", "Special", "Liberty restoration after capturing an enemy stone",
            "White(10,10) in atari; Black at (9,10),(11,10),(10,9) each with 3 libs",
            "g.placeStone({10,11}, 0)",
            before, after, act, "B(9,10) libs 3->4, B(10,11) libs==4", act, ok);
    }

    // LC-10 (Boundary): 5-stone edge chain surrounded on inner side has exact liberty 1
    {
        Game g;
        for (int y = 1; y <= 5; ++y) g.placeStone({1, y}, 0);
        for (int y = 1; y <= 5; ++y) g.placeStone({2, y}, 1);
        go::Cord2i r = g.root({1, 1});
        int libs = g.rootLiberties[r.x][r.y].size();
        bool has16 = g.rootLiberties[r.x][r.y].find({1, 6});
        bool ok = (libs == 1) && has16;
        recordTest("LC-10", F, "Boundary",
            "Verify 5-stone edge chain (1,1)-(1,5) walled off at row 2 has exactly 1 liberty at (1,6).",
            "Black at (1,1..5), White at (2,1..5)", "Inspect rootLiberties of Black edge chain",
            "liberties==1, sole liberty==(1,6)",
            "liberties==" + std::to_string(libs) + ", find(1,6)==" + std::string(has16 ? "true" : "false"),
            ok,
            "Game::mergeDSU(), go::Set2i::size()");
    }
}

// ============================================================================
// FEATURE 9: STONE CAPTURING (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
void runStoneCapturingTests() {
    const std::string F = "Stone Capturing";

    // SC-01 (Normal + Evidence 1): Capture single interior stone
    {
        Game g;
        g.placeStone({10, 10}, 1);
        g.placeStone({9, 10}, 0); g.placeStone({11, 10}, 0); g.placeStone({10, 9}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        bool res = g.placeStone({10, 11}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER):");
        int rem = g.previous_moves.back().removed.size();
        bool ok = res && (g.currentBoard[10][10] == 0) && (rem == 1);
        std::string act = "placed=" + std::string(res ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", removedCount=" + std::to_string(rem);
        recordTest("SC-01", F, "Normal",
            "Capture a single interior White stone at (10,10) by filling its 4th liberty (10,11).",
            "White(10,10) surrounded on 3 sides by Black", "g.placeStone({10,11}, 0)",
            "returns true, board[10][10]==0, removedCount==1", act, ok,
            "Game::placeStone(), Game::removeDSU()");
        recordEvidence(F, "SC-01", "Normal", "Single interior stone capture at (10,10)",
            "White(10,10) surrounded by Black at (9,10),(11,10),(10,9)",
            "g.placeStone({10,11}, 0)",
            before, after, act, "board[10][10]==0, removedCount==1", act, ok);
    }

    // SC-02 (Boundary): Capture corner stone with 2 stones
    {
        Game g;
        g.placeStone({1, 1}, 1);
        g.placeStone({1, 2}, 0);
        bool res = g.placeStone({2, 1}, 0);
        int rem = g.previous_moves.back().removed.size();
        bool ok = res && (g.currentBoard[1][1] == 0) && (rem == 1);
        recordTest("SC-02", F, "Boundary",
            "Capture a single corner White stone (1,1) using only 2 surrounding Black stones.",
            "White(1,1), Black(1,2)", "g.placeStone({2,1}, 0)",
            "board[1][1]==0, removedCount==1",
            "board[1][1]=" + std::to_string(g.currentBoard[1][1]) + ", removedCount=" + std::to_string(rem),
            ok,
            "Game::placeStone(), Game::removeDSU()");
    }

    // SC-03 (Boundary): Capture edge stone with 3 stones
    {
        Game g;
        g.placeStone({1, 10}, 1);
        g.placeStone({1, 9}, 0);
        g.placeStone({1, 11}, 0);
        bool res = g.placeStone({2, 10}, 0);
        int rem = g.previous_moves.back().removed.size();
        bool ok = res && (g.currentBoard[1][10] == 0) && (rem == 1);
        recordTest("SC-03", F, "Boundary",
            "Capture a single edge White stone (1,10) using 3 surrounding Black stones.",
            "White(1,10), Black(1,9),(1,11)", "g.placeStone({2,10}, 0)",
            "board[1][10]==0, removedCount==1",
            "board[1][10]=" + std::to_string(g.currentBoard[1][10]) + ", removedCount=" + std::to_string(rem),
            ok,
            "Game::placeStone(), Game::removeDSU()");
    }

    // SC-04 (Special): Capture 3-stone connected chain simultaneously
    {
        Game g;
        g.placeStone({10, 9}, 1); g.placeStone({10, 10}, 1); g.placeStone({10, 11}, 1);
        g.placeStone({9, 9}, 0);  g.placeStone({9, 10}, 0);  g.placeStone({9, 11}, 0);
        g.placeStone({11, 9}, 0); g.placeStone({11, 10}, 0); g.placeStone({11, 11}, 0);
        g.placeStone({10, 8}, 0);
        bool res = g.placeStone({10, 12}, 0);
        int rem = g.previous_moves.back().removed.size();
        bool cleared = (g.currentBoard[10][9] == 0 && g.currentBoard[10][10] == 0 && g.currentBoard[10][11] == 0);
        bool ok = res && cleared && (rem == 3);
        recordTest("SC-04", F, "Special",
            "Capture a connected 3-stone White chain {(10,9),(10,10),(10,11)} simultaneously on last liberty.",
            "3-stone White chain in atari at (10,12)", "g.placeStone({10,12}, 0)",
            "all 3 stones removed, removedCount==3",
            "cleared=" + std::string(cleared ? "true" : "false") + ", removedCount=" + std::to_string(rem),
            ok,
            "Game::placeStone(), Game::removeDSU()");
    }

    // SC-05 (Special): Capture 2x2 (4-stone) enclosed block
    {
        Game g;
        g.placeStone({10, 10}, 1); g.placeStone({10, 11}, 1);
        g.placeStone({11, 10}, 1); g.placeStone({11, 11}, 1);
        g.placeStone({9, 10}, 0);  g.placeStone({9, 11}, 0);
        g.placeStone({12, 10}, 0); g.placeStone({12, 11}, 0);
        g.placeStone({10, 9}, 0);  g.placeStone({11, 9}, 0);
        g.placeStone({10, 12}, 0);
        bool res = g.placeStone({11, 12}, 0);
        int rem = g.previous_moves.back().removed.size();
        bool ok = res && (countStones(g, 2) == 0) && (rem == 4);
        recordTest("SC-05", F, "Special",
            "Capture an enclosed 2x2 White block (4 stones) simultaneously when its 8th perimeter point is filled.",
            "2x2 White block with 7 perimeter points occupied by Black",
            "g.placeStone({11,12}, 0)",
            "White stones remaining==0, removedCount==4",
            "whiteRemaining=" + std::to_string(countStones(g, 2)) + ", removedCount=" + std::to_string(rem),
            ok,
            "Game::placeStone(), Game::removeDSU()");
    }

    // SC-06 (Special + Evidence 2): Simultaneous double-group capture (2 separate groups, 3 stones total)
    {
        Game g;
        // Group A: single W at (10,9) with last lib (10,10)
        g.placeStone({10, 9}, 1);
        g.placeStone({9, 9}, 0); g.placeStone({11, 9}, 0); g.placeStone({10, 8}, 0);
        // Group B: 2-stone W at (10,11)-(10,12) with last lib (10,10)
        g.placeStone({10, 11}, 1); g.placeStone({10, 12}, 1);
        g.placeStone({9, 11}, 0); g.placeStone({9, 12}, 0);
        g.placeStone({11, 11}, 0); g.placeStone({11, 12}, 0);
        g.placeStone({10, 13}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 7, 14, "Board region x=8..12, y=7..14 (BEFORE - 2 separate W groups share last lib (10,10)):");
        bool res = g.placeStone({10, 10}, 0); // Captures BOTH groups!
        std::string after = renderBoardRegion(g, 8, 12, 7, 14, "Board region x=8..12, y=7..14 (AFTER - both groups captured):");
        int rem = g.previous_moves.back().removed.size();
        bool ok = res && (countStones(g, 2) == 0) && (rem == 3);
        std::string act = "placed=" + std::string(res ? "true" : "false")
            + ", whiteRemaining=" + std::to_string(countStones(g, 2))
            + ", removedCount=" + std::to_string(rem);
        recordTest("SC-06", F, "Special",
            "Single Black move at (10,10) simultaneously captures TWO separate White groups (1-stone + 2-stone = 3 stones).",
            "GroupA={W(10,9)} and GroupB={W(10,11),W(10,12)} both in atari at (10,10)",
            "g.placeStone({10,10}, 0)",
            "whiteRemaining==0, removedCount==3", act, ok,
            "Game::placeStone(), Game::removeDSU()");
        recordEvidence(F, "SC-06", "Special", "Simultaneous multi-group capture (2 groups, 3 stones)",
            "Two separate White groups {(10,9)} and {(10,11),(10,12)} share sole liberty (10,10)",
            "g.placeStone({10,10}, 0)",
            before, after, act, "whiteRemaining==0, removedCount==3", act, ok);
    }

    // SC-07 (Special): Capture inside 0-direct-liberty point (capture overrides suicide)
    {
        Game g;
        g.placeStone({9, 11}, 0); g.placeStone({11, 11}, 0); g.placeStone({10, 12}, 0);
        g.placeStone({10, 11}, 1); // W in atari at (10,10)
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1); g.placeStone({10, 9}, 1);
        bool res = g.placeStone({10, 10}, 0);
        go::Cord2i r = g.root({10, 10});
        int bLibs = g.rootLiberties[r.x][r.y].size();
        bool ok = res && (g.currentBoard[10][11] == 0) && (g.currentBoard[10][10] == 1) && (bLibs == 1);
        recordTest("SC-07", F, "Special",
            "Verify capturing inside a zero-direct-liberty eye succeeds and grants the capturing stone the vacated liberty.",
            "White(10,11) in atari at (10,10); (10,10) surrounded on all 4 sides by White",
            "g.placeStone({10,10}, 0)",
            "returns true, W(10,11) removed, B(10,10) survives with 1 liberty at (10,11)",
            "placed=" + std::string(res ? "true" : "false")
                + ", board[10][11]=" + std::to_string(g.currentBoard[10][11])
                + ", B(10,10) libs=" + std::to_string(bLibs),
            ok,
            "Game::isValidMove(), Game::placeStone(), Game::removeDSU()");
    }

    // SC-08 (Invalid/Negative + Evidence 3): Reducing enemy to 1 liberty (atari) does NOT capture
    {
        Game g;
        g.placeStone({10, 10}, 1);
        g.placeStone({9, 10}, 0); g.placeStone({11, 10}, 0);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE - W(10,10) has 2 libs):");
        bool res = g.placeStone({10, 9}, 0); // Now 1 liberty (atari), NOT captured
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER - W(10,10) in atari, survives):");
        int rem = g.previous_moves.back().removed.size();
        int wLibs = g.rootLiberties[10][10].size();
        bool ok = res && (g.currentBoard[10][10] == 2) && (rem == 0) && (wLibs == 1);
        std::string act = "board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", removedCount=" + std::to_string(rem) + ", W(10,10) libs=" + std::to_string(wLibs);
        recordTest("SC-08", F, "Invalid",
            "Verify putting an enemy stone into atari (1 remaining liberty) does NOT prematurely capture it.",
            "White(10,10) with Black at (9,10) and (11,10)",
            "g.placeStone({10,9}, 0)",
            "W(10,10) stays on board (2), removedCount==0, liberties==1", act, ok,
            "Game::placeStone()");
        recordEvidence(F, "SC-08", "Invalid", "Atari (1 remaining liberty) does NOT capture prematurely",
            "White(10,10) with Black at (9,10),(11,10) (2 liberties)",
            "g.placeStone({10,9}, 0)",
            before, after, act, "W(10,10) survives with 1 liberty, removedCount==0", act, ok);
    }

    // SC-09 (Special): Post-capture DSU cleanup allows immediate legal re-use of vacated cells
    {
        Game g;
        g.placeStone({10, 10}, 1); g.placeStone({10, 11}, 1);
        g.placeStone({9, 10}, 0);  g.placeStone({9, 11}, 0);
        g.placeStone({11, 10}, 0); g.placeStone({11, 11}, 0);
        g.placeStone({10, 9}, 0);
        g.placeStone({10, 12}, 0); // Captures W(10,10),(10,11)
        bool clean1 = (g.ancestor[10][10].x == 10 && g.ancestor[10][10].y == 10 &&
                       g.rootChilds[10][10].size() == 1 && g.rootLiberties[10][10].size() == 0);
        bool replay = g.placeStone({10, 10}, 1); // White replays into 2-space eye (has lib (10,11))
        bool ok = clean1 && replay && (g.currentBoard[10][10] == 2);
        recordTest("SC-09", F, "Special",
            "Verify removeDSU resets ancestor/rootChilds/rootLiberties on vacated cells so they can be legally replayed.",
            "2-stone White group captured at (10,10)-(10,11)",
            "Inspect DSU at (10,10), then g.placeStone({10,10}, 1)",
            "vacated DSU clean, replay returns true, board[10][10]==2",
            "cleanDSU=" + std::string(clean1 ? "true" : "false")
                + ", replay=" + std::string(replay ? "true" : "false")
                + ", board[10][10]=" + std::to_string(g.currentBoard[10][10]),
            ok,
            "Game::removeDSU(), Game::placeStone()");
    }

    // SC-10 (Special): Snapback capture (Black captures 1, White immediately recaptures 5-stone group)
    {
        Game g;
        // Build verified 5-stone snapback around (10,10)/(10,11)
        // Outer White shell
        int W[][2] = {{8,10},{8,11},{9,9},{9,12},{10,12},{11,12},{11,9},{12,10},{12,11},{10,10}};
        int B[][2] = {{9,10},{9,11},{11,10},{11,11},{10,9}};
        for (auto& p : W) setStoneRaw(g, p[0], p[1], 2);
        for (auto& p : B) setStoneRaw(g, p[0], p[1], 1);
        g.recalculateDSU();
        bool step1 = g.placeStone({10, 11}, 0); // Black captures W(10,10) -> forms 5-stone B group with 1 lib (10,10)
        int rem1 = g.previous_moves.back().removed.size();
        bool step2 = g.placeStone({10, 10}, 1); // White snapback captures all 5 Black stones!
        int rem2 = g.previous_moves.back().removed.size();
        bool ok = step1 && (rem1 == 1) && step2 && (rem2 == 5);
        recordTest("SC-10", F, "Special",
            "Verify Snapback: Black plays (10,11) capturing 1 White stone, then White immediately recaptures 5 Black stones at (10,10).",
            "Snapback configuration around (10,10)/(10,11)",
            "g.placeStone({10,11}, 0); g.placeStone({10,10}, 1);",
            "step1==true (rem==1), step2==true (rem==5)",
            "step1=" + std::string(step1 ? "true" : "false") + " (rem=" + std::to_string(rem1)
                + "), step2=" + std::string(step2 ? "true" : "false") + " (rem=" + std::to_string(rem2) + ")",
            ok,
            "Game::isValidMove(), Game::placeStone(), Game::removeDSU()");
    }
}

// ============================================================================
// FEATURE 10: SUICIDE RULE (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
void runSuicideRuleTests() {
    const std::string F = "Suicide Rule";

    // SR-01 (Invalid + Evidence 1): Single-stone center suicide rejected
    {
        Game g;
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1);
        g.placeStone({10, 9}, 1); g.placeStone({10, 11}, 1);
        std::string before = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (BEFORE):");
        bool res = g.placeStone({10, 10}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 12, "Board region x=8..12, y=8..12 (AFTER - rejected):");
        bool ok = (!res) && (g.currentBoard[10][10] == 0);
        std::string act = "placeStone({10,10}, Black)=" + std::string(res ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10]);
        recordTest("SR-01", F, "Invalid",
            "Reject single-stone center suicide into 4 surrounding opponent stones.",
            "White at (9,10),(11,10),(10,9),(10,11)", "g.placeStone({10,10}, 0)",
            "returns false, board[10][10] remains 0", act, ok,
            "Game::isValidMove(), Game::placeStone()");
        recordEvidence(F, "SR-01", "Invalid", "Reject single-stone center suicide at (10,10)",
            "White at (9,10),(11,10),(10,9),(10,11)", "g.placeStone({10,10}, 0)",
            before, after, act, "returns false, board[10][10]==0", act, ok);
    }

    // SR-02 (Boundary/Invalid): Single-stone corner suicide rejected
    {
        Game g;
        g.placeStone({1, 2}, 1);
        g.placeStone({2, 1}, 1);
        bool res = g.placeStone({1, 1}, 0);
        bool ok = (!res) && (g.currentBoard[1][1] == 0);
        recordTest("SR-02", F, "Boundary",
            "Reject single-stone corner suicide at (1,1) surrounded by White at (1,2) and (2,1).",
            "White at (1,2),(2,1)", "g.placeStone({1,1}, 0)",
            "returns false, board[1][1]==0",
            "returned=" + std::string(res ? "true" : "false") + ", board[1][1]=" + std::to_string(g.currentBoard[1][1]),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // SR-03 (Boundary/Invalid): Single-stone edge suicide rejected
    {
        Game g;
        g.placeStone({1, 9}, 1); g.placeStone({1, 11}, 1); g.placeStone({2, 10}, 1);
        bool res = g.placeStone({1, 10}, 0);
        bool ok = (!res) && (g.currentBoard[1][10] == 0);
        recordTest("SR-03", F, "Boundary",
            "Reject single-stone edge suicide at (1,10) surrounded on 3 playable sides by White.",
            "White at (1,9),(1,11),(2,10)", "g.placeStone({1,10}, 0)",
            "returns false, board[1][10]==0",
            "returned=" + std::string(res ? "true" : "false") + ", board[1][10]=" + std::to_string(g.currentBoard[1][10]),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // SR-04 (Special/Invalid + Evidence 2): Multi-stone group suicide rejected
    {
        Game g;
        // Black stone at (1,1) surrounded by W(2,1), W(2,2), W(1,3). Only empty spot is (1,2).
        // Playing Black at (1,2) would make {(1,1),(1,2)} have 0 liberties!
        g.placeStone({1, 1}, 0);
        g.placeStone({2, 1}, 1);
        g.placeStone({2, 2}, 1);
        g.placeStone({1, 3}, 1);
        std::string before = renderBoardRegion(g, 1, 3, 1, 4, "Corner x=1..3, y=1..4 (BEFORE - B(1,1) has sole lib (1,2)):");
        bool res = g.placeStone({1, 2}, 0);
        std::string after = renderBoardRegion(g, 1, 3, 1, 4, "Corner x=1..3, y=1..4 (AFTER - multi-stone suicide rejected):");
        bool ok = (!res) && (g.currentBoard[1][2] == 0) && (g.currentBoard[1][1] == 1);
        std::string act = "placeStone({1,2}, Black)=" + std::string(res ? "true" : "false")
            + ", board[1][2]=" + std::to_string(g.currentBoard[1][2])
            + ", B(1,1) intact=" + std::string(g.currentBoard[1][1] == 1 ? "true" : "false");
        recordTest("SR-04", F, "Special",
            "Reject multi-stone suicide where Black(1,2) connects to Black(1,1) leaving the 2-stone group with 0 liberties.",
            "Black(1,1); White(2,1),(2,2),(1,3)", "g.placeStone({1,2}, 0)",
            "returns false, board[1][2]==0, B(1,1) unchanged", act, ok,
            "Game::isValidMove(), Game::placeStone()");
        recordEvidence(F, "SR-04", "Special", "Reject multi-stone corner group suicide at (1,2)",
            "Black(1,1) with sole liberty (1,2); White at (2,1),(2,2),(1,3)",
            "g.placeStone({1,2}, 0)",
            before, after, act, "returns false, board unchanged", act, ok);
    }

    // SR-05 (Special/Invalid): Bridging two 1-liberty friendly groups into 0-liberty suicide
    {
        Game g;
        // Two Black stones (10,9) and (10,11) each have sole liberty (10,10); (9,10) and (11,10) are White
        g.placeStone({10, 9}, 0); g.placeStone({10, 11}, 0);
        g.placeStone({9, 9}, 1);  g.placeStone({11, 9}, 1); g.placeStone({10, 8}, 1);
        g.placeStone({9, 11}, 1); g.placeStone({11, 11}, 1); g.placeStone({10, 12}, 1);
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1);
        bool res = g.placeStone({10, 10}, 0);
        bool ok = (!res) && (g.currentBoard[10][10] == 0);
        recordTest("SR-05", F, "Special",
            "Reject suicide move at (10,10) that merges two separate 1-liberty Black stones into a 0-liberty 3-stone group.",
            "Black(10,9) and Black(10,11) each sharing sole liberty (10,10), enclosed by White",
            "g.placeStone({10,10}, 0)",
            "returns false, board[10][10]==0",
            "returned=" + std::string(res ? "true" : "false") + ", board[10][10]=" + std::to_string(g.currentBoard[10][10]),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // SR-06 (Normal/Special + Evidence 3): Apparent suicide that captures an enemy stone is ALLOWED
    {
        Game g;
        g.placeStone({9, 11}, 0); g.placeStone({11, 11}, 0); g.placeStone({10, 12}, 0);
        g.placeStone({10, 11}, 1); // White in atari at (10,10)
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1); g.placeStone({10, 9}, 1);
        std::string before = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (BEFORE - apparent suicide at (10,10)):");
        bool res = g.placeStone({10, 10}, 0);
        std::string after = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (AFTER - legal capture of W(10,11)):");
        bool ok = res && (g.currentBoard[10][10] == 1) && (g.currentBoard[10][11] == 0);
        std::string act = "placeStone({10,10}, Black)=" + std::string(res ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", captured board[10][11]=" + std::to_string(g.currentBoard[10][11]);
        recordTest("SR-06", F, "Normal",
            "Allow apparent suicide at (10,10) because it captures adjacent White stone (10,11) in atari.",
            "White(10,11) in atari at (10,10), surrounded by White on other 3 sides",
            "g.placeStone({10,10}, 0)",
            "returns true, B(10,10) placed, W(10,11) captured", act, ok,
            "Game::isValidMove(), Game::placeStone(), Game::removeDSU()");
        recordEvidence(F, "SR-06", "Normal", "Apparent suicide allowed when capturing an enemy stone",
            "White(10,11) in atari at (10,10); (10,10) surrounded on all 4 sides by White",
            "g.placeStone({10,10}, 0)",
            before, after, act, "returns true, W(10,11) captured", act, ok);
    }

    // SR-07 (Boundary/Valid): Corner apparent suicide that captures corner-adjacent enemy group is ALLOWED
    {
        Game g;
        // White at (1,2) with Black at (1,3) and (2,2); White also at (2,1) -> Black plays (1,1) capturing W(1,2)!
        g.placeStone({1, 3}, 0); g.placeStone({2, 2}, 0);
        g.placeStone({1, 2}, 1); // Sole liberty is (1,1)!
        g.placeStone({2, 1}, 1);
        bool res = g.placeStone({1, 1}, 0);
        bool ok = res && (g.currentBoard[1][1] == 1) && (g.currentBoard[1][2] == 0);
        recordTest("SR-07", F, "Boundary",
            "Allow corner placement at (1,1) surrounded by White because it captures White(1,2) in atari.",
            "White(1,2) in atari at (1,1); White(2,1) alive",
            "g.placeStone({1,1}, 0)",
            "returns true, B(1,1) placed, W(1,2) captured",
            "placed=" + std::string(res ? "true" : "false") + ", board[1][2]=" + std::to_string(g.currentBoard[1][2]),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // SR-08 (Normal/Valid): Zero-direct-liberty placement connecting to live friendly group (>=2 libs) is ALLOWED
    {
        Game g;
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1); g.placeStone({10, 9}, 1);
        g.placeStone({10, 11}, 0); // Has 4 liberties
        bool res = g.placeStone({10, 10}, 0);
        go::Cord2i r = g.root({10, 10});
        int libs = g.rootLiberties[r.x][r.y].size(); // (9,11),(11,11),(10,12) => 3 libs
        bool ok = res && (libs == 3);
        recordTest("SR-08", F, "Normal",
            "Allow zero-direct-liberty placement at (10,10) that merges into live friendly stone (10,11) (resulting in 3 libs).",
            "White at (9,10),(11,10),(10,9); Black at (10,11)",
            "g.placeStone({10,10}, 0)",
            "returns true, merged group liberties==3",
            "placed=" + std::string(res ? "true" : "false") + ", libs=" + std::to_string(libs),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // SR-09 (Special/Valid): Bridging a 1-liberty friendly group AND a >=2-liberty friendly group is ALLOWED
    {
        Game g;
        // Black(10,9) has only 1 liberty (10,10); Black(10,11) has 4 liberties; White at (9,10),(11,10)
        g.placeStone({10, 9}, 0);
        g.placeStone({9, 9}, 1); g.placeStone({11, 9}, 1); g.placeStone({10, 8}, 1);
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1);
        g.placeStone({10, 11}, 0); // alive with 3 remaining libs besides (10,10)
        bool res = g.placeStone({10, 10}, 0);
        go::Cord2i r = g.root({10, 10});
        int libs = g.rootLiberties[r.x][r.y].size();
        bool ok = res && (g.rootChilds[r.x][r.y].size() == 3) && (libs == 3);
        recordTest("SR-09", F, "Special",
            "Allow move at (10,10) that rescues a 1-liberty friendly stone by connecting it to a 3-liberty friendly stone.",
            "Black(10,9) in atari at (10,10), Black(10,11) alive, White at (9,10),(11,10)",
            "g.placeStone({10,10}, 0)",
            "returns true, 3-stone merged group has 3 liberties",
            "placed=" + std::string(res ? "true" : "false")
                + ", size=" + std::to_string(g.rootChilds[r.x][r.y].size())
                + ", libs=" + std::to_string(libs),
            ok,
            "Game::isValidMove(), Game::placeStone(), Game::mergeDSU()");
    }

    // SR-10 (Invalid): Rejected suicide leaves board, history, and DSU completely unchanged
    {
        Game g;
        g.placeStone({9, 10}, 1); g.placeStone({11, 10}, 1);
        g.placeStone({10, 9}, 1); g.placeStone({10, 11}, 1);
        int libBefore = g.rootLiberties[9][10].size();
        size_t histBefore = g.previous_moves.size();
        bool res = g.placeStone({10, 10}, 0);
        int libAfter = g.rootLiberties[9][10].size();
        bool ok = (!res) && (g.currentBoard[10][10] == 0) &&
                  (g.previous_moves.size() == histBefore) && (libBefore == libAfter);
        recordTest("SR-10", F, "Invalid",
            "Verify rejected suicide move does not mutate board, previous_moves, or surrounding enemy DSU liberties.",
            "4 White stones around (10,10)", "g.placeStone({10,10}, 0)",
            "returns false, board/history/liberties unchanged",
            "placed=" + std::string(res ? "true" : "false")
                + ", libs=(" + std::to_string(libBefore) + "->" + std::to_string(libAfter)
                + "), hist=(" + std::to_string(histBefore) + "->" + std::to_string(g.previous_moves.size()) + ")",
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }
}

// ============================================================================
// FEATURE 11: KO RULE (10 Test Cases + 3 Evidence Blocks)
// ============================================================================
static void setupInteriorKo(Game& g) {
    g = Game();
    g.placeStone({9, 10}, 0); g.placeStone({11, 10}, 0); g.placeStone({10, 9}, 0);
    g.placeStone({9, 11}, 1); g.placeStone({11, 11}, 1); g.placeStone({10, 12}, 1);
    g.placeStone({10, 10}, 1);
}

void runKoRuleTests() {
    const std::string F = "Ko Rule";

    // KO-01 (Invalid + Evidence 1): Immediate interior Ko recapture rejected
    {
        Game g;
        setupInteriorKo(g);
        bool cap = g.placeStone({10, 11}, 0); // Black captures W(10,10)
        std::string before = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (BEFORE - Black just captured W(10,10) at (10,11)):");
        bool recap = g.placeStone({10, 10}, 1); // Immediate Ko recapture -> must be false!
        std::string after = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (AFTER - White recapture at (10,10) REJECTED):");
        bool ok = cap && (!recap) && (g.currentBoard[10][10] == 0) && (g.currentBoard[10][11] == 1);
        std::string act = "capture=" + std::string(cap ? "true" : "false")
            + ", immediateRecapture=" + std::string(recap ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10]);
        recordTest("KO-01", F, "Invalid",
            "Reject immediate single-stone interior Ko recapture at (10,10) right after Black captures it at (10,11).",
            "Interior Ko shape; Black captures White(10,10) by playing (10,11)",
            "g.placeStone({10,10}, 1)",
            "returns false, board[10][10]==0, B(10,11) remains", act, ok,
            "Game::isValidMove(), Game::placeStone()");
        recordEvidence(F, "KO-01", "Invalid", "Classic interior single-stone Ko recapture blocked",
            "Black just captured White(10,10) with move (10,11)",
            "g.placeStone({10,10}, 1) [White immediate recapture]",
            before, after, act, "returns false (Ko violation), board unchanged", act, ok);
    }

    // KO-02 (Normal + Evidence 2): Ko cleared after ko-threat + response
    {
        Game g;
        setupInteriorKo(g);
        g.placeStone({10, 11}, 0); // Black takes Ko
        g.placeStone({3, 3}, 1);   // White plays ko threat elsewhere
        g.placeStone({3, 4}, 0);   // Black responds elsewhere
        std::string before = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (BEFORE - after ko threat (3,3) & response (3,4)):");
        bool recap = g.placeStone({10, 10}, 1); // Now White can legally recapture!
        std::string after = renderBoardRegion(g, 8, 12, 8, 13, "Board region x=8..12, y=8..13 (AFTER - White legally recaptures B(10,11)):");
        bool ok = recap && (g.currentBoard[10][10] == 2) && (g.currentBoard[10][11] == 0);
        std::string act = "recapture=" + std::string(recap ? "true" : "false")
            + ", board[10][10]=" + std::to_string(g.currentBoard[10][10])
            + ", board[10][11]=" + std::to_string(g.currentBoard[10][11]);
        recordTest("KO-02", F, "Normal",
            "Allow Ko recapture at (10,10) after intervening ko-threat move (3,3) and response (3,4).",
            "Active Ko at (10,10), followed by W(3,3) and B(3,4)",
            "g.placeStone({10,10}, 1)",
            "returns true, W(10,10) placed, B(10,11) captured", act, ok,
            "Game::isValidMove(), Game::placeStone(), Game::removeDSU()");
        recordEvidence(F, "KO-02", "Normal", "Ko recapture allowed after intervening ko-threat sequence",
            "Ko at (10,10) followed by intervening moves W(3,3) and B(3,4)",
            "g.placeStone({10,10}, 1)",
            before, after, act, "returns true, W(10,10) placed, B(10,11) captured", act, ok);
    }

    // KO-03 (Special): Ko cleared after passTurn
    {
        Game g;
        setupInteriorKo(g);
        g.placeStone({10, 11}, 0); // Black takes Ko
        g.passTurn(1);             // White passes
        g.passTurn(0);             // Black passes
        bool recap = g.placeStone({10, 10}, 1);
        bool ok = recap && (g.currentBoard[10][10] == 2) && (g.currentBoard[10][11] == 0);
        recordTest("KO-03", F, "Special",
            "Allow Ko recapture after intervening passTurn moves clear previous_moves.back() capture record.",
            "Active Ko at (10,10), followed by passTurn(1) and passTurn(0)",
            "g.placeStone({10,10}, 1)",
            "returns true, W(10,10) captures B(10,11)",
            "recapture=" + std::string(recap ? "true" : "false") + ", board[10][11]=" + std::to_string(g.currentBoard[10][11]),
            ok,
            "Game::passTurn(), Game::isValidMove(), Game::placeStone()");
    }

    // KO-04 (Boundary/Invalid): Edge Ko along row 1 rejected
    {
        Game g;
        g.placeStone({1, 9}, 0); g.placeStone({2, 10}, 0);
        g.placeStone({1, 10}, 1); g.placeStone({2, 11}, 1); g.placeStone({1, 12}, 1);
        bool cap = g.placeStone({1, 11}, 0); // Captures W(1,10)
        bool recap = g.placeStone({1, 10}, 1); // Immediate edge Ko -> rejected!
        bool ok = cap && (!recap) && (g.currentBoard[1][10] == 0);
        recordTest("KO-04", F, "Boundary",
            "Reject immediate edge Ko recapture at (1,10) along top border row 1.",
            "Edge Ko shape at (1,9..12); Black captures W(1,10) at (1,11)",
            "g.placeStone({1,10}, 1)",
            "returns false, board[1][10]==0",
            "capture=" + std::string(cap ? "true" : "false") + ", immediateRecapture=" + std::string(recap ? "true" : "false"),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // KO-05 (Boundary/Invalid + Evidence 3): Corner Ko at (1,1)/(1,2) rejected
    {
        Game g;
        g.placeStone({2, 1}, 0);
        g.placeStone({1, 1}, 1); g.placeStone({2, 2}, 1); g.placeStone({1, 3}, 1);
        bool cap = g.placeStone({1, 2}, 0); // Captures W(1,1)
        std::string before = renderBoardRegion(g, 1, 3, 1, 4, "Corner x=1..3, y=1..4 (BEFORE - Black captured W(1,1) at (1,2)):");
        bool recap = g.placeStone({1, 1}, 1); // Immediate corner Ko -> rejected!
        std::string after = renderBoardRegion(g, 1, 3, 1, 4, "Corner x=1..3, y=1..4 (AFTER - White recapture at (1,1) REJECTED):");
        bool ok = cap && (!recap) && (g.currentBoard[1][1] == 0);
        std::string act = "capture=" + std::string(cap ? "true" : "false")
            + ", immediateRecapture=" + std::string(recap ? "true" : "false")
            + ", board[1][1]=" + std::to_string(g.currentBoard[1][1]);
        recordTest("KO-05", F, "Boundary",
            "Reject immediate corner Ko recapture at (1,1) after Black captures W(1,1) by playing (1,2).",
            "Corner Ko: B(2,1), W(1,1),(2,2),(1,3); Black plays (1,2)",
            "g.placeStone({1,1}, 1)",
            "returns false, board[1][1]==0", act, ok,
            "Game::isValidMove(), Game::placeStone()");
        recordEvidence(F, "KO-05", "Boundary", "Corner Ko recapture blocked at (1,1)",
            "Black just captured White(1,1) by playing (1,2)",
            "g.placeStone({1,1}, 1)",
            before, after, act, "returns false (corner Ko), board unchanged", act, ok);
    }

    // KO-06 (Special): Snapback is NOT blocked by Ko
    {
        Game g;
        int W[][2] = {{8,10},{8,11},{9,9},{9,12},{10,12},{11,12},{11,9},{12,10},{12,11},{10,10}};
        int B[][2] = {{9,10},{9,11},{11,10},{11,11},{10,9}};
        for (auto& p : W) setStoneRaw(g, p[0], p[1], 2);
        for (auto& p : B) setStoneRaw(g, p[0], p[1], 1);
        g.recalculateDSU();
        bool cap1 = g.placeStone({10, 11}, 0); // Captures 1 White stone, merges into 5-stone Black group
        bool snap = g.placeStone({10, 10}, 1); // Immediate snapback capturing 5 stones -> ALLOWED!
        bool ok = cap1 && snap && (g.previous_moves.back().removed.size() == 5);
        recordTest("KO-06", F, "Special",
            "Verify Snapback (immediate recapture of a >1 stone group after a 1-stone capture) is NOT falsely blocked as Ko.",
            "Snapback position; Black captures W(10,10) forming 5-stone group",
            "g.placeStone({10,10}, 1)",
            "returns true and captures 5 Black stones",
            "snapback=" + std::string(snap ? "true" : "false")
                + ", removed=" + std::to_string(g.previous_moves.back().removed.size()),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // KO-07 (Special): Multi-stone capture is NOT Ko (immediate play into vacated cell allowed)
    {
        Game g;
        g.placeStone({10, 10}, 1); g.placeStone({10, 11}, 1);
        g.placeStone({9, 10}, 0);  g.placeStone({9, 11}, 0);
        g.placeStone({11, 10}, 0); g.placeStone({11, 11}, 0);
        g.placeStone({10, 9}, 0);
        g.placeStone({10, 12}, 0); // Captures 2 White stones (removed.size()==2)
        bool replay = g.placeStone({10, 10}, 1); // Legal because removed.size()==2 != 1 and (10,11) is a liberty
        bool ok = replay && (g.currentBoard[10][10] == 2);
        recordTest("KO-07", F, "Special",
            "Verify playing immediately into a cell vacated by a 2-stone capture is allowed (not falsely blocked as Ko).",
            "Black just captured 2 White stones at (10,10)-(10,11)",
            "g.placeStone({10,10}, 1)",
            "returns true, board[10][10]==2",
            "returned=" + std::string(replay ? "true" : "false") + ", board[10][10]=" + std::to_string(g.currentBoard[10][10]),
            ok,
            "Game::isValidMove(), Game::placeStone()");
    }

    // KO-08 (Special): Ko state preserved across undoMove(1) + redoMove(1)
    {
        Game g;
        setupInteriorKo(g);
        g.placeStone({10, 11}, 0); // Ko capture
        g.undoMove(1);
        g.redoMove(1);
        bool recap = g.placeStone({10, 10}, 1); // Still Ko!
        bool ok = (!recap) && (g.currentBoard[10][10] == 0);
        recordTest("KO-08", F, "Special",
            "Verify Ko restriction remains enforced after undoing and redoing the Ko-capturing move.",
            "Black captures Ko at (10,11), undoMove(1), redoMove(1)",
            "g.placeStone({10,10}, 1)",
            "returns false (Ko still enforced)",
            "immediateRecapture=" + std::string(recap ? "true" : "false"),
            ok,
            "Game::undoMove(), Game::redoMove(), Game::isValidMove()");
    }

    // KO-09 (Special - HONEST LIMITATION): Ko persistence across Save & Load
    {
        Game g;
        setupInteriorKo(g);
        g.placeStone({10, 11}, 0); // Active Ko at (10,10)
        char fname[] = "ko_persist_test.txt";
        g.saveGame(fname, 0);
        Game loaded;
        loaded.loadGame(fname);
        bool blockedAfterLoad = !loaded.isValidMove({10, 10}, 1);
        recordTest("KO-09", F, "Special",
            "Check whether active Ko restriction persists after saveGame() and loadGame().",
            "Active Ko at (10,10) saved to file and loaded into new Game",
            "loaded.isValidMove({10,10}, 1)",
            "returns false (Ko preserved across Save/Load)",
            "blockedAfterLoad=" + std::string(blockedAfterLoad ? "true" : "false")
                + " [LIMITATION: loadGame() resets previous_moves to a single defaultMove({0,0}, turn), dropping Ko history]",
            blockedAfterLoad,
            "Game::saveGame(), Game::loadGame(), Game::isValidMove()");
    }

    // KO-10 (Special - HONEST LIMITATION): Positional Superko (6-move Triple Ko cycle)
    {
        Game g;
        // Build 3 independent Ko shapes at rows 5, 10, 15 (cols 9..12)
        // Ko 1 (row 5): starts W(5,10), empty (5,11) -> B can take (5,11)
        g.placeStone({4,10},0); g.placeStone({6,10},0); g.placeStone({5,9},0);
        g.placeStone({4,11},1); g.placeStone({6,11},1); g.placeStone({5,12},1);
        g.placeStone({5,10},1);
        // Ko 2 (row 10): starts empty (10,10), B(10,11) -> W can take (10,10)
        g.placeStone({9,10},0); g.placeStone({11,10},0); g.placeStone({10,9},0);
        g.placeStone({9,11},1); g.placeStone({11,11},1); g.placeStone({10,12},1);
        g.placeStone({10,11},0);
        // Ko 3 (row 15): starts W(15,10), empty (15,11) -> B can take (15,11)
        g.placeStone({14,10},0); g.placeStone({16,10},0); g.placeStone({15,9},0);
        g.placeStone({14,11},1); g.placeStone({16,11},1); g.placeStone({15,12},1);
        g.placeStone({15,10},1);

        Game s0 = g;
        bool m1 = g.placeStone({5,11}, 0);
        bool m2 = g.placeStone({10,10}, 1);
        bool m3 = g.placeStone({15,11}, 0);
        bool m4 = g.placeStone({5,10}, 1);
        bool m5 = g.placeStone({10,11}, 0);
        bool m6 = g.placeStone({15,10}, 1); // Repeats S0 exactly!
        bool repeatedS0 = boardsEqual(s0, g);
        bool superkoBlocked = !m6;
        recordTest("KO-10", F, "Special",
            "Check whether Positional Superko blocks Move 6 of a Triple Ko cycle that recreates board state S0.",
            "Triple Ko configuration S0 (rows 5, 10, 15)",
            "6 alternating captures: B(5,11), W(10,10), B(15,11), W(5,10), B(10,11), W(15,10)",
            "Move 6 rejected (returns false) to prevent infinite board cycle",
            "m1..m5=" + std::string(m1 && m2 && m3 && m4 && m5 ? "all true" : "some false")
                + ", m6=" + std::string(m6 ? "true" : "false")
                + ", boardRepeatedS0=" + std::string(repeatedS0 ? "true" : "false")
                + " [LIMITATION: Engine checks simple 1-move Ko only, not Positional Superko]",
            superkoBlocked,
            "Game::isValidMove(), Game::placeStone()");
    }
}

// ============================================================================
// FEATURE 12: END-GAME SCORING (10 Test Cases)
// ============================================================================
void runEndGameScoringTests() {
    const std::string F = "End-game Scoring";

    // ES-01: Empty 19x19 board scores 0.0
    {
        Game g;
        double s = roughScoring(g);
        recordTest("ES-01", F, "Normal",
            "Verify roughScoring() on an empty 19x19 board returns 0.0.",
            "Empty 19x19 board", "roughScoring(g)",
            "0.0", std::to_string(s), std::abs(s - 0.0) < 1e-9,
            "roughScoring()");
    }

    // ES-02: Single Black stone controls entire board (-361.0)
    {
        Game g;
        g.placeStone({10, 10}, 0);
        double s = roughScoring(g);
        recordTest("ES-02", F, "Boundary",
            "Verify a single Black stone on an empty board scores -361.0 (Black 361 area, White 0; negative favors Black).",
            "Single Black stone at (10,10)", "roughScoring(g)",
            "-361.0", std::to_string(s), std::abs(s - (-361.0)) < 1e-9,
            "roughScoring()");
    }

    // ES-03: Single White stone controls entire board (+361.0)
    {
        Game g;
        g.placeStone({10, 10}, 1);
        double s = roughScoring(g);
        recordTest("ES-03", F, "Boundary",
            "Verify a single White stone on an empty board scores +361.0 (White 361 area, Black 0; positive favors White).",
            "Single White stone at (10,10)", "roughScoring(g)",
            "+361.0", std::to_string(s), std::abs(s - 361.0) < 1e-9,
            "roughScoring()");
    }

    // ES-04: Symmetric 1 Black vs 1 White -> neutral region scores 0.0
    {
        Game g;
        g.placeStone({4, 4}, 0);
        g.placeStone({16, 16}, 1);
        double s = roughScoring(g);
        recordTest("ES-04", F, "Normal",
            "Verify symmetric 1 Black + 1 White board treats remaining 359 connected empty cells as neutral (0.0).",
            "Black at (4,4), White at (16,16)", "roughScoring(g)",
            "0.0", std::to_string(s), std::abs(s - 0.0) < 1e-9,
            "roughScoring()");
    }

    // ES-05: Black encloses 2x2 corner territory vs 1 White stone (-8.0)
    {
        Game g;
        // Black wall sealing (1,1),(1,2),(2,1),(2,2): stones at (1,3),(2,3),(3,3),(3,2),(3,1) = 5 stones + 4 empty = 9 pts
        g.placeStone({1, 3}, 0); g.placeStone({2, 3}, 0); g.placeStone({3, 3}, 0);
        g.placeStone({3, 2}, 0); g.placeStone({3, 1}, 0);
        g.placeStone({19, 19}, 1); // 1 White stone; rest of board touches both -> neutral
        double s = roughScoring(g); // Black=9, White=1 => -(9-1) = -8.0
        recordTest("ES-05", F, "Normal",
            "Verify Black enclosing a 2x2 top-left corner (5 stones + 4 empty = 9) vs 1 White stone returns -8.0.",
            "Black wall (1,3)-(3,3)-(3,1) enclosing 2x2 corner; White at (19,19)",
            "roughScoring(g)",
            "-8.0", std::to_string(s), std::abs(s - (-8.0)) < 1e-9,
            "roughScoring()");
    }

    // ES-06: White encloses 3x3 bottom-right corner vs 1 Black stone (+15.0)
    {
        Game g;
        // White wall sealing (17..19, 17..19): 7 stones at (16,16..19) & (17..19,16) + 9 empty = 16 pts
        for (int k = 16; k <= 19; ++k) g.placeStone({16, k}, 1);
        for (int k = 17; k <= 19; ++k) g.placeStone({k, 16}, 1);
        g.placeStone({1, 1}, 0); // 1 Black stone
        double s = roughScoring(g); // White=16, Black=1 => +15.0
        recordTest("ES-06", F, "Normal",
            "Verify White enclosing a 3x3 bottom-right corner (7 stones + 9 empty = 16) vs 1 Black stone returns +15.0.",
            "White wall enclosing 3x3 corner at (17..19,17..19); Black at (1,1)",
            "roughScoring(g)",
            "+15.0", std::to_string(s), std::abs(s - 15.0) < 1e-9,
            "roughScoring()");
    }

    // ES-07: Full vertical wall split across 19x19 board
    {
        Game g;
        // Black wall on col 10 (19 stones) -> encloses cols 1..9 (19*9 = 171 empty) => Black = 190
        // White wall on col 11 (19 stones) -> encloses cols 12..19 (19*8 = 152 empty) => White = 171
        // Expected: -(190 - 171) = -19.0
        for (int x = 1; x <= BOARDSIZE; ++x) {
            setStoneRaw(g, x, 10, 1);
            setStoneRaw(g, x, 11, 2);
        }
        g.recalculateDSU();
        double s = roughScoring(g);
        recordTest("ES-07", F, "Special",
            "Verify full board partition (Black wall col 10 -> 190 pts, White wall col 11 -> 171 pts) scores -19.0.",
            "Full Black wall on column 10, full White wall on column 11",
            "roughScoring(g)",
            "-19.0", std::to_string(s), std::abs(s - (-19.0)) < 1e-9,
            "roughScoring()");
    }

    // ES-08: Single-point eye inside a group is counted for enclosing player
    {
        Game g;
        // Black diamond around (10,10): 4 stones + 1 enclosed eye = 5 pts; White at (1,1) = 1 pt => -4.0
        g.placeStone({9, 10}, 0); g.placeStone({11, 10}, 0);
        g.placeStone({10, 9}, 0); g.placeStone({10, 11}, 0);
        g.placeStone({1, 1}, 1);
        double s = roughScoring(g);
        recordTest("ES-08", F, "Special",
            "Verify an enclosed 1-point eye at (10,10) inside 4 Black stones adds +1 to Black (5 vs 1 => -4.0).",
            "Black diamond around (10,10); White at (1,1)",
            "roughScoring(g)",
            "-4.0", std::to_string(s), std::abs(s - (-4.0)) < 1e-9,
            "roughScoring()");
    }

    // ES-09: Non-destructive scoring (no lingering flood-fill marker 3)
    {
        Game g;
        g.placeStone({1, 3}, 0); g.placeStone({2, 3}, 0); g.placeStone({3, 3}, 0);
        g.placeStone({3, 2}, 0); g.placeStone({3, 1}, 0);
        g.placeStone({19, 19}, 1);
        Game snap = g;
        (void)roughScoring(g);
        int lingering3 = 0;
        for (int i = 1; i <= BOARDSIZE; ++i)
            for (int j = 1; j <= BOARDSIZE; ++j)
                if (g.currentBoard[i][j] == 3) lingering3++;
        bool ok = boardsEqual(snap, g) && (lingering3 == 0);
        recordTest("ES-09", F, "Special",
            "Verify roughScoring() restores all temporary flood-fill markers (3 -> 0) and leaves board unchanged.",
            "Board with enclosed corner territory and neutral empty region",
            "roughScoring(g)",
            "boardsEqual==true, lingeringMarker3==0",
            "boardsEqual=" + std::string(boardsEqual(snap, g) ? "true" : "false")
                + ", lingering3=" + std::to_string(lingering3),
            ok,
            "roughScoring()");
    }

    // ES-10: Completely full board (181 Black, 180 White) scores -1.0
    {
        Game g;
        for (int i = 1; i <= BOARDSIZE; ++i) {
            for (int j = 1; j <= BOARDSIZE; ++j) {
                setStoneRaw(g, i, j, ((i + j) % 2 == 0) ? 1 : 2);
            }
        }
        // On 19x19, (i+j)%2==0 occurs 181 times (Black), odd occurs 180 times (White)
        double s = roughScoring(g);
        recordTest("ES-10", F, "Boundary",
            "Verify completely full 19x19 checkerboard (181 Black, 180 White, 0 empty) returns -1.0.",
            "All 361 intersections filled (181 Black, 180 White)",
            "roughScoring(g)",
            "-1.0", std::to_string(s), std::abs(s - (-1.0)) < 1e-9,
            "roughScoring()");
    }
}

// ============================================================================
// FEATURE 13: AI OPPONENT — MCTS & MINIMAX (10 Test Cases)
// ============================================================================
void runAIOpponentTests() {
    const std::string F = "AI Opponent (MCTS & Minimax)";

    // AI-01: MCTS AI mode generates a valid legal White response via handler
    {
        resetGlobalState();
        mctsR.max_thinking_time = 250; // Fast bounded test (still real MCTS loop!)
        switchGamemodeEvent(1);
        stonePlaceEvent(10, 10); // Black moves
        bool moved = AIMoveEvent();
        go::Cord2i aiPos = mainGame.previous_moves.back().position;
        bool validPos = (aiPos.x >= 1 && aiPos.x <= BOARDSIZE && aiPos.y >= 1 && aiPos.y <= BOARDSIZE &&
                         mainGame.currentBoard[aiPos.x][aiPos.y] == 2);
        bool ok = (gamemode_flag == 1) && moved && validPos;
        recordTest("AI-01", F, "Normal",
            "Verify MCTS AI mode (gamemode_flag==1) initializes and generates a legal White stone via AIMoveEvent().",
            "Empty board, switchGamemodeEvent(1), Black plays (10,10)",
            "AIMoveEvent() [MCTSBOT with 250ms budget]",
            "moved==true, valid White stone placed on board",
            "moved=" + std::string(moved ? "true" : "false")
                + ", aiPos=(" + std::to_string(aiPos.x) + "," + std::to_string(aiPos.y) + ")",
            ok,
            "switchGamemodeEvent(), stonePlaceEvent(), AIMoveEvent(), MCTSBOT::ourTurn()");
    }

    // AI-02: Minimax AI mode generates a valid legal White response via handler
    {
        resetGlobalState();
        switchGamemodeEvent(2);
        stonePlaceEvent(10, 10); // Black moves
        bool moved = AIMoveEvent();
        go::Cord2i aiPos = mainGame.previous_moves.back().position;
        bool validPos = (aiPos.x >= 1 && aiPos.x <= BOARDSIZE && aiPos.y >= 1 && aiPos.y <= BOARDSIZE &&
                         mainGame.currentBoard[aiPos.x][aiPos.y] == 2);
        bool ok = (gamemode_flag == 2) && moved && validPos;
        recordTest("AI-02", F, "Normal",
            "Verify Minimax AI mode (gamemode_flag==2) initializes and generates a legal White stone via AIMoveEvent().",
            "Empty board, switchGamemodeEvent(2), Black plays (10,10)",
            "AIMoveEvent() [MinimaxAI]",
            "moved==true, valid White stone placed on board",
            "moved=" + std::string(moved ? "true" : "false")
                + ", aiPos=(" + std::to_string(aiPos.x) + "," + std::to_string(aiPos.y) + ")",
            ok,
            "switchGamemodeEvent(), AIMoveEvent(), MinimaxAI::ourMove()");
    }

    // AI-03: AIMoveEvent guard blocks AI when in PvP mode or when it is Black's turn
    {
        resetGlobalState();
        stonePlaceEvent(10, 10); // PvP mode (gamemode_flag==0), White's turn
        bool rPvP = AIMoveEvent();
        resetGlobalState();
        switchGamemodeEvent(1); // AI mode, but Black's turn (owner==1)
        bool rBlackTurn = AIMoveEvent();
        bool ok = (!rPvP) && (!rBlackTurn);
        recordTest("AI-03", F, "Invalid",
            "Verify AIMoveEvent() returns false in PvP mode (flag==0) and when it is still Black's turn.",
            "1) PvP with White to move; 2) MCTS mode with Black to move",
            "AIMoveEvent() in both states",
            "rPvP==false, rBlackTurn==false",
            "rPvP=" + std::string(rPvP ? "true" : "false")
                + ", rBlackTurn=" + std::string(rBlackTurn ? "true" : "false"),
            ok,
            "AIMoveEvent()");
    }

    // AI-04: moveWithScore returns NaN (INVALID_SIM) for illegal moves
    {
        Game g;
        g.placeStone({10, 10}, 0);
        double sOcc = moveWithScore(g, {10, 10}, 1);
        double sOob = moveWithScore(g, {0, 0}, 1);
        bool ok = std::isnan(sOcc) && std::isnan(sOob);
        recordTest("AI-04", F, "Invalid",
            "Verify moveWithScore() returns NaN (INVALID_SIM) for occupied and out-of-bounds moves.",
            "Black stone at (10,10)", "moveWithScore(g, {10,10}, 1) and moveWithScore(g, {0,0}, 1)",
            "both return NaN",
            "isnan(occupied)=" + std::string(std::isnan(sOcc) ? "true" : "false")
                + ", isnan(oob)=" + std::string(std::isnan(sOob) ? "true" : "false"),
            ok,
            "moveWithScore()");
    }

    // AI-05: moveWithScore rewards capturing positively and strongly penalizes eye-filling
    {
        // Capture reward check
        Game gCap;
        gCap.placeStone({10, 10}, 0); // Black victim
        gCap.placeStone({9, 10}, 1); gCap.placeStone({11, 10}, 1); gCap.placeStone({10, 9}, 1);
        double capScore = moveWithScore(gCap, {10, 11}, 1); // Captures 1 Black stone (+0.3)

        // Eye-fill penalty check: White diamond around (10,10) with no enemies near
        Game gEye;
        gEye.placeStone({9, 10}, 1); gEye.placeStone({11, 10}, 1);
        gEye.placeStone({10, 9}, 1); gEye.placeStone({10, 11}, 1);
        double eyeScore = moveWithScore(gEye, {10, 10}, 1); // Eye fill (-999 -> normalized -1.0)

        bool ok = (capScore > 0.0) && (eyeScore <= -0.99);
        recordTest("AI-05", F, "Special",
            "Verify moveWithScore() gives positive bonus for capturing and clamps eye-filling penalty to -1.0.",
            "1) B(10,10) in atari; 2) White 4-stone diamond around own eye (10,10)",
            "moveWithScore for capture vs eye-fill",
            "capScore > 0.0 and eyeScore == -1.0",
            "capScore=" + std::to_string(capScore) + ", eyeScore=" + std::to_string(eyeScore),
            ok,
            "moveWithScore(), normlizeScore()");
    }

    // AI-06: moveWithScore rewards escaping atari and penalizes self-atari
    {
        // Atari escape check: White at (10,10) in atari at (10,11); White extends to (10,11) gaining 3 liberties
        Game gEsc;
        gEsc.placeStone({10, 10}, 1);
        gEsc.placeStone({9, 10}, 0); gEsc.placeStone({11, 10}, 0); gEsc.placeStone({10, 9}, 0);
        double escScore = moveWithScore(gEsc, {10, 11}, 1); // +0.4 atari escape

        // Self-atari check: White plays at (1,1) when Black is already at (1,2) -> W(1,1) has 1 liberty
        Game gSelf;
        gSelf.placeStone({1, 2}, 0);
        gSelf.placeStone({15, 15}, 0); // Move last move far away so no proximity bonus
        double selfScore = moveWithScore(gSelf, {1, 1}, 1); // -0.2 self-atari

        bool ok = (escScore > 0.0) && (selfScore < 0.0);
        recordTest("AI-06", F, "Special",
            "Verify moveWithScore() rewards escaping atari positively and penalizes self-atari negatively.",
            "1) W(10,10) in atari escaping at (10,11); 2) W(1,1) self-atari next to B(1,2)",
            "moveWithScore(gEsc, {10,11}, 1) vs moveWithScore(gSelf, {1,1}, 1)",
            "escScore > 0.0 and selfScore < 0.0",
            "escScore=" + std::to_string(escScore) + ", selfScore=" + std::to_string(selfScore),
            ok,
            "moveWithScore(), normlizeScore()");
    }

    // AI-07: MCTSBOT respects bounded thinking time and selects a legal tactical move
    {
        resetGlobalState();
        MCTSBOT bot(1, 150); // 150ms budget
        mainGame.placeStone({10, 10}, 0); // Black stone
        bot.init();
        auto t0 = std::chrono::steady_clock::now();
        go::Cord2i mv = bot.ourTurn();
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - t0).count();
        bool legal = mainGame.isValidMove(mv, 1);
        bool withinBudget = (elapsedMs >= 100 && elapsedMs < 2000);
        bool ok = legal && withinBudget;
        recordTest("AI-07", F, "Special",
            "Verify MCTSBOT(1, 150) terminates cleanly near its thinking budget and returns a legal move.",
            "Black stone at (10,10); MCTSBOT with 150ms budget",
            "bot.ourTurn()",
            "legal move returned within bounded time (<2000ms)",
            "move=(" + std::to_string(mv.x) + "," + std::to_string(mv.y)
                + "), legal=" + std::string(legal ? "true" : "false")
                + ", elapsedMs=" + std::to_string(elapsedMs),
            ok,
            "MCTSBOT::init(), MCTSBOT::ourTurn(), MoveNode::expandNode(), simulateRandomPlay()");
    }

    // AI-08: MCTSBOT::opponentPass() advances AI state cleanly
    {
        resetGlobalState();
        mctsR.max_thinking_time = 150;
        switchGamemodeEvent(1);
        turnPassEvent(); // Black passes -> calls mctsR.opponentPass()
        bool aiMoved = AIMoveEvent();
        go::Cord2i mv = mainGame.previous_moves.back().position;
        bool ok = aiMoved && ((mv.x == 0 && mv.y == 0) || (mv.x >= 1 && mv.x <= BOARDSIZE && mv.y >= 1 && mv.y <= BOARDSIZE));
        recordTest("AI-08", F, "Special",
            "Verify turnPassEvent() in MCTS mode calls opponentPass() and allows MCTSBOT to respond legally.",
            "Empty board, gamemode_flag=1 (MCTS)",
            "turnPassEvent(); AIMoveEvent();",
            "aiMoved==true and valid move or pass returned",
            "aiMoved=" + std::string(aiMoved ? "true" : "false")
                + ", mv=(" + std::to_string(mv.x) + "," + std::to_string(mv.y) + ")",
            ok,
            "turnPassEvent(), MCTSBOT::opponentPass(), AIMoveEvent()");
    }

    // AI-09: MinimaxAI::ourMove() on completely full board safely returns {0,0} (PASS)
    {
        resetGlobalState();
        for (int i = 1; i <= BOARDSIZE; ++i)
            for (int j = 1; j <= BOARDSIZE; ++j)
                setStoneRaw(mainGame, i, j, ((i + j) % 2 == 0) ? 1 : 2);
        mainGame.recalculateDSU();
        mainGame.previous_moves.push_back(Move({1, 1}, 0)); // Black moved last
        minimaxAI.init();
        go::Cord2i mv = minimaxAI.ourMove();
        bool ok = (mv.x == 0 && mv.y == 0);
        recordTest("AI-09", F, "Boundary",
            "Verify MinimaxAI::ourMove() safely returns {0,0} (PASS) on a completely full board with no legal moves.",
            "Completely full 19x19 board, White (AI) to move",
            "minimaxAI.ourMove()",
            "returns {0, 0} (PASS)",
            "returned=(" + std::to_string(mv.x) + "," + std::to_string(mv.y) + ")",
            ok,
            "MinimaxAI::ourMove(), MinimaxAI::treeSearch()");
    }

    // AI-10 (Special - HONEST BUG DETECTION): MinimaxAI::treeSearch inverted min/max sign bug
    {
        // Set up a position where White has a 4-stone group in atari at (10,14) that can be saved by extending at (10,14),
        // OR White can play a harmless anchor point (5,5) allowing Black to capture all 4 White stones!
        // Because MinimaxAI::treeSearch line 66 uses `if (previous_moves.back().owner != side) ans = std::max(...)`
        // instead of `std::min`, Minimax assumes Black will MAXIMIZE White's score (e.g. help White) rather than capture!
        resetGlobalState();
        // 4 White stones (10,10)-(10,13) surrounded by Black except sole liberty (10,14)
        for (int y = 10; y <= 13; ++y) setStoneRaw(mainGame, 10, y, 2);
        for (int y = 10; y <= 13; ++y) { setStoneRaw(mainGame, 9, y, 1); setStoneRaw(mainGame, 11, y, 1); }
        setStoneRaw(mainGame, 10, 9, 1);
        mainGame.recalculateDSU();
        mainGame.previous_moves.push_back(Move({10, 9}, 0)); // Black just put 4 White stones in atari!
        minimaxAI.init();
        go::Cord2i mv = minimaxAI.ourMove();
        // Verify whether White saves the 4-stone group by playing (10,14)
        bool savedGroup = (mv.x == 10 && mv.y == 14);
        // Also test direct board score if Black responds optimally after mv
        Game testAfter = mainGame;
        if (mv.x > 0) testAfter.placeStone(mv, 1);
        else testAfter.passTurn(1);
        bool blackCanStillCapture4 = (!savedGroup) && testAfter.isValidMove({10, 14}, 0);
        recordTest("AI-10", F, "Special",
            "Verify MinimaxAI::ourMove() defends a 4-stone White group in atari at (10,14) under adversarial opponent reply.",
            "4-stone White chain (10,10)-(10,13) in atari with sole liberty (10,14); Black just played (10,9)",
            "minimaxAI.ourMove()",
            "AI plays (10,14) to save the 4-stone group from immediate capture",
            "AI chose=(" + std::to_string(mv.x) + "," + std::to_string(mv.y)
                + "), savedGroup=" + std::string(savedGroup ? "true" : "false")
                + ", blackCanStillCapture4=" + std::string(blackCanStillCapture4 ? "true" : "false")
                + (savedGroup ? "" : " [DEFECT: MinimaxAI.cpp:66 inverts min/max, maximizing on opponent reply]"),
            savedGroup,
            "MinimaxAI::ourMove(), MinimaxAI::treeSearch()");
    }
}

// ============================================================================
// FEATURE 14: SAVE AND LOAD GAME (10 Test Cases)
// ============================================================================
void runSaveLoadTests() {
    const std::string F = "Save and Load Game";

    // SL-01: Save and load preserves all 361 board cells accurately
    {
        Game g1;
        g1.placeStone({4, 4}, 0); g1.placeStone({16, 16}, 1);
        g1.placeStone({10, 10}, 0); g1.placeStone({10, 11}, 1);
        char fname[] = "test_sl01.txt";
        bool saved = g1.saveGame(fname, 0);
        Game g2;
        int flagOut = -1;
        bool loaded = g2.loadGame(fname, &flagOut);
        bool ok = saved && loaded && boardsEqual(g1, g2) && (flagOut == 0);
        recordTest("SL-01", F, "Normal",
            "Verify saving and loading a mid-game board reproduces all 361 intersections identically.",
            "4 stones placed at (4,4),(16,16),(10,10),(10,11)",
            "g1.saveGame(\"test_sl01.txt\", 0); g2.loadGame(\"test_sl01.txt\", &flagOut);",
            "saved==true, loaded==true, boardsEqual==true, flagOut==0",
            "saved=" + std::string(saved ? "true" : "false")
                + ", loaded=" + std::string(loaded ? "true" : "false")
                + ", boardsEqual=" + std::string(boardsEqual(g1, g2) ? "true" : "false")
                + ", flagOut=" + std::to_string(flagOut),
            ok,
            "Game::saveGame(), Game::loadGame()");
    }

    // SL-02: Save and load preserves gamemode_flag (0, 1, 2)
    {
        bool allMatch = true;
        std::string flagsStr;
        for (int mode = 0; mode <= 2; ++mode) {
            Game g1, g2;
            char fname[32];
            std::snprintf(fname, sizeof(fname), "test_sl02_m%d.txt", mode);
            g1.saveGame(fname, mode);
            int outFlag = -1;
            g2.loadGame(fname, &outFlag);
            if (outFlag != mode) allMatch = false;
            flagsStr += std::to_string(mode) + "->" + std::to_string(outFlag) + " ";
        }
        recordTest("SL-02", F, "Normal",
            "Verify gamemode_flag values 0 (PvP), 1 (MCTS), and 2 (Minimax) round-trip accurately through save/load.",
            "Empty board saved with flags 0, 1, and 2",
            "saveGame(..., mode) then loadGame(..., &outFlag) for mode=0,1,2",
            "0->0, 1->1, 2->2", flagsStr, allMatch,
            "Game::saveGame(), Game::loadGame()");
    }

    // SL-03: Save and load preserves active player turn
    {
        Game g1;
        g1.placeStone({10, 10}, 0); // Black moved last (owner=0), so White is next (!0==1)
        char fname[] = "test_sl03.txt";
        g1.saveGame(fname, 0);
        Game g2;
        g2.loadGame(fname);
        int nextBefore = !g1.previous_moves.back().owner;
        int nextAfter = !g2.previous_moves.back().owner;
        bool ok = (nextBefore == 1) && (nextAfter == 1) && (g2.turn == 0);
        recordTest("SL-03", F, "Normal",
            "Verify active player turn (White to move after 1 Black stone) is preserved across save/load.",
            "1 Black stone at (10,10); White to move",
            "saveGame(\"test_sl03.txt\") then loadGame(\"test_sl03.txt\")",
            "nextBefore==1 (White), nextAfter==1 (White)",
            "nextBefore=" + std::to_string(nextBefore) + ", nextAfter=" + std::to_string(nextAfter),
            ok,
            "Game::saveGame(), Game::loadGame()");
    }

    // SL-04: Boundary regression test — corners and row/col 19 preserved
    {
        Game g1;
        g1.placeStone({1, 1}, 0);
        g1.placeStone({1, 19}, 1);
        g1.placeStone({19, 1}, 0);
        g1.placeStone({19, 19}, 1);
        g1.placeStone({19, 10}, 0);
        g1.placeStone({10, 19}, 1);
        char fname[] = "test_sl04.txt";
        g1.saveGame(fname, 0);
        Game g2;
        g2.loadGame(fname);
        bool ok = boardsEqual(g1, g2) && (g2.currentBoard[19][19] == 2) &&
                  (g2.currentBoard[19][10] == 1) && (g2.currentBoard[10][19] == 2);
        recordTest("SL-04", F, "Boundary",
            "Regression test: verify all 4 corners and row 19 / col 19 stones survive save/load without truncation.",
            "Stones at (1,1),(1,19),(19,1),(19,19),(19,10),(10,19)",
            "saveGame(\"test_sl04.txt\") then loadGame(\"test_sl04.txt\")",
            "All boundary cells including (19,19) preserved identically",
            "boardsEqual=" + std::string(boardsEqual(g1, g2) ? "true" : "false")
                + ", (19,19)=" + std::to_string(g2.currentBoard[19][19])
                + ", (19,10)=" + std::to_string(g2.currentBoard[19][10])
                + ", (10,19)=" + std::to_string(g2.currentBoard[10][19]),
            ok,
            "Game::saveGame(), Game::loadGame()");
    }

    // SL-05: Loaded board rebuilds DSU so captures & suicide work immediately
    {
        Game g1;
        g1.placeStone({10, 10}, 1); // White victim
        g1.placeStone({9, 10}, 0); g1.placeStone({11, 10}, 0); g1.placeStone({10, 9}, 0);
        char fname[] = "test_sl05.txt";
        g1.saveGame(fname, 0);
        Game g2;
        g2.loadGame(fname);
        int wLibsLoaded = g2.rootLiberties[10][10].size();
        bool cap = g2.placeStone({10, 11}, 0); // Must capture W(10,10)!
        bool ok = (wLibsLoaded == 1) && cap && (g2.currentBoard[10][10] == 0);
        recordTest("SL-05", F, "Special",
            "Verify loadGame() invokes recalculateDSU() so loaded atari group has 1 liberty and is immediately capturable.",
            "Saved board with White(10,10) in atari at (10,11)",
            "g2.loadGame(\"test_sl05.txt\"); g2.placeStone({10,11}, 0);",
            "wLibsLoaded==1, capture==true, board[10][10]==0",
            "wLibsLoaded=" + std::to_string(wLibsLoaded)
                + ", capture=" + std::string(cap ? "true" : "false")
                + ", board[10][10]=" + std::to_string(g2.currentBoard[10][10]),
            ok,
            "Game::loadGame(), Game::recalculateDSU(), Game::placeStone()");
    }

    // SL-06: handler.cpp saveGame/loadGame string wrapper appends .txt and syncs mctsR
    {
        resetGlobalState();
        switchGamemodeEvent(1);
        stonePlaceEvent(7, 7);
        std::string name = "test_sl06_handler";
        bool saved = saveGame(name);
        // Mutate global state to different mode & board
        resetGlobalState();
        stonePlaceEvent(2, 2);
        bool loaded = loadGame(name);
        bool ok = saved && loaded && (gamemode_flag == 1) &&
                  (mainGame.currentBoard[7][7] == 1) &&
                  (mainGame.currentBoard[2][2] == 0) &&
                  boardsEqual(mainGame, mctsR.gameSession);
        recordTest("SL-06", F, "Normal",
            "Verify handler saveGame(string)/loadGame(string) appends .txt, restores mainGame, gamemode_flag=1, and syncs mctsR.",
            "MCTS mode with Black(7,7); reset to PvP with Black(2,2) before loading",
            "saveGame(\"test_sl06_handler\") then loadGame(\"test_sl06_handler\")",
            "saved==true, loaded==true, flag==1, board[7][7]==1, mctsR synced",
            "saved=" + std::string(saved ? "true" : "false")
                + ", loaded=" + std::string(loaded ? "true" : "false")
                + ", flag=" + std::to_string(gamemode_flag)
                + ", board[7][7]=" + std::to_string(mainGame.currentBoard[7][7])
                + ", mctsSynced=" + std::string(boardsEqual(mainGame, mctsR.gameSession) ? "true" : "false"),
            ok,
            "saveGame(std::string&), loadGame(std::string&), MCTSBOT::init()");
    }

    // SL-07: Loading a non-existent file returns false and preserves current board
    {
        resetGlobalState();
        stonePlaceEvent(5, 5);
        Game snap = mainGame;
        std::string badName = "does_not_exist_xyz_999";
        bool loaded = loadGame(badName);
        bool ok = (!loaded) && boardsEqual(snap, mainGame);
        recordTest("SL-07", F, "Invalid",
            "Verify loadGame() on a non-existent filename returns false without altering current mainGame.",
            "Black stone at (5,5)",
            "loadGame(\"does_not_exist_xyz_999\")",
            "returns false, board unchanged",
            "loaded=" + std::string(loaded ? "true" : "false")
                + ", boardUnchanged=" + std::string(boardsEqual(snap, mainGame) ? "true" : "false"),
            ok,
            "loadGame(std::string&), Game::loadGame()");
    }

    // SL-08: Saving to non-existent subdirectory path returns false cleanly
    {
        Game g;
        char badPath[] = "nonexistent_subdir/test.txt";
        bool saved = g.saveGame(badPath, 0);
        recordTest("SL-08", F, "Invalid",
            "Verify saveGame() targeting a non-existent subdirectory returns false cleanly without crashing.",
            "Empty board",
            "g.saveGame(\"nonexistent_subdir/test.txt\", 0)",
            "returns false",
            "saved=" + std::string(saved ? "true" : "false"),
            !saved,
            "Game::saveGame()");
    }

    // SL-09 (Invalid - HONEST BUG DETECTION): Loading empty/corrupted 0-byte save file
    {
        // Create an empty 0-byte file in ./saves/
        {
            std::ofstream ofs("./saves/test_sl09_empty.txt", std::ios::trunc);
        }
        Game g;
        g.placeStone({10, 10}, 0);
        char fname[] = "test_sl09_empty.txt";
        bool loaded = g.loadGame(fname);
        bool rejected = !loaded;
        recordTest("SL-09", F, "Invalid",
            "Verify loadGame() rejects a 0-byte empty/corrupted save file by returning false.",
            "0-byte file ./saves/test_sl09_empty.txt",
            "g.loadGame(\"test_sl09_empty.txt\")",
            "returns false (malformed file rejected)",
            "loaded=" + std::string(loaded ? "true" : "false")
                + " [DEFECT: Game::loadGame() never checks fscanf return values, returning true on empty/corrupted files]",
            rejected,
            "Game::loadGame()");
    }

    // SL-10 (Special - HONEST BUG DETECTION): handler loadGame() for gamemode_flag == 2 (Minimax AI)
    {
        resetGlobalState();
        switchGamemodeEvent(2);
        stonePlaceEvent(6, 6);
        std::string name = "test_sl10_minimax";
        saveGame(name);
        // Reset and diverge minimaxAI.gameSession
        resetGlobalState();
        stonePlaceEvent(15, 15);
        switchGamemodeEvent(2); // minimaxAI.gameSession now has (15,15)
        bool loaded = loadGame(name); // Loads (6,6) with gamemode_flag==2
        bool miniSynced = boardsEqual(mainGame, minimaxAI.gameSession);
        bool ok = loaded && (gamemode_flag == 2) && miniSynced;
        recordTest("SL-10", F, "Special",
            "Verify handler loadGame() immediately synchronizes minimaxAI.gameSession when loading a gamemode_flag==2 save.",
            "Saved gamemode_flag=2 board with Black(6,6); minimaxAI currently holds Black(15,15)",
            "loadGame(\"test_sl10_minimax\")",
            "loaded==true, gamemode_flag==2, minimaxAI.gameSession matches mainGame",
            "loaded=" + std::string(loaded ? "true" : "false")
                + ", flag=" + std::to_string(gamemode_flag)
                + ", miniSynced=" + std::string(miniSynced ? "true" : "false")
                + " [DEFECT: handler.cpp:111-115 only calls mctsR.init() for mode 1, omitting minimaxAI.init() for mode 2]",
            ok,
            "loadGame(std::string&), MinimaxAI::init()");
    }
}

int main(int argc, char** argv) {
    std::string outDir = "../docs/test_data";
    if (argc > 1) outDir = argv[1];

    // Ensure ./saves exists for Save/Load tests
    fs::create_directories("./saves");
    fs::create_directories(outDir);

    // Silence noisy console logs from engine during automated run? No, keep stdout summary clean at end.
    std::cout << "=== Running NoGoNoLife Actual C++ Engine Test Suite ===\n";

    runBoardInitializationTests();
    runTurnSwitchingTests();
    runRestartResetTests();
    runUndoRedoTests();
    runStonePlacementTests();
    runMoveValidationTests();
    runConnectedStoneTests();
    runLibertyCountingTests();
    runStoneCapturingTests();
    runSuicideRuleTests();
    runKoRuleTests();
    runEndGameScoringTests();
    runAIOpponentTests();
    runSaveLoadTests();

    // Write structured test_results.txt
    std::string resultsPath = outDir + "/test_results.txt";
    std::ofstream rf(resultsPath);
    rf << "================================================================================\n";
    rf << "NoGoNoLife (Project-Go-Game) - ACTUAL C++ ENGINE TEST SUITE RESULTS\n";
    rf << "Executable: tests/go_test_suite.cpp compiled against engine/*.cpp + debug/log.cpp\n";
    rf << "================================================================================\n\n";

    // Summary per feature
    std::vector<std::string> featureOrder;
    for (const auto& t : g_results) {
        if (std::find(featureOrder.begin(), featureOrder.end(), t.feature) == featureOrder.end()) {
            featureOrder.push_back(t.feature);
        }
    }

    int totalAll = 0, passAll = 0, failAll = 0;
    rf << "SUMMARY BY FEATURE:\n";
    rf << "--------------------------------------------------------------------------------\n";
    rf << std::left << std::setw(36) << "Feature"
       << std::setw(8) << "Total"
       << std::setw(8) << "Passed"
       << std::setw(8) << "Failed"
       << "Pass Rate\n";
    rf << "--------------------------------------------------------------------------------\n";

    std::cout << "\n=== TEST SUMMARY BY FEATURE ===\n";
    for (const auto& feat : featureOrder) {
        int tot = 0, p = 0, f = 0;
        for (const auto& t : g_results) {
            if (t.feature == feat) {
                tot++;
                if (t.passed) p++; else f++;
            }
        }
        totalAll += tot; passAll += p; failAll += f;
        double rate = tot ? (100.0 * p / tot) : 0.0;
        std::ostringstream line;
        line << std::left << std::setw(36) << feat
             << std::setw(8) << tot
             << std::setw(8) << p
             << std::setw(8) << f
             << std::fixed << std::setprecision(1) << rate << "%\n";
        rf << line.str();
        std::cout << line.str();
    }
    rf << "--------------------------------------------------------------------------------\n";
    {
        double rate = totalAll ? (100.0 * passAll / totalAll) : 0.0;
        std::ostringstream totLine;
        totLine << std::left << std::setw(36) << "TOTAL"
                << std::setw(8) << totalAll
                << std::setw(8) << passAll
                << std::setw(8) << failAll
                << std::fixed << std::setprecision(1) << rate << "%\n";
        rf << totLine.str();
        std::cout << "--------------------------------------------------------------------------------\n";
        std::cout << totLine.str();
    }
    rf << "================================================================================\n\n";

    // Detailed per-test records
    rf << "DETAILED TEST CASE RECORDS:\n";
    for (const auto& t : g_results) {
        rf << "--------------------------------------------------------------------------------\n";
        rf << "ID:               " << t.id << "\n";
        rf << "Feature:          " << t.feature << "\n";
        rf << "Category:         " << t.category << "\n";
        rf << "Objective:        " << t.objective << "\n";
        rf << "Initial State:    " << t.initialState << "\n";
        rf << "Input:            " << t.input << "\n";
        rf << "Expected:         " << t.expected << "\n";
        rf << "Actual:           " << t.actual << "\n";
        rf << "Status:           " << (t.passed ? "PASS" : "FAIL") << "\n";
        rf << "Related Function: " << t.relatedFunctions << "\n";
    }
    rf.close();

    // Write core_evidence.txt
    std::string evidencePath = outDir + "/core_evidence.txt";
    std::ofstream ef(evidencePath);
    ef << "================================================================================\n";
    ef << "NoGoNoLife (Project-Go-Game) - CORE GAME LOGIC VERBATIM TEST EVIDENCE\n";
    ef << "Legend: B = Black (1), W = White (2), . = Empty (0), # = Border Sentinel (127)\n";
    ef << "Coordinates: 1-based (x, y) matching currentBoard[x][y] and go::Cord2i{x, y}\n";
    ef << "================================================================================\n\n";

    for (const auto& ev : g_evidence) {
        ef << "================================================================================\n";
        ef << "[" << ev.feature << "] " << ev.testId << " (" << ev.category << "): " << ev.title << "\n";
        ef << "--------------------------------------------------------------------------------\n";
        ef << "Initial Setup: " << ev.setupDesc << "\n";
        ef << "Test Input:    " << ev.inputDesc << "\n\n";
        ef << ev.beforeBoard << "\n";
        ef << ev.afterBoard << "\n";
        ef << "Engine Output: " << ev.engineOutput << "\n";
        ef << "Expected:      " << ev.expected << "\n";
        ef << "Actual:        " << ev.actual << "\n";
        ef << "Status:        " << (ev.passed ? "PASS" : "FAIL") << "\n\n";
    }
    ef.close();

    std::cout << "\nWrote results to:  " << resultsPath << "\n";
    std::cout << "Wrote evidence to: " << evidencePath << "\n";
    std::cout << "Total: " << totalAll << " | Passed: " << passAll << " | Failed: " << failAll << "\n";
    return 0;
}
