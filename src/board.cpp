#include "board.h"

#include <iostream>
#include <tuple>

void Board::set_start_position() {
    // Start for white
    white.pawns   = 0x000000000000FF00ULL;
    white.knights = 0x0000000000000042ULL;
    white.bishops = 0x0000000000000024ULL;
    white.rooks   = 0x0000000000000081ULL;
    white.queens  = 0x0000000000000010ULL;
    white.king    = 0x0000000000000008ULL;

    // Start for black
    black.pawns   = 0x00FF000000000000ULL;
    black.knights = 0x4200000000000000ULL;
    black.bishops = 0x2400000000000000ULL;
    black.rooks   = 0x8100000000000000ULL;
    black.queens  = 0x1000000000000000ULL;
    black.king    = 0x0800000000000000ULL;
}

/* 
    Returns a tuple representing which piece is on the given square
    nothing = 0;
    Pawn    = 1
    knight  = 2
    bishop  = 3
    rook    = 4
    queen   = 5
    king    = 6

    white = True
    black = False
*/
std::tuple<bool, int> Board::piece_at(Square square) const {
    if (square >= 64) {
        return {false, 0};
    }

    Bitboard bit = 1ULL << square;

    if (bit & white.pawns)   return {true, 1};
    if (bit & white.knights) return {true, 2};
    if (bit & white.bishops) return {true, 3};
    if (bit & white.rooks)   return {true, 4};
    if (bit & white.queens)  return {true, 5};
    if (bit & white.king)    return {true, 6};

    if (bit & black.pawns)   return {false, 1};
    if (bit & black.knights) return {false, 2};
    if (bit & black.bishops) return {false, 3};
    if (bit & black.rooks)   return {false, 4};
    if (bit & black.queens)  return {false, 5};
    if (bit & black.king)    return {false, 6};

    return {false, 0}; // Empty square
}

Bitboard Board::king(bool colour) const {
    return colour ? white.king : black.king;
}

Bitboard Board::occupied(bool colour) const {
    const Pieces& side = colour ? white : black;

    return side.pawns | side.knights | side.bishops |
           side.rooks | side.queens | side.king;
}

void Board::print_board() {
    const char* white_symbols = ".PNBRQK";
    const char* black_symbols = ".pnbrqk";

    for (int rank = 7; rank >= 0; --rank) {
        std::cout << rank + 1 << "  ";

        for (int file = 0; file < 8; ++file) {
            const Square square = static_cast<Square>(rank * 8 + (7 - file));
            auto [is_white, piece] = piece_at(square);

            char symbol = is_white ? white_symbols[piece] : black_symbols[piece];

            std::cout << symbol << ' ';
        }

        std::cout << '\n';
    }

    std::cout << "\n   a b c d e f g h\n";
}

void Board::make_move(Move move) {
    if (move.from >= 64 || move.to >= 64) {
        return;
    }

    auto [is_white, piece] = piece_at(move.from);
    auto [target_is_white, target_piece] = piece_at(move.to);

    if (piece == 0 || target_piece == 6 ||
        (target_piece != 0 && target_is_white == is_white)) {
        return;
    }

    Pieces& side = is_white ? white : black;
    Pieces& opponent = is_white ? black : white;

    const Bitboard from_bit = 1ULL << move.from;
    const Bitboard to_bit = 1ULL << move.to;

    switch (target_piece) {
        case 1: opponent.pawns   &= ~to_bit; break;
        case 2: opponent.knights &= ~to_bit; break;
        case 3: opponent.bishops &= ~to_bit; break;
        case 4: opponent.rooks   &= ~to_bit; break;
        case 5: opponent.queens  &= ~to_bit; break;
    }

    switch (piece) {
        case 1: side.pawns   &= ~from_bit; side.pawns   |= to_bit; break;
        case 2: side.knights &= ~from_bit; side.knights |= to_bit; break;
        case 3: side.bishops &= ~from_bit; side.bishops |= to_bit; break;
        case 4: side.rooks   &= ~from_bit; side.rooks   |= to_bit; break;
        case 5: side.queens  &= ~from_bit; side.queens  |= to_bit; break;
        case 6: side.king    &= ~from_bit; side.king    |= to_bit; break;
    }
}
