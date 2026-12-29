# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_rearrange_by_sign: tests/test_rearrange_by_sign.c src/rearrange_by_sign.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/rearrange_by_sign.c tests/test_rearrange_by_sign.c -lm -o $@

.PHONY: test clean
test: build/test_rearrange_by_sign
	./build/test_rearrange_by_sign

clean:
	rm -rf build
