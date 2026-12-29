# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_window_x_sum: tests/test_window_x_sum.c src/window_x_sum.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/window_x_sum.c tests/test_window_x_sum.c -lm -o $@

.PHONY: test clean
test: build/test_window_x_sum
	./build/test_window_x_sum

clean:
	rm -rf build
