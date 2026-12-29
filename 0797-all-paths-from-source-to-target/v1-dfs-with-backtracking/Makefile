# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_all_paths_source_target: tests/test_all_paths_source_target.c src/all_paths_source_target.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/all_paths_source_target.c tests/test_all_paths_source_target.c -lm -o $@

.PHONY: test clean
test: build/test_all_paths_source_target
	./build/test_all_paths_source_target

clean:
	rm -rf build
