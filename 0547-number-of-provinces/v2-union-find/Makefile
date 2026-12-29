# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_number_of_provinces: tests/test_number_of_provinces.c src/number_of_provinces.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/number_of_provinces.c tests/test_number_of_provinces.c -lm -o $@

.PHONY: test clean
test: build/test_number_of_provinces
	./build/test_number_of_provinces

clean:
	rm -rf build
