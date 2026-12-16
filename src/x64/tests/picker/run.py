# run.py - build tests/picker/picker_test.exe (cl x64, idle priority) and run it on the game folder; then mock.py draws the pictures.
#   python -B tests/picker/run.py [game folder]     (default C:\BSP\BSP_Source\out\game, read only)
import os, sys, subprocess
H = os.path.normpath(os.path.dirname(os.path.abspath(__file__)) + '/../..'); os.chdir(H)
GAME = sys.argv[1] if len(sys.argv) > 1 else r'C:\BSP\BSP_Source\out\game'
OUT = os.path.join(H, 'obj', 'picker'); os.makedirs(OUT, exist_ok=True)
env = dict(l.rstrip('\n').split('=', 1) for l in open('proto/env64.txt', errors='replace') if '=' in l)
cl = next(p + '\\cl.exe' for p in env[next(x for x in env if x.upper() == 'PATH')].split(';') if os.path.exists(p + '\\cl.exe'))
exe = os.path.join(OUT, 'picker_test.exe')
r = subprocess.run([cl, '/nologo', '/O2', '/EHsc', '/std:c++20', '/W3', '/MT', '/Fo' + OUT + '\\', '/Fe' + exe, 'tests/picker/picker_test.cpp', 'imports/picker.cpp'], env=env, capture_output=True, text=True, creationflags=0x40)
if r.returncode: sys.exit(r.stdout[-3000:])
r = subprocess.run([exe, GAME, os.path.join(OUT, 'work')], capture_output=True, text=True, timeout=60)
print(r.stdout.strip()); sys.exit(r.returncode)
