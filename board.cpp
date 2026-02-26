#include "board.hpp"
#include <map>
#include <iostream>

void Board::parseFEN(const std::string &fen)
{
    // clear board
    for (int i = 0; i < 12; ++i)
        bitboards[i] = 0ULL;
    for (int i = 0; i < 3; ++i)
        occupancies[i] = 0ULL;
    side = WHITE;
    enPassant = none;
    castle = 0;

    // mapping of characters to piece types
    std::map<char, int> charToPiece = {
        {'P', 0}, {'N', 1}, {'B', 2}, {'R', 3}, {'Q', 4}, {'K', 5}, {'p', 6}, {'n', 7}, {'b', 8}, {'r', 9}, {'q', 10}, {'k', 11}};

    int index = 0;

    for (int rank = 0; rank < 8; ++rank)
    {
        for (int file = 0; file < 8; ++file)
        {
            int square = rank * 8 + file;
            char c = fen[index];

            if (c == '/')
            {
                --file;
            }
            else if (isdigit(c))
            {
                file += (c - '0') - 1;
            }
            else
            {
                SET_BIT(bitboards[charToPiece[c]], square);
            }
            ++index;
        }
    }
    ++index;

    side = fen[index] == 'w' ? WHITE : BLACK;
    index += 2;

    while (fen[index] != ' ')
    {
        switch (fen[index])
        {
        case 'K':
            castle |= WK;
            break;
        case 'Q':
            castle |= WQ;
            break;
        case 'k':
            castle |= BK;
            break;
        case 'q':
            castle |= BQ;
            break;
        case '-':
            break;
        }
        ++index;
    }
    ++index;

    if (fen[index] != '-')
    {
        int file = fen[index] - 'a';
        int rank = fen[index + 1] - '1';
        enPassant = (7 - rank) * 8 + file;
    }
    else
    {
        enPassant = none;
    }

    updateOccupancies();
}

void Board::printBitboard(unsigned long long bitboard)
{
    std::cout << "\n";

    for (int rank = 0; rank < 8; ++rank)
    {
        for (int file = 0; file < 8; ++file)
        {
            int square = rank * 8 + file;

            std::cout << (GET_BIT(bitboard, square) ? " 1" : " .");
        }
        std::cout << "\n";
    }
    std::cout << "\n    Total Bits: " << __builtin_popcountll(bitboard) << "\n\n";
}

void Board::printBoard()
{
    char pieceToChar[12] = {'P', 'N', 'B', 'R', 'Q', 'K', 'p', 'n', 'b', 'r', 'q', 'k'};

    std::cout << "\n";

    for (int rank = 0; rank < 8; ++rank)
    {
        std::cout << " " << (8 - rank) << "  ";

        for (int file = 0; file < 8; ++file)
        {
            int square = rank * 8 + file;
            int piece = none;

            for (int pieceType = 0; pieceType < 12; ++pieceType)
            {
                if (GET_BIT(bitboards[pieceType], square))
                {
                    piece = pieceType;
                    break;
                }
            }
            std::cout << " " << ((piece != none) ? pieceToChar[piece] : '.') << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n     a  b  c  d  e  f  g  h\n\n";

    std::cout << "     Side:     " << ((side == WHITE) ? "White" : "Black") << "\n";

    std::cout << "     EnPassant:   ";
    if (enPassant != none)
        std::cout << (char)('A' + (enPassant % 8)) << (8 - (enPassant / 8)) << "\n";
    else
        std::cout << "None\n";

    std::cout << "     Castling: ";
    std::cout << ((castle & WK) ? 'K' : '-');
    std::cout << ((castle & WQ) ? 'Q' : '-');
    std::cout << ((castle & BK) ? 'k' : '-');
    std::cout << ((castle & BQ) ? 'q' : '-');
    std::cout << "\n\n";
}

bool Board::makeMove(unsigned short move)
{
    int source = move & 0x3F;
    int target = (move >> 6) & 0x3F;
    int flag = (move >> 12) & 0xF;

    int piece = -1;
    for (int i = PAWN; i <= KING; i++)
    {
        if (GET_BIT(bitboards[side * 6 + i], source))
        {
            piece = i;
            break;
        }
    }

    POP_BIT(bitboards[side * 6 + piece], source);
    SET_BIT(bitboards[side * 6 + piece], target);

    if (flag & 4)
    {
        int capSquare = target;

        if (flag == 5)
        {
            capSquare = (side == WHITE) ? target + 8 : target - 8;
        }

        int enemyOffset = (side ^ 1) * 6;
        for (int i = PAWN; i <= KING; i++)
        {
            if (GET_BIT(bitboards[enemyOffset + i], capSquare))
            {
                POP_BIT(bitboards[enemyOffset + i], capSquare);
                break;
            }
        }
    }

    if (flag >= 8)
    {
        POP_BIT(bitboards[side * 6 + PAWN], target);
        int promotedPiece = (flag & 3) + 1;
        SET_BIT(bitboards[side * 6 + promotedPiece], target);
    }

    if (flag == 2)
    {
        if (side == WHITE)
        {
            POP_BIT(bitboards[WHITE * 6 + ROOK], 63);
            SET_BIT(bitboards[WHITE * 6 + ROOK], 61);
        }
        else
        {
            POP_BIT(bitboards[BLACK * 6 + ROOK], 7);
            SET_BIT(bitboards[BLACK * 6 + ROOK], 5);
        }
    }
    else if (flag == 3)
    {
        if (side == WHITE)
        {
            POP_BIT(bitboards[WHITE * 6 + ROOK], 56);
            SET_BIT(bitboards[WHITE * 6 + ROOK], 59);
        }
        else
        {
            POP_BIT(bitboards[BLACK * 6 + ROOK], 0);
            SET_BIT(bitboards[BLACK * 6 + ROOK], 3);
        }
    }

    enPassant = -1;
    if (flag == 1)
    {
        enPassant = (side == WHITE) ? target + 8 : target - 8;
    }

    castle &= castling_rights_update[source];
    castle &= castling_rights_update[target];

    updateOccupancies();

    side ^= 1;

    int kingSquare = __builtin_ctzll(bitboards[(side ^ 1) * 6 + KING]);

    if (isSquareAttacked(kingSquare, side))
    {
        return false;
    }

    return true;
}

void Board::unmakeMove(unsigned short move, int capturedPiece, int prevCastle, int prevEnPassant)
{
    int source = move & 0x3F;
    int target = (move >> 6) & 0x3F;
    int flag = (move >> 12) & 0xF;

    castle = prevCastle;
    enPassant = prevEnPassant;

    side ^= 1;

    if (flag >= 8)
    {
        POP_BIT(bitboards[side * 6 + ((flag & 3) + 1)], target);
        SET_BIT(bitboards[side * 6 + PAWN], source);
    }
    else
    {
        int piece = getPieceAtSquare(target, side);
        POP_BIT(bitboards[side * 6 + piece], target);
        SET_BIT(bitboards[side * 6 + piece], source);
    }

    if (flag & 4)
    {
        int capSquare = target;

        if (flag == 5)
        {
            capSquare = (side == WHITE) ? target + 8 : target - 8;
        }

        if (capturedPiece != none)
        {
            SET_BIT(bitboards[((side ^ 1) * 6) + capturedPiece], capSquare);
        }
    }

    if (flag == 2)
    {
        if (side == WHITE)
        {
            POP_BIT(bitboards[WHITE * 6 + ROOK], 61);
            SET_BIT(bitboards[WHITE * 6 + ROOK], 63);
        }
        else
        {
            POP_BIT(bitboards[BLACK * 6 + ROOK], 5);
            SET_BIT(bitboards[BLACK * 6 + ROOK], 7);
        }
    }
    else if (flag == 3)
    {
        if (side == WHITE)
        {
            POP_BIT(bitboards[WHITE * 6 + ROOK], 59);
            SET_BIT(bitboards[WHITE * 6 + ROOK], 56);
        }
        else
        {
            POP_BIT(bitboards[BLACK * 6 + ROOK], 3);
            SET_BIT(bitboards[BLACK * 6 + ROOK], 0);
        }
    }

    updateOccupancies();
}