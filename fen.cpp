#include "fen.hpp"
#include <sstream>
#include <vector>
#include <cctype>

namespace {
    int char_to_piece(char c) {
        switch (c) {
            case 'P': return P; case 'N': return N; case 'B': return B; 
            case 'R': return R; case 'Q': return Q; case 'K': return K;
            case 'p': return p; case 'n': return n; case 'b': return b; 
            case 'r': return r; case 'q': return q; case 'k': return k;
            default: return -1;
        }
    }
}

void parse_fen(const std::string& fen, BoardState& board) {
    board = BoardState(); 

    std::stringstream ss(fen);
    std::string placement, color, castling, enpassant;
    ss >> placement >> color >> castling >> enpassant;

    int rank = 7;
    int file = 0;

    for (char c : placement) {
        if (c == '/') {
            rank--;
            file = 0;
        } else if (isdigit(c)) {
            file += (c - '0');
        } else {
            int piece = char_to_piece(c);
            if (piece != -1) {
                int sq = rank * 8 + file;
                BitUtils::set_bit(board.pieces[piece], static_cast<Square>(sq));
            }
            file++;
        }
    }

    board.side_to_move = (color == "w") ? WHITE : BLACK;

    board.castle_rights = 0;
    if (castling != "-") {
        for (char c : castling) {
            if (c == 'K') board.castle_rights |= WK;
            if (c == 'Q') board.castle_rights |= WQ;
            if (c == 'k') board.castle_rights |= BK;
            if (c == 'q') board.castle_rights |= BQ;
        }
    }

    if (enpassant != "-") {
        int f = enpassant[0] - 'a';
        int r = enpassant[1] - '1';
        board.en_passant_sq = r * 8 + f;
    } else {
        board.en_passant_sq = no_sq;
    }

    board.update_occupancies();
}