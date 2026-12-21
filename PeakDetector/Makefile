# ---- Конфигурация ----
APP      := app
CC       := gcc
SRC_DIR  := .
OBJ_DIR  := build
BIN_DIR  := bin

# Флаги
CPPFLAGS := -D_POSIX_C_SOURCE=200809L -I.
CFLAGS   := -Wall -Wextra -Wpedantic -Wshadow -std=c11
LDFLAGS  :=
LDLIBS   := -lm

# Режим: make DEBUG=1 для отладки
ifeq ($(DEBUG),1)
  CFLAGS  += -g -O0 -DDEBUG
else
  CFLAGS  += -O2 -DNDEBUG
endif

# ---- Поиск исходников ----
SRCS := $(wildcard $(SRC_DIR)/*.c)
HDRS := $(wildcard $(SRC_DIR)/*.h)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

TARGET := $(BIN_DIR)/$(APP)

# ---- Тесты ----
TEST_BIN := $(OBJ_DIR)/test_core
TEST_SRC := tests/test_core.c
LIB_SRCS := $(filter-out $(SRC_DIR)/main.c,$(SRCS))
SANITIZE_FLAGS := -g -O1 -fsanitize=address,undefined \
                  -fno-sanitize-recover=undefined -fno-omit-frame-pointer

# ---- Цели ----
.PHONY: all clean run debug rebuild test test-pty test-sanitize help

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

test: $(TEST_BIN)
	./$(TEST_BIN)

test-pty: $(TARGET)
	python3 tests/test_pty.py

$(TEST_BIN): $(TEST_SRC) $(LIB_SRCS) $(HDRS) | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $(TEST_SRC) $(LIB_SRCS) $(LDLIBS)

test-sanitize:
	$(MAKE) clean
	$(MAKE) CFLAGS="-std=c11 -Wall -Wextra -Wpedantic -Wshadow -g -O1 -DDEBUG $(SANITIZE_FLAGS)" \
		LDFLAGS="-fsanitize=address,undefined" all test
	$(MAKE) CFLAGS="-std=c11 -Wall -Wextra -Wpedantic -Wshadow -g -O1 -DDEBUG $(SANITIZE_FLAGS)" \
		LDFLAGS="-fsanitize=address,undefined" test-pty

run: all
	./$(TARGET)

debug: clean
	$(MAKE) DEBUG=1 all

rebuild: clean all

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

help:
	@echo "Цели:"
	@echo "  make             - релизная сборка"
	@echo "  make DEBUG=1     - отладочная сборка (-g -O0)"
	@echo "  make debug       - пересборка с нуля в debug"
	@echo "  make run         - собрать и запустить"
	@echo "  make test        - юнит-тесты"
	@echo "  make test-pty    - интеграционные PTY-тесты (python3)"
	@echo "  make test-sanitize - тесты под ASan/UBSan"
	@echo "  make rebuild     - пересобрать с нуля"
	@echo "  make clean       - удалить build/ и bin/"

-include $(DEPS)
