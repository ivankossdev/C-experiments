#!/usr/bin/env python3
"""Интеграционные тесты вывода: запускает часы в псевдотерминале.

Проверяет положение и размер рамки, количество и координаты строк текста
для крупного 5×7, компактных режимов и мелкого 3×5, а также отсутствие
прокрутки и подсказку для слишком маленького окна.

Зависимостей, кроме python3 (stdlib), нет.

Запуск из корня проекта:
    python3 tests/run_pty.py [путь-к-бинарнику]
"""

import fcntl
import os
import pathlib
import pty
import re
import select
import signal
import struct
import subprocess
import sys
import termios
import time

ROOT = pathlib.Path(__file__).resolve().parent.parent
DEFAULT_BINARY = ROOT / "build" / "bin" / "draw"

CUP = re.compile(rb"\x1b\[(\d+);(\d+)H")
CSI = re.compile(rb"\x1b\[[0-9;?]*[A-Za-z]")

failures = 0


def fail(message):
    global failures
    print(f"FAIL: {message}")
    failures += 1


def run(binary, rows, cols, seconds=1.0, resize=None):
    """Запускает binary в pty заданного размера; возвращает сырой вывод."""
    master, slave = pty.openpty()
    fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", rows, cols, 0, 0))
    proc = subprocess.Popen(
        [str(binary)], stdin=slave, stdout=slave, stderr=slave, close_fds=True
    )
    os.close(slave)
    os.set_blocking(master, False)

    def drain(duration):
        out = b""
        end = time.monotonic() + duration
        while time.monotonic() < end:
            ready, _, _ = select.select([master], [], [], 0.05)
            if not ready:
                continue
            try:
                chunk = os.read(master, 65536)
            except OSError:
                break
            if not chunk:
                break
            out += chunk
        return out

    data = drain(seconds)
    if resize is not None:
        new_rows, new_cols = resize
        fcntl.ioctl(master, termios.TIOCSWINSZ, struct.pack("HHHH", new_rows, new_cols, 0, 0))
        proc.send_signal(signal.SIGWINCH)
        data += drain(1.0)

    if proc.poll() is None:
        proc.send_signal(signal.SIGTERM)
        data += drain(0.2)
    if proc.poll() is None:
        proc.send_signal(signal.SIGKILL)
    proc.wait()
    os.close(master)
    return data


def emulate(rows, cols, data):
    """Минимальный VT: CUP, очистка экрана и перенос строк."""
    screen = [[" "] * cols for _ in range(rows)]
    y = x = 0
    pending = False
    scrolls = 0
    i = 0

    while i < len(data):
        c = data[i]
        if c == 0x1B:  # ESC
            m = CSI.match(data, i)
            if m:
                seq = m.group(0)
                if seq.endswith(b"H"):
                    params = seq[2:-1]
                    if params:
                        parts = params.split(b";")
                        y = int(parts[0]) - 1
                        x = int(parts[1]) - 1 if len(parts) > 1 else 0
                    else:
                        y = x = 0
                    pending = False
                elif seq.endswith(b"J"):
                    screen = [[" "] * cols for _ in range(rows)]
                    pending = False
                i = m.end()
                continue
            i += 1
            continue

        if c == 0x0D:  # CR
            x = 0
            pending = False
        elif c == 0x0A:  # LF
            if y == rows - 1:
                screen.pop(0)
                screen.append([" "] * cols)
                scrolls += 1
            else:
                y += 1
            x = 0
            pending = False
        else:
            if pending:
                x = 0
                if y == rows - 1:
                    screen.pop(0)
                    screen.append([" "] * cols)
                    scrolls += 1
                else:
                    y += 1
                pending = False
            screen[y][x] = chr(c)
            if x == cols - 1:
                pending = True
            else:
                x += 1
        i += 1

    return screen, scrolls


def frame_bbox(screen):
    xs, ys = [], []
    for yy, line in enumerate(screen):
        for xx, ch in enumerate(line):
            if ch == "#":
                xs.append(xx)
                ys.append(yy)
    if not xs:
        return None
    return min(xs), min(ys), max(xs), max(ys)


def text_bands(screen):
    bands = []
    current = None
    for yy, line in enumerate(screen):
        if "@" in line:
            if current is None:
                current = [yy, yy]
            else:
                current[1] = yy
        elif current is not None:
            bands.append(tuple(current))
            current = None
    if current is not None:
        bands.append(tuple(current))
    return bands


def check_case(binary, rows, cols, want_frame, want_bands):
    data = run(binary, rows, cols)
    screen, scrolls = emulate(rows, cols, data)
    bbox = frame_bbox(screen)
    bands = text_bands(screen)

    name = f"{cols}x{rows}"
    if scrolls:
        fail(f"{name}: прокрутка {scrolls}")
    if bbox != want_frame:
        fail(f"{name}: кадр {bbox}, ожидали {want_frame}")
    if bands != want_bands:
        fail(f"{name}: строки {bands}, ожидали {want_bands}")
    if bbox == want_frame and bands == want_bands and not scrolls:
        print(f"PASS {name}")


def check_message(binary, rows, cols):
    data = run(binary, rows, cols)
    screen, _ = emulate(rows, cols, data)
    text = data.decode("utf-8", "replace")
    name = f"{cols}x{rows}"

    if frame_bbox(screen) is not None:
        fail(f"{name}: нарисован кадр вместо подсказки")
    elif "нужно окно" not in text:
        fail(f"{name}: нет подсказки")
    else:
        print(f"PASS {name} (подсказка)")


def check_resize(binary):
    data = run(binary, 26, 100, seconds=0.5, resize=(25, 60))
    # Берём только хвост после последней очистки экрана: это уже новый размер.
    cut = data.rfind(b"\x1b[2J")
    if cut < 0:
        fail("resize 100x26 -> 60x25: нет очистки после ресайза")
        return
    screen, scrolls = emulate(25, 60, data[cut:])
    bbox = frame_bbox(screen)
    bands = text_bands(screen)

    if scrolls:
        fail(f"resize: прокрутка {scrolls}")
    if bbox != (0, 0, 59, 24):
        fail(f"resize: кадр {bbox}, ожидали (0, 0, 59, 24)")
    if bands != [(4, 10), (13, 19)]:
        fail(f"resize: строки {bands}, ожидали [(4, 10), (13, 19)]")
    if not scrolls and bbox == (0, 0, 59, 24) and bands == [(4, 10), (13, 19)]:
        print("PASS resize 100x26 -> 60x25")


def main():
    binary = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_BINARY
    if not binary.exists():
        sys.exit(f"нет {binary} — сначала выполните make")

    cases = [
        (26, 100, (0, 0, 99, 25), [(1, 7), (9, 15), (17, 23)]),
        (60, 200, (0, 4, 199, 55), [(5, 18), (23, 36), (41, 54)]),
        (24, 80, (0, 0, 79, 23), [(1, 21)]),
        (23, 63, (0, 0, 62, 22), [(1, 21)]),
        (23, 62, (0, 0, 61, 22), [(3, 9), (12, 18)]),
        (25, 60, (0, 0, 59, 24), [(4, 10), (13, 19)]),
        (25, 55, (0, 0, 54, 24), [(9, 15)]),
        (10, 40, (0, 0, 39, 9), [(2, 6)]),
        (7, 35, (0, 0, 34, 6), [(1, 5)]),
        (15, 50, (0, 0, 49, 14), [(5, 9)]),
    ]
    for rows, cols, want_frame, want_bands in cases:
        check_case(binary, rows, cols, want_frame, want_bands)

    check_message(binary, 6, 35)
    check_message(binary, 15, 34)
    check_resize(binary)

    if failures:
        print(f"{failures} FAILURES")
        return 1
    print("all pty tests passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
