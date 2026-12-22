CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Wconversion
CPPFLAGS += -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=
LDLIBS ?=

SRC_DIR := src
OBJ_DIR := obj

TARGET := main
DEBUG_TARGET := main-debug
TEST_TARGET := $(OBJ_DIR)/run_tests
TEST_DEBUG_TARGET := $(OBJ_DIR)/run_tests-debug
SANITIZE_FLAGS := -O1 -g -fsanitize=address,undefined
DEPFLAGS := -MMD -MP

SRCS := $(SRC_DIR)/main.c $(SRC_DIR)/fire.c $(SRC_DIR)/render.c $(SRC_DIR)/term.c
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
HEADERS := $(wildcard $(SRC_DIR)/*.h)
DEPS := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(DEBUG_TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SANITIZE_FLAGS) $(SRCS) -o $@ $(LDFLAGS) $(LDLIBS)

$(TEST_TARGET): tests/run_tests.c $(SRC_DIR)/fire.c $(SRC_DIR)/render.c $(SRC_DIR)/fire.h $(SRC_DIR)/render.h | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/run_tests.c -o $@

$(TEST_DEBUG_TARGET): tests/run_tests.c $(SRC_DIR)/fire.c $(SRC_DIR)/render.c $(SRC_DIR)/fire.h $(SRC_DIR)/render.h | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SANITIZE_FLAGS) tests/run_tests.c -o $@

run: $(TARGET)
	@./$(TARGET)

debug: $(DEBUG_TARGET)

test: $(TEST_TARGET)
	@./$(TEST_TARGET)

test-sanitize: $(TEST_DEBUG_TARGET)
	@./$(TEST_DEBUG_TARGET)

update-snapshot: $(TEST_TARGET)
	@./$(TEST_TARGET) --update-snapshot

clean:
	rm -f $(TARGET) $(DEBUG_TARGET)
	rm -rf $(OBJ_DIR)

-include $(DEPS)

.PHONY: all run debug clean test test-sanitize update-snapshot
