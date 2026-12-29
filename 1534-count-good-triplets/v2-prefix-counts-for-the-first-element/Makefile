# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_good_triplets: tests/test_good_triplets.c src/good_triplets.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/good_triplets.c tests/test_good_triplets.c -lm -o $@

.PHONY: test clean
test: build/test_good_triplets
	./build/test_good_triplets

clean:
	rm -rf build
