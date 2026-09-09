# Host build of the portable game-logic core + its tests (plain gcc, no Mac
# toolchain). Links against the combat engine in ../engine.
#   make test   -> build and run the core test suite
#   make clean
CC      ?= cc
CFLAGS  ?= -std=c99 -Wall -Wextra -O2 -I. -I../engine

ENGINE_SRC = ../engine/combat.c
CORE_SRC   = stats.c item.c gem.c loadout.c affixpool.c crafting.c bases.c loot.c \
             enemies.c run.c
TEST_SRC   = core_test.c

core_test: $(CORE_SRC) $(ENGINE_SRC) $(TEST_SRC) *.h ../engine/combat.h
	$(CC) $(CFLAGS) $(CORE_SRC) $(ENGINE_SRC) $(TEST_SRC) -o core_test

.PHONY: test clean
test: core_test
	./core_test

clean:
	rm -f core_test
