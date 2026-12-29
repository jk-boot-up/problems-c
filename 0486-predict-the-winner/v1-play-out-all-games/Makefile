# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_predict_the_winner: tests/test_predict_the_winner.c src/predict_the_winner.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/predict_the_winner.c tests/test_predict_the_winner.c -lm -o $@

.PHONY: test clean
test: build/test_predict_the_winner
	./build/test_predict_the_winner

clean:
	rm -rf build
