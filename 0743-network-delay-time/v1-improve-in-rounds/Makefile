# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_network_delay_time: tests/test_network_delay_time.c src/network_delay_time.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/network_delay_time.c tests/test_network_delay_time.c -lm -o $@

.PHONY: test clean
test: build/test_network_delay_time
	./build/test_network_delay_time

clean:
	rm -rf build
