# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_taxi_earnings: tests/test_taxi_earnings.c src/taxi_earnings.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/taxi_earnings.c tests/test_taxi_earnings.c -lm -o $@

.PHONY: test clean
test: build/test_taxi_earnings
	./build/test_taxi_earnings

clean:
	rm -rf build
