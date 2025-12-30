#include "bitboard.hpp"
#include <iostream>

BoardState::BoardState() {
    pieces.fill(0ULL);
    occupancies.fill(0ULL);
    side_to_move = WHITE;
    en_passant_sq = no_sq;
    castle_rights = 0;
}

void BoardState::print() const {
    std::cout << "\n   +---+---+---+---+---+---+---+---+\n";
    for (int rank = 7; rank >= 0; rank--) {
        std::cout << " " << rank + 1 << " |";
        for (int file = 0; file < 8; file++) {
            int sq = rank * 8 + file;
            char piece_char = '.';
            
            // Inefficient loop, but okay for debug printing
            for (int p = 0; p < 12; p++) {
                if (BitUtils::get_bit(pieces[p], static_cast<Square>(sq))) {
                    // Map enum index to char...
                    const char* piece_chars = "PNBRQKpnbrqk";
                    piece_char = piece_chars[p];
                    break;
                }
            }
            std::cout << " " << piece_char << " |";
        }
        std::cout << "\n   +---+---+---+---+---+---+---+---+\n";
    }
    std::cout << "     a   b   c   d   e   f   g   h\n\n";
    std::cout << "   Side: " << (side_to_move == WHITE ? "White" : "Black") << "\n";
    std::cout << "   EnPassant: " << en_passant_sq << "\n";
    std::cout << "   Castling: " << castle_rights << "\n";
}
