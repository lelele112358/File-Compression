CC := gcc

TARGET := fcu
BUILD_DIR := build

SRC_DIR := src
INC_DIR := include

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

CFLAGS_BASE := -std=c11 -Wall -Wextra -Wpedantic -I$(INC_DIR)
CFLAGS_RELEASE := -O2
CFLAGS_DEBUG := -O0 -g
LDFLAGS :=

.PHONY: all debug run clean format

#***************************************************************
# Target: all
#***************************************************************
all: CFLAGS := $(CFLAGS_BASE) $(CFLAGS_RELEASE)
all: $(TARGET)

#***************************************************************
# Target: debug
#***************************************************************
debug: CFLAGS := $(CFLAGS_BASE) $(CFLAGS_DEBUG)
debug: $(TARGET)

#***************************************************************
# Target: $(TARGET)
#***************************************************************
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)

#***************************************************************
# Target: object build
#***************************************************************
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

#***************************************************************
# Target: create build dir
#***************************************************************
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

#***************************************************************
# Target: run
# Usage:
#   make run ARGS="compress -i input.bin -o out.huf"
#***************************************************************
run: all
	./$(TARGET) $(ARGS)

#***************************************************************
# Target: format (optional)
# Notes:
#   Requires clang-format installed.
#***************************************************************
format:
	clang-format -i $(SRC_DIR)/*.c $(INC_DIR)/*.h

#***************************************************************
# Target: clean
#***************************************************************
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
