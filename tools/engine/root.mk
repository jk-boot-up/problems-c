# make test            test every project, in parallel; only failures are printed in full
# make test P=0001     test the projects of one problem
# make clean           remove every build folder
P ?=
JOBS ?= $(shell getconf _NPROCESSORS_ONLN)

.PHONY: test clean
test:
	@python3 tools/test_all.py -j $(JOBS) $(P)

clean:
	@find . -type d -name build -path './[0-9]*' -prune -exec rm -rf {} +
