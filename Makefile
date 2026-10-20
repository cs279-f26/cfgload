CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

all: cfgload

cfgload: src/main.c src/config.c src/config.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/config.c $(LDFLAGS)

# libFuzzer harness for the config parser: make fuzz CC=clang
fuzz: fuzz/fuzz_config.c src/config.c
	$(CC) -g -O1 -fsanitize=fuzzer,address -Isrc -o fuzz_config fuzz/fuzz_config.c src/config.c

test: cfgload
	sh tests/run.sh ./cfgload

clean:
	rm -f cfgload fuzz_config

.PHONY: all fuzz test clean
