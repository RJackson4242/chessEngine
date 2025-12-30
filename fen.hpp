#pragma once
#include <string>
#include "bitboard.hpp"

void parse_fen(const std::string& fen, BoardState& board);

std::string get_fen(const BoardState& board);