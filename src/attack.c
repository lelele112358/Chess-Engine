//***************************************************************
// File: attack.c
// Description:
//   Implements attack detection for square_attacked().
// Notes:
//   - Used by move legality and castling validation
//***************************************************************

#include "attack.h"

// Function: square_attacked
// Parameters:
//   const Board* b - board
//   uint8_t sq - square to test
//   Color by - attacking side
// Output:
//   true if attacked by 'by'
// Notes:
//   - Checks pawns, knights, king, sliders
bool square_attacked(const Board* b, uint8_t sq, Color by) {
    // Pawn attacks
    if (by == WHITE) {
        int a = (int)sq - 17;
        int c = (int)sq - 15;
        if (!(a & 0x88) && b->sq[a] == WP) return true;
        if (!(c & 0x88) && b->sq[c] == WP) return true;
    } else {
        int a = (int)sq + 17;
        int c = (int)sq + 15;
        if (!(a & 0x88) && b->sq[a] == BP) return true;
        if (!(c & 0x88) && b->sq[c] == BP) return true;
    }

    // Knight attacks
    static const int knd[8] = { 31, 33, 14, 18, -31, -33, -14, -18 };
    uint8_t n = (by == WHITE) ? WN : BN;
    for (int i = 0; i < 8; i++) {
        int t = (int)sq + knd[i];
        if (t & 0x88) continue;
        if (b->sq[t] == n) return true;
    }

    // King attacks
    static const int kd[8] = { 1, -1, 16, -16, 15, 17, -15, -17 };
    uint8_t k = (by == WHITE) ? WK : BK;
    for (int i = 0; i < 8; i++) {
        int t = (int)sq + kd[i];
        if (t & 0x88) continue;
        if (b->sq[t] == k) return true;
    }

    // Bishop/Queen diagonals
    static const int diag[4] = { 15, 17, -15, -17 };
    for (int i = 0; i < 4; i++) {
        int t = (int)sq;
        while (1) {
            t += diag[i];
            if (t & 0x88) break;
            uint8_t p = b->sq[t];
            if (p != EMPTY) {
                if (by == WHITE && (p == WB || p == WQ)) return true;
                if (by == BLACK && (p == BB || p == BQ)) return true;
                break;
            }
        }
    }

    // Rook/Queen orthogonals
    static const int ortho[4] = { 1, -1, 16, -16 };
    for (int i = 0; i < 4; i++) {
        int t = (int)sq;
        while (1) {
            t += ortho[i];
            if (t & 0x88) break;
            uint8_t p = b->sq[t];
            if (p != EMPTY) {
                if (by == WHITE && (p == WR || p == WQ)) return true;
                if (by == BLACK && (p == BR || p == BQ)) return true;
                break;
            }
        }
    }

    return false;
}
