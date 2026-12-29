# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_walking_robot: tests/test_walking_robot.c src/walking_robot.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/walking_robot.c tests/test_walking_robot.c -lm -o $@

.PHONY: test clean
test: build/test_walking_robot
	./build/test_walking_robot

clean:
	rm -rf build
