# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_queue_reconstruction: tests/test_queue_reconstruction.c src/queue_reconstruction.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/queue_reconstruction.c tests/test_queue_reconstruction.c -lm -o $@

.PHONY: test clean
test: build/test_queue_reconstruction
	./build/test_queue_reconstruction

clean:
	rm -rf build
