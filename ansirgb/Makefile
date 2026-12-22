CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Wconversion
CPPFLAGS += -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=
LDLIBS ?=

TARGET := main
DEBUG_TARGET := main-debug
TEST_TARGET := tests/run_tests
TEST_DEBUG_TARGET := tests/run_tests-debug
SANITIZE_FLAGS := -O1 -g -fsanitize=address,undefined
DEPFLAGS := -MMD -MP

SRCS := main.c fire.c render.c term.c
OBJS := $(SRCS:.c=.o)
HEADERS := $(wildcard *.h)
DEPS := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(DEBUG_TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SANITIZE_FLAGS) $(SRCS) -o $@ $(LDFLAGS) $(LDLIBS)

$(TEST_TARGET): tests/run_tests.c fire.c render.c fire.h render.h
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/run_tests.c -o $@

$(TEST_DEBUG_TARGET): tests/run_tests.c fire.c render.c fire.h render.h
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
	rm -f *.o *.d $(TARGET) $(DEBUG_TARGET) $(TEST_TARGET) $(TEST_DEBUG_TARGET)

-include $(DEPS)

.PHONY: all run debug clean test test-sanitize update-snapshot
