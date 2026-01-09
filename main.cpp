#include "BitBoard.hpp"

int main() {
    init_tables();
    Board board;
    board.clear();
    board.print();
    board.parseFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    board.print();
    return 0;
}