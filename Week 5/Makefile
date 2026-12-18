CROSS_COMPILE = riscv64-linux-gnu-

CC = $(CROSS_COMPILE)gcc

CFLAGS = -O2 -Wall -Wextra -std=c11 \
         -march=rv64gc -mabi=lp64d -static

BENCHMARKS = matrix_mul sorting encryption

BUILD_DIR = build

TARGETS = $(addprefix $(BUILD_DIR)/,$(BENCHMARKS))

.PHONY: all clean

all: $(TARGETS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%: benchmarks/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)
