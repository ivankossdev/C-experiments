#!/bin/bash

# ===================================================================
# Скрипт: create.sh
# Назначение: Создает пустой проект на языке С из папки project
# Автор: ivan.koss
# Дата: 2026-11-16
# Версия: 1.0
# ===================================================================

set -euo pipefail

# Очистка экрана
if [ -t 1 ] && command -v clear >/dev/null 2>&1; then
    clear
fi

# Дериктории 
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PARENT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
LIB_DIR="$SCRIPT_DIR/lib"
COPY_DIR="$SCRIPT_DIR/project"

# Подключаем библиотеку log.sh
source "$LIB_DIR/log.sh"

# Проверка наличия файлов main.c Makefile 
MAIN_C="$COPY_DIR/main.c"
MAKFILE="$COPY_DIR/Makefile"

[ -r "$MAIN_C" ] || { err "Не найден файл $MAIN_C"; exit 1; }
[ -r "$MAKFILE" ] || { err "Не найден файл $MAKFILE"; exit 1; }

PROJ_NAME="${1:-}"                   # Первый аргрумент название проекта 
PROJ_NAME="${PROJ_NAME// /_}"        # Замена пробелао в названии на '_'

[[ -z "$PROJ_NAME" ]] && { err "Нет названия проекта"; exit 1; }


CREATED_PROJECT="$PARENT_DIR/$PROJ_NAME"

# Сделать проверку дериктории если есть предложить другое имя. 
[[ -e "$CREATED_PROJECT" ]] && { err "Дериктория или файл с именем $PROJ_NAME уже существует, введите другое название."; exit 1; }

mkdir -p "$CREATED_PROJECT/" 
cp "$COPY_DIR"/* "$CREATED_PROJECT/"

log "Проект $PROJ_NAME создан. "