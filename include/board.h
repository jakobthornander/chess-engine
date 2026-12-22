#pragma once

#include "move.h"
#include "types.h"

#include <tuple>

class Board {
public:
    void set_start_position();
    void print_board();
    void make_move(Move move);

    std::tuple<bool, int> piece_at(Square square) const;
    Bitboard occupied(bool colour) const;
    Bitboard king(bool colour) const;

private:
    struct Pieces {
        Bitboard pawns   = 0;
        Bitboard knights = 0;
        Bitboard bishops = 0;
        Bitboard rooks   = 0;
        Bitboard queens  = 0;
        Bitboard king    = 0;
    };

    Pieces white;
    Pieces black;
};