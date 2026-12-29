# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_magnetic_force: tests/test_magnetic_force.c src/magnetic_force.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/magnetic_force.c tests/test_magnetic_force.c -lm -o $@

.PHONY: test clean
test: build/test_magnetic_force
	./build/test_magnetic_force

clean:
	rm -rf build
