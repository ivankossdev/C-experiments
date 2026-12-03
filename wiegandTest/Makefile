# --- компилятор и флаги ---
CC          = gcc
CSTD        = -std=c11
WARN        = -Wall -Wextra -Wpedantic -Werror
CPPFLAGS    = -Isrc
CFLAGS      = $(CSTD) $(WARN) -g -O2 -MMD -MP
SANFLAGS    = $(CSTD) $(WARN) -g -O1 -fsanitize=address,undefined \
              -fno-omit-frame-pointer
LDFLAGS     =
LDLIBS      =

# --- каталоги ---
SRC_DIR     = src
OBJ_DIR     = obj
SAN_OBJ_DIR = obj_san

# --- цели ---
TARGET      = app
TEST_TARGET = test_conv
SAN_TARGET  = test_conv_san

# --- данные: файл карт по умолчанию (переопределяется: make run FILE=...) ---
FILE ?= cards.txt

# --- исходники ---
# Библиотечные модули: нужны и приложению, и тестам.
LIB_SRC     = $(SRC_DIR)/hex_codec.c \
              $(SRC_DIR)/wiegand.c \
              $(SRC_DIR)/card_file.c

# Модуль отчётов: нужен только приложению (main.c).
REPORT_SRC  = $(SRC_DIR)/card_report.c

APP_SRC     = $(SRC_DIR)/main.c
TEST_SRC    = $(SRC_DIR)/test_conv.c

# --- объектные файлы (обычная сборка) ---
LIB_OBJ     = $(LIB_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
REPORT_OBJ  = $(REPORT_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
APP_OBJ     = $(APP_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
TEST_OBJ    = $(TEST_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# --- объектные файлы (sanitizer) ---
LIB_SAN_OBJ  = $(LIB_SRC:$(SRC_DIR)/%.c=$(SAN_OBJ_DIR)/%.o)
TEST_SAN_OBJ = $(TEST_SRC:$(SRC_DIR)/%.c=$(SAN_OBJ_DIR)/%.o)

# --- по умолчанию ---
all: $(TARGET) $(TEST_TARGET)

# --- основной бинарник ---
$(TARGET): $(APP_OBJ) $(REPORT_OBJ) $(LIB_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# --- тесты (без card_report — он только печатает) ---
$(TEST_TARGET): $(TEST_OBJ) $(LIB_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# --- санитайзер-версия тестов ---
$(SAN_TARGET): $(TEST_SAN_OBJ) $(LIB_SAN_OBJ)
	$(CC) $(SANFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# --- компиляция (обычная) ---
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# --- компиляция (sanitizer) ---
$(SAN_OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(SAN_OBJ_DIR)
	$(CC) $(CPPFLAGS) $(SANFLAGS) -c $< -o $@

# --- создание каталогов ---
$(OBJ_DIR) $(SAN_OBJ_DIR):
	mkdir -p $@

# --- запуск (демо): не валит make ни на каком коде выхода app ---
run: $(TARGET)
	@./$(TARGET) "$(FILE)"; \
	rc=$$?; \
	case $$rc in \
	    0) ;; \
	    1) echo "(app exited with 1 — некоторые карты отвергнуты, см. Summary выше)" ;; \
	    2) echo "(app exited with 2 — usage error)" ;; \
	    3) echo "(app exited with 3 — I/O error)" ;; \
	    4) echo "(app exited with 4 — out of memory)" ;; \
	    5) echo "(app exited with 5 — no cards loaded from file)" ;; \
	    *) echo "(app exited with $$rc)" ;; \
	esac

# --- интерактивное меню: ручной ввод кода или загрузка из файла ---
interactive: $(TARGET)
	@./$(TARGET)

# --- строгий прогон app (для CI): любой ненулевой код — ошибка ---
check-app: $(TARGET)
	./$(TARGET) "$(FILE)"

test: $(TEST_TARGET)
	./$(TEST_TARGET)

valgrind: $(TEST_TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./$(TEST_TARGET)

sanitize: $(SAN_TARGET)
	./$(SAN_TARGET)

# --- всё сразу (CI-режим) ---
check: test sanitize check-app

# --- очистка ---
clean:
	rm -rf $(OBJ_DIR) $(SAN_OBJ_DIR) $(TARGET) $(TEST_TARGET) $(SAN_TARGET)

# --- автозависимости (глоб по .d) ---
-include $(wildcard $(OBJ_DIR)/*.d) $(wildcard $(SAN_OBJ_DIR)/*.d)

.PHONY: all run interactive check-app test valgrind sanitize check clean