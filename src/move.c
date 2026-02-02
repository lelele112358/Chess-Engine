//***************************************************************
// File: move.c
// Description:
//   Implements move list utilities and UCI string conversions.
// Notes:
//   - uci_to_move creates a "candidate" move (not verified legal)
//***************************************************************

#include "move.h"
#include <string.h>
#include <ctype.h>

// Function: movelist_clear
// Parameters:
//   MoveList* ml - move list
// Output:
//   None
// Notes:
//   - Sets move count to 0
void movelist_clear(MoveList* ml) {
    ml->count = 0;
}

// Function: movelist_push
// Parameters:
//   MoveList* ml - list
//   Move m - move
// Output:
//   None
// Notes:
//   - Will ignore pushes if list is full
void movelist_push(MoveList* ml, Move m) {
    int cap = (int)(sizeof(ml->moves) / sizeof(ml->moves[0]));
    if (ml->count < cap) {
        ml->moves[ml->count++] = m;
    }
}

// Function: move_make
// Parameters:
//   uint8_t from - from square
//   uint8_t to - to square
//   uint8_t promo - promotion piece or 0
//   uint8_t flags - MoveFlags
// Output:
//   Move struct
// Notes:
//   - Leaves validation to move generator/search
Move move_make(uint8_t from, uint8_t to, uint8_t promo, uint8_t flags) {
    Move m;
    m.from = from;
    m.to = to;
    m.promo = promo;
    m.flags = flags;
    return m;
}

// Function: sq_to_str
// Parameters:
//   uint8_t sq - square
//   char out[3] - output like "e4"
// Output:
//   None
// Notes:
//   - Internal helper for UCI formatting
static void sq_to_str(uint8_t sq, char out[3]) {
    out[0] = (char)('a' + sq_file(sq));
    out[1] = (char)('1' + sq_rank(sq));
    out[2] = '\0';
}

// Function: move_to_uci
// Parameters:
//   const Move* m - move
//   char out[6] - output
// Output:
//   true if written
// Notes:
//   - Promotion uses lowercase letter: q,r,b,n
bool move_to_uci(const Move* m, char out[6]) {
    char a[3], b[3];
    sq_to_str(m->from, a);
    sq_to_str(m->to, b);

    out[0] = a[0]; out[1] = a[1];
    out[2] = b[0]; out[3] = b[1];

    int idx = 4;
    if (m->flags & MF_PROMO) {
        char pc = 'q';
        switch (m->promo) {
            case WN: case BN: pc = 'n'; break;
            case WB: case BB: pc = 'b'; break;
            case WR: case BR: pc = 'r'; break;
            default: pc = 'q'; break;
        }
        out[idx++] = pc;
    }
    out[idx] = '\0';
    return true;
}

// Function: parse_sq2
// Parameters:
//   const char* s - two chars like "e2"
//   uint8_t* sq_out - output square
// Output:
//   true if parsed
// Notes:
//   - Internal helper; validates file/rank bounds
static bool parse_sq2(const char* s, uint8_t* sq_out) {
    if (!s) return false;
    if (!isalpha((unsigned char)s[0]) || !isdigit((unsigned char)s[1])) return false;

    int file = tolower((unsigned char)s[0]) - 'a';
    int rank = s[1] - '1';

    if (file < 0 || file > 7 || rank < 0 || rank > 7) return false;
    *sq_out = make_sq(file, rank);
    return true;
}

// Function: uci_to_move
// Parameters:
//   const Board* b - board (for promo color)
//   const char* uci - string
//   Move* out - candidate move
// Output:
//   true if parsed
// Notes:
//   - This does NOT check if the move is legal
bool uci_to_move(const Board* b, const char* uci, Move* out) {
    if (!b || !uci || !out) return false;
    if (strlen(uci) < 4) return false;

    uint8_t from, to;
    if (!parse_sq2(uci, &from)) return false;
    if (!parse_sq2(uci + 2, &to)) return false;

    Move m = move_make(from, to, 0, MF_NONE);

    if (strlen(uci) >= 5) {
        char p = (char)tolower((unsigned char)uci[4]);
        m.flags |= MF_PROMO;

        bool white = (b->side == WHITE);
        if (p == 'n') m.promo = white ? WN : BN;
        else if (p == 'b') m.promo = white ? WB : BB;
        else if (p == 'r') m.promo = white ? WR : BR;
        else m.promo = white ? WQ : BQ;
    }

    *out = m;
    return true;
}
