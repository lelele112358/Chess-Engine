//***************************************************************
// File: search.h
// Description:
//   Search interface (alpha-beta negamax).
// Notes:
//   - Expand to iterative deepening + time controls
//***************************************************************

#pragma once
#include "board.h"
#include "move.h"

typedef struct {
    int depth;
    int nodes;
    Move best;
} SearchResult;

// Function: search_bestmove
// Parameters:
//   Board* b - board (read/modified during search)
//   int depth - fixed depth
// Output:
//   SearchResult containing best move and node count
// Notes:
//   - Simple root search; add move ordering later
SearchResult search_bestmove(Board* b, int depth);
