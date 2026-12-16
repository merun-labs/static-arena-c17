CC ?= cc
CFLAGS ?= -O2 -std=c17 -Wall -Wextra

all: arena_bench

arena_bench: arena_bench.c
	$(CC) $(CFLAGS) arena_bench.c -o arena_bench

test: arena_bench
	./arena_bench

clean:
	rm -f arena_bench arena_bench.exe arena_bench.obj

.PHONY: all test clean
