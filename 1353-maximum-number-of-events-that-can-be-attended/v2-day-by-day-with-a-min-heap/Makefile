# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_max_events_attended: tests/test_max_events_attended.c src/max_events_attended.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/max_events_attended.c tests/test_max_events_attended.c -lm -o $@

.PHONY: test clean
test: build/test_max_events_attended
	./build/test_max_events_attended

clean:
	rm -rf build
