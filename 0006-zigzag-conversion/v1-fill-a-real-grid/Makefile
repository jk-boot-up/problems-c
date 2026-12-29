# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_zigzag_conversion: tests/test_zigzag_conversion.c src/zigzag_conversion.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/zigzag_conversion.c tests/test_zigzag_conversion.c -lm -o $@

.PHONY: test clean
test: build/test_zigzag_conversion
	./build/test_zigzag_conversion

clean:
	rm -rf build
