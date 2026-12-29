# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_redundant_connection: tests/test_redundant_connection.c src/redundant_connection.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/redundant_connection.c tests/test_redundant_connection.c -lm -o $@

.PHONY: test clean
test: build/test_redundant_connection
	./build/test_redundant_connection

clean:
	rm -rf build
