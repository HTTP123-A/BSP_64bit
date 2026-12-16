# test_install.py G6_PACKAGE OLD_PACKAGE GAME_COPY [OTHER_DRIVE_BACKUP_ROOT]   (without the 4th argument: backup next to the game copy; with it: backup on that other drive;
#   use a FRESH scratch (make_scratch.py) for each of the two runs)
# Tests `bspx install --game` on a SCRATCH copy of out\game (never the real one). Port of MOD\tools\maintenance\test_install_pkg.py, same cases,
# run once with the backup folder next to the game copy and once (fresh scratch) with a backup folder on another drive (the real MOD\_backup_game64 is on E: via a junction).
# The game copy keeps the real structure: everything outside bin\ / root exe / user\ / boot.ini is a HARD LINK of out\game (so replaced
# link files must become new files and the real out\game must stay byte-identical: checked by md5 of the real file).
# Cases: 1 failure in the middle -> rolled back, identical (inode, size, links); 2 compare failure -> rolled back; 3 dry-run -> nothing changed;
# 4 g6 -> g6 package: only the files that differ change, everything else keeps its inode, SAVES_UNCHANGED, logs written, MOVED_TO when cross-drive;
# 5 g6 -> old package; 6 old -> g6 package: bin\boot.exe, bsp_guest.exe, bsp_r4.dll gone; 7 a file held open -> STOP, nothing changed.
# Exit 0 = all passed. It sets BSPX_INSTALL_SCRATCH_WHILE_PLAYING=1 (the real game is not asked: the copy is only checked for programs started from it).
import hashlib, os, shutil, subprocess, sys, time

G6, OLD, GAME = sys.argv[1], sys.argv[2], sys.argv[3]
X = sys.argv[4] if len(sys.argv) > 4 else None
HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BSPX = os.path.join(HERE, 'bspx.py')
REAL = os.environ.get('BSPX_REAL_GAME', r'C:\BSP\BSP_Source\out\game')
AN = r'bin\renderer\analysis'
fails = []


def md5(p):
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def snap(root, deep=False):
    """relative path -> (size, nlink, file id [, md5 for bin\\, root files, user\\])"""
    r = {}
    for d, _, fs in os.walk(root):
        for f in fs:
            p = os.path.join(d, f); s = os.stat(p); rel = os.path.relpath(p, root)
            top = rel.split(os.sep)[0]
            r[rel] = (s.st_size, s.st_nlink, s.st_ino) + ((md5(p),) if deep and (os.sep not in rel or top in ('bin', 'user')) and AN not in rel else ())
    return r


def run(args, extra=None, root=None):
    e = dict(os.environ, BSPX_INSTALL_SCRATCH_WHILE_PLAYING='1', **(extra or {}))
    if root:
        e['BSPX_INSTALL_BACKUP_ROOT'] = root
    r = subprocess.run([sys.executable, '-B', BSPX, 'install', '--game', GAME] + args, env=e, capture_output=True, text=True)
    return r.returncode, (r.stdout + r.stderr).strip()


def check(label, ok, text=''):
    print(('PASS ' if ok else 'FAIL ') + label + ('' if ok else '\n   ' + text[-900:]), flush=True)
    if not ok:
        fails.append(label)


side = os.path.normcase(os.path.abspath(GAME)) + '_bspx_side'
real_probe = [os.path.join(REAL, AN, f) for f in os.listdir(os.path.join(REAL, AN)) if os.path.isfile(os.path.join(REAL, AN, f))][:5] if os.path.isdir(os.path.join(REAL, AN)) else []
real_md5 = {p: md5(p) for p in real_probe}
# one run = one backup place (a second place needs a fresh scratch copy: the first run installs the test package)
for where, root in ((('other drive', X),) if X else (('same drive', None),)):
    s0 = snap(GAME, deep=True)
    root = root or os.path.join(side, '_backup_game64')
    # 1 failure in the middle (a replaced analysis file is the 1st change; the fault comes at README/bsp_ultra.ini)
    c, t = run([G6, 'T_g6', 'test'], {'BSPX_INSTALL_FAULT': 'at:bin\\bsp_ultra.ini'}, root)
    check(where + ': 1 failure -> ROLLED BACK, identical', c == 1 and 'ROLLED BACK, nothing changed' in t and snap(GAME, True) == s0, t)
    c, t = run([G6, 'T_g6', 'test'], {'BSPX_INSTALL_FAULT': 'compare'}, root)
    check(where + ': 2 compare failure -> ROLLED BACK, identical', c == 1 and 'ROLLED BACK, nothing changed' in t and snap(GAME, True) == s0, t)
    e = dict(os.environ, BSPX_INSTALL_SCRATCH_WHILE_PLAYING='1', BSPX_INSTALL_BACKUP_ROOT=root)
    r = subprocess.run([sys.executable, '-B', BSPX, '--dry-run', 'install', '--game', GAME, G6, 'T_g6', 'test'], env=e, capture_output=True, text=True)
    check(where + ': 3 dry-run changes nothing', r.returncode == 0 and 'DRY-RUN' in r.stdout and snap(GAME, True) == s0, r.stdout + r.stderr)
    # 4 g6 -> g6
    c, t = run([G6, 'T_g6', 'test'], None, root)
    s4 = snap(GAME, deep=True)
    changed = sorted(f for f in set(s0) | set(s4) if s0.get(f) != s4.get(f))
    bad_inode = [f for f in s0 if f in s4 and s0[f][2] != s4[f][2] and f not in changed]
    equal = all(f in s4 and md5(os.path.join(GAME, f)) == md5(os.path.join(G6, f)) for f in ['Battlestations Pacific x64.exe', 'README.txt'] + [os.path.join('bin', x) for x in os.listdir(os.path.join(G6, 'bin')) if os.path.isfile(os.path.join(G6, 'bin', x)) and x != 'build.txt'])
    link_ok = all(s4[f][1] == s0[f][1] for f in s0 if f not in changed and f in s4)
    real_ok = all(md5(p) == h for p, h in real_md5.items())
    logs = [os.path.join(side, 'install_log.txt'), os.path.join(GAME, '_ultra_tools', 'docs', 'install_log.txt'), os.path.join(side, 'COORDINATOR.md')]
    logs_ok = all(os.path.isfile(l) and 'T_g6' in open(l, encoding='utf-8', errors='replace').read() for l in logs)
    check(where + ': 4 g6 -> g6 (%d files changed; SAVES_UNCHANGED; links kept; real out\\game untouched; logs)' % len(changed),
          c == 0 and 'SAVES_UNCHANGED' in t and 0 < len(changed) <= 12 and not bad_inode and equal and link_ok and real_ok and logs_ok
          and os.path.exists(os.path.join(GAME, 'bin', 'new_file_test.txt')) and open(os.path.join(GAME, 'bin', 'build.txt')).read() == 'T_g6',
          t + ' changed=%s bad_inode=%s equal=%s link_ok=%s real_ok=%s logs_ok=%s' % (changed[:12], bad_inode[:3], equal, link_ok, real_ok, logs_ok))
    if where == 'other drive':
        mt = [os.path.join(root, d, 'MOVED_TO.txt') for d in os.listdir(root) if os.path.isfile(os.path.join(root, d, 'MOVED_TO.txt'))]
        check(where + ': 4b MOVED_TO.txt points at a folder on the game drive with the moved files', bool(mt) and all(os.path.isdir(open(m).read().splitlines()[1]) for m in mt), str(mt))
    # 5 g6 -> old
    c, t = run([OLD, 'T_old', 'test'], None, root)
    check(where + ': 5 g6 -> old layout', c == 0 and os.path.isfile(os.path.join(GAME, 'bin', 'boot.exe')) and 'SAVES_UNCHANGED' in t, t)
    # 6 old -> g6
    c, t = run([G6, 'T_g6b', 'test'], None, root)
    check(where + ': 6 old -> g6 (bin\\boot.exe, bsp_guest.exe moved away)', c == 0 and not os.path.exists(os.path.join(GAME, 'bin', 'boot.exe'))
          and not os.path.exists(os.path.join(GAME, 'bin', 'bsp_guest.exe')) and 'SAVES_UNCHANGED' in t, t)
    # 7 a file held open
    s7 = snap(GAME, deep=True)
    held = os.path.join(GAME, 'README.txt')
    # a package that differs in README.txt (and in build.txt), made BEFORE the helper starts (copying 5800 files can take a minute)
    pk2 = os.path.join(os.path.dirname(os.path.abspath(G6)), 'pkg_held')
    if os.path.exists(pk2):
        shutil.rmtree(pk2)
    os.makedirs(pk2)
    shutil.copy2(os.path.join(G6, 'Battlestations Pacific x64.exe'), pk2)
    shutil.copytree(os.path.join(G6, 'bin'), os.path.join(pk2, 'bin'), ignore=shutil.ignore_patterns('analysis'))
    shutil.copytree(os.path.join(G6, 'bin', 'renderer', 'analysis'), os.path.join(pk2, 'bin', 'renderer', 'analysis'))
    open(os.path.join(pk2, 'README.txt'), 'w').write('different readme ' + where)
    h = subprocess.Popen([sys.executable, '-c', "import time; f = open(r'%s', 'rb'); time.sleep(120)" % held])
    sys.path.insert(0, HERE)
    from bspx import winproc
    t_end = time.time() + 60
    while not winproc.locked(held) and time.time() < t_end:
        time.sleep(0.5)                      # wait until the helper really holds the file
    check(where + ': 7a the helper holds README.txt', winproc.locked(held))
    c, t = run([pk2, 'T_held', 'test'], None, root)
    h.kill(); h.wait()
    check(where + ': 7 file in use -> STOP, nothing changed', c == 1 and 'files in use' in t and snap(GAME, True) == s7, t)
    shutil.rmtree(pk2, ignore_errors=True)
print('ALL PASSED' if not fails else 'FAILED: %s' % fails)
sys.exit(1 if fails else 0)
