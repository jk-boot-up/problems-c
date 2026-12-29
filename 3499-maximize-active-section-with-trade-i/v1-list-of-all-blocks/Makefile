# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_active_section_trade: tests/test_active_section_trade.c src/active_section_trade.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/active_section_trade.c tests/test_active_section_trade.c -lm -o $@

.PHONY: test clean
test: build/test_active_section_trade
	./build/test_active_section_trade

clean:
	rm -rf build
