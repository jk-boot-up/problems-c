# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_maximum_subsequence_score: tests/test_maximum_subsequence_score.c src/maximum_subsequence_score.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/maximum_subsequence_score.c tests/test_maximum_subsequence_score.c -lm -o $@

.PHONY: test clean
test: build/test_maximum_subsequence_score
	./build/test_maximum_subsequence_score

clean:
	rm -rf build
