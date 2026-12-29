# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_remove_list_elements: tests/test_remove_list_elements.c src/remove_list_elements.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/remove_list_elements.c tests/test_remove_list_elements.c -lm -o $@

.PHONY: test clean
test: build/test_remove_list_elements
	./build/test_remove_list_elements

clean:
	rm -rf build
