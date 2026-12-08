CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

check: test

test: test_ring_buffer
	./test_ring_buffer

test_ring_buffer: test_ring_buffer.c ring_buffer.c ring_buffer.h
	$(CC) $(CFLAGS) -o $@ test_ring_buffer.c ring_buffer.c

clean:
	rm -f test_ring_buffer

.PHONY: check test clean
