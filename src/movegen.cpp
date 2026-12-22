#include "movegen.h"

#include <vector>

std::vector<Square> knight_moves(const Board& board, Square square) {
    std::vector<Square> valid_moves;

    auto [colour, piece] = board.piece_at(square);
    bool player_colour   = colour;

    int row = square / 8;
    int col = square % 8; 
    
    const int offsets[8][2] = {
        { 2, 1}, { 2, -1},
        {-2, 1}, {-2, -1},
        { 1, 2}, { 1, -2},
        {-1, 2}, {-1, -2}
    };
    
    for (const auto& [dr, dc] : offsets) {
        int new_row = row + dr;
        int new_col = col + dc;

        if (new_row < 0 || new_row >= 8 ||
            new_col < 0 || new_col >= 8) {
            continue;
        }

        Square target = static_cast<Square>(new_row * 8 + new_col);
        auto [target_colour, target_piece] = board.piece_at(target);

        if (target_colour != player_colour || target_piece == 0) {
            valid_moves.push_back(target);
        }
    }
    return valid_moves;
}

std::vector<Square> bishop_moves(const Board& board, Square square) {
    std::vector<Square> valid_moves;
    auto [colour, piece] = board.piece_at(square);
    bool player_colour = colour;

    int row = square / 8;
    int col = square % 8;

    const int directions[4][2] = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    for (const auto& [dr, dc] : directions) {
        int new_row = row + dr;   
        int new_col = col + dc;

        while (new_row >= 0 && new_row < 8 &&
               new_col >= 0 && new_col < 8) {

            Square target = static_cast<Square>(new_row * 8 + new_col);
            auto [target_colour, target_piece] = board.piece_at(target);
            
            if (target_piece == 0) {
                valid_moves.push_back(target);
            } else if (target_colour != player_colour) {
                valid_moves.push_back(target);
                break;
            } else {
                break;
            } 

            new_row += dr;
            new_col += dc;
        }
    }
    return valid_moves;
}

std::vector<Square> rook_moves(const Board& board, Square square) {
    std::vector<Square> valid_moves;

    auto [colour, piece] = board.piece_at(square);
    bool player_colour   = colour;

    int row = square / 8;
    int col = square % 8;

    const int directions[4][2] {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    for (const auto& [dr, dc] : directions) {

        int new_row = row + dr;
        int new_col = col + dc;

        while (new_row >= 0 && new_row < 8 &&
               new_col >= 0 && new_col < 8) {

            Square target = static_cast<Square>(new_row * 8 + new_col);
            auto [target_colour, target_piece] = board.piece_at(target);
            
            if (target_piece == 0) {
                valid_moves.push_back(target);
            } else if (target_colour != player_colour) {
                valid_moves.push_back(target);
                break;
            } else {
                break;
            } 

            new_row += dr;
            new_col += dc;
        }

    }
    return valid_moves;
}

std::vector<Square> pawn_moves(const Board& board, Square square) {
    std::vector<Square> valid_moves;

    if (square >= 64) {
        return valid_moves;
    }

    auto [player_colour, piece] = board.piece_at(square);
    if (piece != 1) {
        return valid_moves;
    }

    int row = square / 8;
    int col = square % 8;
    int direction = player_colour ? 1 : -1;
    int start_row = player_colour ? 1 : 6;
    int max_steps = (row == start_row) ? 2 : 1;

    for (int step = 1; step <= max_steps; ++step) {
        int new_row = row + step * direction;
        if (new_row < 0 || new_row >= 8) {
            break;
        }

        Square target = static_cast<Square>(new_row * 8 + col);
        const auto [_, target_piece] = board.piece_at(target);
        if (target_piece != 0) {
            break;
        }

        valid_moves.push_back(target);
    }

    int new_row = row + direction;
    if (new_row < 0 || new_row >= 8) {
        return valid_moves;
    }

    for (int dc : {-1, 1}) {
        int new_col = col + dc;
        if (new_col < 0 || new_col >= 8) {
            continue;
        }

        Square target = static_cast<Square>(new_row * 8 + new_col);
        auto [target_colour, target_piece] = board.piece_at(target);
        if (target_piece != 0 && target_colour != player_colour) {
            valid_moves.push_back(target);
        }
    }

    return valid_moves;
}

std::vector<Square> queen_moves(const Board& board, Square square) {
    std::vector<Square> valid_moves;

    auto [colour, piece] = board.piece_at(square);
    bool player_colour   = colour;

    int row = square / 8;
    int col = square % 8;

    const int directions[8][2] = {
        { 1, 0}, { -1, 0},
        { 0, 1}, { 0, -1},
        { 1, 1}, { 1, -1},
        {-1, 1}, {-1, -1}
    };

    for (const auto& [dr, dc] : directions) {

        int new_row = row + dr;
        int new_col = col + dc;

        while (new_row >= 0 && new_row < 8 &&
               new_col >= 0 && new_col < 8) {

            Square target = static_cast<Square>(new_row * 8 + new_col);
            auto [target_colour, target_piece] = board.piece_at(target);
            
            if (target_piece == 0) {
                valid_moves.push_back(target);
            } else if (target_colour != player_colour) {
                valid_moves.push_back(target);
                break;
            } else {
                break;
            } 

            new_row += dr;
            new_col += dc;
        }

    }
    return valid_moves;
}

std::vector<Square> king_moves(const Board& board, Square square) {
    std::vector<Square> valid_moves;

    auto [player_colour, piece] = board.piece_at(square);

    int row = square / 8;
    int col = square % 8;

    const int offsets[8][2] = {
        { 1,  0}, {-1,  0}, { 0,  1}, { 0, -1},
        { 1,  1}, { 1, -1}, {-1,  1}, {-1, -1}
    };

    for (const auto& [dr, dc] : offsets) {
        int new_row = row + dr;
        int new_col = col + dc;

        if (new_row < 0 || new_row >= 8 ||
            new_col < 0 || new_col >= 8) {
            continue;
        }

        Square target = static_cast<Square>(new_row * 8 + new_col);
        auto [target_colour, target_piece] = board.piece_at(target);

        if (target_piece == 0) {
            valid_moves.push_back(target);
        } else if (target_colour != player_colour) {
            valid_moves.push_back(target);
        }
    }

    return valid_moves;
}

std::vector<Move> candidate_moves(const Board& board, bool colour) {
    const Bitboard all_pieces = board.occupied(colour);

    std::vector<Move> moves;
    std::vector<Square> temp;

    for (Square i = 0; i < 64; i++) {
        if ((1ULL << i) & all_pieces) {
            const auto [_, piece] = board.piece_at(i);

            switch (piece) {
                case 1: temp = pawn_moves(board, i); break;
                case 2: temp = knight_moves(board, i); break;
                case 3: temp = bishop_moves(board, i); break;
                case 4: temp = rook_moves(board, i); break;
                case 5: temp = queen_moves(board, i); break;
                case 6: temp = king_moves(board, i); break;
                default: continue;
            }

            for (Square target : temp) {
                moves.push_back({i, target});
            }
        }
    }

    return moves;
}

bool is_in_check(const Board& board, bool colour) {

    auto all_moves = candidate_moves(board, !colour);
    Bitboard king = board.king(colour);

    for (Move move : all_moves) {
        if (king & (1ULL << move.to)) {
            return true;
        }
    }
    return false;
}

std::vector<Move> legal_moves(const Board& board, bool colour) {
    std::vector<Move> moves;
    const Bitboard enemy_king = board.king(!colour);

    for (Move move : candidate_moves(board, colour)) {
        if (enemy_king & (1ULL << move.to)) {
            continue;
        }

        Board copy = board;
        copy.make_move(move);

        if (!is_in_check(copy, colour)) {
            moves.push_back(move);
        }
    }

    return moves;
}
