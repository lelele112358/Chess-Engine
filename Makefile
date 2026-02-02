CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11 -Iinclude

TARGET = chess
SRCS = \
  src/main.c src/util.c src/board.c src/move.c src/attack.c src/movegen.c \
  src/fen.c src/eval.c src/search.c src/uci.c src/perft.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
