# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_two_city_scheduling: tests/test_two_city_scheduling.c src/two_city_scheduling.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/two_city_scheduling.c tests/test_two_city_scheduling.c -lm -o $@

.PHONY: test clean
test: build/test_two_city_scheduling
	./build/test_two_city_scheduling

clean:
	rm -rf build
