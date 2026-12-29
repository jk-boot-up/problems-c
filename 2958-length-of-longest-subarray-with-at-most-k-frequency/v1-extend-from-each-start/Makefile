# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_at_most_k_frequency: tests/test_at_most_k_frequency.c src/at_most_k_frequency.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/at_most_k_frequency.c tests/test_at_most_k_frequency.c -lm -o $@

.PHONY: test clean
test: build/test_at_most_k_frequency
	./build/test_at_most_k_frequency

clean:
	rm -rf build
