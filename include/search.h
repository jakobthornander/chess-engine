#pragma once

#include "board.h"
#include "types.h"

#include <cstdint>

Score minimax(const Board& board, std::uint8_t depth, bool white);
