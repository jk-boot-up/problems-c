# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_single_threaded_cpu: tests/test_single_threaded_cpu.c src/single_threaded_cpu.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/single_threaded_cpu.c tests/test_single_threaded_cpu.c -lm -o $@

.PHONY: test clean
test: build/test_single_threaded_cpu
	./build/test_single_threaded_cpu

clean:
	rm -rf build
