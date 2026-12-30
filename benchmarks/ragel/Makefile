RAGEL_DIR := ../../thirdparty/ragel
BENCH_ROOT := ../..
JSON_C := $(RAGEL_DIR)/json.c

all: ragel_benchmark

$(JSON_C): $(RAGEL_DIR)/json.rl
	ragel -C -o $@ $<

ragel_benchmark: ragel_benchmark.c $(JSON_C) $(RAGEL_DIR)/context.c $(RAGEL_DIR)/context.h $(RAGEL_DIR)/json.h
	cc -std=c99 -Wall -Wextra -I$(RAGEL_DIR) -o $@ ragel_benchmark.c $(JSON_C) $(RAGEL_DIR)/context.c

test: ragel_benchmark
	./ragel_benchmark $(BENCH_ROOT)

clean:
	rm -f ragel_benchmark $(JSON_C)

.PHONY: all test clean
