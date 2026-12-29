# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_robot_collisions: tests/test_robot_collisions.c src/robot_collisions.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/robot_collisions.c tests/test_robot_collisions.c -lm -o $@

.PHONY: test clean
test: build/test_robot_collisions
	./build/test_robot_collisions

clean:
	rm -rf build
