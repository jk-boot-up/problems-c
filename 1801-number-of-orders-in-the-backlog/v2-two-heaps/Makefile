# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_orders_in_backlog: tests/test_orders_in_backlog.c src/orders_in_backlog.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/orders_in_backlog.c tests/test_orders_in_backlog.c -lm -o $@

.PHONY: test clean
test: build/test_orders_in_backlog
	./build/test_orders_in_backlog

clean:
	rm -rf build
