#pragma once
#include "board.hpp"

int search(int depth, int alpha, int beta, Board &board);
unsigned short searchRoot(int depth, Board &board);
int scoreMove(unsigned short move, Board &board);
void sortMoves(unsigned short *moveList, int moveCount, Board &board);
int quiescence(int alpha, int beta, Board &board);