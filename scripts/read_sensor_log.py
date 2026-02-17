#!/usr/bin/env python3
"""Realtime IHS log dump"""

import argparse
import datetime
import serial
import signal
import sys
import time


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Monitor IHS sensor values over serial")
    parser.add_argument(
        "--port",
        default="/dev/ttyACM0",
        help="Serial port exposed by Arduino Nano R4",
    )
    parser.add_argument(
        "--baud",
        type=int,
        default=57600,
        help="Serial baud rate that matches Arduino sketch",
    )
    parser.add_argument(
        "--lines",
        type=int,
        default=0,
        help="Stop after this many lines (0 = run forever)",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_args()

    keep_running = True

    def stop(_signum, _frame):
        nonlocal keep_running
        keep_running = False

    signal.signal(signal.SIGINT, stop)

    print(f"Opening {args.port} @ {args.baud}bps (Ctrl+C to stop)")
    try:
        ser = serial.Serial(args.port, args.baud, timeout=1)
    except serial.SerialException as exc:
        print(f"Failed to open serial port: {exc}")
        sys.exit(1)

    line_count = 0
    try:
        while keep_running and (args.lines == 0 or line_count < args.lines):
            raw = ser.readline()
            if not raw:
                continue
            line = raw.decode("utf-8", errors="ignore").strip()
            if not line:
                continue
            timestamp = datetime.datetime.now().strftime("%H:%M:%S.%f")[:-3]
            print(f"[{timestamp}] {line}")
            line_count += 1
    finally:
        ser.close()


if __name__ == "__main__":
    main()
