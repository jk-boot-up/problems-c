# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_exam_confusion: tests/test_exam_confusion.c src/exam_confusion.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/exam_confusion.c tests/test_exam_confusion.c -lm -o $@

.PHONY: test clean
test: build/test_exam_confusion
	./build/test_exam_confusion

clean:
	rm -rf build
