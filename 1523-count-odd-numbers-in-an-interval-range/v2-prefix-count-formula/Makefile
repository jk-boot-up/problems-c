# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_count_odds_in_range: tests/test_count_odds_in_range.c src/count_odds_in_range.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/count_odds_in_range.c tests/test_count_odds_in_range.c -lm -o $@

.PHONY: test clean
test: build/test_count_odds_in_range
	./build/test_count_odds_in_range

clean:
	rm -rf build
