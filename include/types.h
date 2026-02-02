//***************************************************************
// File: types.h
// Description:
//   Core type definitions for the chess engine.
// Notes:
//   - Uses 0x88 board representation
//   - Piece enum includes both colors
//***************************************************************

#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef uint64_t U64;

typedef enum {
    WHITE = 0,
    BLACK = 1
} Color;

typedef enum {
    EMPTY = 0,
    WP, WN, WB, WR, WQ, WK,
    BP, BN, BB, BR, BQ, BK
} Piece;

typedef enum {
    CASTLE_WK = 1 << 0,
    CASTLE_WQ = 1 << 1,
    CASTLE_BK = 1 << 2,
    CASTLE_BQ = 1 << 3
} CastlingRights;

typedef enum {
    GAME_OK = 0,
    GAME_ILLEGAL
} Status;
