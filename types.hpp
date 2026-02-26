#pragma once

// Macros
#define GET_BIT(bitboard, square) ((bitboard) & (1ULL << (square)))
#define SET_BIT(bitboard, square) ((bitboard) |= (1ULL << (square)))
#define POP_BIT(bitboard, square) ((bitboard) &= ~(1ULL << (square)))

// Big-Endian Rank-File Mapping
enum Square
{
    none = -1,
    a8,
    b8,
    c8,
    d8,
    e8,
    f8,
    g8,
    h8,
    a7,
    b7,
    c7,
    d7,
    e7,
    f7,
    g7,
    h7,
    a6,
    b6,
    c6,
    d6,
    e6,
    f6,
    g6,
    h6,
    a5,
    b5,
    c5,
    d5,
    e5,
    f5,
    g5,
    h5,
    a4,
    b4,
    c4,
    d4,
    e4,
    f4,
    g4,
    h4,
    a3,
    b3,
    c3,
    d3,
    e3,
    f3,
    g3,
    h3,
    a2,
    b2,
    c2,
    d2,
    e2,
    f2,
    g2,
    h2,
    a1,
    b1,
    c1,
    d1,
    e1,
    f1,
    g1,
    h1
};

enum Colour
{
    WHITE,
    BLACK,
    BOTH
};

enum PieceType
{
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
};

enum CastlingRights
{
    WK = 1,
    WQ = 2,
    BK = 4,
    BQ = 8
};

const int castling_rights_update[64] = {
    7, 15, 15, 15, 3, 15, 15, 11,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    13, 15, 15, 15, 12, 15, 15, 14};

const unsigned long long notAFile = 0xFEFEFEFEFEFEFEFEULL;
const unsigned long long notABFile = 0xFCFCFCFCFCFCFCFCULL;
const unsigned long long notABCDFile = 0xF0F0F0F0F0F0F0F0ULL;
const unsigned long long notHFile = 0x7F7F7F7F7F7F7F7F;
const unsigned long long notGHFile = 0x3F3F3F3F3F3F3F3F;
const unsigned long long notEFGHFile = 0x0F0F0F0F0F0F0F0FULL;