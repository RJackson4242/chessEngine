# BudaPEXT

BudaPEXT is a custom chess engine custom-built from scratch in C++. Using a 64-bit board representation, the engine heavily leverages the BMI2 hardware intrinsics `_pdep_u64` and `_pext_u64` for efficient sliding-piece move generation.

## Features

- **Bitboard Architecture**: Big endian rank-file mapping to simplify FEN parsing.
- **Hardware-Accelerate Move Gen**: Utilizes the `_pext_u64` to enable constant-time indexing of sliding-piece attack tables.
- **Evaluation**: Simple evaluation using material weights and piece-square tables.
- **Search**: Negamax search framework with alpha-beta pruning, best-first move ordering with MVV-LVA and early-promotion sorting, and quiescence search.

## Build Requirements

- x86-64 CPU that supports the BMI2 instruction set (Intel Haswell (2013) / AMD Excavator (2015) or newer)
- GCC / Clang Compiler
  Because BudaPEX relies on hardware intrinsics, you must compile with the `mbmi2` flag. For maximum performance, the `-O3` flag is highly reccomended.

```bash
g++ -O3 -mbmi2 attacks.cpp board.cpp main.cpp movegen.cpp perft.cpp evaluate.cpp search.cpp -o "budapext"
```

## Version History

**v0.1.0 - Initial Release**

- Core Functionality: Board representation, piece-centric move gen with hardware accelerated indexing of pre-computed attack tables.
- Static Evalutaion: Material-weight and piece-square tables.
- Search: Negamax + alpha-beta pruning + best-first ordering + quiescence search.

## Planned Features

- [ ] Improved Main Function
- [ ] Zobrist Hashing (Draw by Repetition + Eval Speedup)
- [ ] UCI Compliance
- [ ] Board-Centric Move Generation
- [ ] Better Eval
- [ ] Lichess Integration
