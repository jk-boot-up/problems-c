# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_house_robber_four: tests/test_house_robber_four.c src/house_robber_four.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/house_robber_four.c tests/test_house_robber_four.c -lm -o $@

.PHONY: test clean
test: build/test_house_robber_four
	./build/test_house_robber_four

clean:
	rm -rf build
