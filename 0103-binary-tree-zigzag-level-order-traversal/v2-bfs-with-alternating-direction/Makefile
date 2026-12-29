# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_zigzag_level_order: tests/test_zigzag_level_order.c src/zigzag_level_order.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/zigzag_level_order.c tests/test_zigzag_level_order.c -lm -o $@

.PHONY: test clean
test: build/test_zigzag_level_order
	./build/test_zigzag_level_order

clean:
	rm -rf build
