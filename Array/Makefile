# =========================================================
#  Makefile для проекта анимации (заливка + построчное стирание)
#  Платформа: Linux, стандарт: C11
# =========================================================

CC := gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?= -D_DEFAULT_SOURCE
LDFLAGS ?=

TARGET := build/bin/anim
OBJDIR := build/obj

SRCS := $(wildcard *.c)
OBJS := $(patsubst %.c,$(OBJDIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean rebuild debug help

# --- Сборка по умолчанию ---
all: $(TARGET)

$(TARGET): $(OBJS) | build/bin
	$(CC) $(OBJS) $(LDFLAGS) -o $@

# -MMD -MP: gcc сам сгенерирует .d-файл со списком include-зависимостей
$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/bin $(OBJDIR):
	mkdir -p $@

-include $(DEPS)

# --- Запуск ---
run: $(TARGET)
	./$(TARGET)

# --- Debug-сборка: ASan+UBSan для ловли выходов за границы и UB ---
debug: CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O0 -g \
                 -fsanitize=address,undefined
debug: LDFLAGS := -fsanitize=address,undefined
debug: clean all

# --- Очистка ---
clean:
	rm -rf build

rebuild: clean all

# --- Справка ---
help:
	@echo "make         — сборка → build/bin/anim"
	@echo "make run     — собрать (если надо) и запустить"
	@echo "make debug   — пересборка с ASan+UBSan"
	@echo "make clean   — удалить build/"
	@echo "make rebuild — clean + all"