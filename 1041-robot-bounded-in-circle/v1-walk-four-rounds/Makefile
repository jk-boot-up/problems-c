# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_robot_bounded_in_circle: tests/test_robot_bounded_in_circle.c src/robot_bounded_in_circle.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/robot_bounded_in_circle.c tests/test_robot_bounded_in_circle.c -lm -o $@

.PHONY: test clean
test: build/test_robot_bounded_in_circle
	./build/test_robot_bounded_in_circle

clean:
	rm -rf build
