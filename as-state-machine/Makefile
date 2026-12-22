CC = gcc
CFLAGS = -Wall -Wextra -std=c11

asm: main.c as_names.c as_names.h
	$(CC) $(CFLAGS) main.c as_names.c -o asm

clean:
	rm -f asm

.PHONY: clean
