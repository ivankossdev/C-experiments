CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Wconversion
CPPFLAGS += -D_POSIX_C_SOURCE=200809L
LDFLAGS ?=
LDLIBS ?=

TARGET := main
DEBUG_TARGET := main-debug
SANITIZE_FLAGS := -O1 -g -fsanitize=address,undefined

all: $(TARGET)

$(TARGET): main.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

main.o: main.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(DEBUG_TARGET): main.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SANITIZE_FLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

run: $(TARGET)
	@./$(TARGET)

debug: $(DEBUG_TARGET)

clean:
	rm -f *.o $(TARGET) $(DEBUG_TARGET)

.PHONY: all run debug clean
