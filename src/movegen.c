//***************************************************************
// File: movegen.c
// Description:
//   Implements move generation and make/undo move logic.
// Notes:
//   - gen_pseudo_legal generates pseudo-legal moves
//   - gen_legal filters pseudo moves by king safety
//***************************************************************

#include "movegen.h"
#include "attack.h"

// Function: same_side
// Parameters:
//   Color side - side to compare
//   uint8_t p - piece on square
// Output:
//   true if piece belongs to 'side'
// Notes:
//   - EMPTY returns false
static bool same_side(Color side, uint8_t p) {
    if (p == EMPTY) return false;
    return (side == WHITE) ? is_white_piece(p) : is_black_piece(p);
}

// Function: opp_side
// Parameters:
//   Color side - side to compare against
//   uint8_t p - piece on square
// Output:
//   true if piece belongs to opponent of 'side'
// Notes:
//   - EMPTY returns false
static bool opp_side(Color side, uint8_t p) {
    if (p == EMPTY) return false;
    return (side == WHITE) ? is_black_piece(p) : is_white_piece(p);
}

// Function: add_move
// Parameters:
//   MoveList* ml - list to push into
//   uint8_t from - from square
//   uint8_t to - to square
//   uint8_t promo - promotion piece or 0
//   uint8_t flags - MoveFlags
// Output:
//   None
// Notes:
//   - Small wrapper to keep generator code clean
static void add_move(MoveList* ml, uint8_t from, uint8_t to, uint8_t promo, uint8_t flags) {
    movelist_push(ml, move_make(from, to, promo, flags));
}

// Function: gen_sliders
// Parameters:
//   const Board* b - board
//   MoveList* ml - move list
//   uint8_t from - from square
//   const int* dirs - direction array
//   int ndirs - number of directions
// Output:
//   None
// Notes:
//   - Used for bishop/rook/queen
static void gen_sliders(const Board* b, MoveList* ml, uint8_t from, const int* dirs, int ndirs) {
    Color us = b->side;
    for (int i = 0; i < ndirs; i++) {
        int sq = (int)from;
        while (1) {
            sq += dirs[i];
            if (sq & 0x88) break;

            uint8_t tp = b->sq[sq];
            if (tp == EMPTY) {
                add_move(ml, from, (uint8_t)sq, 0, MF_NONE);
            } else {
                if (opp_side(us, tp)) add_move(ml, from, (uint8_t)sq, 0, MF_CAPTURE);
                break;
            }
        }
    }
}

// Function: gen_pawns
// Parameters:
//   const Board* b - board
//   MoveList* ml - move list
//   uint8_t from - pawn square
// Output:
//   None
// Notes:
//   - Includes: single push, double push, captures, en-passant, promotions
static void gen_pawns(const Board* b, MoveList* ml, uint8_t from) {
    Color us = b->side;

    int dir        = (us == WHITE) ? 16 : -16;
    int start_rank = (us == WHITE) ? 1  : 6;
    int promo_rank = (us == WHITE) ? 6  : 1;

    int r = sq_rank(from);

    // one step
    int one = (int)from + dir;
    if (!(one & 0x88) && b->sq[one] == EMPTY) {
        if (r == promo_rank) {
            add_move(ml, from, (uint8_t)one, us == WHITE ? WQ : BQ, MF_PROMO);
            add_move(ml, from, (uint8_t)one, us == WHITE ? WR : BR, MF_PROMO);
            add_move(ml, from, (uint8_t)one, us == WHITE ? WB : BB, MF_PROMO);
            add_move(ml, from, (uint8_t)one, us == WHITE ? WN : BN, MF_PROMO);
        } else {
            add_move(ml, from, (uint8_t)one, 0, MF_NONE);

            // double push
            if (r == start_rank) {
                int two = (int)from + 2 * dir;
                if (!(two & 0x88) && b->sq[two] == EMPTY) {
                    add_move(ml, from, (uint8_t)two, 0, MF_DBLPUSH);
                }
            }
        }
    }

    // captures + ep
    int d1 = (us == WHITE) ? 15 : -15;
    int d2 = (us == WHITE) ? 17 : -17;

    int cap1 = (int)from + d1;
    int cap2 = (int)from + d2;

    if (!(cap1 & 0x88)) {
        uint8_t tp = b->sq[cap1];
        if (tp != EMPTY && opp_side(us, tp)) {
            if (r == promo_rank) {
                add_move(ml, from, (uint8_t)cap1, us == WHITE ? WQ : BQ, MF_CAPTURE | MF_PROMO);
                add_move(ml, from, (uint8_t)cap1, us == WHITE ? WR : BR, MF_CAPTURE | MF_PROMO);
                add_move(ml, from, (uint8_t)cap1, us == WHITE ? WB : BB, MF_CAPTURE | MF_PROMO);
                add_move(ml, from, (uint8_t)cap1, us == WHITE ? WN : BN, MF_CAPTURE | MF_PROMO);
            } else {
                add_move(ml, from, (uint8_t)cap1, 0, MF_CAPTURE);
            }
        } else if (b->ep != NO_SQ && (uint8_t)cap1 == b->ep) {
            add_move(ml, from, (uint8_t)cap1, 0, MF_EP | MF_CAPTURE);
        }
    }

    if (!(cap2 & 0x88)) {
        uint8_t tp = b->sq[cap2];
        if (tp != EMPTY && opp_side(us, tp)) {
            if (r == promo_rank) {
                add_move(ml, from, (uint8_t)cap2, us == WHITE ? WQ : BQ, MF_CAPTURE | MF_PROMO);
                add_move(ml, from, (uint8_t)cap2, us == WHITE ? WR : BR, MF_CAPTURE | MF_PROMO);
                add_move(ml, from, (uint8_t)cap2, us == WHITE ? WB : BB, MF_CAPTURE | MF_PROMO);
                add_move(ml, from, (uint8_t)cap2, us == WHITE ? WN : BN, MF_CAPTURE | MF_PROMO);
            } else {
                add_move(ml, from, (uint8_t)cap2, 0, MF_CAPTURE);
            }
        } else if (b->ep != NO_SQ && (uint8_t)cap2 == b->ep) {
            add_move(ml, from, (uint8_t)cap2, 0, MF_EP | MF_CAPTURE);
        }
    }
}

// Function: gen_castles
// Parameters:
//   const Board* b - board
//   MoveList* ml - move list
//   uint8_t ksq - king square
// Output:
//   None
// Notes:
//   - Validates empty squares and attacked squares (UCI legality)
static void gen_castles(const Board* b, MoveList* ml, uint8_t ksq) {
    Color us = b->side;

    if (us == WHITE) {
        // O-O
        if ((b->castle & CASTLE_WK) &&
            b->sq[make_sq(5, 0)] == EMPTY && b->sq[make_sq(6, 0)] == EMPTY &&
            !square_attacked(b, make_sq(4, 0), BLACK) &&
            !square_attacked(b, make_sq(5, 0), BLACK) &&
            !square_attacked(b, make_sq(6, 0), BLACK)) {
            add_move(ml, ksq, make_sq(6, 0), 0, MF_CASTLE);
        }

        // O-O-O
        if ((b->castle & CASTLE_WQ) &&
            b->sq[make_sq(3, 0)] == EMPTY && b->sq[make_sq(2, 0)] == EMPTY && b->sq[make_sq(1, 0)] == EMPTY &&
            !square_attacked(b, make_sq(4, 0), BLACK) &&
            !square_attacked(b, make_sq(3, 0), BLACK) &&
            !square_attacked(b, make_sq(2, 0), BLACK)) {
            add_move(ml, ksq, make_sq(2, 0), 0, MF_CASTLE);
        }
    } else {
        // O-O
        if ((b->castle & CASTLE_BK) &&
            b->sq[make_sq(5, 7)] == EMPTY && b->sq[make_sq(6, 7)] == EMPTY &&
            !square_attacked(b, make_sq(4, 7), WHITE) &&
            !square_attacked(b, make_sq(5, 7), WHITE) &&
            !square_attacked(b, make_sq(6, 7), WHITE)) {
            add_move(ml, ksq, make_sq(6, 7), 0, MF_CASTLE);
        }

        // O-O-O
        if ((b->castle & CASTLE_BQ) &&
            b->sq[make_sq(3, 7)] == EMPTY && b->sq[make_sq(2, 7)] == EMPTY && b->sq[make_sq(1, 7)] == EMPTY &&
            !square_attacked(b, make_sq(4, 7), WHITE) &&
            !square_attacked(b, make_sq(3, 7), WHITE) &&
            !square_attacked(b, make_sq(2, 7), WHITE)) {
            add_move(ml, ksq, make_sq(2, 7), 0, MF_CASTLE);
        }
    }
}

// Function: gen_pseudo_legal
// Parameters:
//   const Board* b - board
//   MoveList* ml - output move list
// Output:
//   None
// Notes:
//   - Does not check king safety
void gen_pseudo_legal(const Board* b, MoveList* ml) {
    movelist_clear(ml);
    Color us = b->side;

    static const int knight_d[8] = { 31, 33, 14, 18, -31, -33, -14, -18 };
    static const int king_d[8]   = { 1, -1, 16, -16, 15, 17, -15, -17 };

    for (int sq = 0; sq < 128; sq++) {
        if (sq & 0x88) { sq += 7; continue; }

        uint8_t p = b->sq[sq];
        if (!same_side(us, p)) continue;

        uint8_t from = (uint8_t)sq;

        switch (p) {
            case WP: case BP:
                gen_pawns(b, ml, from);
                break;

            case WN: case BN: {
                for (int i = 0; i < 8; i++) {
                    int to = sq + knight_d[i];
                    if (to & 0x88) continue;

                    uint8_t tp = b->sq[to];
                    if (tp == EMPTY) add_move(ml, from, (uint8_t)to, 0, MF_NONE);
                    else if (opp_side(us, tp)) add_move(ml, from, (uint8_t)to, 0, MF_CAPTURE);
                }
            } break;

            case WB: case BB: {
                static const int dirs[4] = { 15, 17, -15, -17 };
                gen_sliders(b, ml, from, dirs, 4);
            } break;

            case WR: case BR: {
                static const int dirs[4] = { 1, -1, 16, -16 };
                gen_sliders(b, ml, from, dirs, 4);
            } break;

            case WQ: case BQ: {
                static const int dirs[8] = { 1, -1, 16, -16, 15, 17, -15, -17 };
                gen_sliders(b, ml, from, dirs, 8);
            } break;

            case WK: case BK: {
                for (int i = 0; i < 8; i++) {
                    int to = sq + king_d[i];
                    if (to & 0x88) continue;

                    uint8_t tp = b->sq[to];
                    if (tp == EMPTY) add_move(ml, from, (uint8_t)to, 0, MF_NONE);
                    else if (opp_side(us, tp)) add_move(ml, from, (uint8_t)to, 0, MF_CAPTURE);
                }
                gen_castles(b, ml, from);
            } break;

            default:
                break;
        }
    }
}

// Function: make_move
// Parameters:
//   Board* b - board to mutate
//   const Move* m - move to apply
//   uint8_t* captured_out - captured piece
//   uint8_t* old_castle - old castling rights
//   uint8_t* old_ep - old ep square
//   int* old_halfmove - old halfmove clock
// Output:
//   true if move is legal and applied; false otherwise
// Notes:
//   - If illegal (king in check), function restores board state
bool make_move(Board* b, const Move* m,
               uint8_t* captured_out, uint8_t* old_castle, uint8_t* old_ep, int* old_halfmove) {
    uint8_t from = m->from;
    uint8_t to   = m->to;

    *old_castle  = b->castle;
    *old_ep      = b->ep;
    *old_halfmove= b->halfmove;

    uint8_t piece    = b->sq[from];
    uint8_t captured = b->sq[to];

    // reset ep by default
    b->ep = NO_SQ;

    // halfmove rule reset on pawn move or capture
    if (piece == WP || piece == BP || captured != EMPTY || (m->flags & MF_EP)) b->halfmove = 0;
    else b->halfmove++;

    // en-passant capture: remove pawn behind target
    if (m->flags & MF_EP) {
        int cap_sq = (b->side == WHITE) ? (int)to - 16 : (int)to + 16;
        captured = b->sq[cap_sq];
        b->sq[cap_sq] = EMPTY;
    }

    // move piece
    b->sq[to] = piece;
    b->sq[from] = EMPTY;

    // promotion
    if (m->flags & MF_PROMO) {
        b->sq[to] = m->promo;
    }

    // castling rook move
    if (m->flags & MF_CASTLE) {
        if (b->side == WHITE) {
            if (to == make_sq(6, 0)) { // O-O
                b->sq[make_sq(5, 0)] = WR;
                b->sq[make_sq(7, 0)] = EMPTY;
            } else if (to == make_sq(2, 0)) { // O-O-O
                b->sq[make_sq(3, 0)] = WR;
                b->sq[make_sq(0, 0)] = EMPTY;
            }
        } else {
            if (to == make_sq(6, 7)) { // O-O
                b->sq[make_sq(5, 7)] = BR;
                b->sq[make_sq(7, 7)] = EMPTY;
            } else if (to == make_sq(2, 7)) { // O-O-O
                b->sq[make_sq(3, 7)] = BR;
                b->sq[make_sq(0, 7)] = EMPTY;
            }
        }
    }

    // double pawn push sets ep square
    if (m->flags & MF_DBLPUSH) {
        b->ep = (b->side == WHITE) ? (uint8_t)((int)from + 16) : (uint8_t)((int)from - 16);
    }

    // update castling rights if king moved
    if (piece == WK) b->castle &= ~(CASTLE_WK | CASTLE_WQ);
    if (piece == BK) b->castle &= ~(CASTLE_BK | CASTLE_BQ);

    // rooks moved
    if (piece == WR && from == make_sq(7, 0)) b->castle &= ~CASTLE_WK;
    if (piece == WR && from == make_sq(0, 0)) b->castle &= ~CASTLE_WQ;
    if (piece == BR && from == make_sq(7, 7)) b->castle &= ~CASTLE_BK;
    if (piece == BR && from == make_sq(0, 7)) b->castle &= ~CASTLE_BQ;

    // rooks captured
    if (captured == WR && to == make_sq(7, 0)) b->castle &= ~CASTLE_WK;
    if (captured == WR && to == make_sq(0, 0)) b->castle &= ~CASTLE_WQ;
    if (captured == BR && to == make_sq(7, 7)) b->castle &= ~CASTLE_BK;
    if (captured == BR && to == make_sq(0, 7)) b->castle &= ~CASTLE_BQ;

    // legality: king must not be in check
    Color us   = b->side;
    Color them = (us == WHITE) ? BLACK : WHITE;

    uint8_t ksq = king_square(b, us);
    bool illegal = square_attacked(b, ksq, them);

    if (!illegal) {
        // finalize side to move and fullmove
        b->side = them;
        if (b->side == WHITE) b->fullmove++;
        *captured_out = captured;
        return true;
    }

    // revert if illegal (manual revert)
    b->side = us;
    b->castle = *old_castle;
    b->ep = *old_ep;
    b->halfmove = *old_halfmove;

    // undo rook if castling
    if (m->flags & MF_CASTLE) {
        if (us == WHITE) {
            if (to == make_sq(6, 0)) { b->sq[make_sq(7, 0)] = WR; b->sq[make_sq(5, 0)] = EMPTY; }
            else { b->sq[make_sq(0, 0)] = WR; b->sq[make_sq(3, 0)] = EMPTY; }
        } else {
            if (to == make_sq(6, 7)) { b->sq[make_sq(7, 7)] = BR; b->sq[make_sq(5, 7)] = EMPTY; }
            else { b->sq[make_sq(0, 7)] = BR; b->sq[make_sq(3, 7)] = EMPTY; }
        }
    }

    // restore moved piece
    b->sq[from] = piece;
    b->sq[to] = EMPTY;

    // restore captured
    if (m->flags & MF_EP) {
        int cap_sq = (us == WHITE) ? (int)to - 16 : (int)to + 16;
        b->sq[cap_sq] = captured;
    } else {
        b->sq[to] = captured;
    }

    // restore pawn if promotion
    if (m->flags & MF_PROMO) {
        b->sq[from] = (us == WHITE) ? WP : BP;
    }

    *captured_out = EMPTY;
    return false;
}

// Function: undo_move
// Parameters:
//   Board* b - board to mutate
//   const Move* m - move to undo
//   uint8_t captured - captured piece
//   uint8_t old_castle - previous castle rights
//   uint8_t old_ep - previous ep square
//   int old_halfmove - previous halfmove clock
// Output:
//   None
// Notes:
//   - Assumes make_move succeeded before undo
void undo_move(Board* b, const Move* m,
               uint8_t captured, uint8_t old_castle, uint8_t old_ep, int old_halfmove) {
    // current side is "after move"
    Color them = b->side;
    Color us = (them == WHITE) ? BLACK : WHITE;

    // revert fullmove if needed
    if (them == WHITE) b->fullmove--;
    b->side = us;

    b->castle = old_castle;
    b->ep = old_ep;
    b->halfmove = old_halfmove;

    uint8_t from = m->from;
    uint8_t to   = m->to;

    uint8_t piece = b->sq[to];

    // undo castling rook move
    if (m->flags & MF_CASTLE) {
        if (us == WHITE) {
            if (to == make_sq(6, 0)) { b->sq[make_sq(7, 0)] = WR; b->sq[make_sq(5, 0)] = EMPTY; }
            else { b->sq[make_sq(0, 0)] = WR; b->sq[make_sq(3, 0)] = EMPTY; }
        } else {
            if (to == make_sq(6, 7)) { b->sq[make_sq(7, 7)] = BR; b->sq[make_sq(5, 7)] = EMPTY; }
            else { b->sq[make_sq(0, 7)] = BR; b->sq[make_sq(3, 7)] = EMPTY; }
        }
    }

    // undo promotion
    if (m->flags & MF_PROMO) {
        piece = (us == WHITE) ? WP : BP;
    }

    b->sq[from] = piece;

    // restore captured piece
    if (m->flags & MF_EP) {
        b->sq[to] = EMPTY;
        int cap_sq = (us == WHITE) ? (int)to - 16 : (int)to + 16;
        b->sq[cap_sq] = captured;
    } else {
        b->sq[to] = captured;
    }
}

// Function: gen_legal
// Parameters:
//   const Board* b - board
//   MoveList* ml - output list
// Output:
//   None
// Notes:
//   - Uses copy + make_move to filter illegal pseudo moves
void gen_legal(const Board* b, MoveList* ml) {
    MoveList pseudo;
    gen_pseudo_legal(b, &pseudo);

    movelist_clear(ml);

    for (int i = 0; i < pseudo.count; i++) {
        Board copy = *b;

        uint8_t cap, oc, oep;
        int oh;

        if (make_move(&copy, &pseudo.moves[i], &cap, &oc, &oep, &oh)) {
            movelist_push(ml, pseudo.moves[i]);
        }
    }
}
