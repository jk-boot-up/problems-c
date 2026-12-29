# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_task_scheduler: tests/test_task_scheduler.c src/task_scheduler.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/task_scheduler.c tests/test_task_scheduler.c -lm -o $@

.PHONY: test clean
test: build/test_task_scheduler
	./build/test_task_scheduler

clean:
	rm -rf build
