# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_job_scheduling: tests/test_job_scheduling.c src/job_scheduling.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/job_scheduling.c tests/test_job_scheduling.c -lm -o $@

.PHONY: test clean
test: build/test_job_scheduling
	./build/test_job_scheduling

clean:
	rm -rf build
