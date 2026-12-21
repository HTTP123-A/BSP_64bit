"""Check that Lua damage operations reject objects without damage slots."""
import ctypes
import os

if os.name == "nt":
    ctypes.windll.kernel32.SetErrorMode(3)

from pathlib import Path
import re


def check(source):
    bodies = dict(re.findall(r"(?:void|Unit\*) (\w+)\(Call& call\) \{(.*?)\n\}", source, re.S))
    if "return unit && unit->is(Kind::Damageable) ? unit : nullptr;" not in bodies.get("damageable", ""):
        raise ValueError("Missing damage kind check")
    for operation in ("addDamage", "setDamageLook", "setFailure", "hasFailure", "clearFailure", "setControlFactor"):
        callers = [body for body in bodies.values() if re.search(r"\b" + operation + r"\(", body)]
        if not callers or any("unit = damageable(call)" not in body or "call.object" in body for body in callers):
            raise ValueError(f"{operation} needs a damageable object")


if __name__ == "__main__":
    path = Path(__file__).resolve().parents[2] / "src/x64/clean/own/script/units.cpp"
    source = path.read_text(encoding="utf-8")
    check(source)
    try:
        check(source.replace("damageable(call)) addDamage", "call.object(0)) addDamage"))
    except ValueError:
        print("Damage checks passed and the unguarded call was caught.")
    else:
        raise SystemExit("Missed the unguarded call")
