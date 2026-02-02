//***************************************************************
// File: board.c
// Description:
//   Implements board helpers for 0x88 chess representation.
// Notes:
//   - board_reset sets a clean empty board state
//***************************************************************

#include "board.h"
#include <string.h>

// Function: board_is_valid_sq
// Parameters:
//   uint8_t sq - 0x88 square index
// Output:
//   true if valid square; false otherwise.
// Notes:
//   - 0x88 invalid squares have bit 0x88 set
bool board_is_valid_sq(uint8_t sq) {
    return (sq & 0x88) == 0;
}

// Function: make_sq
// Parameters:
//   int file - 0..7
//   int rank - 0..7
// Output:
//   0x88 square index
// Notes:
//   - rank 0 corresponds to "1"
uint8_t make_sq(int file, int rank) {
    return (uint8_t)(rank * 16 + file);
}

// Function: sq_file
// Parameters:
//   uint8_t sq - square
// Output:
//   File (0..7)
// Notes:
//   - Assumes sq is valid
int sq_file(uint8_t sq) {
    return sq & 7;
}

// Function: sq_rank
// Parameters:
//   uint8_t sq - square
// Output:
//   Rank (0..7)
// Notes:
//   - Assumes sq is valid
int sq_rank(uint8_t sq) {
    return sq >> 4;
}

// Function: piece_color
// Parameters:
//   uint8_t p - piece enum
// Output:
//   Color of the piece
// Notes:
//   - EMPTY has no color; return value not meaningful then
Color piece_color(uint8_t p) {
    if (p >= WP && p <= WK) return WHITE;
    if (p >= BP && p <= BK) return BLACK;
    return WHITE;
}

// Function: is_white_piece
// Parameters:
//   uint8_t p - piece
// Output:
//   true if p is white
// Notes:
//   - false for EMPTY
bool is_white_piece(uint8_t p) {
    return (p >= WP && p <= WK);
}

// Function: is_black_piece
// Parameters:
//   uint8_t p - piece
// Output:
//   true if p is black
// Notes:
//   - false for EMPTY
bool is_black_piece(uint8_t p) {
    return (p >= BP && p <= BK);
}

// Function: board_is_empty
// Parameters:
//   const Board* b - board
//   uint8_t sq - square
// Output:
//   true if square has EMPTY
// Notes:
//   - Assumes sq is valid
bool board_is_empty(const Board* b, uint8_t sq) {
    return b->sq[sq] == EMPTY;
}

// Function: board_reset
// Parameters:
//   Board* b - board
// Output:
//   None
// Notes:
//   - Clears piece array and sets default metadata
void board_reset(Board* b) {
    memset(b->sq, 0, sizeof(b->sq));
    b->side = WHITE;
    b->castle = 0;
    b->ep = NO_SQ;
    b->halfmove = 0;
    b->fullmove = 1;
}

// Function: king_square
// Parameters:
//   const Board* b - board
//   Color c - side
// Output:
//   Square index of king, or NO_SQ if not found.
// Notes:
//   - Linear scan; can be optimized by caching king squares
uint8_t king_square(const Board* b, Color c) {
    uint8_t k = (c == WHITE) ? WK : BK;
    for (int sq = 0; sq < 128; sq++) {
        if (sq & 0x88) { sq += 7; continue; }
        if (b->sq[sq] == k) return (uint8_t)sq;
    }
    return NO_SQ;
}
