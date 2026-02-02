//***************************************************************
// File: movegen.h
// Description:
//   Move generation and make/undo logic.
// Notes:
//   - gen_pseudo_legal generates pseudo moves
//   - gen_legal filters by king safety using make_move
//***************************************************************

#pragma once
#include "board.h"
#include "move.h"

// Function: gen_pseudo_legal
// Parameters:
//   const Board* b - board
//   MoveList* ml - out list
// Output:
//   None
// Notes:
//   - Includes castles, ep, promotions
//   - Does not check king safety
void gen_pseudo_legal(const Board* b, MoveList* ml);

// Function: gen_legal
// Parameters:
//   const Board* b - board
//   MoveList* ml - out list
// Output:
//   None
// Notes:
//   - Uses copy+make_move to filter illegal moves
void gen_legal(const Board* b, MoveList* ml);

// Function: make_move
// Parameters:
//   Board* b - board (mutated)
//   const Move* m - move to apply
//   uint8_t* captured_out - captured piece
//   uint8_t* old_castle - previous castling rights
//   uint8_t* old_ep - previous ep square
//   int* old_halfmove - previous halfmove
// Output:
//   true if move is legal and applied
// Notes:
//   - Returns false and reverts if move leaves king in check
bool make_move(Board* b, const Move* m,
               uint8_t* captured_out, uint8_t* old_castle, uint8_t* old_ep, int* old_halfmove);

// Function: undo_move
// Parameters:
//   Board* b - board (mutated)
//   const Move* m - move to undo
//   uint8_t captured - captured piece
//   uint8_t old_castle - restore castling rights
//   uint8_t old_ep - restore ep square
//   int old_halfmove - restore halfmove
// Output:
//   None
// Notes:
//   - Assumes move was previously applied via make_move
void undo_move(Board* b, const Move* m,
               uint8_t captured, uint8_t old_castle, uint8_t old_ep, int old_halfmove);
