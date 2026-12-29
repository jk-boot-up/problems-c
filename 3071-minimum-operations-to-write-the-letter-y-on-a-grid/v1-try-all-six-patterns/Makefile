# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_write_letter_y: tests/test_write_letter_y.c src/write_letter_y.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/write_letter_y.c tests/test_write_letter_y.c -lm -o $@

.PHONY: test clean
test: build/test_write_letter_y
	./build/test_write_letter_y

clean:
	rm -rf build
