# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_rotating_the_box: tests/test_rotating_the_box.c src/rotating_the_box.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/rotating_the_box.c tests/test_rotating_the_box.c -lm -o $@

.PHONY: test clean
test: build/test_rotating_the_box
	./build/test_rotating_the_box

clean:
	rm -rf build
