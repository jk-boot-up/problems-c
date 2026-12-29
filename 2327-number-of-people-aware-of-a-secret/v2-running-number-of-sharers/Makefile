# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_people_aware_of_secret: tests/test_people_aware_of_secret.c src/people_aware_of_secret.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/people_aware_of_secret.c tests/test_people_aware_of_secret.c -lm -o $@

.PHONY: test clean
test: build/test_people_aware_of_secret
	./build/test_people_aware_of_secret

clean:
	rm -rf build
