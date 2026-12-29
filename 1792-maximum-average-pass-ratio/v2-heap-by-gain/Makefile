# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_average_pass_ratio: tests/test_average_pass_ratio.c src/average_pass_ratio.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/average_pass_ratio.c tests/test_average_pass_ratio.c -lm -o $@

.PHONY: test clean
test: build/test_average_pass_ratio
	./build/test_average_pass_ratio

clean:
	rm -rf build
