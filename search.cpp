#include "search.hpp"
#include "evaluate.hpp"

const int MATE_VALUE = 30000;
const int INFINITY_VALUE = 50000;

int search(int depth, int alpha, int beta, Board &board)
{
    if (depth == 0)
    {
        return quiescence(alpha, beta, board);
    }

    unsigned short moveList[256];
    int moveCount = 0;
    board.generateMoves(moveList, moveCount);
    sortMoves(moveList, moveCount, board);

    int legalMoves = 0;
    int bestScore = -INFINITY_VALUE;

    for (int i = 0; i < moveCount; i++)
    {
        unsigned short move = moveList[i];

        int prevCastle = board.castle;
        int prevEnPassant = board.enPassant;
        int flag = (move >> 12) & 0xF;
        int target = (move >> 6) & 0x3F;

        int capturedPiece = -1;
        if (flag & 4)
        {
            capturedPiece = (flag == 5) ? PAWN : board.getPieceAtSquare(target, board.side ^ 1);
        }

        if (board.makeMove(move))
        {
            legalMoves++;

            int score = -search(depth - 1, -beta, -alpha, board);

            board.unmakeMove(move, capturedPiece, prevCastle, prevEnPassant);

            if (score > bestScore)
            {
                bestScore = score;
                if (score > alpha)
                {
                    alpha = score;
                    if (alpha >= beta)
                    {
                        break;
                    }
                }
            }
        }
        else
        {
            board.unmakeMove(move, capturedPiece, prevCastle, prevEnPassant);
        }
    }

    if (legalMoves == 0)
    {
        int kingSquare = __builtin_ctzll(board.bitboards[board.side * 6 + KING]);
        if (board.isSquareAttacked(kingSquare, board.side ^ 1))
        {
            return -MATE_VALUE + (100 - depth);
        }
        else
        {
            return 0;
        }
    }

    return bestScore;
}

unsigned short searchRoot(int depth, Board &board)
{
    unsigned short moveList[256];
    int moveCount = 0;
    board.generateMoves(moveList, moveCount);
    sortMoves(moveList, moveCount, board);

    int bestScore = -INFINITY_VALUE;
    unsigned short bestMove = 0;

    int alpha = -INFINITY_VALUE;
    int beta = INFINITY_VALUE;

    for (int i = 0; i < moveCount; i++)
    {
        unsigned short move = moveList[i];

        int prevCastle = board.castle;
        int prevEnPassant = board.enPassant;
        int flag = (move >> 12) & 0xF;
        int target = (move >> 6) & 0x3F;

        int capturedPiece = -1;
        if (flag & 4)
            capturedPiece = (flag == 5) ? PAWN : board.getPieceAtSquare(target, board.side ^ 1);

        if (board.makeMove(move))
        {
            int score = -search(depth - 1, -beta, -alpha, board);

            board.unmakeMove(move, capturedPiece, prevCastle, prevEnPassant);

            if (score > bestScore)
            {
                bestScore = score;
                bestMove = move;
            }

            if (score > alpha)
            {
                alpha = score;
            }
        }
        else
        {
            board.unmakeMove(move, capturedPiece, prevCastle, prevEnPassant);
        }
    }

    return bestMove;
}

const int piece_values[6] = {PAWN_VALUE, KNIGHT_VALUE, BISHOP_VALUE, ROOK_VALUE, QUEEN_VALUE, 0};

int scoreMove(unsigned short move, Board &board)
{
    int score = 0;
    int flag = (move >> 12) & 0xF;

    if (flag >= 8)
    {
        int promoPiece = (flag & 3) + 1;
        if (promoPiece == QUEEN)
            score += 90000;
        else
            score += 10000 * piece_values[promoPiece];
    }

    if (flag & 4)
    {
        int source = move & 0x3F;
        int target = (move >> 6) & 0x3F;
        int attacker = board.getPieceAtSquare(source, board.side);
        int victim = (flag == 5) ? PAWN : board.getPieceAtSquare(target, board.side ^ 1);
        score += 100000 + (piece_values[victim] * 10) - piece_values[attacker];
    }

    return score;
}

void sortMoves(unsigned short *moveList, int moveCount, Board &board)
{
    int moveScores[256];

    for (int i = 0; i < moveCount; i++)
    {
        moveScores[i] = scoreMove(moveList[i], board);
    }

    for (int i = 1; i < moveCount; i++)
    {
        int j = i;
        int currentScore = moveScores[i];
        unsigned short currentMove = moveList[i];

        while (j > 0 && moveScores[j - 1] < currentScore)
        {
            moveScores[j] = moveScores[j - 1];
            moveList[j] = moveList[j - 1];
            j--;
        }
        moveScores[j] = currentScore;
        moveList[j] = currentMove;
    }
}

int quiescence(int alpha, int beta, Board &board)
{
    int standPat = evaluate(board);

    if (standPat >= beta)
    {
        return standPat;
    }

    if (alpha < standPat)
    {
        alpha = standPat;
    }

    unsigned short moveList[256];
    int moveCount = 0;
    board.generateMoves(moveList, moveCount);

    sortMoves(moveList, moveCount, board);

    for (int i = 0; i < moveCount; i++)
    {
        unsigned short move = moveList[i];
        int flag = (move >> 12) & 0xF;

        if (!(flag & 4) && flag < 8)
        {
            continue;
        }

        int prevCastle = board.castle;
        int prevEnPassant = board.enPassant;
        int target = (move >> 6) & 0x3F;

        int capturedPiece = -1;
        if (flag & 4)
        {
            capturedPiece = (flag == 5) ? PAWN : board.getPieceAtSquare(target, board.side ^ 1);
        }

        if (board.makeMove(move))
        {
            int score = -quiescence(-beta, -alpha, board);

            board.unmakeMove(move, capturedPiece, prevCastle, prevEnPassant);

            if (score > standPat)
            {
                standPat = score;

                if (score >= beta)
                {
                    break;
                }
                if (score > alpha)
                {
                    alpha = score;
                }
            }
        }
        else
        {
            board.unmakeMove(move, capturedPiece, prevCastle, prevEnPassant);
        }
    }

    return standPat;
}