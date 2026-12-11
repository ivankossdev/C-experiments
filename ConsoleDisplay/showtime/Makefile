# =========================================================
#  Makefile для проекта draw (консольные часы ASCII)
#  Платформа: Linux, стандарт: C11, POSIX.1-2008
# =========================================================

CC := gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?= -Iinclude -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=

TARGET := build/bin/draw
SRCDIR := src
INCDIR := include
OBJDIR := build/obj

SRCS := $(wildcard $(SRCDIR)/*.c)
HDRS := $(wildcard $(INCDIR)/*.h)
OBJS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

CLANG_FORMAT ?= clang-format

.PHONY: all run clean rebuild debug format check-format help

# --- Сборка по умолчанию ---
all: $(TARGET)

$(TARGET): $(OBJS) | build/bin
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/bin $(OBJDIR):
	mkdir -p $@

-include $(DEPS)

# --- Запуск ---
run: $(TARGET)
	./$(TARGET)

# --- Debug-сборка: ASan+UBSan для ловли выходов за границы и UB ---
# Через рекурсивный make: clean и all нельзя запускать параллельно,
# иначе `make -j debug` может удалить сборку, ничего не собрав.
DEBUG_CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O0 -g -fsanitize=address,undefined
DEBUG_LDFLAGS := -fsanitize=address,undefined

debug: clean
	$(MAKE) all CFLAGS='$(DEBUG_CFLAGS)' LDFLAGS='$(DEBUG_LDFLAGS)'

# --- Форматирование ---
format:
	$(CLANG_FORMAT) -i $(SRCS) $(HDRS)

check-format:
	$(CLANG_FORMAT) --dry-run --Werror $(SRCS) $(HDRS)

# --- Очистка ---
clean:
	rm -rf build

rebuild: clean
	$(MAKE) all

# --- Справка ---
help:
	@echo "make               — сборка → build/bin/draw"
	@echo "make run           — собрать (если надо) и запустить"
	@echo "make debug         — пересборка с ASan+UBSan"
	@echo "make format        — прогнать clang-format по src/ и include/"
	@echo "make check-format  — проверить, что код отформатирован (для CI)"
	@echo "make clean         — удалить build/"
	@echo "make rebuild       — clean + all"
