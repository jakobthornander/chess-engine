#include "tests.h"
#include <cstdint>
#include <vector>

uint64_t perft(Board& board, bool colour, int depth){

    if (depth == 0) return 1;

    std::vector<Move> legal_moves;
    legal_moves = board.legal_moves(colour);

    uint64_t tot_moves = 0;

    for(Move move : legal_moves){
        Board copy = board;
        copy.make_move(move);
        tot_moves += perft(copy, !colour, depth - 1);
    }

    return tot_moves;
}
