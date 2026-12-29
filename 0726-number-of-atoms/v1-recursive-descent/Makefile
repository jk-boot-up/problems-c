# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_number_of_atoms: tests/test_number_of_atoms.c src/number_of_atoms.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/number_of_atoms.c tests/test_number_of_atoms.c -lm -o $@

.PHONY: test clean
test: build/test_number_of_atoms
	./build/test_number_of_atoms

clean:
	rm -rf build
