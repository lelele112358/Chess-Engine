//***************************************************************
// File: eval.c
// Description:
//   Implements static evaluation.
// Notes:
//   - Current evaluation is material-only
//   - Score is returned from side-to-move perspective
//***************************************************************

#include "eval.h"

// Function: piece_value
// Parameters:
//   uint8_t p - piece enum
// Output:
//   Material value in centipawns
// Notes:
//   - King value is 0 because checkmate is handled in search
static int piece_value(uint8_t p) {
    switch (p) {
        case WP: case BP: return 100;
        case WN: case BN: return 320;
        case WB: case BB: return 330;
        case WR: case BR: return 500;
        case WQ: case BQ: return 900;
        case WK: case BK: return 0;
        default: return 0;
    }
}

// Function: eval_static
// Parameters:
//   const Board* b - board
// Output:
//   evaluation score (positive = good for side to move)
// Notes:
//   - Computes white material minus black material then flips if black to move
int eval_static(const Board* b) {
    int score_white_minus_black = 0;

    for (int sq = 0; sq < 128; sq++) {
        if (sq & 0x88) { sq += 7; continue; }

        uint8_t p = b->sq[sq];
        if (p == EMPTY) continue;

        int v = piece_value(p);
        if (is_white_piece(p)) score_white_minus_black += v;
        else score_white_minus_black -= v;
    }

    // convert to side-to-move perspective
    return (b->side == WHITE) ? score_white_minus_black : -score_white_minus_black;
}
