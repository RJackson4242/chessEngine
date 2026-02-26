#include <immintrin.h>
#include "attacks.hpp"
#include "types.hpp"

unsigned long long pawn_attacks[2][64];

void initPawnAttacks()
{
    for (int square = 0; square < 64; ++square)
    {
        unsigned long long white_attacks = 0ULL;
        unsigned long long black_attacks = 0ULL;
        unsigned long long squareBB = 1ULL << square;
        white_attacks |= (squareBB >> 9) & notHFile;
        white_attacks |= (squareBB >> 7) & notAFile;
        pawn_attacks[WHITE][square] = white_attacks;

        black_attacks |= (squareBB << 7) & notHFile;
        black_attacks |= (squareBB << 9) & notAFile;
        pawn_attacks[BLACK][square] = black_attacks;
    }
}

unsigned long long knight_attacks[64];

void initKnightAttacks()
{
    for (int square = 0; square < 64; ++square)
    {
        unsigned long long attacks = 0ULL;
        unsigned long long squareBB = 1ULL << square;

        // NNW
        attacks |= (squareBB >> 17) & notHFile;

        // NNE
        attacks |= (squareBB >> 15) & notAFile;

        // WNW
        attacks |= (squareBB >> 10) & notGHFile;

        // ENE
        attacks |= (squareBB >> 6) & notABFile;

        // WSW
        attacks |= (squareBB << 6) & notGHFile;

        // ESE
        attacks |= (squareBB << 10) & notABFile;

        // SSW
        attacks |= ((squareBB << 15) & notHFile);

        // SSE
        attacks |= (squareBB << 17) & notAFile;

        knight_attacks[square] = attacks;
    }
}

unsigned long long bishop_masks[64];

void initBishopMasks()
{
    for (int square = 0; square < 64; ++square)
    {
        unsigned long long mask = 0ULL;
        int rank = square / 8;
        int file = square % 8;

        for (int r = rank - 1, f = file - 1; r > 0 && f > 0; --r, --f)
            mask |= (1ULL << (r * 8 + f));

        for (int r = rank - 1, f = file + 1; r > 0 && f < 7; --r, ++f)
            mask |= (1ULL << (r * 8 + f));

        for (int r = rank + 1, f = file - 1; r < 7 && f > 0; ++r, --f)
            mask |= (1ULL << (r * 8 + f));

        for (int r = rank + 1, f = file + 1; r < 7 && f < 7; ++r, ++f)
            mask |= (1ULL << (r * 8 + f));

        bishop_masks[square] = mask;
    }
}

unsigned long long bishop_attacks[64][512];

void initBishopAttacks()
{
    initBishopMasks();
    for (int square = 0; square < 64; ++square)
    {
        int bitCount = __builtin_popcountll(bishop_masks[square]);
        int combinations = 1 << bitCount;
        for (int i = 0; i < combinations; ++i)
        {
            unsigned long long occupancy = _pdep_u64(i, bishop_masks[square]);
            unsigned long long attacks = 0ULL;
            int rank = square / 8;
            int file = square % 8;
            for (int r = rank - 1, f = file - 1; r >= 0 && f >= 0; --r, --f)
            {
                unsigned long long squareBB = 1ULL << (r * 8 + f);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            for (int r = rank - 1, f = file + 1; r >= 0 && f <= 7; --r, ++f)
            {
                unsigned long long squareBB = 1ULL << (r * 8 + f);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            for (int r = rank + 1, f = file - 1; r <= 7 && f >= 0; ++r, --f)
            {
                unsigned long long squareBB = 1ULL << (r * 8 + f);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            for (int r = rank + 1, f = file + 1; r <= 7 && f <= 7; ++r, ++f)
            {
                unsigned long long squareBB = 1ULL << (r * 8 + f);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            bishop_attacks[square][i] = attacks;
        }
    }
}

unsigned long long rook_masks[64];

void initRookMasks()
{
    for (int square = 0; square < 64; ++square)
    {
        unsigned long long mask = 0ULL;
        int rank = square / 8;
        int file = square % 8;

        for (int r = rank - 1; r > 0; --r)
            mask |= (1ULL << (r * 8 + file));

        for (int r = rank + 1; r < 7; ++r)
            mask |= (1ULL << (r * 8 + file));

        for (int f = file - 1; f > 0; --f)
            mask |= (1ULL << (rank * 8 + f));

        for (int f = file + 1; f < 7; ++f)
            mask |= (1ULL << (rank * 8 + f));

        rook_masks[square] = mask;
    }
}

unsigned long long rook_attacks[64][4096];

void initRookAttacks()
{
    initRookMasks();
    for (int square = 0; square < 64; ++square)
    {
        int bitCount = __builtin_popcountll(rook_masks[square]);
        int combinations = 1 << bitCount;
        for (int i = 0; i < combinations; ++i)
        {
            unsigned long long occupancy = _pdep_u64(i, rook_masks[square]);
            unsigned long long attacks = 0ULL;
            int rank = square / 8;
            int file = square % 8;
            for (int r = rank - 1; r >= 0; --r)
            {
                unsigned long long squareBB = 1ULL << (r * 8 + file);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            for (int r = rank + 1; r <= 7; ++r)
            {
                unsigned long long squareBB = 1ULL << (r * 8 + file);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            for (int f = file - 1; f >= 0; --f)
            {
                unsigned long long squareBB = 1ULL << (rank * 8 + f);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            for (int f = file + 1; f <= 7; ++f)
            {
                unsigned long long squareBB = 1ULL << (rank * 8 + f);
                attacks |= squareBB;
                if (occupancy & squareBB)
                    break;
            }

            rook_attacks[square][i] = attacks;
        }
    }
}

unsigned long long king_attacks[64];

void initKingAttacks()
{
    for (int square = 0; square < 64; ++square)
    {
        unsigned long long attacks = 0ULL;
        unsigned long long squareBB = 1ULL << square;

        // NW
        attacks |= (squareBB >> 9) & notHFile;

        // N
        attacks |= squareBB >> 8;

        // NE
        attacks |= (squareBB >> 7) & notAFile;

        // W
        attacks |= (squareBB >> 1) & notHFile;

        // E
        attacks |= (squareBB << 1) & notAFile;

        // SW
        attacks |= (squareBB << 7) & notHFile;

        // S
        attacks |= squareBB << 8;

        // SE
        attacks |= (squareBB << 9) & notAFile;

        king_attacks[square] = attacks;
    }
}

void initAttacks()
{
    initPawnAttacks();
    initKnightAttacks();
    initBishopAttacks();
    initRookAttacks();
    initKingAttacks();
}