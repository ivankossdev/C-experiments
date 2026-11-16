#!/bin/bash

# ===================================================================
# Скрипт: create.sh
# Назначение: Создает пустой проект на языке С из папки project
# Автор: ivan.koss
# Дата: 2026-11-16
# Версия: 1.2
# ===================================================================

set -euo pipefail

# Очистка экрана
if [ -t 1 ] && command -v clear >/dev/null 2>&1; then
    clear
fi

# Директории
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PARENT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
LIB_DIR="$SCRIPT_DIR/lib"
COPY_DIR="$SCRIPT_DIR/project"

# Проверяем библиотеку логирования до подключения
[ -r "$LIB_DIR/log.sh" ] || { echo "Не найден $LIB_DIR/log.sh" >&2; exit 1; }

# Подключаем библиотеку log.sh
source "$LIB_DIR/log.sh"

# Проверка количества аргументов
if (( $# != 1 )); then
    err "Использование: $0 <имя_проекта>"
    exit 1
fi

# Первый аргумент — название проекта
PROJ_NAME="${1:-}"
PROJ_NAME="${PROJ_NAME// /_}"        # Замена пробелов в названии на '_'

# Валидация имени
[[ -n "$PROJ_NAME" ]] || { err "Нет названия проекта"; exit 1; }
[[ "$PROJ_NAME" =~ ^[A-Za-z0-9_.-]+$ ]] || { err "Недопустимое имя '$PROJ_NAME': разрешены только латиница, цифры, '_', '.', '-'"; exit 1; }
[[ "$PROJ_NAME" =~ [A-Za-z0-9] ]] || { err "Недопустимое имя '$PROJ_NAME': должно содержать хотя бы одну букву или цифру"; exit 1; }

# Проверка наличия файлов main.c и Makefile
MAIN_C="$COPY_DIR/main.c"
MAKEFILE="$COPY_DIR/Makefile"

[ -r "$MAIN_C" ]   || { err "Не найден файл $MAIN_C"; exit 1; }
[ -r "$MAKEFILE" ] || { err "Не найден файл $MAKEFILE"; exit 1; }

CREATED_PROJECT="$PARENT_DIR/$PROJ_NAME"

# Проверка директории
[[ -e "$CREATED_PROJECT" ]] && { err "Директория или файл '$CREATED_PROJECT' уже существует"; exit 1; }

mkdir "$CREATED_PROJECT"
cp -a "$COPY_DIR/." "$CREATED_PROJECT/"

log "Проект $PROJ_NAME создан."