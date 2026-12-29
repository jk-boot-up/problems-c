# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_power_of_string: tests/test_power_of_string.c src/power_of_string.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/power_of_string.c tests/test_power_of_string.c -lm -o $@

.PHONY: test clean
test: build/test_power_of_string
	./build/test_power_of_string

clean:
	rm -rf build
