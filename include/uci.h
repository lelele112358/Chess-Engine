//***************************************************************
// File: uci.h
// Description:
//   UCI protocol loop for integrating with chess GUIs.
// Notes:
//   - Supports: uci, isready, position, go depth, perft, quit
//***************************************************************

#pragma once
#include "board.h"

// Function: uci_loop
// Parameters:
//   Board* b - engine board
// Output:
//   None
// Notes:
//   - Blocking loop reading stdin line-by-line
void uci_loop(Board* b);
