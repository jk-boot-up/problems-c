# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_v_shaped_diagonal: tests/test_v_shaped_diagonal.c src/v_shaped_diagonal.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/v_shaped_diagonal.c tests/test_v_shaped_diagonal.c -lm -o $@

.PHONY: test clean
test: build/test_v_shaped_diagonal
	./build/test_v_shaped_diagonal

clean:
	rm -rf build
