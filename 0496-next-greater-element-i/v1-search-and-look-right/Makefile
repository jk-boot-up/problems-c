# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_next_greater_element_i: tests/test_next_greater_element_i.c src/next_greater_element_i.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/next_greater_element_i.c tests/test_next_greater_element_i.c -lm -o $@

.PHONY: test clean
test: build/test_next_greater_element_i
	./build/test_next_greater_element_i

clean:
	rm -rf build
