# Makefile para emulador Manus-64
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -I./include
LDFLAGS = -lm

TARGET = m64emu
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@echo "  LD      $@"
	@$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

clean:
	@echo "  CLEAN"
	@rm -rf $(BUILD_DIR) $(TARGET)

run: $(TARGET)
	@./$(TARGET) simple.bin

debug: $(TARGET)
	@gdb --args ./$(TARGET) simple.bin

test: $(TARGET)
	@echo "=== Testando emulador ==="
	@./$(TARGET) simple.bin

.PHONY: all clean run debug test
