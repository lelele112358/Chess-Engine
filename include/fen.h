//***************************************************************
// File: fen.h
// Description:
//   FEN parsing and serialization.
// Notes:
//   - board_from_fen parses 6-field FEN
//***************************************************************

#pragma once
#include "board.h"

// Function: board_from_fen
// Parameters:
//   Board* b - board to fill
//   const char* fen - fen string
// Output:
//   true on success
// Notes:
//   - Requires at least piece placement, side, castling, ep
bool board_from_fen(Board* b, const char* fen);

// Function: board_to_fen
// Parameters:
//   const Board* b - board
//   char* out - output buffer
//   int out_sz - buffer size
// Output:
//   None
// Notes:
//   - Writes a standard 6-field FEN
void board_to_fen(const Board* b, char* out, int out_sz);
