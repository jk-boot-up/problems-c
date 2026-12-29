# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_kth_symbol_in_grammar: tests/test_kth_symbol_in_grammar.c src/kth_symbol_in_grammar.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/kth_symbol_in_grammar.c tests/test_kth_symbol_in_grammar.c -lm -o $@

.PHONY: test clean
test: build/test_kth_symbol_in_grammar
	./build/test_kth_symbol_in_grammar

clean:
	rm -rf build
