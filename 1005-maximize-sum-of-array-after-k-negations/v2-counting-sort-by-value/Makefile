# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sum_after_negations: tests/test_sum_after_negations.c src/sum_after_negations.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sum_after_negations.c tests/test_sum_after_negations.c -lm -o $@

.PHONY: test clean
test: build/test_sum_after_negations
	./build/test_sum_after_negations

clean:
	rm -rf build
