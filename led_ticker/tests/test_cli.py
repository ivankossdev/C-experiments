#!/usr/bin/env python3
import os
import pty
import select
import signal
import subprocess
import time
from pathlib import Path

APP = Path(__file__).resolve().parent.parent / "app"


def check(condition, message):
    if not condition:
        raise AssertionError(message)


def run_plain(args):
    return subprocess.run(
        [str(APP), *args],
        capture_output=True,
        text=True,
        encoding="utf-8",
        timeout=5,
    )


def run_pty(args, timeout=5.0, signal_to_send=None, wait_for=None):
    master, slave = pty.openpty()
    proc = subprocess.Popen(
        [str(APP), *args],
        stdin=slave,
        stdout=slave,
        stderr=slave,
        close_fds=True,
    )
    os.close(slave)

    output = bytearray()
    sent = False
    deadline = time.monotonic() + timeout

    try:
        while True:
            if signal_to_send is not None and not sent:
                if wait_for is None or wait_for in output:
                    proc.send_signal(signal_to_send)
                    sent = True

            remaining = deadline - time.monotonic()
            if remaining <= 0:
                proc.kill()
                raise AssertionError(f"timeout; output={bytes(output)!r}")

            ready, _, _ = select.select([master], [], [], 0.05)
            if ready:
                try:
                    chunk = os.read(master, 4096)
                except OSError:
                    break
                if not chunk:
                    break
                output.extend(chunk)

            if proc.poll() is not None:
                while select.select([master], [], [], 0.05)[0]:
                    try:
                        chunk = os.read(master, 4096)
                    except OSError:
                        break
                    if not chunk:
                        break
                    output.extend(chunk)
                break
    finally:
        os.close(master)
        try:
            proc.wait(timeout=2.0)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()

    return proc.returncode, bytes(output)


def main():
    result = run_plain(["--help"])
    check(result.returncode == 0, f"--help exit {result.returncode}")
    check("Использование" in result.stdout, f"--help output: {result.stdout!r}")

    result = run_plain(["Hi", "0"])
    check(result.returncode == 2, f"bad delay exit {result.returncode}")
    check("Использование" in result.stderr, f"bad delay stderr: {result.stderr!r}")

    result = run_plain(["Hi", "1"])
    check(result.returncode == 1, f"non-tty exit {result.returncode}")
    check("терминал" in result.stderr, f"non-tty stderr: {result.stderr!r}")

    code, output = run_pty(["Hi", "1"])
    check(code == 0, f"pty run exit {code}, output={output[:200]!r}")
    check(b"\x1b[?25l" in output, "hide cursor sequence missing")
    check(b"\x1b[?25h" in output, "show cursor sequence missing on normal exit")

    code, output = run_pty(
        ["Hello", "1000"],
        signal_to_send=signal.SIGINT,
        wait_for=b"\x1b[?25l",
    )
    check(code == 128 + signal.SIGINT, f"SIGINT exit {code}, output={output[:200]!r}")
    check(b"\x1b[?25h" in output, "show cursor sequence missing after SIGINT")
    check(b"\x1b[?25h\x1b[2J" in output, "screen clear missing after SIGINT")

    print("All CLI tests passed")


if __name__ == "__main__":
    main()
