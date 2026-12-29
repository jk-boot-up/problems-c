# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_parallel_courses_iii: tests/test_parallel_courses_iii.c src/parallel_courses_iii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/parallel_courses_iii.c tests/test_parallel_courses_iii.c -lm -o $@

.PHONY: test clean
test: build/test_parallel_courses_iii
	./build/test_parallel_courses_iii

clean:
	rm -rf build
