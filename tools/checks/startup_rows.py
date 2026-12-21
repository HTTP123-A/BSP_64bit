"""Count enabled rows displaced during one boot, using guest64.log."""
import sys

if sys.platform == "win32":
    import ctypes
    ctypes.windll.kernel32.SetErrorMode(3)

import re
from pathlib import Path


def report(lines):
    refused = {}
    twice = {}
    summary = None
    for line in lines:
        match = re.search(r"set_fn ([\dA-F]{8}) by (.*?) refused: belongs to (.*)", line)
        if match:
            va, row, owner = match.groups()
            if va in refused:
                raise ValueError(f"Repeated refusal at {va}. Supply one boot log.")
            refused[va] = (row, owner)
        match = re.search(r"clean C\+\+ twice: ([\dA-F]{8}) used (.*)", line)
        if match:
            va, rows = match.groups()
            if va in twice:
                raise ValueError(f"Repeated address {va}. Supply one boot log.")
            twice[va] = rows.split(" | not used ")
        match = re.search(r"(\d+) addresses with more than one row on, (\d+) of them with two own rows on", line)
        if match:
            if summary is not None:
                raise ValueError("Supply one boot log.")
            summary = tuple(map(int, match.groups()))
    own = {va for va, rows in twice.items() if sum(r.endswith(" (own)") for r in rows) > 1}
    if summary != (len(twice), len(own)):
        raise ValueError(f"Missing or inconsistent duplicate records for summary {summary}")
    for va in sorted(twice.keys() | refused.keys()):
        rows = twice.get(va, [])
        if va in refused:
            row, winner = refused[va]
            if not rows:
                rows = [row]
        else:
            winner, *rows = rows
        print(va, "two-own" if va in own else "other", "installed", winner, "| displaced", " | ".join(rows))
    lost = sum(len(rows) - 1 for rows in twice.values())
    print(f"{len(twice)} duplicate addresses, {len(own)} with multiple own rows")
    print(f"{lost} duplicate losers + {len(refused)} refusals = {lost + len(refused)} displaced rows")


if __name__ == "__main__":
    with Path(sys.argv[1]).open(encoding="utf-8", errors="replace") as log:
        report(log)
