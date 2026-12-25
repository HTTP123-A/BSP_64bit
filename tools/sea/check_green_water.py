"""check_green_water.py - the rule of own/ships/green_water.h (src/x64/clean/tests/ships/green_water_test.cpp) and its planted faults.
Windows: from an x64 MSVC prompt (cl). Linux: g++ (or $CXX). Every plant is built on its own at low priority and must end with its own number."""
import os
from pathlib import Path
import subprocess

root = Path(__file__).resolve().parents[2]
out = root / 'out/job/green_tests'
out.mkdir(parents=True, exist_ok=True)
ships = root / 'src/x64/clean/own/ships'
test = root / 'src/x64/clean/tests/ships/green_water_test.cpp'
source = (ships / 'green_water.h').read_text()
isWindows = os.name == 'nt'
low = {'creationflags': 0x4000} if isWindows else {'preexec_fn': lambda: os.nice(10)}
if isWindows:
    import ctypes
    ctypes.windll.kernel32.SetErrorMode(3)
for name, term, planted, expected in [
    ('clean', '', '', 0),
    ('the deck is no edge', 'lastOver > 0 &&', 'lastOver > -9 &&', 2),
    ('starts again while it is over', 'before <= 0', 'true', 3),
    ('green water in a calm sea', 'hs > rule.leastHs', 'true', 4),
    ('green water at rest', 'speed > rule.leastSpeed', 'true', 5),
    ('green water in a following sea', 'headingCos < rule.mostHeadingCos', 'true', 6),
    ('no gap', 'gap >= rule.leastGap', 'true', 7),
    ('always as hard', '(lastOver - before) / dt / rule.hardest', '1.0f', 8),
    ('no wave of its own', '0.18f * full * v * v', '0.0f * full * v * v', 10),
]:
    if term and source.count(term) != 1:
        raise SystemExit('Missing plant site ' + term)
    (out / 'green_water.h').write_text(source.replace(term, planted) if term else source)
    exe = out / ('green_water_test' + ('.exe' if isWindows else ''))
    subprocess.run(['cl', '/nologo', '/std:c++20', '/EHsc', '/I.', '/I' + str(ships), str(test), '/Fe' + str(exe)] if isWindows else
                   [os.environ.get('CXX', 'g++'), '-std=c++20', '-O1', '-I' + str(out), '-I' + str(ships), str(test), '-o', str(exe)], cwd=out, check=True, **low)
    result = subprocess.run([str(exe)], cwd=out, **low)
    if result.returncode != expected:
        raise SystemExit(f'{name}: returned {result.returncode}, expected {expected}')
    print(name + ':', 'caught' if term else 'passed', flush=True)
