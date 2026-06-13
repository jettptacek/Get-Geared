# Host build of the portable combat engine demo (plain gcc, no Mac toolchain).
#   make        -> builds ./combat_demo
#   make run    -> builds and runs it
#   make clean
CC      ?= cc
CFLAGS  ?= -std=c99 -Wall -Wextra -O2

combat_demo: combat.c combat_demo.c combat.h
	$(CC) $(CFLAGS) combat.c combat_demo.c -o combat_demo

combat_test: combat.c combat_test.c combat.h
	$(CC) $(CFLAGS) combat.c combat_test.c -o combat_test

.PHONY: run test clean
run: combat_demo
	./combat_demo

test: combat_test
	./combat_test

clean:
	rm -f combat_demo combat_test
