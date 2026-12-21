#pragma once

#include "board.h"

class Engine {
public:
    int evaluate(const Board& board);
    int minimax(Board& board, uint8_t depth, bool white);
};
