# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_reorder_routes: tests/test_reorder_routes.c src/reorder_routes.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/reorder_routes.c tests/test_reorder_routes.c -lm -o $@

.PHONY: test clean
test: build/test_reorder_routes
	./build/test_reorder_routes

clean:
	rm -rf build
