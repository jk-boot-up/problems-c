# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_trapping_rain_water_ii: tests/test_trapping_rain_water_ii.c src/trapping_rain_water_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/trapping_rain_water_ii.c tests/test_trapping_rain_water_ii.c -lm -o $@

.PHONY: test clean
test: build/test_trapping_rain_water_ii
	./build/test_trapping_rain_water_ii

clean:
	rm -rf build
