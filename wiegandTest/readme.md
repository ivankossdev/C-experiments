# wiegandTest

Проект на C: конвертация кодов карт Wiegand 26-bit
между «полным» 24-символьным представлением (12 байт кадра)
и «компактным» 6-символьным (facility + card number).

Основная цель — потренироваться на чистом C11: работа с битами,
парсинг hex, разделение слоёв (кодек / логика / представление),
модульное тестирование, sanitizer-сборка, инкрементальный Makefile.

## Быстрый старт

```sh
make              # собрать app и test_conv
make test         # прогнать юнит-тесты
make interactive  # интерактивное меню: ручной ввод кода или файл
make run          # запустить демо на cards.txt
make sanitize     # ASAN + UBSAN на тестах
make valgrind     # проверка утечек (нужен valgrind в системе)
make check        # всё сразу: test + sanitize + check-app
make clean        # вычистить obj/, obj_san/ и бинарники
```

## Интерактивный режим

`./app` без аргументов (или `make interactive`) открывает меню:

1. **ручной ввод** — 6 hex-символов (compact) или 24 (full); ввод
   нормализуется, проверяются header/parity, печатается отчёт и compact-код;
2. **загрузка из файла** — путь вводится в ответ на приглашение
   (Enter — `cards.txt` по умолчанию), дальше печатается отчёт по всем картам.

`./app cards.txt` — прежний неинтерактивный режим для скриптов.

```text
.
├── Makefile
├── readme.md
├── .gitignore
├── run.sh
├── cards.txt
├── cards_bad.txt
└── src/
    ├── hex_codec.c   hex_codec.h    — hex ↔ байты (не знает о Wiegand)
    ├── wiegand.c     wiegand.h      — Wiegand 26-bit: header/parity/encode/decode
    ├── card_file.c   card_file.h    — чтение файла, парсинг строк, CardList
    ├── card_report.c card_report.h  — печать отчётов (только app)
    ├── main.c                       — CLI: файл / интерактивное меню
    └── test_conv.c                  — юнит-тесты (без внешних фреймворков)
```
