# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_power_grid_maintenance: tests/test_power_grid_maintenance.c src/power_grid_maintenance.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/power_grid_maintenance.c tests/test_power_grid_maintenance.c -lm -o $@

.PHONY: test clean
test: build/test_power_grid_maintenance
	./build/test_power_grid_maintenance

clean:
	rm -rf build
