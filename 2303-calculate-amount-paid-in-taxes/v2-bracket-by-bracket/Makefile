# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_calculate_tax: tests/test_calculate_tax.c src/calculate_tax.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/calculate_tax.c tests/test_calculate_tax.c -lm -o $@

.PHONY: test clean
test: build/test_calculate_tax
	./build/test_calculate_tax

clean:
	rm -rf build
