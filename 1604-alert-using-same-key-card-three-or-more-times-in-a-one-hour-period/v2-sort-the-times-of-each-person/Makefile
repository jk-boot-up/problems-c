# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_key_card_alert: tests/test_key_card_alert.c src/key_card_alert.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/key_card_alert.c tests/test_key_card_alert.c -lm -o $@

.PHONY: test clean
test: build/test_key_card_alert
	./build/test_key_card_alert

clean:
	rm -rf build
