# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_paint_grid: tests/test_paint_grid.c src/paint_grid.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/paint_grid.c tests/test_paint_grid.c -lm -o $@

.PHONY: test clean
test: build/test_paint_grid
	./build/test_paint_grid

clean:
	rm -rf build
