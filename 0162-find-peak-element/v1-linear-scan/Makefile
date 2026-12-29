# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_find_peak_element: tests/test_find_peak_element.c src/find_peak_element.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/find_peak_element.c tests/test_find_peak_element.c -lm -o $@

.PHONY: test clean
test: build/test_find_peak_element
	./build/test_find_peak_element

clean:
	rm -rf build
