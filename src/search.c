//***************************************************************
// File: search.c
// Description:
//   Implements alpha-beta negamax search.
// Notes:
//   - Basic root search with fixed depth
//   - Expand later: move ordering, quiescence, TT, time manager
//***************************************************************

#include "search.h"
#include "movegen.h"
#include "eval.h"
#include "attack.h"

static const int INF = 1000000;

// Function: terminal_score
// Parameters:
//   Board* b - board
// Output:
//   terminal evaluation for checkmate/stalemate
// Notes:
//   - If no legal moves: return mate score if in check, else 0 for stalemate
static int terminal_score(Board* b) {
    Color us = b->side;
    Color them = (us == WHITE) ? BLACK : WHITE;

    uint8_t ksq = king_square(b, us);
    if (ksq != NO_SQ && square_attacked(b, ksq, them)) {
        // checkmated
        return -100000;
    }
    // stalemate
    return 0;
}

// Function: negamax
// Parameters:
//   Board* b - board
//   int depth - remaining depth
//   int alpha - alpha bound
//   int beta - beta bound
//   int* nodes - node counter
// Output:
//   best score for current player
// Notes:
//   - Standard alpha-beta negamax
static int negamax(Board* b, int depth, int alpha, int beta, int* nodes) {
    (*nodes)++;

    if (depth == 0) {
        return eval_static(b);
    }

    MoveList ml;
    gen_legal(b, &ml);

    if (ml.count == 0) {
        return terminal_score(b);
    }

    int best = -INF;

    for (int i = 0; i < ml.count; i++) {
        uint8_t cap, oc, oep;
        int oh;

        if (!make_move(b, &ml.moves[i], &cap, &oc, &oep, &oh)) continue;

        int score = -negamax(b, depth - 1, -beta, -alpha, nodes);

        undo_move(b, &ml.moves[i], cap, oc, oep, oh);

        if (score > best) best = score;
        if (score > alpha) alpha = score;
        if (alpha >= beta) break;
    }

    return best;
}

// Function: search_bestmove
// Parameters:
//   Board* b - board
//   int depth - fixed depth
// Output:
//   SearchResult containing best move and node count
// Notes:
//   - Root loop tries all legal moves and calls negamax
SearchResult search_bestmove(Board* b, int depth) {
    SearchResult r;
    r.depth = depth;
    r.nodes = 0;
    r.best = move_make(0, 0, 0, 0);

    MoveList ml;
    gen_legal(b, &ml);

    if (ml.count == 0) {
        return r;
    }

    int bestScore = -INF;

    for (int i = 0; i < ml.count; i++) {
        uint8_t cap, oc, oep;
        int oh;

        if (!make_move(b, &ml.moves[i], &cap, &oc, &oep, &oh)) continue;

        int score = -negamax(b, depth - 1, -INF, INF, &r.nodes);

        undo_move(b, &ml.moves[i], cap, oc, oep, oh);

        if (score > bestScore) {
            bestScore = score;
            r.best = ml.moves[i];
        }
    }

    return r;
}
