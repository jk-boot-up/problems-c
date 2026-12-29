# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_validate_ip_address: tests/test_validate_ip_address.c src/validate_ip_address.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/validate_ip_address.c tests/test_validate_ip_address.c -lm -o $@

.PHONY: test clean
test: build/test_validate_ip_address
	./build/test_validate_ip_address

clean:
	rm -rf build
