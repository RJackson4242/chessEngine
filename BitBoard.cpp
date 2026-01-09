#include "BitBoard.hpp"
#include <iostream>

BitBoard SQUARE_BB[65]; 

void init_tables() {
    for (int i = 0; i < 64; i++) {
        SQUARE_BB[i] = 1ULL << i;
    }
    SQUARE_BB[64] = 0;
}

void Board::print() const {
    for (int rank = 7; rank >= 0; rank--) {
        for (int file = 0; file < 8; file++) {
            Square sq = rank * 8 + file;
            BitBoard bb = SQUARE_BB[sq];
            char pieceChar = '.';
            for (int color = 0; color < NUM_COLORS; color++) {
                for (int piece = 0; piece < NUM_PIECES; piece++) {
                    if (pieceBitboards[color][piece] & bb) {
                        pieceChar = "PNBRQKpnbrqk"[color * NUM_PIECES + piece];
                    }
                }
            }
            std::cout << pieceChar << ' ';
        }
        std::cout << std::endl;
    }
}