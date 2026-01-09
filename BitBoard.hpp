#pragma once
# include "types.hpp"
#include <array>
#include <bit>

extern BitBoard SQUARE_BB[65];
void init_tables();

using Board = struct alignas(64)
{
    std::array<std::array<BitBoard, NUM_PIECES>, NUM_COLORS> pieceBitboards;
    std::array<BitBoard, NUM_COLORS> occupancyBitboards;
    BitBoard allOccupancyBitboard;

    struct State
    {
        uint64_t zobristHash;
        uint8_t sideToMove;
        uint8_t enPassantSquare;
        uint8_t castlingRights;
        uint8_t fiftyMoveCounter;
        uint32_t _padding = 0;
    } state;

    void clear() {
        for (auto& arr : pieceBitboards) arr.fill(0);
        occupancyBitboards.fill(0);
        allOccupancyBitboard = 0;
        state = State{};
        state.enPassantSquare = NO_SQUARE;
        state.sideToMove = WHITE;
    }

    inline void toggleSquare(Square const square, Colour const colour, PieceType const piece)
    {
        BitBoard bb = SQUARE_BB[square];
        pieceBitboards[colour][piece] ^= bb;
        occupancyBitboards[colour] ^= bb;
        allOccupancyBitboard ^= bb;
    }

    inline int get_lsb_index(uint64_t b)
    {
        return std::countr_zero(b);
    }

    inline int get_msb_index(uint64_t b)
    {
        return 63 - std::countl_zero(b);
    }

    inline int pop_count(uint64_t b)
    {
        return std::popcount(b);
    }

    static inline int pop_lsb(BitBoard &bb)
    {
        int lsb_index = std::countr_zero(bb);
        bb &= bb - 1;
        return lsb_index;
    }

    void print() const;
};