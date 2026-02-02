//***************************************************************
// File: uci.c
// Description:
//   Implements a basic UCI protocol loop.
// Notes:
//   - Supports: uci, isready, position, go depth, perft, quit
//   - Easy to extend for time controls and options
//***************************************************************

#include "uci.h"
#include "engine.h"
#include "fen.h"
#include "move.h"
#include "movegen.h"
#include "perft.h"
#include "search.h"
#include "util.h"

#include <stdio.h>
#include <string.h>

static const char* STARTPOS =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// Function: find_legal_move_from_uci
// Parameters:
//   Board* b - board (current position)
//   const char* uci_str - move string
//   Move* out - legal move if found
// Output:
//   true if found and returned
// Notes:
//   - Converts to candidate then matches against generated legal moves
static bool find_legal_move_from_uci(Board* b, const char* uci_str, Move* out) {
    Move cand;
    if (!uci_to_move(b, uci_str, &cand)) return false;

    MoveList ml;
    gen_legal(b, &ml);

    for (int i = 0; i < ml.count; i++) {
        Move m = ml.moves[i];

        if (m.from != cand.from || m.to != cand.to) continue;

        // promo must match if present
        if ((m.flags & MF_PROMO) != (cand.flags & MF_PROMO)) continue;
        if ((m.flags & MF_PROMO) && m.promo != cand.promo) continue;

        *out = m;
        return true;
    }

    return false;
}

// Function: cmd_position
// Parameters:
//   Board* b - board to set/update
//   char* line - mutable command line
// Output:
//   None
// Notes:
//   - Handles: "position startpos [moves ...]"
//   - Handles: "position fen <6 fields> [moves ...]"
static void cmd_position(Board* b, char* line) {
    // tokenize
    char* tok = strtok(line, " ");
    (void)tok; // "position"

    tok = strtok(NULL, " "); // "startpos" or "fen"
    if (!tok) return;

    if (strcmp(tok, "startpos") == 0) {
        board_from_fen(b, STARTPOS);
        tok = strtok(NULL, " ");
    } else if (strcmp(tok, "fen") == 0) {
        char fen[256] = {0};
        int parts = 0;

        while ((tok = strtok(NULL, " ")) != NULL) {
            if (strcmp(tok, "moves") == 0) break;

            if (parts) strncat(fen, " ", sizeof(fen) - strlen(fen) - 1);
            strncat(fen, tok, sizeof(fen) - strlen(fen) - 1);

            parts++;
            if (parts == 6) break;
        }

        if (parts >= 4) {
            board_from_fen(b, fen);
        }
    }

    // apply moves
    if (tok && strcmp(tok, "moves") == 0) {
        while ((tok = strtok(NULL, " ")) != NULL) {
            Move m;
            if (find_legal_move_from_uci(b, tok, &m)) {
                uint8_t cap, oc, oep;
                int oh;
                make_move(b, &m, &cap, &oc, &oep, &oh);
            }
        }
    }
}

// Function: cmd_go
// Parameters:
//   Board* b - board
//   char* line - mutable command line
// Output:
//   None
// Notes:
//   - Supports: "go depth N"
static void cmd_go(Board* b, char* line) {
    int depth = 4;

    char* tok = strtok(line, " ");
    (void)tok; // "go"

    while ((tok = strtok(NULL, " ")) != NULL) {
        if (strcmp(tok, "depth") == 0) {
            char* n = strtok(NULL, " ");
            if (n) parse_int(n, &depth);
        }
    }

    SearchResult r = search_bestmove(b, depth);

    char u[6];
    move_to_uci(&r.best, u);

    printf("info depth %d nodes %d\n", r.depth, r.nodes);
    printf("bestmove %s\n", u);
    fflush(stdout);
}

// Function: uci_loop
// Parameters:
//   Board* b - engine board
// Output:
//   None
// Notes:
//   - Blocking loop reading stdin line-by-line
void uci_loop(Board* b) {
    char line[512];

    while (fgets(line, sizeof(line), stdin)) {
        trim_newline(line);

        if (strcmp(line, "uci") == 0) {
            printf("id name %s\n", ENGINE_NAME);
            printf("id author %s\n", ENGINE_AUTHOR);
            printf("uciok\n");
            fflush(stdout);
        } else if (strcmp(line, "isready") == 0) {
            printf("readyok\n");
            fflush(stdout);
        } else if (str_startswith(line, "position")) {
            cmd_position(b, line);
        } else if (str_startswith(line, "go")) {
            cmd_go(b, line);
        } else if (strcmp(line, "ucinewgame") == 0) {
            board_from_fen(b, STARTPOS);
        } else if (strcmp(line, "quit") == 0) {
            break;
        } else if (str_startswith(line, "perft")) {
            // helper: "perft N"
            int d = 1;
            char* tok = strtok(line, " ");
            tok = strtok(NULL, " ");
            if (tok) parse_int(tok, &d);

            U64 n = perft(b, d);
            printf("perft %d = %llu\n", d, (unsigned long long)n);
            fflush(stdout);
        }
    }
}
