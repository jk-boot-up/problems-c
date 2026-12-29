# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_populating_next_right_perfect: tests/test_populating_next_right_perfect.c src/populating_next_right_perfect.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/populating_next_right_perfect.c tests/test_populating_next_right_perfect.c -lm -o $@

.PHONY: test clean
test: build/test_populating_next_right_perfect
	./build/test_populating_next_right_perfect

clean:
	rm -rf build
