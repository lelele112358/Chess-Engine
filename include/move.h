//***************************************************************
// File: move.h
// Description:
//   Move and move list definitions and UCI conversions.
// Notes:
//   - Move encoding is a small struct (easy to debug)
//***************************************************************

#pragma once
#include "types.h"
#include "board.h"

typedef enum {
    MF_NONE    = 0,
    MF_CAPTURE = 1 << 0,
    MF_EP      = 1 << 1,
    MF_CASTLE  = 1 << 2,
    MF_PROMO   = 1 << 3,
    MF_DBLPUSH = 1 << 4
} MoveFlags;

typedef struct {
    uint8_t from;
    uint8_t to;
    uint8_t promo;
    uint8_t flags;
} Move;

typedef struct {
    Move moves[256];
    int  count;
} MoveList;

// Function: movelist_clear
// Parameters:
//   MoveList* ml - list
// Output:
//   None
// Notes:
//   - Resets count to 0
void movelist_clear(MoveList* ml);

// Function: movelist_push
// Parameters:
//   MoveList* ml - list
//   Move m - move to add
// Output:
//   None
// Notes:
//   - Silently ignores overflow beyond internal capacity
void movelist_push(MoveList* ml, Move m);

// Function: move_make
// Parameters:
//   uint8_t from - from square
//   uint8_t to - to square
//   uint8_t promo - promotion piece or 0
//   uint8_t flags - MoveFlags
// Output:
//   Move
// Notes:
//   - Promo piece should be WQ/WR/WB/WN or BQ/BR/BB/BN
Move move_make(uint8_t from, uint8_t to, uint8_t promo, uint8_t flags);

// Function: move_to_uci
// Parameters:
//   const Move* m - move
//   char out[6] - output buffer
// Output:
//   true if converted
// Notes:
//   - Output is "e2e4" or "e7e8q"
bool move_to_uci(const Move* m, char out[6]);

// Function: uci_to_move
// Parameters:
//   const Board* b - current board (for promo color)
//   const char* uci - string like "e2e4" or "e7e8q"
//   Move* out - result
// Output:
//   true on success
// Notes:
//   - Produces a "candidate" move, not guaranteed legal
bool uci_to_move(const Board* b, const char* uci, Move* out);
