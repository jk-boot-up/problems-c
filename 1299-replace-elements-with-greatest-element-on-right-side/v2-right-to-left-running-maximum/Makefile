# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_replace_with_greatest_on_right: tests/test_replace_with_greatest_on_right.c src/replace_with_greatest_on_right.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/replace_with_greatest_on_right.c tests/test_replace_with_greatest_on_right.c -lm -o $@

.PHONY: test clean
test: build/test_replace_with_greatest_on_right
	./build/test_replace_with_greatest_on_right

clean:
	rm -rf build
