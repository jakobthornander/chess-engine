#pragma once

#include "board.h"
#include "move.h"

#include <vector>

std::vector<Move> legal_moves(const Board& board, bool colour);
bool is_in_check(const Board& board, bool colour);
