"""Bound static SM5 slots, filtered samples and loads independently."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)

import glob
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[2]
source = root / 'src/x64/renderer/src/host_dx11/ocean_v5/ocean_v5_game.hlsl'
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
limits = [(1535, 26, 82), (6200, 50, 412), (1511, 26, 82), (6176, 50, 412)]   # 25.12 wake froth without the star grid: both hashes of a Worley point from one load, no ALU hash (-1200 slots), bent cells (+24 loads); GPU of the sea at 4K msaa 8, A40, 10th percentile: PW02 2.44 -> 2.09 ms, 100 m over the bow foam of Kii 3.18 -> 2.67 ms; 25.12: light on the rain rings (+118 slots, inside the rain branch; GPU of the sea, PW02 4K dry, A40: 2.5 ms, before all of this 2.7); 24.12: lacy foam with bubbles + horizon lift of the reflected ray + flash tied to the lit sky (+67 slots, +4 loads, mostly inside the foam branch); before: B20.8 22/12: J3 shallow tint / shore foam (+96 slots, +4 loads) + V4 rain/lightning (+228, +6, rain_fx.hlsli, inside the rain / flash branches) + J1 vfoam smooth wake read (wake variants +263 slots, +10 samples, +6 loads: B-spline 4 taps + gather4 axes; vfoam did not raise the bound)


def measure(path, wake, alpha):
    with tempfile.TemporaryDirectory() as folder:
        asm = Path(folder) / 'shader.asm'
        subprocess.run([fxc, '/nologo', '/O3', '/T', 'ps_5_0', '/E', 'PS_OceanV5',
                        '/D', f'V5_WAKE={wake}', '/D', f'V5_ATEST={alpha}',
                        '/Fc', asm, path], cwd=folder, check=True,
                       creationflags=subprocess.IDLE_PRIORITY_CLASS)
        listing = asm.read_text(errors='replace')
        slots = int(re.search(r'(\d+) instruction slots', listing)[1])
        def count(op):
            return len(re.findall(r'^\s*(?:' + op + r')\w*\b', listing, re.M))
        return slots, count('sample|gather'), count('ld')


def exceeds(result, bound):
    return any(x > y for x, y in zip(result, bound))


if __name__ == '__main__':
    failed = False
    for i, bound in enumerate(limits):
        w, a = i % 2, 1 - i // 2
        result = measure(source, w, a)
        print(f'wake={w} alpha={a} slots/samples/loads {result} limit {bound}')
        failed |= exceeds(result, bound)
    if '--plant' in sys.argv:
        with tempfile.TemporaryDirectory() as folder:
            planted = Path(folder) / source.name
            code = source.read_text(encoding='utf8')
            planted.write_text(code.replace('OUT.oC0 = oC0;', 'OUT.oC0 = oC0 + T0.SampleLevel(S0, v0.xy, 0);'), encoding='utf8')
            result = measure(planted, 0, 1)
            print('planted extra sample', result)
            failed |= result[1] <= limits[0][1] or not exceeds(result, limits[0])
    sys.exit(int(failed))
