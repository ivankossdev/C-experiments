TARGET = app
CC = gcc
CPPFLAGS = -Isrc
CFLAGS = -std=c2x -D_DEFAULT_SOURCE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2
LDFLAGS =
LDLIBS =

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,obj/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

obj/%.o: src/%.c | obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

obj:
	mkdir -p $@

clean:
	rm -rf obj $(TARGET)

-include $(DEP)
