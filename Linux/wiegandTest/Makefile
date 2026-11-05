# --- компилятор и флаги ---
CC       = gcc
CSTD     = -std=c11
WARN     = -Wall -Wextra -Werror
CFLAGS   = $(CSTD) $(WARN) -g -O2 -MMD -MP
SANFLAGS = $(CSTD) $(WARN) -g -O1 -fsanitize=address,undefined
LDFLAGS  =
LDLIBS   =

# --- каталоги ---
OBJ_DIR  = obj

# --- цели ---
TARGET      = app
TEST_TARGET = test_conv
SAN_TARGET  = test_conv_san

# --- исходники ---
SRC_COMMON = src/conv.c
SRC_APP    = src/main.c
SRC_TEST   = src/test_conv.c

OBJ_APP    = $(OBJ_DIR)/main.o    $(OBJ_DIR)/conv.o
OBJ_TEST   = $(OBJ_DIR)/test_conv.o $(OBJ_DIR)/conv.o

DEPS = $(OBJ_DIR)/main.d $(OBJ_DIR)/conv.d $(OBJ_DIR)/test_conv.d

# --- цели по умолчанию ---
all: $(TARGET) $(TEST_TARGET)

# --- основной бинарник ---
$(TARGET): $(OBJ_APP)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# --- тестовый бинарник ---
$(TEST_TARGET): $(OBJ_TEST)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# --- санитайзер-версия тестов ---
$(SAN_TARGET): $(SRC_TEST) $(SRC_COMMON) src/conv.h
	$(CC) $(SANFLAGS) -o $@ $(SRC_TEST) $(SRC_COMMON) $(LDFLAGS) $(LDLIBS)

# --- компиляция .c -> .o (с автозависимостями) ---
$(OBJ_DIR)/%.o: src/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# --- создание каталога obj (order-only prerequisite) ---
$(OBJ_DIR):
	mkdir -p $@

# --- запуск тестов ---
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# --- valgrind на тестах ---
valgrind: $(TEST_TARGET)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_TARGET)

# --- санитайзеры на тестах ---
sanitize: $(SAN_TARGET)
	./$(SAN_TARGET)

# --- очистка ---
clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(TEST_TARGET) $(SAN_TARGET)

# --- автоподключение зависимостей по заголовкам ---
-include $(DEPS)

.PHONY: all test valgrind sanitize clean