"""
Parse LoRa receiver Serial Monitor logs into a CSV file.

Author: HAMAILI Ahmed-Imad

The receiver prints lines such as:
[RX] payload="node=LO53-A;seq=4;time_ms=8012;label=LO53 Practice" bytes=52 rssi=-47 dBm

This utility extracts the sequence number, sender timestamp and RSSI so the
experiment can be reviewed later in a spreadsheet or plotted with Python.
"""

from __future__ import annotations

import argparse
import csv
import re
from pathlib import Path

RX_PATTERN = re.compile(
    r'\[RX\]\s+payload="(?P<payload>[^"]+)"\s+bytes=(?P<bytes>\d+)\s+rssi=(?P<rssi>-?\d+)\s+dBm'
)

FIELD_PATTERN = re.compile(r'(?P<key>[a-zA-Z_]+)=(?P<value>[^;]+)')


def parse_payload(payload: str) -> dict[str, str]:
    """Convert a semicolon-separated LoRa payload into a dictionary."""
    return {match.group("key"): match.group("value") for match in FIELD_PATTERN.finditer(payload)}


def parse_log(input_path: Path) -> list[dict[str, str]]:
    """Read a Serial Monitor log and return normalized receiver records."""
    rows: list[dict[str, str]] = []

    for raw_line in input_path.read_text(encoding="utf-8", errors="ignore").splitlines():
        match = RX_PATTERN.search(raw_line.strip())
        if not match:
            continue

        payload_fields = parse_payload(match.group("payload"))
        rows.append(
            {
                "node": payload_fields.get("node", ""),
                "seq": payload_fields.get("seq", ""),
                "sender_time_ms": payload_fields.get("time_ms", ""),
                "label": payload_fields.get("label", ""),
                "bytes": match.group("bytes"),
                "rssi_dbm": match.group("rssi"),
            }
        )

    return rows


def write_csv(rows: list[dict[str, str]], output_path: Path) -> None:
    """Write parsed receiver records to CSV."""
    output_path.parent.mkdir(parents=True, exist_ok=True)
    fieldnames = ["node", "seq", "sender_time_ms", "label", "bytes", "rssi_dbm"]

    with output_path.open("w", encoding="utf-8", newline="") as csv_file:
        writer = csv.DictWriter(csv_file, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def main() -> None:
    parser = argparse.ArgumentParser(description="Parse LoRa receiver Serial Monitor logs.")
    parser.add_argument("input", type=Path, help="Input text log copied from the Arduino Serial Monitor.")
    parser.add_argument("output", type=Path, help="Output CSV file.")
    args = parser.parse_args()

    rows = parse_log(args.input)
    write_csv(rows, args.output)
    print(f"Parsed {len(rows)} received packets into {args.output}")


if __name__ == "__main__":
    main()
