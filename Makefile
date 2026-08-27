CC ?= gcc
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Werror -Iinclude -g
RELEASE_CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Werror -Iinclude -O2 -DNDEBUG
SAN_CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Werror -Iinclude -g -fsanitize=address,undefined -fno-omit-frame-pointer

BUILD_DIR = build
SRC_DIR = src
INC_DIR = include
TEST_C_DIR = tests/c

LIB_SRCS = $(SRC_DIR)/error.c $(SRC_DIR)/config.c $(SRC_DIR)/frame.c $(SRC_DIR)/ethernet.c $(SRC_DIR)/descriptor.c $(SRC_DIR)/ring.c $(SRC_DIR)/buffer_pool.c $(SRC_DIR)/classifier.c $(SRC_DIR)/statistics.c $(SRC_DIR)/simulator.c $(SRC_DIR)/queue.c
LIB_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(LIB_SRCS))

MAIN_SRC = $(SRC_DIR)/main.c
MAIN_OBJ = $(BUILD_DIR)/main.o
TARGET = $(BUILD_DIR)/ens_sim

TEST_SRCS = $(wildcard $(TEST_C_DIR)/*.c)
TEST_OBJS = $(patsubst $(TEST_C_DIR)/%.c,$(BUILD_DIR)/test_%.o,$(TEST_SRCS))
TEST_TARGET = $(BUILD_DIR)/test_runner

.PHONY: all debug release test test-c test-python sanitize clean format

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/test_%.o: $(TEST_C_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(LIB_OBJS) $(MAIN_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_TARGET): $(LIB_OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

debug: CFLAGS := $(CFLAGS) -O0 -DDEBUG
debug: all

release: CFLAGS := $(RELEASE_CFLAGS)
release: clean all

sanitize: CFLAGS := $(SAN_CFLAGS)
sanitize: clean test-c

test: test-c test-python

test-c: $(BUILD_DIR) $(TEST_TARGET)
	./$(TEST_TARGET)

test-python:
	python3 tools/run_pytest.py

clean:
	rm -rf $(BUILD_DIR)/*

format:
	@if command -v clang-format >/dev/null 2>&1; then \
		clang-format -i $(INC_DIR)/ens/*.h $(SRC_DIR)/*.c $(TEST_C_DIR)/*.c; \
		echo "Code formatted."; \
	else \
		echo "clang-format not found."; \
	fi
