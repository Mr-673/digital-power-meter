# ================================================================
# Makefile — Digital Power Meter Engine
# ================================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c99 -O2 -g
LDFLAGS = -lm

# Direktori
SRC_DIR  = src
OUT_DIR  = output
TEST_DIR = tests

# Source files — tambahkan file baru di sini seiring progress
SRCS = $(SRC_DIR)/main.c          \
       $(SRC_DIR)/signal_generator.c \
       $(SRC_DIR)/adc_emulator.c   \
       $(SRC_DIR)/power_calculator.c \
       $(SRC_DIR)/harmonic_analyzer.c \
       $(SRC_DIR)/report_generator.c

# Object files (auto-generated dari SRCS)
OBJS = $(SRCS:.c=.o)

# Target utama
TARGET = power_meter

# ── Build Rules ──
all: $(TARGET)
	@echo ""
	@echo "  BUILD SUCCESS: ./$(TARGET)"
	@echo ""

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# ── Utility Targets ──
run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)
	rm -f $(OUT_DIR)/*.csv $(OUT_DIR)/*.txt
	@echo "  Cleaned build artifacts"

plot:
	python3 docs/plot_results.py

test: $(TARGET)
	./$(TARGET) --test

# Buat direktori output jika belum ada
$(OUT_DIR):
	mkdir -p $(OUT_DIR)

.PHONY: all run clean plot test
