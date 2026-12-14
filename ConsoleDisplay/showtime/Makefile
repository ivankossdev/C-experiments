# =========================================================
#  Makefile для проекта draw (консольные часы ASCII)
#  Платформа: Linux, стандарт: C11, POSIX.1-2008
# =========================================================

ifeq ($(origin CC),default)
CC := gcc
endif
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
CPPFLAGS ?= -Iinclude -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=

TARGET := build/bin/draw
TARGET_SAN := build/bin/draw_san
SRCDIR := src
INCDIR := include
TESTDIR := tests
OBJDIR := build/obj
OBJDIR_SAN := build/obj_san
TEST_BIN := build/tests/run

SRCS := $(wildcard $(SRCDIR)/*.c)
HDRS := $(wildcard $(INCDIR)/*.h)
TEST_SRCS := $(wildcard $(TESTDIR)/*.c)
TEST_HDRS := $(wildcard $(TESTDIR)/*.h)
LIB_SRCS := $(filter-out $(SRCDIR)/main.c,$(SRCS))
OBJS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
OBJS_SAN := $(patsubst $(SRCDIR)/%.c,$(OBJDIR_SAN)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)
DEPS_SAN := $(OBJS_SAN:.o=.d)

CLANG_FORMAT ?= clang-format

.PHONY: all run clean rebuild debug test test-pty format check-format ci demo help

# --- Сборка по умолчанию ---
all: $(TARGET)

$(TARGET): $(OBJS) | build/bin
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# --- ASan+UBSan-сборка: отдельный каталог объектов и бинарник ---
# Так `make` и `make debug` не затирают друг друга и не путают флаги.
SAN_CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Werror -O0 -g -fsanitize=address,undefined
SAN_LDFLAGS := -fsanitize=address,undefined

debug: $(TARGET_SAN)

$(TARGET_SAN): $(OBJS_SAN) | build/bin
	$(CC) $(OBJS_SAN) $(SAN_LDFLAGS) -o $@

$(OBJDIR_SAN)/%.o: $(SRCDIR)/%.c | $(OBJDIR_SAN)
	$(CC) $(CPPFLAGS) $(SAN_CFLAGS) -MMD -MP -c $< -o $@

# --- Юнит-тесты: собираются сразу с ASan+UBSan и запускаются ---
TEST_CFLAGS := $(CFLAGS) -g -fsanitize=address,undefined
TEST_LDFLAGS := -fsanitize=address,undefined

test: $(TEST_BIN)
	./$(TEST_BIN)

# --- Интеграционные тесты: реальный вывод в pty (нужен python3) ---
test-pty: $(TARGET)
	python3 $(TESTDIR)/run_pty.py $(TARGET)

$(TEST_BIN): $(TEST_SRCS) $(LIB_SRCS) $(HDRS) | build/tests
	$(CC) $(CPPFLAGS) -I$(TESTDIR) $(TEST_CFLAGS) $(TEST_SRCS) $(LIB_SRCS) \
		$(TEST_LDFLAGS) -o $@

build/bin $(OBJDIR) $(OBJDIR_SAN) build/tests:
	mkdir -p $@

-include $(DEPS)
-include $(DEPS_SAN)

# --- Запуск ---
run: $(TARGET)
	./$(TARGET)

# --- Форматирование ---
format:
	$(CLANG_FORMAT) -i $(SRCS) $(HDRS) $(TEST_SRCS) $(TEST_HDRS)

check-format:
	$(CLANG_FORMAT) --dry-run --Werror $(SRCS) $(HDRS) $(TEST_SRCS) $(TEST_HDRS)

# --- Демо-GIF из реального вывода (нужен Pillow) ---
demo: $(TARGET)
	python3 tools/make_demo.py

# --- Полная проверка (для CI): сборка -Werror, формат, тесты, санитайзеры ---
ci: clean
	$(MAKE) all
	$(MAKE) check-format
	$(MAKE) test
	$(MAKE) test-pty
	$(MAKE) debug

# --- Очистка ---
clean:
	rm -rf build

rebuild: clean
	$(MAKE) all

# --- Справка ---
help:
	@echo "make               — сборка → build/bin/draw"
	@echo "make run           — собрать (если надо) и запустить"
	@echo "make debug         — ASan+UBSan-сборка → build/bin/draw_san"
	@echo "make test          — юнит-тесты (ASan+UBSan)"
	@echo "make test-pty      — интеграционные тесты вывода (python3)"
	@echo "make format        — clang-format по src/, include/ и tests/"
	@echo "make check-format  — проверить, что код отформатирован"
	@echo "make ci            — all + check-format + test + test-pty + debug"
	@echo "make demo          — пересобрать docs/demo.gif (нужен Pillow)"
	@echo "make clean         — удалить build/"
	@echo "make rebuild       — clean + all"
