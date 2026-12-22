#include "tests.h"
#include "movegen.h"
#include <cstdint>
#include <vector>

std::uint64_t perft(Board& board, bool colour, int depth){

    if (depth == 0) return 1;


    std::uint64_t tot_moves = 0;

    for (Move move : legal_moves(board, colour)) {
        Board copy = board;
        copy.make_move(move);
        tot_moves += perft(copy, !colour, depth - 1);
    }

    return tot_moves;
}
