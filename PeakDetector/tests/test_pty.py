#!/usr/bin/env python3
"""Интеграционные тесты приложения в псевдотерминале (только stdlib)."""

import array
import fcntl
import math
import os
import pty
import select
import signal
import struct
import subprocess
import sys
import tempfile
import termios
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
APP = str(ROOT / "bin" / "app")
RATE = 48000
RESTORE = b"\x1b[?25h\x1b[?1049l"
ALT_ON = b"\x1b[?1049h"


class PtyApp:
    def __init__(self, args, cols=80, rows=24, env=None):
        self.master, slave = pty.openpty()
        fcntl.ioctl(slave, termios.TIOCSWINSZ,
                    struct.pack("HHHH", rows, cols, 0, 0))
        self.proc = subprocess.Popen(
            args,
            stdin=slave,
            stdout=slave,
            stderr=slave,
            close_fds=True,
            start_new_session=True,
            env=env,
        )
        os.close(slave)
        self.output = bytearray()

    def _read_once(self, timeout):
        ready, _, _ = select.select([self.master], [], [], timeout)
        if not ready:
            return False
        try:
            data = os.read(self.master, 65536)
        except OSError:
            return False
        if not data:
            return False
        self.output += data
        return True

    def read_until(self, needle, timeout):
        deadline = time.monotonic() + timeout
        while needle not in self.output and time.monotonic() < deadline:
            self._read_once(min(0.05, max(0.0, deadline - time.monotonic())))
            if self.proc.poll() is not None:
                self._drain()
                break
        return needle in self.output

    def _drain(self):
        while self._read_once(0.02):
            pass

    def wait(self, timeout):
        deadline = time.monotonic() + timeout
        try:
            while True:
                code = self.proc.poll()
                if code is not None:
                    self._drain()
                    return code
                if time.monotonic() >= deadline:
                    self.proc.kill()
                    self.proc.wait()
                    self._drain()
                    raise subprocess.TimeoutExpired(self.proc.args, timeout)
                self._read_once(0.02)
        finally:
            os.close(self.master)

    def resize(self, cols, rows):
        fcntl.ioctl(self.master, termios.TIOCSWINSZ,
                    struct.pack("HHHH", rows, cols, 0, 0))
        # В тесте нет управляющего терминала, поэтому SIGWINCH шлём явно.
        os.kill(self.proc.pid, signal.SIGWINCH)

    def signal(self, sig):
        os.kill(self.proc.pid, sig)


def write_tone(path, seconds, amplitude=16384, frequency=440.0):
    count = int(RATE * seconds)
    samples = array.array(
        "h",
        (int(round(amplitude * math.sin(2.0 * math.pi * frequency * i / RATE)))
         for i in range(count)),
    )
    if sys.byteorder != "little":
        samples.byteswap()
    with path.open("wb") as stream:
        samples.tofile(stream)


def make_fake_capture(tmpdir, names):
    """Создаёт поддельные arecord/pw-record, чтобы проверять захват без железа."""
    script_body = (
        "#!" + sys.executable + "\n"
        "import array\n"
        "import math\n"
        "import os\n"
        "import sys\n"
        "import time\n"
        "\n"
        "rate = 48000\n"
        "count = 4800\n"
        # Подделка старого pw-record 1.0.x: -a не поддерживается.
        # Если приложение передаст -a, тест не получит звук и упадёт.
        "if '-a' in sys.argv[1:]:\n"
        "    sys.exit(1)\n"
        "samples = array.array(\n"
        "    'h',\n"
        "    (int(16384 * math.sin(2.0 * math.pi * 440.0 * i / rate))\n"
        "     for i in range(count)),\n"
        ")\n"
        "if sys.byteorder != 'little':\n"
        "    samples.byteswap()\n"
        "data = samples.tobytes()\n"
        "try:\n"
        "    while True:\n"
        "        os.write(1, data)\n"
        "        time.sleep(0.1)\n"
        "except (BrokenPipeError, KeyboardInterrupt):\n"
        "    pass\n"
    )
    for name in names:
        script = Path(tmpdir) / name
        script.write_text(script_body)
        script.chmod(0o755)
    env = os.environ.copy()
    # Только подделки: если приложение выберет не тот backend, тест упадёт.
    env["PATH"] = str(tmpdir)
    return env


def test_raw_file():
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "tone.raw"
        write_tone(path, 0.25)

        app = PtyApp([APP, "--raw", str(path)])
        assert app.read_until(b"PEAK DETECTOR", 3.0)
        code = app.wait(5.0)
        output = bytes(app.output)

    assert code == 0, code
    assert ALT_ON in output
    assert b"\x1b[?25l" in output
    assert b"PEAK DETECTOR" in output
    assert b"RAW  48.0 kHz  mono  S16LE" in output
    assert b"PEAK/HOLD [" in output
    assert b"| = HOLD" in output
    assert b"PEAK HISTORY" in output
    assert b"-6.0 dBFS" in output
    assert output.endswith(RESTORE), output[-80:]


def test_resize_from_small_window():
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "tone.raw"
        write_tone(path, 0.5)

        app = PtyApp([APP, "--raw", str(path)], cols=40, rows=10)
        assert app.read_until(b"window too small", 3.0)
        assert app.proc.poll() is None
        app.resize(80, 24)
        assert app.read_until(b"PEAK DETECTOR", 3.0)
        code = app.wait(5.0)
        output = bytes(app.output)

    assert code == 0, code
    assert b"window too small" in output
    assert b"PEAK DETECTOR" in output
    assert output.endswith(RESTORE), output[-80:]


def test_sigint_restores_terminal():
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "tone.raw"
        write_tone(path, 3.0)

        app = PtyApp([APP, "--raw", str(path)])
        assert app.read_until(b"PEAK DETECTOR", 3.0)
        app.signal(signal.SIGINT)
        code = app.wait(3.0)
        output = bytes(app.output)

    assert code == 0, code
    assert output.endswith(RESTORE), output[-80:]


def test_suspend_and_resume():
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "tone.raw"
        write_tone(path, 3.0)

        app = PtyApp([APP, "--raw", str(path)])
        try:
            assert app.read_until(b"PEAK DETECTOR", 3.0)
            app.signal(signal.SIGTSTP)
            deadline = time.monotonic() + 2.0
            while RESTORE not in app.output and time.monotonic() < deadline:
                app._read_once(0.05)
            assert RESTORE in app.output

            # Дожидаемся именно остановки процесса, а не только выхода из
            # альтернативного экрана.
            deadline = time.monotonic() + 2.0
            state = ""
            while time.monotonic() < deadline:
                try:
                    state = Path(f"/proc/{app.proc.pid}/stat").read_text().split()[2]
                except (OSError, IndexError):
                    state = ""
                if state == "T":
                    break
                time.sleep(0.02)
            assert state == "T", state

            enters_before = app.output.count(ALT_ON)
            app.signal(signal.SIGCONT)
            deadline = time.monotonic() + 2.0
            while app.output.count(ALT_ON) <= enters_before and \
                    time.monotonic() < deadline:
                app._read_once(0.05)
            assert app.output.count(ALT_ON) > enters_before

            app.signal(signal.SIGINT)
            code = app.wait(3.0)
            output = bytes(app.output)
        finally:
            if app.proc.poll() is None:
                app.proc.kill()
                app.proc.wait()
            try:
                os.close(app.master)
            except OSError:
                pass

    assert code == 0, code
    assert output.endswith(RESTORE), output[-80:]


def test_source_zero_with_fake_arecord():
    with tempfile.TemporaryDirectory() as tmp:
        env = make_fake_capture(tmp, ("arecord",))
        app = PtyApp([APP, "--source", "0"], env=env)
        try:
            assert app.read_until(b"PEAK DETECTOR", 3.0), bytes(app.output[-500:])
            assert b"default  48.0 kHz  mono  S16LE" in app.output
            app.signal(signal.SIGINT)
            code = app.wait(3.0)
            output = bytes(app.output)
        finally:
            if app.proc.poll() is None:
                app.proc.kill()
                app.proc.wait()
            try:
                os.close(app.master)
            except OSError:
                pass

    assert code == 0, code
    assert output.endswith(RESTORE), output[-80:]


def test_start_menu_with_fake_arecord():
    if not Path("/proc/asound/cards").is_file() or \
            not Path("/proc/asound/pcm").is_file():
        return

    with tempfile.TemporaryDirectory() as tmp:
        env = make_fake_capture(tmp, ("arecord",))
        app = PtyApp([APP], env=env)
        try:
            assert app.read_until("Выберите источник".encode(), 3.0)
            os.write(app.master, b"abc\n")
            assert app.read_until("Неверный номер".encode(), 2.0)
            os.write(app.master, b"0\n")
            assert app.read_until(b"PEAK DETECTOR", 3.0), bytes(app.output[-800:])
            assert b"default  48.0 kHz  mono  S16LE" in app.output
            app.signal(signal.SIGINT)
            code = app.wait(3.0)
            output = bytes(app.output)
        finally:
            if app.proc.poll() is None:
                app.proc.kill()
                app.proc.wait()
            try:
                os.close(app.master)
            except OSError:
                pass

    assert code == 0, code
    assert output.endswith(RESTORE), output[-80:]


def test_system_source_with_fake_pw_record():
    with tempfile.TemporaryDirectory() as tmp:
        env = make_fake_capture(tmp, ("pw-record",))
        app = PtyApp([APP, "--source", "system"], env=env)
        try:
            assert app.read_until(b"PEAK DETECTOR", 3.0), bytes(app.output[-500:])
            assert b"SYSTEM  48.0 kHz  mono  S16LE" in app.output
            app.signal(signal.SIGINT)
            code = app.wait(3.0)
            output = bytes(app.output)
        finally:
            if app.proc.poll() is None:
                app.proc.kill()
                app.proc.wait()
            try:
                os.close(app.master)
            except OSError:
                pass

    assert code == 0, code
    assert output.endswith(RESTORE), output[-80:]


def test_system_source_from_menu():
    if not Path("/proc/asound/cards").is_file() or \
            not Path("/proc/asound/pcm").is_file():
        return

    with tempfile.TemporaryDirectory() as tmp:
        env = make_fake_capture(tmp, ("pw-record",))
        app = PtyApp([APP], env=env)
        try:
            assert app.read_until("Выберите источник".encode(), 3.0)
            os.write(app.master, b"s\n")
            assert app.read_until(b"PEAK DETECTOR", 3.0), bytes(app.output[-800:])
            assert b"SYSTEM  48.0 kHz  mono  S16LE" in app.output
            app.signal(signal.SIGINT)
            code = app.wait(3.0)
            output = bytes(app.output)
        finally:
            if app.proc.poll() is None:
                app.proc.kill()
                app.proc.wait()
            try:
                os.close(app.master)
            except OSError:
                pass

    assert code == 0, code
    assert output.endswith(RESTORE), output[-80:]


def test_list_command():
    if not Path("/proc/asound/cards").is_file() or \
            not Path("/proc/asound/pcm").is_file():
        return

    result = subprocess.run(
        [APP, "--list"], capture_output=True, timeout=5, check=False)
    assert result.returncode == 0, result.stderr
    assert b"default" in result.stdout
    assert b"PipeWire monitor" in result.stdout


def test_cli_without_tty():
    help_result = subprocess.run(
        [APP, "--help"], capture_output=True, timeout=5, check=False)
    assert help_result.returncode == 0
    assert "Использование".encode() in help_result.stdout

    bad_result = subprocess.run(
        [APP, "--rate", "0"], capture_output=True, timeout=5, check=False)
    assert bad_result.returncode == 2
    assert bad_result.stderr

    bad_source = subprocess.run(
        [APP, "--source", "abc"], capture_output=True, timeout=5, check=False)
    assert bad_source.returncode == 2
    assert bad_source.stderr

    source_and_device = subprocess.run(
        [APP, "--source", "0", "--device", "default"],
        capture_output=True, timeout=5, check=False)
    assert source_and_device.returncode == 2

    source_and_raw = subprocess.run(
        [APP, "--source", "0", "--raw", "/tmp/nonexistent.raw"],
        capture_output=True, timeout=5, check=False)
    assert source_and_raw.returncode == 2

    list_and_source = subprocess.run(
        [APP, "--list", "--source", "0"],
        capture_output=True, timeout=5, check=False)
    assert list_and_source.returncode == 2

    no_tty = subprocess.run(
        [APP], capture_output=True, timeout=5, check=False)
    assert no_tty.returncode == 1
    assert b"tty" in no_tty.stderr


def main():
    tests = [
        test_raw_file,
        test_resize_from_small_window,
        test_sigint_restores_terminal,
        test_suspend_and_resume,
        test_source_zero_with_fake_arecord,
        test_start_menu_with_fake_arecord,
        test_system_source_with_fake_pw_record,
        test_system_source_from_menu,
        test_list_command,
        test_cli_without_tty,
    ]
    for test in tests:
        test()
        print(f"ok  {test.__name__}")
    print(f"OK: {len(tests)} PTY-тестов пройдено")


if __name__ == "__main__":
    main()
