#pragma once
#include <iostream>
#include "types.hpp"

void initAttacks();

class Board
{
public:
    unsigned long long bitboards[12];
    unsigned long long occupancies[3];
    int side;
    int enPassant;
    int castle;

    Board()
    {
        static bool isInitialized = false;
        if (!isInitialized)
        {
            initAttacks();
            isInitialized = true;
        }

        for (int i = 0; i < 12; ++i)
            bitboards[i] = 0ULL;
        for (int i = 0; i < 3; ++i)
            occupancies[i] = 0ULL;
        side = WHITE;
        enPassant = -1;
        castle = 0;
    }

    void updateOccupancies()
    {
        occupancies[WHITE] = 0ULL;
        for (int p = 0; p < 6; ++p)
            occupancies[WHITE] |= bitboards[p];

        occupancies[BLACK] = 0ULL;
        for (int p = 6; p < 12; ++p)
            occupancies[BLACK] |= bitboards[p];

        occupancies[BOTH] = occupancies[WHITE] | occupancies[BLACK];
    }

    void parseFEN(const std::string &fen);
    void printBitboard(unsigned long long bitboard);
    void printBoard();
    bool makeMove(unsigned short move);
    void unmakeMove(unsigned short move, int capturedPiece, int prevCastle, int prevEnPassant);

    bool isSquareAttacked(int square, int attackerColour);
    int getPieceAtSquare(int square, int colour);
    void generateMoves(unsigned short *moveList, int &moveCount);

    unsigned long long perft(int depth);
};