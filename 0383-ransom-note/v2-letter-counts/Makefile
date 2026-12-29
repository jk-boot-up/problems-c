# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_ransom_note: tests/test_ransom_note.c src/ransom_note.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/ransom_note.c tests/test_ransom_note.c -lm -o $@

.PHONY: test clean
test: build/test_ransom_note
	./build/test_ransom_note

clean:
	rm -rf build
