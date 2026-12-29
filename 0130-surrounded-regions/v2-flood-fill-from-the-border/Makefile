# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_surrounded_regions: tests/test_surrounded_regions.c src/surrounded_regions.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/surrounded_regions.c tests/test_surrounded_regions.c -lm -o $@

.PHONY: test clean
test: build/test_surrounded_regions
	./build/test_surrounded_regions

clean:
	rm -rf build
