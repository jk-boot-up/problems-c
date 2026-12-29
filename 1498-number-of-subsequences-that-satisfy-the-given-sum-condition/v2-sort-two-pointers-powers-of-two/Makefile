# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_num_subseq_sum_condition: tests/test_num_subseq_sum_condition.c src/num_subseq_sum_condition.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/num_subseq_sum_condition.c tests/test_num_subseq_sum_condition.c -lm -o $@

.PHONY: test clean
test: build/test_num_subseq_sum_condition
	./build/test_num_subseq_sum_condition

clean:
	rm -rf build
