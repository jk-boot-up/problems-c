# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_equal_elements_by_steps: tests/test_equal_elements_by_steps.c src/equal_elements_by_steps.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/equal_elements_by_steps.c tests/test_equal_elements_by_steps.c -lm -o $@

.PHONY: test clean
test: build/test_equal_elements_by_steps
	./build/test_equal_elements_by_steps

clean:
	rm -rf build
