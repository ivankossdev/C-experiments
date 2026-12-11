#!/usr/bin/env python3
"""Собирает docs/demo.gif из реального вывода build/bin/draw.

Запускает часы в псевдотерминале 100x26, снимает несколько секунд,
разбирает кадры (программа позиционирует каждую строку через
ESC[<row>;<col>H) и рендерит их моноширинным шрифтом.

Зависимости: Pillow (python3 -m pip install pillow) и любой
моноширинный TTF (по умолчанию DejaVu Sans Mono из пакета fonts-dejavu).

Запуск из корня проекта:
    python3 tools/make_demo.py
"""

import fcntl
import os
import pathlib
import pty
import re
import select
import struct
import subprocess
import sys
import termios
import time

from PIL import Image, ImageDraw, ImageFont

ROOT = pathlib.Path(__file__).resolve().parent.parent
BINARY = ROOT / "build" / "bin" / "draw"
OUT = ROOT / "docs" / "demo.gif"

TERM_ROWS = 26
TERM_COLS = 100
CAPTURE_SECONDS = 5.0
FRAMES = 4
FONT_CANDIDATES = [
    "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
    "/usr/share/fonts/truetype/noto/NotoSansMono-Regular.ttf",
    "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf",
]

CUP = re.compile(rb"\x1b\[(\d+);(\d+)H")
ESC = re.compile(rb"\x1b\[[0-9;?]*[A-Za-z]")

BG = (13, 17, 23)
BORDER = (88, 166, 255)
TEXT = (201, 209, 217)


def capture():
    """Снимает вывод draw в pty 100x26 и возвращает сырые байты."""
    master, slave = pty.openpty()
    fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", TERM_ROWS, TERM_COLS, 0, 0))
    proc = subprocess.Popen([str(BINARY)], stdin=slave, stdout=slave, stderr=slave, close_fds=True)
    os.close(slave)

    data = b""
    deadline = time.monotonic() + CAPTURE_SECONDS
    while time.monotonic() < deadline:
        ready, _, _ = select.select([master], [], [], 0.1)
        if not ready:
            continue
        try:
            chunk = os.read(master, 65536)
        except OSError:
            break
        if not chunk:
            break
        data += chunk

    proc.send_signal(15)  # SIGTERM: обработчик вернёт терминал
    proc.wait(timeout=2)
    os.close(master)
    return data


def parse_frame(part):
    """Разбирает один кадр: ESC[<row>;<col>H + строка текста."""
    grid = [[" "] * TERM_COLS for _ in range(TERM_ROWS)]
    row, col = 1, 1
    pos = 0
    matches = list(CUP.finditer(part))

    def put(text):
        text = ESC.sub(b"", text).decode("utf-8", "replace")
        for k, ch in enumerate(text):
            x = col - 1 + k
            if 0 < row <= TERM_ROWS and 0 <= x < TERM_COLS:
                grid[row - 1][x] = ch

    for m in matches:
        put(part[pos : m.start()])
        row, col = int(m.group(1)), int(m.group(2))
        pos = m.end()
    put(part[pos:])
    return ["".join(line) for line in grid]


def frames_from(data):
    parts = re.split(rb"\x1b\[1;1H", data)
    frames = []
    for part in parts[1:]:
        if len(CUP.findall(part)) < TERM_ROWS - 1:
            continue  # обрезанный кадр на конце записи
        grid = parse_frame(part)
        if frames and grid == frames[-1]:
            continue  # повторная перерисовка того же кадра (например, после SIGWINCH)
        frames.append(grid)
        if len(frames) == FRAMES:
            break
    return frames


def render(frames):
    font_path = next((p for p in FONT_CANDIDATES if os.path.exists(p)), None)
    if font_path is None:
        sys.exit("не найден моноширинный TTF (поставьте fonts-dejavu)")

    font = ImageFont.truetype(font_path, 16)
    ascent, descent = font.getmetrics()
    cell_w = max(1, round(font.getlength("M")))
    cell_h = ascent + descent

    images = []
    for grid in frames:
        img = Image.new("RGB", (TERM_COLS * cell_w, TERM_ROWS * cell_h), BG)
        draw = ImageDraw.Draw(img)
        for y, line in enumerate(grid):
            for x, ch in enumerate(line):
                if ch == " ":
                    continue
                color = BORDER if ch == "#" else TEXT
                draw.text((x * cell_w, y * cell_h), ch, font=font, fill=color)
        images.append(img)
    return images


def main():
    if not BINARY.exists():
        sys.exit(f"нет {BINARY} — сначала выполните make")

    data = capture()
    frames = frames_from(data)
    if not frames:
        sys.exit("не удалось разобрать ни одного кадра")

    images = render(frames)
    images = [img.convert("P", palette=Image.ADAPTIVE, colors=8) for img in images]

    OUT.parent.mkdir(parents=True, exist_ok=True)
    images[0].save(
        OUT,
        save_all=True,
        append_images=images[1:],
        duration=1000,
        loop=0,
        optimize=True,
    )
    print(f"{OUT} — {len(images)} кадров, {OUT.stat().st_size // 1024} КБ")


if __name__ == "__main__":
    main()
