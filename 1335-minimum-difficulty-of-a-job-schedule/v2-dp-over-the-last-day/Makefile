# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_job_schedule_difficulty: tests/test_job_schedule_difficulty.c src/job_schedule_difficulty.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/job_schedule_difficulty.c tests/test_job_schedule_difficulty.c -lm -o $@

.PHONY: test clean
test: build/test_job_schedule_difficulty
	./build/test_job_schedule_difficulty

clean:
	rm -rf build
