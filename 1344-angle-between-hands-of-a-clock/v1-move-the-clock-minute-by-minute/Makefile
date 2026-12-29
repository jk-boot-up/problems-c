# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_clock_angle: tests/test_clock_angle.c src/clock_angle.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/clock_angle.c tests/test_clock_angle.c -lm -o $@

.PHONY: test clean
test: build/test_clock_angle
	./build/test_clock_angle

clean:
	rm -rf build
