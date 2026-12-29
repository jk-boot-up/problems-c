# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_total_cost_to_hire: tests/test_total_cost_to_hire.c src/total_cost_to_hire.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/total_cost_to_hire.c tests/test_total_cost_to_hire.c -lm -o $@

.PHONY: test clean
test: build/test_total_cost_to_hire
	./build/test_total_cost_to_hire

clean:
	rm -rf build
