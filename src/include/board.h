#pragma once

#include <cstdint>
#include <tuple>
#include <vector>

struct Move {
    std::uint8_t from;
    std::uint8_t to;
};

class Board {
public:
    void set_start_position();
    void print_board();
    void make_move(Move move);
    std::vector<Move> legal_moves(bool colour);
    std::tuple<bool, int> piece_at(std::uint8_t square) const;
    bool is_in_check(bool colour);

private:
    std::vector<std::uint8_t> knight_moves(std::uint8_t square);
    std::vector<std::uint8_t> bishop_moves(std::uint8_t square);
    std::vector<std::uint8_t> rook_moves(std::uint8_t square);
    std::vector<std::uint8_t> pawn_moves(std::uint8_t square);
    std::vector<std::uint8_t> queen_moves(std::uint8_t square);
    std::vector<std::uint8_t> king_moves(std::uint8_t square);
    std::vector<Move> candidate_moves(bool colour);

    struct Pieces {
        std::uint64_t pawns   = 0;
        std::uint64_t knights = 0;
        std::uint64_t bishops = 0;
        std::uint64_t rooks   = 0;
        std::uint64_t queens  = 0;
        std::uint64_t king    = 0;
    };

    Pieces white;
    Pieces black;
};
