# ---- Конфигурация ----
APP      := app
CC       := gcc
SRC_DIR  := .
OBJ_DIR  := build
BIN_DIR  := bin

# Флаги
CFLAGS   := -Wall -Wextra -Wpedantic -std=c11 -I.
LDFLAGS  :=
LDLIBS   :=

# Режим: make DEBUG=1 для отладки
ifeq ($(DEBUG),1)
  CFLAGS  += -g -O0 -DDEBUG
else
  CFLAGS  += -O2 -DNDEBUG
endif

# ---- Поиск исходников ----
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

TARGET := $(BIN_DIR)/$(APP)

# ---- Цели ----
.PHONY: all clean run debug rebuild help

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

run: all
	./$(TARGET)

debug: clean
	$(MAKE) DEBUG=1 all

rebuild: clean all

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

help:
	@echo "Цели:"
	@echo "  make          - релизная сборка"
	@echo "  make DEBUG=1  - отладочная сборка (-g -O0)"
	@echo "  make debug    - пересборка с нуля в debug"
	@echo "  make run      - собрать и запустить"
	@echo "  make rebuild  - пересобрать с нуля"
	@echo "  make clean    - удалить build/ и bin/"

-include $(DEPS)