#include "handler.hpp"


MCTSBOT mctsR;
MinimaxAI minimaxAI;
AlphaBetaAI BetaGO;

int gamemode_flag = 0; 
// 0 : play with human
// 1 : play with MCTS Random

bool switchGamemodeEvent(int index) {
    if (index == 0) {
        gamemode_flag = 0;
    } else if (index == 1) {
        gamemode_flag = 1;
        mctsR.init();
    } else if (index == 2) {
        gamemode_flag = 2;
        minimaxAI.init();
    } else if (index == 3) {
        gamemode_flag = 3;
        BetaGO.init();
    }
    return true;
}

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
bool moveWithAlphaBetaAI(int x, int y) {
    if (mainGame.placeStone({x, y}, !mainGame.previous_moves.back().owner)) {
        BetaGO.opponentMove(x, y);
        return true;
    }
    return false;
}

bool AIMoveEvent() {
    if (mainGame.gameend) return false;
    if (gamemode_flag == 0 || mainGame.previous_moves.back().owner != 0) return 0;
    else if (gamemode_flag == 1) {
        go::Cord2i loca = mctsR.ourTurn();
        if (loca.x == 0 && loca.y == 0) return mainGame.passTurn(!mainGame.previous_moves.back().owner);
        return mainGame.placeStone({loca.x, loca.y}, !mainGame.previous_moves.back().owner);
    } else if (gamemode_flag == 2) {
        go::Cord2i loca = minimaxAI.ourMove();
        std::cout << loca.x << " move move move " << loca.y << "\n";
        if (loca.x == 0 && loca.y == 0) return mainGame.passTurn(!mainGame.previous_moves.back().owner);
        return mainGame.placeStone({loca.x, loca.y}, !mainGame.previous_moves.back().owner);
    } else if (gamemode_flag == 3) {
        go::Cord2i loca = BetaGO.ourMove();
        std::cout << loca.x << " move move move " << loca.y << "\n";
        if (loca.x == 0 && loca.y == 0) return mainGame.passTurn(!mainGame.previous_moves.back().owner);
        return mainGame.placeStone({loca.x, loca.y}, !mainGame.previous_moves.back().owner);
    }
    // audio::SFX::placeStone();
    return 1;
}

bool stonePlaceEvent(int x, int y) {
    if (mainGame.gameend) return false;
    // audio::SFX::placeStone();
    if (gamemode_flag == 0) {
        return mainGame.placeStone({x, y}, !mainGame.previous_moves.back().owner);
    } else if (gamemode_flag == 1) {
        return moveWithMCTSRandom(x, y);
    } else if (gamemode_flag == 2) {
        return moveWithMinimaxAI(x, y);
    } else if (gamemode_flag == 3) {
        return moveWithAlphaBetaAI(x, y);
    }
    return false;
}

void turnPassEvent() {
    if (mainGame.gameend) return;
    mainGame.passTurn(!mainGame.previous_moves.back().owner);
    if (gamemode_flag == 0) {
    } else if (gamemode_flag == 1) {
        mctsR.opponentPass();
    } else if (gamemode_flag == 2) {
        minimaxAI.opponentPass();
    } else if (gamemode_flag == 3) {
        BetaGO.opponentPass();
    }
}

void undoEvent() {
    if (gamemode_flag == 0) {
        mainGame.undoMove(1);
    } else if (gamemode_flag == 1) {
        mainGame.undoMove(2);
        mctsR.init();
    } else if (gamemode_flag == 2) {
        mainGame.undoMove(2);
        minimaxAI.init();
    } else if (gamemode_flag == 3) {
        mainGame.undoMove(2);
        BetaGO.init();
    }
}

void redoEvent() {
    if (gamemode_flag == 0) {
        mainGame.redoMove(1);
    } else if (gamemode_flag == 1) {
        mainGame.redoMove(2);
        mctsR.init();
    } else if (gamemode_flag == 2) {
        mainGame.redoMove(2);
        minimaxAI.init();
    } else if (gamemode_flag == 3) {
        mainGame.redoMove(2);
        BetaGO.init();
    }
}

bool saveGame(std::string &filename) {
    char filenamewithextension[100];
    strcpy(filenamewithextension, (filename + ".txt").c_str());
    return mainGame.saveGame(filenamewithextension, gamemode_flag);
}

bool loadGame(std::string &filename) {
    char filenamewithextension[100];
    strcpy(filenamewithextension, (filename + ".txt").c_str());
    if (!mainGame.loadGame(filenamewithextension, &gamemode_flag)) return false;

    if (gamemode_flag == 0) {

    } if (gamemode_flag == 1) {
        mctsR.init();
    } if (gamemode_flag == 2) {
        minimaxAI.init();
    } if (gamemode_flag == 3) {
        BetaGO.init();
    }
    return true;
}