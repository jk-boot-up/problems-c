# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_loud_and_rich: tests/test_loud_and_rich.c src/loud_and_rich.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/loud_and_rich.c tests/test_loud_and_rich.c -lm -o $@

.PHONY: test clean
test: build/test_loud_and_rich
	./build/test_loud_and_rich

clean:
	rm -rf build
