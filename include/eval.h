//***************************************************************
// File: eval.h
// Description:
//   Static evaluation interface.
// Notes:
//   - Start with material-only, expand later
//***************************************************************

#pragma once
#include "board.h"

// Function: eval_static
// Parameters:
//   const Board* b - board
// Output:
//   score (positive good for side to move)
// Notes:
//   - Current: material only
int eval_static(const Board* b);
