# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_to_lower_case: tests/test_to_lower_case.c src/to_lower_case.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/to_lower_case.c tests/test_to_lower_case.c -lm -o $@

.PHONY: test clean
test: build/test_to_lower_case
	./build/test_to_lower_case

clean:
	rm -rf build
