//***************************************************************
// File: main.c
// Description:
//   Program entry point for the chess engine.
// Notes:
//   - Starts in standard chess initial position
//   - Runs UCI loop on stdin/stdout
//***************************************************************

#include "board.h"
#include "fen.h"
#include "uci.h"

// Function: main
// Parameters:
//   None
// Output:
//   Exit code (0 = success)
// Notes:
//   - Initializes board to startpos and enters UCI loop
int main(void) {
    Board b;
    board_reset(&b);

    board_from_fen(&b, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    uci_loop(&b);
    return 0;
}
