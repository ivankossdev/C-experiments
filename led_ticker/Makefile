TARGET = app
CC ?= cc
CPPFLAGS = -Isrc -D_POSIX_C_SOURCE=200809L
CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2
LDFLAGS =
LDLIBS =

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,obj/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

TEST_BIN = obj/test_core
TEST_SRC = $(filter-out src/main.c,$(SRC))
TEST_DEPS = tests/test_core.c $(TEST_SRC) $(wildcard src/*.h)

SANITIZE_FLAGS = -g -O1 -fsanitize=address,undefined \
                 -fno-sanitize-recover=undefined -fno-omit-frame-pointer

.PHONY: all clean test test-pty test-sanitize
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

obj/%.o: src/%.c | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

obj:
	mkdir -p $@

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_DEPS) | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ tests/test_core.c $(TEST_SRC) $(LDLIBS)

test-pty: $(TARGET)
	python3 tests/test_cli.py

# Полный прогон под ASan/UBSan: и юнит-тесты, и CLI/PTY — вместе с app,
# чтобы санитайзеры видели main.c и сам бинарник.
test-sanitize:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) $(SANITIZE_FLAGS)" all test
	$(MAKE) CFLAGS="$(CFLAGS) $(SANITIZE_FLAGS)" test-pty

clean:
	rm -rf obj $(TARGET)

-include $(DEP)
