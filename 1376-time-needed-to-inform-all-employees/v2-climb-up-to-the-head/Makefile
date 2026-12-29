# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_time_to_inform: tests/test_time_to_inform.c src/time_to_inform.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/time_to_inform.c tests/test_time_to_inform.c -lm -o $@

.PHONY: test clean
test: build/test_time_to_inform
	./build/test_time_to_inform

clean:
	rm -rf build
