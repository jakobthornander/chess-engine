#pragma once

#include "board.h"
#include <cstdint>

std::uint64_t perft(Board& board, bool colour, int depth);
