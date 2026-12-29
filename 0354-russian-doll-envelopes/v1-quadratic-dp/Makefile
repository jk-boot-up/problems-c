# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_russian_doll_envelopes: tests/test_russian_doll_envelopes.c src/russian_doll_envelopes.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/russian_doll_envelopes.c tests/test_russian_doll_envelopes.c -lm -o $@

.PHONY: test clean
test: build/test_russian_doll_envelopes
	./build/test_russian_doll_envelopes

clean:
	rm -rf build
