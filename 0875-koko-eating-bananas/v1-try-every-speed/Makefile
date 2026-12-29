# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_koko_eating_bananas: tests/test_koko_eating_bananas.c src/koko_eating_bananas.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/koko_eating_bananas.c tests/test_koko_eating_bananas.c -lm -o $@

.PHONY: test clean
test: build/test_koko_eating_bananas
	./build/test_koko_eating_bananas

clean:
	rm -rf build
