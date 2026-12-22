#include "search.h"
#include "movegen.h"
#include "eval.h"

#include <algorithm>

Score minimax(const Board& board, std::uint8_t depth, bool white) {
    const Score mate_score = 100000;
    auto moves = legal_moves(board, white);

    if(moves.empty()) {
        if (is_in_check(board, white)) {
            return white ? -mate_score : mate_score;
        }
        return 0; // Patt
    }

    if (depth == 0) {
        return evaluate(board);
    }

    Score best_score = white ? -mate_score : mate_score;

    for (Move move : moves) {
        Board copy = board;
        copy.make_move(move);

        Score score = minimax(copy, depth - 1, !white);

        if (white) {
            best_score = std::max(best_score, score);
        } else {
            best_score = std::min(best_score, score);
        }
    }

    return best_score;
}
