#include <iostream>
#include "bitboard.hpp"
#include "fen.hpp"

const std::string KIWIPETE_FEN = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";

int main() {
    std::cout << "Chess Client Test\n\n";

    BoardState board;

    std::cout << "Test 1: Loading Standard Start Position...\n";
    std::string start_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    parse_fen(start_fen, board);
    
    board.print();

    std::cout << "   [Validation] Side to move: " << (board.side_to_move == WHITE ? "White" : "Black") << "\n";
    std::cout << "   [Validation] Occupancy (Both) Count: " << BitUtils::count_bits(board.occupancies[BOTH]) << " (Should be 32)\n";

    std::cout << "\n----------------------------------------------------\n";
    std::cout << "Test 2: Loading Kiwipete...\n";
    parse_fen(KIWIPETE_FEN, board);

    board.print();

    std::cout << "   [Validation] Side to move: " << (board.side_to_move == WHITE ? "White" : "Black") << "\n";
    std::cout << "   [Validation] Castling Rights: " << board.castle_rights << " (15 = 1111 binary means all rights)\n";
    
    bool knightOnE5 = BitUtils::get_bit(board.pieces[N], e5);
    std::cout << "   [Validation] White Knight on E5? " << (knightOnE5 ? "YES" : "NO") << "\n";

    return 0;
}