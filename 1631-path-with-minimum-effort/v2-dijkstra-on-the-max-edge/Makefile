# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_path_with_minimum_effort: tests/test_path_with_minimum_effort.c src/path_with_minimum_effort.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/path_with_minimum_effort.c tests/test_path_with_minimum_effort.c -lm -o $@

.PHONY: test clean
test: build/test_path_with_minimum_effort
	./build/test_path_with_minimum_effort

clean:
	rm -rf build
