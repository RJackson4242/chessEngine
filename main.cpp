#include "board.hpp"
#include "search.hpp"

int main()
{
    Board b;
    b.parseFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    for (int i = 0; i < 200; i++)
    {
        b.printBoard();
        unsigned short move = searchRoot(7, b);
        int source = move & 0x3F;
        int target = (move >> 6) & 0x3F;
        int flag = (move >> 12) & 0xF;
        std::string moveStr;
        moveStr += 'a' + (source % 8);
        char sourceRank = '8' - (source / 8);
        moveStr += sourceRank;
        moveStr += " to ";
        moveStr += 'a' + (target % 8);
        moveStr += '8' - (target / 8);
        if (flag >= 8)
        {
            int promoPiece = (flag & 3);
            const char promoChars[] = {'n', 'b', 'r', 'q'};
            moveStr += " = ";
            moveStr += promoChars[promoPiece];
        }
        std::cout << moveStr << std::endl;
        b.makeMove(move);
    }
    return 0;
}