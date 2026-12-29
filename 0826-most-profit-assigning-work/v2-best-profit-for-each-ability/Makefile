# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_most_profit_assignment: tests/test_most_profit_assignment.c src/most_profit_assignment.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/most_profit_assignment.c tests/test_most_profit_assignment.c -lm -o $@

.PHONY: test clean
test: build/test_most_profit_assignment
	./build/test_most_profit_assignment

clean:
	rm -rf build
