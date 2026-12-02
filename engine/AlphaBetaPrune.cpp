#include "AlphaBetaPrune.hpp"



const int MINIMAX_DEPTH = 3;
go::Cord2i AlphaBetaAI::ourMove() {
    std::pair<float, go::Cord2i> mini = {-INFINITY, {0, 0}}, maxi = {INFINITY, {0, 0}};
    gameSession = mainGame;
    bool prevowner = gameSession.previous_moves.back().owner;
    std::pair<float, go::Cord2i> ans;

    gameSession.passTurn(!prevowner);
    ans = {treeSearch(MINIMAX_DEPTH - 1, mini.first, maxi.first), {0, 0}};
    gameSession.undoMove(1);
    for (int i = 1; i <= BOARDSIZE; i++) {
        for (int j = 1; j <= BOARDSIZE; j++) {
            if (gameSession.currentBoard[i][j] == 0) {
                bool is_valid_move = 0; // only place moves next to some stone and 
                if ((i % 5 == 0) && (j % 5 == 0)) is_valid_move = 1;
                for (int _ = 0; _ < 8; _++) {
                    int x = i + PROCORD_X[_], y = j + PROCORD_Y[_];
                    if ((int) gameSession.currentBoard[x][y] == 1 || (int) gameSession.currentBoard[x][y] == 2) is_valid_move = 1;
                } 
                if (!is_valid_move) continue;
                
                float reward = moveWithScore(gameSession, {i, j}, !prevowner);
                if (!std::isfinite(reward)) continue;
                // us chose - so chose good for us
                ans = std::max(ans, {treeSearch(MINIMAX_DEPTH - 1, mini.first, maxi.first) + reward, {i, j}}, [] (std::pair<float, go::Cord2i> a, std::pair<float, go::Cord2i> b) {return a.first < b.first;});
                gameSession.undoMove(1);

                if (ans.first > mini.first) {
                    mini = ans;
                }
            }
        }
    }
    return ans.second;
}

void AlphaBetaAI::opponentMove(int8_t x, int8_t y) {
    gameSession.placeStone({x, y}, !side);
}

void AlphaBetaAI::opponentPass() {
    gameSession.passTurn(!side);
}

float AlphaBetaAI::treeSearch(int depth, float mini, float maxi) {
    if (depth <= 0 || (gameSession.previous_moves.size() > 1 && (gameSession.previous_moves.back().position.x == 0 && (gameSession.previous_moves.end() - 2)->position.x == 0 )) ) {
        return roughScoring(gameSession);
    }

    bool pruned = false;

    bool prevowner = gameSession.previous_moves.back().owner;
    float ans;
    gameSession.passTurn(!prevowner);
    ans = treeSearch(depth - 1, mini, maxi);
    gameSession.undoMove(1);
    for (int i = 1; i <= BOARDSIZE; i++) {
        for (int j = 1; j <= BOARDSIZE; j++) {
            if (gameSession.currentBoard[i][j] == 0) {
                bool is_valid_move = 0; // only place moves next to some stone and 
                if ((i % 5 == 0) && (j % 5 == 0)) is_valid_move = 1;
                for (int _ = 0; _ < 8; _++) {
                    int x = i + PROCORD_X[_], y = j + PROCORD_Y[_];
                    if ((int) gameSession.currentBoard[x][y] == 1 || (int) gameSession.currentBoard[x][y] == 2) is_valid_move = 1;
                } 
                if (!is_valid_move) continue;
                
                float reward = moveWithScore(gameSession, {i, j}, !prevowner);
                if (!std::isfinite(reward)) continue;
                if (gameSession.previous_moves.back().owner != side) {
                    // us chose - so chose good for us
                    ans = std::max(ans, treeSearch(depth - 1, mini, maxi) + reward);
                    if (ans > mini) {
                        mini = ans;
                    }
                    if (ans > maxi) {
                        pruned = true;
                    }
                } else {
                    // not us - so chose not good for us
                    ans = std::min(ans, treeSearch(depth - 1, mini, maxi) - reward);
                    if (ans < maxi) {
                        maxi = ans;
                    }
                    if (ans < mini) {
                        pruned = true;
                    }
                }
                gameSession.undoMove(1);
                if (pruned) return ans;
            }
        }
    }
    return ans;
}