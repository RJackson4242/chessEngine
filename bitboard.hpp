#pragma once
#include <array>
#include <bit>
#include "types.hpp"


namespace BitUtils {
    constexpr void set_bit(Bitboard& bb, Square sq) {
        bb |= (1ULL << sq);
    }

    constexpr bool get_bit(Bitboard bb, Square sq) {
        return bb & (1ULL << sq);
    }

    constexpr void pop_bit(Bitboard& bb, Square sq) {
        bb &= ~(1ULL << sq);
    }

    inline int count_bits(Bitboard bb) {
        return std::popcount(bb);
    }

    inline int get_lsb_index(Bitboard bb) {
        if (bb == 0) return -1;
        return std::countr_zero(bb);
    }
}

struct BoardState {
    std::array<Bitboard, 12> pieces;
    std::array<Bitboard, 3> occupancies;

    Color side_to_move;
    int en_passant_sq;
    int castle_rights;

    BoardState();

    void update_occupancies() {
        occupancies[WHITE] = 0ULL;
        occupancies[BLACK] = 0ULL;

        for (int i = P; i <= K; ++i) occupancies[WHITE] |= pieces[i];
        for (int i = p; i <= k; ++i) occupancies[BLACK] |= pieces[i];

        occupancies[BOTH] = occupancies[WHITE] | occupancies[BLACK];
    }

    void print() const;
};