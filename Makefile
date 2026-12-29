# make test            test the shared helpers and every project, in parallel; only failures are printed in full
# make test P=1        test the projects of one problem
# make test-helpers    test the shared helpers in tools/helpers/
# make clean           remove every build folder
P ?=
JOBS ?= $(shell getconf _NPROCESSORS_ONLN)

.PHONY: test test-helpers clean
test: $(if $(P),,test-helpers)
	@python3 tools/test_all.py -j $(JOBS) $(P)

build/test_helpers: tools/harness/test_helpers.c $(wildcard tools/harness/*.h tools/helpers/*.h)
	@mkdir -p build
	@$(CC) -g -O1 -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all \
		-Itools/helpers -Itools/harness -include tools/harness/mem_check.h $< -lm -o $@

test-helpers: build/test_helpers
	@./build/test_helpers

clean:
	@rm -rf build
	@find . -type d -name build -path './[0-9]*' -prune -exec rm -rf {} +
