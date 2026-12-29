# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_hand_of_straights: tests/test_hand_of_straights.c src/hand_of_straights.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/hand_of_straights.c tests/test_hand_of_straights.c -lm -o $@

.PHONY: test clean
test: build/test_hand_of_straights
	./build/test_hand_of_straights

clean:
	rm -rf build
