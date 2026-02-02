//***************************************************************
// File: board.h
// Description:
//   Board structure and board utility helpers.
// Notes:
//   - Board uses 0x88 indexing (0..127, invalid if sq & 0x88)
//***************************************************************

#pragma once
#include "types.h"

#define NO_SQ 0xFF

typedef struct {
    uint8_t sq[128];
    Color   side;
    uint8_t castle;
    uint8_t ep;
    int     halfmove;
    int     fullmove;
} Board;

// Function: board_reset
// Parameters:
//   Board* b - board to reset
// Output:
//   None
// Notes:
//   - Clears board and sets default state
void board_reset(Board* b);

// Function: board_is_valid_sq
// Parameters:
//   uint8_t sq - square index in 0x88
// Output:
//   true if square is valid; false otherwise
// Notes:
//   - Valid square means (sq & 0x88) == 0
bool board_is_valid_sq(uint8_t sq);

// Function: board_is_empty
// Parameters:
//   const Board* b - board
//   uint8_t sq - square
// Output:
//   true if empty
// Notes:
//   - Assumes sq is valid
bool board_is_empty(const Board* b, uint8_t sq);

// Function: piece_color
// Parameters:
//   uint8_t p - piece enum
// Output:
//   Color of the piece
// Notes:
//   - For EMPTY, return value is not meaningful
Color piece_color(uint8_t p);

// Function: is_white_piece
// Parameters:
//   uint8_t p - piece
// Output:
//   true if white piece
// Notes:
//   - false for EMPTY
bool is_white_piece(uint8_t p);

// Function: is_black_piece
// Parameters:
//   uint8_t p - piece
// Output:
//   true if black piece
// Notes:
//   - false for EMPTY
bool is_black_piece(uint8_t p);

// Function: make_sq
// Parameters:
//   int file - 0..7
//   int rank - 0..7
// Output:
//   0x88 square index
// Notes:
//   - rank 0 = "1", rank 7 = "8"
uint8_t make_sq(int file, int rank);

// Function: sq_file
// Parameters:
//   uint8_t sq - square
// Output:
//   file 0..7
// Notes:
//   - Assumes sq is valid
int sq_file(uint8_t sq);

// Function: sq_rank
// Parameters:
//   uint8_t sq - square
// Output:
//   rank 0..7
// Notes:
//   - Assumes sq is valid
int sq_rank(uint8_t sq);

// Function: king_square
// Parameters:
//   const Board* b - board
//   Color c - side
// Output:
//   square index of king or NO_SQ
// Notes:
//   - Linear scan; upgrade later with cached king squares
uint8_t king_square(const Board* b, Color c);
