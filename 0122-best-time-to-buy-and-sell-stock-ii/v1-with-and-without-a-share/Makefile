# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_best_time_to_buy_and_sell_stock_ii: tests/test_best_time_to_buy_and_sell_stock_ii.c src/best_time_to_buy_and_sell_stock_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/best_time_to_buy_and_sell_stock_ii.c tests/test_best_time_to_buy_and_sell_stock_ii.c -lm -o $@

.PHONY: test clean
test: build/test_best_time_to_buy_and_sell_stock_ii
	./build/test_best_time_to_buy_and_sell_stock_ii

clean:
	rm -rf build
