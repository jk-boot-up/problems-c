# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_recipes_from_supplies: tests/test_recipes_from_supplies.c src/recipes_from_supplies.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/recipes_from_supplies.c tests/test_recipes_from_supplies.c -lm -o $@

.PHONY: test clean
test: build/test_recipes_from_supplies
	./build/test_recipes_from_supplies

clean:
	rm -rf build
