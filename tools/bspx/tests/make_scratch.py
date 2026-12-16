# make_scratch.py SCRATCH_DIR : a full-size scratch copy of out\game for test_install.py, made with hard links (no 24 GB copy).
# SCRATCH_DIR\game = real structure: bin\ (except renderer\analysis), root exe, README, boot.ini, user\, _ultra_tools\ are real copies,
# everything else (models, movies, sound, ...) is a hard link of out\game, as in the real game. SCRATCH_DIR\pkg_g6 = a g6 package made from
# that game with 3 changed files in bin\, 1 changed hard-linked file (renderer\analysis), 1 new file, a changed exe, build name B10.99test.
# SCRATCH_DIR must be on the same drive as out\game (hard links). Nothing in out\game is written.
import os, shutil, sys, time
SRC = os.environ.get('BSPX_REAL_GAME', r'C:\BSP\BSP_Source\out\game'); S = os.path.abspath(sys.argv[1])
D, P = os.path.join(S, 'game'), os.path.join(S, 'pkg_g6')
assert not os.path.exists(D) and not os.path.exists(P), 'scratch exists: move it away first'
REAL = {'bin', 'user', 'boot.ini', 'Battlestations Pacific x64.exe', 'README.txt', '_ultra_tools'}
t = time.time(); n = l = 0
for d, ds, fs in os.walk(SRC):
    rel = os.path.relpath(d, SRC); os.makedirs(os.path.join(D, rel), exist_ok=True)
    for f in fs:
        s = os.path.join(d, f); r = os.path.relpath(s, SRC); dst = os.path.join(D, r)
        if r.split(os.sep)[0] in REAL and not r.startswith(r'bin\renderer\analysis'): shutil.copy2(s, dst); n += 1
        else: os.link(s, dst); l += 1
print('game: copied', n, 'linked', l, round(time.time() - t), 's')
os.makedirs(P)
for f in ('Battlestations Pacific x64.exe', 'README.txt'): shutil.copy2(os.path.join(D, f), os.path.join(P, f))
shutil.copytree(os.path.join(D, 'bin'), os.path.join(P, 'bin'))
with open(os.path.join(P, 'Battlestations Pacific x64.exe'), 'ab') as h: h.write(b'\0' * 16)
mods = [os.path.join(d, f) for d, _, fs in os.walk(os.path.join(P, 'bin')) for f in fs if f.endswith(('.dll', '.ini', '.json')) and 'analysis' not in d][:3]
an = [os.path.join(d, f) for d, _, fs in os.walk(os.path.join(P, 'bin', 'renderer', 'analysis')) for f in fs][:1]
for m in mods + an:
    with open(m, 'ab') as h: h.write(b'\n')
open(os.path.join(P, 'bin', 'new_file_test.txt'), 'w').write('new'); open(os.path.join(P, 'bin', 'build.txt'), 'w').write('B10.99test')
print('package:', P, [os.path.relpath(m, P) for m in mods + an])
