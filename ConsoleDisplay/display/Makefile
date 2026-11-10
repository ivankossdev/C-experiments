# =========================================================
#  Makefile для demo-проекта (typewriter + slow filling)
#  Платформа: Linux, стандарт: C11
# =========================================================

CC := gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?= -Iinclude -D_DEFAULT_SOURCE
LDFLAGS ?=

TARGET := build/bin/anim
SRCDIR := src
INCDIR := include
OBJDIR := build/obj

SRCS := $(wildcard $(SRCDIR)/*.c)
HDRS := $(wildcard $(INCDIR)/*.h)
OBJS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

CLANG_FORMAT ?= clang-format

.PHONY: all run clean rebuild debug format check-format help

all: $(TARGET)

$(TARGET): $(OBJS) | build/bin
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/bin $(OBJDIR):
	mkdir -p $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

debug: CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O0 -g -fsanitize=address,undefined
debug: LDFLAGS := -fsanitize=address,undefined
debug: clean all

format:
	$(CLANG_FORMAT) -i $(SRCS) $(HDRS)

check-format:
	$(CLANG_FORMAT) --dry-run --Werror $(SRCS) $(HDRS)

clean:
	rm -rf build

rebuild: clean all

help:
	@echo "make               — сборка → build/bin/anim"
	@echo "make run           — запуск"
	@echo "make debug         — с ASan+UBSan"
	@echo "make format        — прогнать clang-format"
	@echo "make check-format  — проверить форматирование"
	@echo "make clean         — удалить build/"
	@echo "make rebuild       — clean + all"