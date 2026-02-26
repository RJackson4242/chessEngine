#include "board.hpp"

unsigned long long Board::perft(int depth)
{
    if (depth == 0)
    {
        return 1ULL;
    }

    unsigned short moveList[256];
    int moveCount = 0;
    generateMoves(moveList, moveCount);

    unsigned long long nodes = 0;

    for (int i = 0; i < moveCount; i++)
    {
        unsigned short move = moveList[i];

        int prevCastleRights = castle;
        int prevEnPassant = enPassant;
        int flag = (move >> 12) & 0xF;
        int target = (move >> 6) & 0x3F;

        int capturedPiece = -1;
        if (flag & 4)
        {
            if (flag == 5)
            {
                capturedPiece = PAWN;
            }
            else
            {
                capturedPiece = getPieceAtSquare(target, side ^ 1);
            }
        }

        bool isLegal = makeMove(move);

        if (isLegal)
        {
            nodes += perft(depth - 1);
        }

        unmakeMove(move, capturedPiece, prevCastleRights, prevEnPassant);
    }

    return nodes;
}