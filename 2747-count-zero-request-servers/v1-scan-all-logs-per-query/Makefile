# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_zero_request_servers: tests/test_zero_request_servers.c src/zero_request_servers.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/zero_request_servers.c tests/test_zero_request_servers.c -lm -o $@

.PHONY: test clean
test: build/test_zero_request_servers
	./build/test_zero_request_servers

clean:
	rm -rf build
