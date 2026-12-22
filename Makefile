CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Isrc

.PHONY: all test clean

all: arrays

arrays: src/main.c src/arrays.c src/arrays.h
	$(CC) $(CFLAGS) src/main.c src/arrays.c -o arrays

test: test_arrays
	./test_arrays

test_arrays: tests/test_arrays.c src/arrays.c src/arrays.h
	$(CC) $(CFLAGS) tests/test_arrays.c src/arrays.c -o test_arrays

clean:
	rm -f arrays test_arrays arrays.exe test_arrays.exe
