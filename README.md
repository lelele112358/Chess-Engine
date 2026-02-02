# CChess — C Chess Engine (UCI)

A clean, expandable chess engine written in C using a 0x88 board.

## Features
- FEN parser
- Legal move generation (castling, en-passant, promotions)
- Perft (correctness testing)
- UCI interface (basic)
- Alpha-beta negamax search
- Simple material evaluation

## Build
```bash
make
```
## Run
```yaml
./chess
```

### Quick UCI test (manual)
```yaml
uci
isready
position startpos
go depth 4
```

### Perft test
```yaml
position startpos
perft 4
```

Expansion points
- src/eval.c: piece-square tables, pawn structure, king safety
- src/search.c: iterative deepening, quiescence, move ordering
- add tt.c/tt.h: zobrist + transposition table
- add time manager: parse go wtime btime binc winc