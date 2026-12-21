#pragma once

#include "../src/include/board.h"
#include <cstdint>

uint64_t perft(Board& board, bool colour, int depth);