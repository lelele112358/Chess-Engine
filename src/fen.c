//***************************************************************
// File: fen.c
// Description:
//   Implements FEN parsing and serialization.
// Notes:
//   - Expects standard 6-field FEN
//   - Uses 0x88 indexing internally
//***************************************************************

#include "fen.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// Function: char_to_piece
// Parameters:
//   char c - FEN piece character
// Output:
//   Piece enum value
// Notes:
//   - Returns EMPTY for invalid
static uint8_t char_to_piece(char c) {
    switch (c) {
        case 'P': return WP; case 'N': return WN; case 'B': return WB;
        case 'R': return WR; case 'Q': return WQ; case 'K': return WK;
        case 'p': return BP; case 'n': return BN; case 'b': return BB;
        case 'r': return BR; case 'q': return BQ; case 'k': return BK;
        default:  return EMPTY;
    }
}

// Function: piece_to_char
// Parameters:
//   uint8_t pc - piece enum
// Output:
//   FEN character
// Notes:
//   - Returns '\0' for EMPTY/invalid
static char piece_to_char(uint8_t pc) {
    switch (pc) {
        case WP: return 'P'; case WN: return 'N'; case WB: return 'B';
        case WR: return 'R'; case WQ: return 'Q'; case WK: return 'K';
        case BP: return 'p'; case BN: return 'n'; case BB: return 'b';
        case BR: return 'r'; case BQ: return 'q'; case BK: return 'k';
        default: return '\0';
    }
}

// Function: board_from_fen
// Parameters:
//   Board* b - board to fill
//   const char* fen - fen string
// Output:
//   true on success; false on parse error
// Notes:
//   - Reads: placement, side, castling, ep, halfmove, fullmove
bool board_from_fen(Board* b, const char* fen) {
    if (!b || !fen) return false;

    board_reset(b);

    // 1) piece placement
    int file = 0;
    int rank = 7;

    const char* p = fen;
    while (*p && *p != ' ') {
        if (*p == '/') {
            rank--;
            file = 0;
            p++;
            continue;
        }

        if (isdigit((unsigned char)*p)) {
            int n = *p - '0';
            for (int i = 0; i < n; i++) {
                if (file > 7 || rank < 0) return false;
                b->sq[make_sq(file, rank)] = EMPTY;
                file++;
            }
            p++;
            continue;
        }

        uint8_t pc = char_to_piece(*p);
        if (pc == EMPTY) return false;
        if (file > 7 || rank < 0) return false;

        b->sq[make_sq(file, rank)] = pc;
        file++;
        p++;
    }

    if (*p != ' ') return false;
    p++;

    // 2) side to move
    if (*p == 'w') b->side = WHITE;
    else if (*p == 'b') b->side = BLACK;
    else return false;

    while (*p && *p != ' ') p++;
    if (*p != ' ') return false;
    p++;

    // 3) castling rights
    b->castle = 0;
    if (*p == '-') {
        p++;
    } else {
        while (*p && *p != ' ') {
            if (*p == 'K') b->castle |= CASTLE_WK;
            else if (*p == 'Q') b->castle |= CASTLE_WQ;
            else if (*p == 'k') b->castle |= CASTLE_BK;
            else if (*p == 'q') b->castle |= CASTLE_BQ;
            else return false;
            p++;
        }
    }

    if (*p != ' ') return false;
    p++;

    // 4) en passant
    if (*p == '-') {
        b->ep = NO_SQ;
        p++;
    } else {
        if (p[0] < 'a' || p[0] > 'h') return false;
        if (p[1] < '1' || p[1] > '8') return false;
        b->ep = make_sq(p[0] - 'a', p[1] - '1');
        p += 2;
    }

    if (*p != ' ') return false;
    p++;

    // 5) halfmove clock
    b->halfmove = 0;
    if (!isdigit((unsigned char)*p)) return false;
    while (*p && isdigit((unsigned char)*p)) {
        b->halfmove = b->halfmove * 10 + (*p - '0');
        p++;
    }

    if (*p != ' ') return false;
    p++;

    // 6) fullmove number
    b->fullmove = 0;
    if (!isdigit((unsigned char)*p)) return false;
    while (*p && isdigit((unsigned char)*p)) {
        b->fullmove = b->fullmove * 10 + (*p - '0');
        p++;
    }
    if (b->fullmove <= 0) b->fullmove = 1;

    return true;
}

// Function: board_to_fen
// Parameters:
//   const Board* b - board
//   char* out - output buffer
//   int out_sz - buffer size
// Output:
//   None
// Notes:
//   - Writes placement/side/castling/ep/halfmove/fullmove
void board_to_fen(const Board* b, char* out, int out_sz) {
    if (!b || !out || out_sz <= 0) return;

    int w = 0;

    // placement
    for (int r = 7; r >= 0; r--) {
        int empties = 0;
        for (int f = 0; f < 8; f++) {
            uint8_t sq = make_sq(f, r);
            uint8_t pc = b->sq[sq];

            if (pc == EMPTY) {
                empties++;
                continue;
            }

            if (empties) {
                w += snprintf(out + w, out_sz - w, "%d", empties);
                empties = 0;
            }

            char c = piece_to_char(pc);
            w += snprintf(out + w, out_sz - w, "%c", c);
        }

        if (empties) w += snprintf(out + w, out_sz - w, "%d", empties);
        if (r) w += snprintf(out + w, out_sz - w, "/");
    }

    // side
    w += snprintf(out + w, out_sz - w, " %c ", (b->side == WHITE) ? 'w' : 'b');

    // castling
    if (!b->castle) {
        w += snprintf(out + w, out_sz - w, "-");
    } else {
        if (b->castle & CASTLE_WK) w += snprintf(out + w, out_sz - w, "K");
        if (b->castle & CASTLE_WQ) w += snprintf(out + w, out_sz - w, "Q");
        if (b->castle & CASTLE_BK) w += snprintf(out + w, out_sz - w, "k");
        if (b->castle & CASTLE_BQ) w += snprintf(out + w, out_sz - w, "q");
    }

    // ep
    if (b->ep == NO_SQ) {
        w += snprintf(out + w, out_sz - w, " - ");
    } else {
        w += snprintf(out + w, out_sz - w, " %c%c ",
                     (char)('a' + sq_file(b->ep)),
                     (char)('1' + sq_rank(b->ep)));
    }

    // clocks
    snprintf(out + w, out_sz - w, "%d %d", b->halfmove, b->fullmove);
}
