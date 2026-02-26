#pragma once

extern unsigned long long pawn_attacks[2][64];
void initPawnAttacks();

extern unsigned long long knight_attacks[64];
void initKnightAttacks();

extern unsigned long long bishop_masks[64];
void initBishopMasks();
extern unsigned long long bishop_attacks[64][512];
void initBishopAttacks();

extern unsigned long long rook_masks[64];
void initRookMasks();
extern unsigned long long rook_attacks[64][4096];
void initRookAttacks();

extern unsigned long long king_attacks[64];
void initKingAttacks();

void initAttacks();