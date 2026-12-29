# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_ship_within_days: tests/test_ship_within_days.c src/ship_within_days.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/ship_within_days.c tests/test_ship_within_days.c -lm -o $@

.PHONY: test clean
test: build/test_ship_within_days
	./build/test_ship_within_days

clean:
	rm -rf build
