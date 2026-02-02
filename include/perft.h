//***************************************************************
// File: perft.h
// Description:
//   Perft (performance test) for move generator correctness.
// Notes:
//   - perft counts leaf nodes at a given depth
//***************************************************************

#pragma once
#include "board.h"
#include <stdint.h>

// Function: perft
// Parameters:
//   Board* b - board
//   int depth - depth
// Output:
//   U64 count of leaf nodes
// Notes:
//   - Standard perft definition
U64 perft(Board* b, int depth);

// Function: perft_divide
// Parameters:
//   Board* b - board
//   int depth - depth
// Output:
//   None
// Notes:
//   - Prints each root move and its perft count
void perft_divide(Board* b, int depth);
