CC = gcc
CFLAGS = -Wall -Wextra -std=c11

asm: main.c as_names.c as_logic.c as_names.h as_logic.h
	$(CC) $(CFLAGS) main.c as_names.c as_logic.c -o asm

clean:
	rm -f asm

.PHONY: clean
