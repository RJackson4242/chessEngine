#include <immintrin.h>
#include "board.hpp"
#include "attacks.hpp"
#include "move.hpp"

bool Board::isSquareAttacked(int square, int attackerColour)
{
    unsigned long long allPieces = occupancies[BOTH];

    if (knight_attacks[square] & bitboards[attackerColour * 6 + KNIGHT])
        return true;

    if (king_attacks[square] & bitboards[attackerColour * 6 + KING])
        return true;

    if (rook_attacks[square][_pext_u64(allPieces, rook_masks[square])] & (bitboards[attackerColour * 6 + ROOK] | bitboards[attackerColour * 6 + QUEEN]))
        return true;

    if (bishop_attacks[square][_pext_u64(allPieces, bishop_masks[square])] & (bitboards[attackerColour * 6 + BISHOP] | bitboards[attackerColour * 6 + QUEEN]))
        return true;

    if (pawn_attacks[attackerColour ^ 1][square] & bitboards[attackerColour * 6 + PAWN])
        return true;

    return false;
}

int Board::getPieceAtSquare(int square, int colour)
{
    int piece = -1;
    for (int i = PAWN; i <= KING; i++)
    {
        if (GET_BIT(bitboards[colour * 6 + i], square))
        {
            piece = i;
            break;
        }
    }
    return piece;
}

void Board::generateMoves(unsigned short *moveList, int &moveCount)
{
    moveCount = 0;

    unsigned long long friendlyPieces = occupancies[side];
    unsigned long long enemyPieces = occupancies[side ^ 1];
    unsigned long long allPieces = occupancies[BOTH];

    unsigned long long knights = bitboards[side * 6 + KNIGHT];
    while (knights)
    {
        int fromSquare = __builtin_ctzll(knights);
        unsigned long long moves = knight_attacks[fromSquare] & ~friendlyPieces;
        while (moves)
        {
            int toSquare = __builtin_ctzll(moves);
            int flag = (GET_BIT(enemyPieces, toSquare)) ? CAPTURE : NORMAL_MOVE;
            moveList[moveCount++] = create_move(fromSquare, toSquare, flag);
            moves &= moves - 1;
        }
        knights &= knights - 1;
    }

    unsigned long long kings = bitboards[side * 6 + KING];
    while (kings)
    {
        int fromSquare = __builtin_ctzll(kings);
        unsigned long long moves = king_attacks[fromSquare] & ~friendlyPieces;
        while (moves)
        {
            int toSquare = __builtin_ctzll(moves);
            int flag = (GET_BIT(enemyPieces, toSquare)) ? CAPTURE : NORMAL_MOVE;
            moveList[moveCount++] = create_move(fromSquare, toSquare, flag);
            moves &= moves - 1;
        }
        kings &= kings - 1;
    }

    unsigned long long rooks = bitboards[side * 6 + ROOK];
    while (rooks)
    {
        int fromSquare = __builtin_ctzll(rooks);
        unsigned long long moves = rook_attacks[fromSquare][_pext_u64(allPieces, rook_masks[fromSquare])] & ~friendlyPieces;
        while (moves)
        {
            int toSquare = __builtin_ctzll(moves);
            int flag = (GET_BIT(enemyPieces, toSquare)) ? CAPTURE : NORMAL_MOVE;
            moveList[moveCount++] = create_move(fromSquare, toSquare, flag);
            moves &= moves - 1;
        }
        rooks &= rooks - 1;
    }

    unsigned long long bishops = bitboards[side * 6 + BISHOP];
    while (bishops)
    {
        int fromSquare = __builtin_ctzll(bishops);
        unsigned long long moves = bishop_attacks[fromSquare][_pext_u64(allPieces, bishop_masks[fromSquare])] & ~friendlyPieces;
        while (moves)
        {
            int toSquare = __builtin_ctzll(moves);
            int flag = (GET_BIT(enemyPieces, toSquare)) ? CAPTURE : NORMAL_MOVE;
            moveList[moveCount++] = create_move(fromSquare, toSquare, flag);
            moves &= moves - 1;
        }
        bishops &= bishops - 1;
    }

    unsigned long long queens = bitboards[side * 6 + QUEEN];
    while (queens)
    {
        int fromSquare = __builtin_ctzll(queens);
        unsigned long long moves = (rook_attacks[fromSquare][_pext_u64(allPieces, rook_masks[fromSquare])] | bishop_attacks[fromSquare][_pext_u64(allPieces, bishop_masks[fromSquare])]) & ~friendlyPieces;
        while (moves)
        {
            int toSquare = __builtin_ctzll(moves);
            int flag = (GET_BIT(enemyPieces, toSquare)) ? CAPTURE : NORMAL_MOVE;
            moveList[moveCount++] = create_move(fromSquare, toSquare, flag);
            moves &= moves - 1;
        }
        queens &= queens - 1;
    }

    if (side == WHITE)
    {
        unsigned long long pawns = bitboards[PAWN];
        while (pawns)
        {
            int fromSquare = __builtin_ctzll(pawns);
            int push = fromSquare - 8;
            if (!GET_BIT(allPieces, push))
            {
                if (push < 8)
                {
                    moveList[moveCount++] = create_move(fromSquare, push, KNIGHT_PROMOTION);
                    moveList[moveCount++] = create_move(fromSquare, push, BISHOP_PROMOTION);
                    moveList[moveCount++] = create_move(fromSquare, push, ROOK_PROMOTION);
                    moveList[moveCount++] = create_move(fromSquare, push, QUEEN_PROMOTION);
                }
                else
                {
                    moveList[moveCount++] = create_move(fromSquare, push, NORMAL_MOVE);
                    if (fromSquare >= 48 && fromSquare <= 55 && !GET_BIT(allPieces, push - 8))
                    {
                        moveList[moveCount++] = create_move(fromSquare, push - 8, DOUBLE_PAWN_PUSH);
                    }
                }
            }

            unsigned long long attacks = pawn_attacks[WHITE][fromSquare] & enemyPieces;
            while (attacks)
            {
                int toSquare = __builtin_ctzll(attacks);
                if (toSquare < 8)
                {
                    moveList[moveCount++] = create_move(fromSquare, toSquare, KNIGHT_PROMOTION_CAPTURE);
                    moveList[moveCount++] = create_move(fromSquare, toSquare, BISHOP_PROMOTION_CAPTURE);
                    moveList[moveCount++] = create_move(fromSquare, toSquare, ROOK_PROMOTION_CAPTURE);
                    moveList[moveCount++] = create_move(fromSquare, toSquare, QUEEN_PROMOTION_CAPTURE);
                }
                else
                {
                    moveList[moveCount++] = create_move(fromSquare, toSquare, CAPTURE);
                }
                attacks &= attacks - 1;
            }

            if (enPassant != none && GET_BIT(pawn_attacks[WHITE][fromSquare], enPassant))
            {
                moveList[moveCount++] = create_move(fromSquare, enPassant, EN_PASSANT);
            }

            pawns &= pawns - 1;
        }

        if (castle & WK)
        {
            if (!GET_BIT(allPieces, 61) && !GET_BIT(allPieces, 62))
            {
                if (!isSquareAttacked(60, BLACK) && !isSquareAttacked(61, BLACK) && !isSquareAttacked(62, BLACK))
                {
                    moveList[moveCount++] = create_move(60, 62, KING_CASTLE);
                }
            }
        }

        if (castle & WQ)
        {
            if (!GET_BIT(allPieces, 59) && !GET_BIT(allPieces, 58) && !GET_BIT(allPieces, 57))
            {
                if (!isSquareAttacked(60, BLACK) && !isSquareAttacked(59, BLACK) && !isSquareAttacked(58, BLACK))
                {
                    moveList[moveCount++] = create_move(60, 58, QUEEN_CASTLE);
                }
            }
        }
    }
    else
    {
        unsigned long long pawns = bitboards[PAWN + 6];
        while (pawns)
        {
            int fromSquare = __builtin_ctzll(pawns);
            int push = fromSquare + 8;
            if (!GET_BIT(allPieces, push))
            {
                if (push >= 56)
                {
                    moveList[moveCount++] = create_move(fromSquare, push, KNIGHT_PROMOTION);
                    moveList[moveCount++] = create_move(fromSquare, push, BISHOP_PROMOTION);
                    moveList[moveCount++] = create_move(fromSquare, push, ROOK_PROMOTION);
                    moveList[moveCount++] = create_move(fromSquare, push, QUEEN_PROMOTION);
                }
                else
                {
                    moveList[moveCount++] = create_move(fromSquare, push, NORMAL_MOVE);
                    if (fromSquare >= 8 && fromSquare <= 15 && !GET_BIT(allPieces, push + 8))
                    {
                        moveList[moveCount++] = create_move(fromSquare, push + 8, DOUBLE_PAWN_PUSH);
                    }
                }
            }

            unsigned long long attacks = pawn_attacks[BLACK][fromSquare] & enemyPieces;
            while (attacks)
            {
                int toSquare = __builtin_ctzll(attacks);
                if (toSquare >= 56)
                {
                    moveList[moveCount++] = create_move(fromSquare, toSquare, KNIGHT_PROMOTION_CAPTURE);
                    moveList[moveCount++] = create_move(fromSquare, toSquare, BISHOP_PROMOTION_CAPTURE);
                    moveList[moveCount++] = create_move(fromSquare, toSquare, ROOK_PROMOTION_CAPTURE);
                    moveList[moveCount++] = create_move(fromSquare, toSquare, QUEEN_PROMOTION_CAPTURE);
                }
                else
                {
                    moveList[moveCount++] = create_move(fromSquare, toSquare, CAPTURE);
                }
                attacks &= attacks - 1;
            }

            if (enPassant != none && GET_BIT(pawn_attacks[BLACK][fromSquare], enPassant))
            {
                moveList[moveCount++] = create_move(fromSquare, enPassant, EN_PASSANT);
            }

            pawns &= pawns - 1;
        }

        if (castle & BK)
        {
            if (!GET_BIT(allPieces, 5) && !GET_BIT(allPieces, 6))
            {
                if (!isSquareAttacked(4, WHITE) && !isSquareAttacked(5, WHITE) && !isSquareAttacked(6, WHITE))
                {
                    moveList[moveCount++] = create_move(4, 6, KING_CASTLE);
                }
            }
        }

        if (castle & BQ)
        {
            if (!GET_BIT(allPieces, 3) && !GET_BIT(allPieces, 2) && !GET_BIT(allPieces, 1))
            {
                if (!isSquareAttacked(4, WHITE) && !isSquareAttacked(3, WHITE) && !isSquareAttacked(2, WHITE))
                {
                    moveList[moveCount++] = create_move(4, 2, QUEEN_CASTLE);
                }
            }
        }
    }
}