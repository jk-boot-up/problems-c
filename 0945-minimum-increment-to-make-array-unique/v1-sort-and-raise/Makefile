# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_increment_to_unique: tests/test_increment_to_unique.c src/increment_to_unique.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/increment_to_unique.c tests/test_increment_to_unique.c -lm -o $@

.PHONY: test clean
test: build/test_increment_to_unique
	./build/test_increment_to_unique

clean:
	rm -rf build
