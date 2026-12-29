# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sell_colored_balls: tests/test_sell_colored_balls.c src/sell_colored_balls.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sell_colored_balls.c tests/test_sell_colored_balls.c -lm -o $@

.PHONY: test clean
test: build/test_sell_colored_balls
	./build/test_sell_colored_balls

clean:
	rm -rf build
