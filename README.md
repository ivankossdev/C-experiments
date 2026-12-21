# C-experiments

Монорепозиторий с учебными и экспериментальными проектами на C: терминальные
анимации, консольная псевдографика, разбор битовых кодов и небольшие утилиты.
Каждый проект самостоятелен — у него свой `Makefile`, а у части есть отдельный
README.

## Проекты

| Каталог | Описание |
|---|---|
| [`led_ticker/`](led_ticker/) | Терминальный LED-тикер 32×8: бегущая строка, шрифт 5×7 (латиница, кириллица, «Ё»/«ё»), UTF-8-декодер, восстановление терминала по сигналам; юнит-, PTY-тесты и санитайзеры. |
| [`ConsoleDisplay/showtime/`](ConsoleDisplay/showtime/) | Консольные часы ASCII-глифами 5×7/3×5: подстройка под окно, компактные режимы, зум 2×, `SIGWINCH`, альтернативный экран; Linux. |
| [`PeakDetector/`](PeakDetector/) | Консольный пиковый детектор звука: выбор ALSA-источника или системного звука PipeWire (меню/`--source`), захват через `arecord`/`pw-record` или raw-файл, объединённая ASCII-шкала `PEAK/HOLD`, история, `CLIP`, `SIGWINCH` и `Ctrl+Z`; юнит- и PTY-тесты. |
| [`ConsoleDisplay/fontgen/`](ConsoleDisplay/fontgen/) | Генератор C-деклараций глифов 5×7 из текстового шаблона (7 строк × 5 символов, `-`/`*`). |
| [`ConsoleDisplay/display/`](ConsoleDisplay/display/) | Ранняя версия консольной анимации в рамке 100×29: «печатная машинка» и волны заливки. |
| [`ansirgb/`](ansirgb/) | Анимация «огня» в ANSI truecolor 80×25, 30 FPS, палитра 256 цветов. |
| [`Array/`](Array/) | ASCII-анимация 100×29: заливка символами и построчное стирание (3 цикла). |
| [`gen_image/`](gen_image/) | Генератор BMP-файла 640×480 с однотонной заливкой, без внешних библиотек. |
| [`shiftIntExample/`](shiftIntExample/) | Демонстрация побитового разбора числа: байты, количество сегментов, сдвиг массива сегментов. |
| [`wiegandTest/`](wiegandTest/) | Конвертация кодов карт Wiegand 26-bit между полным 24-символьным и компактным 6-символьным представлением; файловый режим и интерактивное меню. |
| [`OldLogic/`](OldLogic/) | Архив ранней логики Wiegand и CRC32, перенесённой из `wiegandTest`; отдельного `Makefile` нет. |
| [`CreateProject/`](CreateProject/) | Скрипт создания каркаса нового C-проекта (шаблон `main.c`, `Makefile`, библиотека логирования). |

Подробности по каждому проекту — в его README или комментариях в исходниках.

## Сборка и запуск

Большинство проектов собираются через `make` внутри своего каталога:

```sh
cd led_ticker && make && ./app "Hello led!" 30
cd ConsoleDisplay/showtime && make run
cd PeakDetector && make && make run      # микрофон, линейный вход или системный звук
cd ConsoleDisplay/fontgen && make && ./build/bin/fontgen <файл> <символ>
cd ConsoleDisplay/display && make run
cd ansirgb && ./run.sh
cd Array && make run
cd gen_image && ./run.sh
cd shiftIntExample && ./run.sh
cd wiegandTest && make && make run      # или make interactive
cd CreateProject && ./create.sh <имя>   # создаёт проект рядом, в корне репозитория
```

`OldLogic` собирается вручную:

```sh
cd OldLogic && gcc -std=c11 -Wall -Wextra -Wpedantic test_crc32.c crc32.c -o test_crc32 && ./test_crc32
```

Сборочные артефакты (`obj/`, `build/`, бинарники) в репозиторий не входят и
перечислены в `.gitignore`.

## Тесты и CI

- `led_ticker`: `make test`, `make test-pty`, `make test-sanitize` (ASan/UBSan
  для юнит- и PTY-тестов).
- `ConsoleDisplay/showtime`: `make test`, `make test-pty`, `make ci`.
- `PeakDetector`: `make test`, `make test-pty`, `make test-sanitize`
  (ASan/UBSan для юнит- и PTY-тестов).
- `wiegandTest`: `make test`, `make sanitize`, `make check`.
- GitHub Actions (`.github/workflows/`):
  - `led_ticker.yml` — изменения в `led_ticker/**`: сборка, юнит- и PTY-тесты,
    ASan/UBSan;
  - `showtime.yml` — изменения в `ConsoleDisplay/showtime/**`: сборка на gcc и
    clang с `-Werror`, проверка формата, юнит- и PTY-тесты, ASan/UBSan.
  Остальные проекты CI не покрывают.

## Требования

- Linux/POSIX с ANSI-терминалом; для сборки — `gcc`/`clang` и `make`;
- `arecord` (пакет `alsa-utils`), микрофон и `/proc/asound` — для живого режима
  и выбора источника в `PeakDetector`;
- `pw-record` (PipeWire) — для системного звука в `PeakDetector`;
- Python 3 — для PTY-тестов `led_ticker`, `showtime` и `PeakDetector`;
- `clang-format` — для `make check-format`/`make format` в `showtime`
  (в CI устанавливается дополнительно).

## Лицензия

Проект распространяется под лицензией MIT — см. [LICENSE](LICENSE).
