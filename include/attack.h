//***************************************************************
// File: attack.h
// Description:
//   Attack detection utilities.
// Notes:
//   - Used for legality checking and castling conditions
//***************************************************************

#pragma once
#include "board.h"

// Function: square_attacked
// Parameters:
//   const Board* b - board
//   uint8_t sq - target square
//   Color by - attacking side
// Output:
//   true if attacked
// Notes:
//   - Uses direct scans (0x88); optimize later if needed
bool square_attacked(const Board* b, uint8_t sq, Color by);
