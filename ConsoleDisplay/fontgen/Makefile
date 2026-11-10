# =========================================================
#  Makefile для fontgen — генератора C-деклараций глифов 5×7
#  Платформа: Linux, стандарт: C11
# =========================================================

CC := gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?= -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=

TARGET := build/bin/fontgen
SRCDIR := src
OBJDIR := build/obj

SRCS := $(wildcard $(SRCDIR)/*.c)
OBJS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean rebuild debug help

all: $(TARGET)

$(TARGET): $(OBJS) | build/bin
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/bin $(OBJDIR):
	mkdir -p $@

-include $(DEPS)

clean:
	rm -rf build

rebuild: clean all

debug: CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O0 -g -fsanitize=address,undefined
debug: LDFLAGS := -fsanitize=address,undefined
debug: clean all

help:
	@echo "make         — сборка → build/bin/fontgen"
	@echo "make debug   — пересборка с ASan+UBSan"
	@echo "make clean   — удалить build/"
	@echo "make rebuild — clean + all"