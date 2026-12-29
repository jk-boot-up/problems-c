# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_robot_return_to_origin: tests/test_robot_return_to_origin.c src/robot_return_to_origin.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/robot_return_to_origin.c tests/test_robot_return_to_origin.c -lm -o $@

.PHONY: test clean
test: build/test_robot_return_to_origin
	./build/test_robot_return_to_origin

clean:
	rm -rf build
