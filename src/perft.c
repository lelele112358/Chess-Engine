//***************************************************************
// File: perft.c
// Description:
//   Implements perft for move generator correctness testing.
// Notes:
//   - perft counts leaf nodes at a given depth
//   - perft_divide prints root move breakdown
//***************************************************************

#include "perft.h"
#include "movegen.h"
#include "move.h"
#include <stdio.h>

// Function: perft
// Parameters:
//   Board* b - board
//   int depth - depth remaining
// Output:
//   U64 number of leaf nodes
// Notes:
//   - Standard definition: depth 0 returns 1
U64 perft(Board* b, int depth) {
    if (depth == 0) return 1ULL;

    MoveList ml;
    gen_legal(b, &ml);

    U64 nodes = 0;

    for (int i = 0; i < ml.count; i++) {
        uint8_t cap, oc, oep;
        int oh;

        if (!make_move(b, &ml.moves[i], &cap, &oc, &oep, &oh)) continue;

        nodes += perft(b, depth - 1);

        undo_move(b, &ml.moves[i], cap, oc, oep, oh);
    }

    return nodes;
}

// Function: perft_divide
// Parameters:
//   Board* b - board
//   int depth - depth
// Output:
//   None
// Notes:
//   - Prints each root move with leaf count
void perft_divide(Board* b, int depth) {
    MoveList ml;
    gen_legal(b, &ml);

    U64 total = 0;

    for (int i = 0; i < ml.count; i++) {
        uint8_t cap, oc, oep;
        int oh;

        if (!make_move(b, &ml.moves[i], &cap, &oc, &oep, &oh)) continue;

        U64 n = perft(b, depth - 1);

        undo_move(b, &ml.moves[i], cap, oc, oep, oh);

        char u[6];
        move_to_uci(&ml.moves[i], u);
        printf("%s: %llu\n", u, (unsigned long long)n);

        total += n;
    }

    printf("Total: %llu\n", (unsigned long long)total);
}
