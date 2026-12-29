# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_days_for_bouquets: tests/test_days_for_bouquets.c src/days_for_bouquets.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/days_for_bouquets.c tests/test_days_for_bouquets.c -lm -o $@

.PHONY: test clean
test: build/test_days_for_bouquets
	./build/test_days_for_bouquets

clean:
	rm -rf build
