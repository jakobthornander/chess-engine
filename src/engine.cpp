
#include "include/engine.h"
#include "include/board.h"

#include <cstdint>
#include <algorithm>



int Engine::evaluate(const Board& board){

    int total_score = 0;

    const int piece_values[] = {0, 100, 300, 300, 500, 900, 0};

    for(uint8_t square = 0; square < 64; square++) {
        auto [is_white, piece] = board.piece_at(square);

        if(is_white){
            total_score += piece_values[piece];
        } else {
            total_score -= piece_values[piece];
        }

    }
    return total_score;

}

int Engine::minimax(Board& board, uint8_t depth, bool white) {
    const int mate_score = 100000;
    auto moves = board.legal_moves(white);

    if(moves.empty()) {
        if (board.is_in_check(white)) {
            return white ? -mate_score : mate_score;
        }
        return 0; // Patt
    }

    if (depth == 0) {
        return evaluate(board);
    }

    int best_score = white ? -mate_score : mate_score;

    for (Move move : moves) {
        Board copy = board;
        copy.make_move(move);

        int score = minimax(copy, depth - 1, !white);

        if (white) {
            best_score = std::max(best_score, score);
        } else {
            best_score = std::min(best_score, score);
        }
    }

    return best_score;
}

