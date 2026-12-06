#include "engine.hpp"

bool INVALID_MOVE() {
    CONSOLE_LOG("INVALID MOVE\n");
    return false;
}

bool Game::isValidMove(go::Cord2i position, bool side) {
    if (position.x < 1 || position.x > BOARDSIZE || position.y < 1 || position.y > BOARDSIZE) return false;
    if (currentBoard[position.x][position.y] != 0) return false;
    int theirsideminlib = 67;
    int oursidetotallib = 0;
    go::Cord2i sus = {0, 0};
    for (int _ = 0; _ < 4; _++) {
        go::Cord2i adj = {position.x + ADJCORD_X[_], position.y + ADJCORD_Y[_]};
        if (currentBoard[adj.x][adj.y] == 127) continue;
        go::Cord2i adjroot = root(adj);
        if (currentBoard[adj.x][adj.y] != 0) {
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
        } else {
            oursidetotallib++;
        }
    }
    if (theirsideminlib > 1 && oursidetotallib == 0) return false;
    if (
        sus.x > 0 && sus.y > 0 &&
        previous_moves.back().placed.size() == 1 && previous_moves.back().removed.size() == 1 &&
        previous_moves.back().placed.back() == sus && previous_moves.back().removed.back() == position
    ) return false;
    return true;
}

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

bool Game::passTurn(bool side) {
    Move thismove({0, 0}, side);
    
    future_moves.clear();

    if (
        previous_moves.size() > 1 &&
        previous_moves.back().position.x == 0 &&
        previous_moves.back().position.y == 0
    ) {
        gameend = true;
    }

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
        future_moves.push_back(previous_moves.back());
        previous_moves.pop_back();
    }
    recalculateDSU();
    if (
        previous_moves.size() >= 3 &&
        previous_moves[previous_moves.size() - 1].position.x == 0 &&
        previous_moves[previous_moves.size() - 1].position.y == 0 &&
        previous_moves[previous_moves.size() - 2].position.x == 0 &&
        previous_moves[previous_moves.size() - 2].position.y == 0
    ) {
        gameend = true;
    }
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
    if (
        previous_moves.size() >= 3 &&
        previous_moves[previous_moves.size() - 1].position.x == 0 &&
        previous_moves[previous_moves.size() - 1].position.y == 0 &&
        previous_moves[previous_moves.size() - 2].position.x == 0 &&
        previous_moves[previous_moves.size() - 2].position.y == 0
    ) {
        gameend = true;
    }
    return true;
}

bool Game::saveGame(char *file_name, int gamemode_flag) {    
    char file_path[50] = "./saves/";

    strcat(file_path, file_name);
    FILE *save_file = fopen(file_path, "w");

    if (save_file == NULL) {
        CONSOLE_LOG("open file to save failed\n");
        return false;
    }

    // gamemode flag
    fprintf(save_file, "%d\n", gamemode_flag);

    // player that move last
    fprintf(save_file, "%d\n", previous_moves.back().owner);

    // board
    for (int i = 1; i < BOARDSIZE + 1; i++) {
        for (int j = 1; j < BOARDSIZE + 1; j++) {
            fprintf(save_file, "%d ", currentBoard[i][j]);
        }
        fprintf(save_file, "\n");
    }
    fclose(save_file);

    CONSOLE_LOG("SAVED\n");

    return true;
}

bool Game::loadGame(char *file_name, int *gamemode_flag) {
    char file_path[50] = "./saves/";

    strcat(file_path, file_name);
    FILE *save_file = fopen(file_path, "r");

    if (save_file == NULL) {
        CONSOLE_LOG("open file to load failed\n");
        return false;
    }

    // gamemode flag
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

    Move defaultMove({0, 0}, turn);
    previous_moves.clear();
    previous_moves.push_back(defaultMove);
    future_moves.clear();
    recalculateDSU();

    CONSOLE_LOG("LOADED\n");

    return true;
}

ScoreResult Game::calculateScore(double komi) const {
    ScoreResult result;
    result.komi = komi;

    bool visited[BOARDSIZE + 2][BOARDSIZE + 2] = {};

    for (int i = 1; i <= BOARDSIZE; i++) {
        for (int j = 1; j <= BOARDSIZE; j++) {
            int cell = currentBoard[i][j];

            // 1. Nếu là quân cờ -> đếm thẳng vào số quân
            if (cell == 1) {
                result.blackStones++;
                continue;
            }
            if (cell == 2) {
                result.whiteStones++;
                continue;
            }

            // 2. Nếu là ô trống và chưa duyệt -> chạy BFS loang cả vùng
            if (cell == 0 && !visited[i][j]) {
                std::queue<go::Cord2i> q;
                std::vector<go::Cord2i> region; // lưu lại các ô thuộc vùng này

                bool touchesBlack = false;
                bool touchesWhite = false;

                q.push({i, j});
                visited[i][j] = true;

                while (!q.empty()) {
                    go::Cord2i cur = q.front();
                    q.pop();
                    region.push_back(cur);

                    for (int dir = 0; dir < 4; dir++) {
                        int nx = cur.x + ADJCORD_X[dir];
                        int ny = cur.y + ADJCORD_Y[dir];
                        int neighbor = currentBoard[nx][ny];

                        if (neighbor == 127) continue; // gặp viền bàn cờ -> bỏ qua

                        if (neighbor == 0 && !visited[nx][ny]) {
                            visited[nx][ny] = true;
                            q.push({nx, ny});
                        } else if (neighbor == 1) {
                            touchesBlack = true;
                        } else if (neighbor == 2) {
                            touchesWhite = true;
                        }
                    }
                }

                // 3. Xác định vùng này thuộc về ai
                if (touchesBlack && !touchesWhite) {
                    result.blackTerritory += static_cast<int>(region.size());
                    for (const auto& pos : region) {
                        result.territoryOwner[pos.x][pos.y] = 1;
                    }
                } else if (touchesWhite && !touchesBlack) {
                    result.whiteTerritory += static_cast<int>(region.size());
                    for (const auto& pos : region) {
                        result.territoryOwner[pos.x][pos.y] = 2;
                    }
                }
                // Nếu chạm cả hai hoặc không chạm ai -> trung lập, không cộng điểm
            }
        }
    }

    // 4. Tổng hợp điểm & phân định thắng thua
    result.blackTotal = result.blackStones + result.blackTerritory;
    result.whiteTotal = result.whiteStones + result.whiteTerritory + komi;

    if (result.blackTotal > result.whiteTotal) {
        result.winner = 1;
    } else if (result.whiteTotal > result.blackTotal) {
        result.winner = 2;
    } else {
        result.winner = 0;
    }

    return result;
}

Game mainGame;