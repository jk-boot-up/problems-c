# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_poisoned_duration: tests/test_poisoned_duration.c src/poisoned_duration.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/poisoned_duration.c tests/test_poisoned_duration.c -lm -o $@

.PHONY: test clean
test: build/test_poisoned_duration
	./build/test_poisoned_duration

clean:
	rm -rf build
