#pragma once

#include <iostream>
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <stdint.h>
#include <queue>
#include <deque>
#include <stack>
#include <utility>
#include <fstream>
#include <set>
#include <math.h>
#include <random>       // std::default_random_engine
#include <chrono>       // std::chrono::system_clock
#include <algorithm>    // std::shuffle
#include <array>

#include "debug/log.hpp"
#include "engine/engine.hpp"
#include "engine/MCTSRandomAI.hpp"

#define ln(x) log(x)

class AlphaBetaAI {
public:
    Game gameSession;

    unsigned int seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 rng{seed};

    int max_thinking_time;

    bool side;

    AlphaBetaAI(bool ourside = 1, int maxtimethink = 2200) {
        side = ourside;
        max_thinking_time = maxtimethink;
    }

    bool init() {
        gameSession = mainGame;

        return 1;
    }

    go::Cord2i ourMove();
    void opponentMove(int8_t x, int8_t y);
    void opponentPass();
private:
    float treeSearch(int depth, float mini, float maxi);
};