# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_add_to_array_form: tests/test_add_to_array_form.c src/add_to_array_form.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/add_to_array_form.c tests/test_add_to_array_form.c -lm -o $@

.PHONY: test clean
test: build/test_add_to_array_form
	./build/test_add_to_array_form

clean:
	rm -rf build
