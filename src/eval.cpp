#include "eval.h"

Score evaluate(const Board& board){

    Score total_score = 0;

    const Score piece_values[] = {0, 100, 300, 300, 500, 900, 0};

    for(Square square = 0; square < 64; square++) {
        auto [is_white, piece] = board.piece_at(square);

        if(is_white){
            total_score += piece_values[piece];
        } else {
            total_score -= piece_values[piece];
        }

    }
    return total_score;

}
