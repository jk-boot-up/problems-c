# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_max_frequency_elements: tests/test_max_frequency_elements.c src/max_frequency_elements.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/max_frequency_elements.c tests/test_max_frequency_elements.c -lm -o $@

.PHONY: test clean
test: build/test_max_frequency_elements
	./build/test_max_frequency_elements

clean:
	rm -rf build
