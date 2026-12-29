# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_paint_grid_three_colors: tests/test_paint_grid_three_colors.c src/paint_grid_three_colors.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/paint_grid_three_colors.c tests/test_paint_grid_three_colors.c -lm -o $@

.PHONY: test clean
test: build/test_paint_grid_three_colors
	./build/test_paint_grid_three_colors

clean:
	rm -rf build
