# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_third_maximum: tests/test_third_maximum.c src/third_maximum.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/third_maximum.c tests/test_third_maximum.c -lm -o $@

.PHONY: test clean
test: build/test_third_maximum
	./build/test_third_maximum

clean:
	rm -rf build
