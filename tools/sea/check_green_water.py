"""Run from an x64 MSVC prompt. Build each fault separately at low priority."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)
from pathlib import Path
import subprocess

root = Path(__file__).resolve().parents[2]
out = root / 'out/job/green_tests'
out.mkdir(parents=True, exist_ok=True)
ships = root / 'src/x64/clean/own/ships'
test = root / 'src/x64/clean/tests/ships/green_water_test.cpp'
source = (ships / 'green_water.h').read_text()
for name, term, expected in [
    ('clean', '', 0),
    ('wave', 'deck < wave', 2),
    ('calm', 'hs > 1.25f', 4),
    ('cooldown', 'remaining <= 0', 5),
    ('heading', 'heading < -0.15f', 6),
]:
    if term and source.count(term) != 1:
        raise SystemExit('Missing plant site ' + term)
    (out / 'green_water.h').write_text(source.replace(term, 'true') if term else source)
    exe = out / (name + '.exe')
    subprocess.run(['cl', '/nologo', '/std:c++20', '/EHsc', '/I.', '/I' + str(ships),
                    str(test), '/Fe' + str(exe)], cwd=out, check=True, creationflags=0x4000)
    result = subprocess.run([str(exe)], cwd=out, creationflags=0x4000)
    if result.returncode != expected:
        raise SystemExit(f'{name} returned {result.returncode}, expected {expected}')
    print(name, 'caught' if term else 'passed', flush=True)
