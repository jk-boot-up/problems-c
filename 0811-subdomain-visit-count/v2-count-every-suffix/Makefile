# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_subdomain_visits: tests/test_subdomain_visits.c src/subdomain_visits.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/subdomain_visits.c tests/test_subdomain_visits.c -lm -o $@

.PHONY: test clean
test: build/test_subdomain_visits
	./build/test_subdomain_visits

clean:
	rm -rf build
