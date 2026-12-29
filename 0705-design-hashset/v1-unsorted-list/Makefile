# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_design_hash_set: tests/test_design_hash_set.c src/design_hash_set.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/design_hash_set.c tests/test_design_hash_set.c -lm -o $@

.PHONY: test clean
test: build/test_design_hash_set
	./build/test_design_hash_set

clean:
	rm -rf build
