# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_positive_negative_count: tests/test_positive_negative_count.c src/positive_negative_count.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/positive_negative_count.c tests/test_positive_negative_count.c -lm -o $@

.PHONY: test clean
test: build/test_positive_negative_count
	./build/test_positive_negative_count

clean:
	rm -rf build
