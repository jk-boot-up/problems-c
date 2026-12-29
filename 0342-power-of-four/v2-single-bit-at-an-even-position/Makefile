# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_power_of_four: tests/test_power_of_four.c src/power_of_four.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/power_of_four.c tests/test_power_of_four.c -lm -o $@

.PHONY: test clean
test: build/test_power_of_four
	./build/test_power_of_four

clean:
	rm -rf build
