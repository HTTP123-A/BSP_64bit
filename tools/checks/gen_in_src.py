"""gen_in_src.py - generated folders must not lie in the source tree (port.py rule: a check lays gen_src / wrap / obj under out/ with port.lay()).
Train 2 (24.12): linux_sim.sh ran `port.py overlay` in src/x64/clean, which left an ignored src/x64/clean/gen_src in the train tree; k2gen.py read it as
our C++, 17 cascade funclets became 'named in C++' and the Windows build STOPped in K2.
  python -B tools/checks/gen_in_src.py [TREE]        TREE default this repository: 'GEN IN SRC OK' or one line per folder + 'GEN IN SRC FAIL' (exit 1)
  python -B tools/checks/gen_in_src.py --plant       a planted src/x64/clean/gen_src in a scratch tree must be caught: 'GEN IN SRC PLANT CAUGHT'
  python -B tools/checks/gen_in_src.py --worktrees   the same for every worktree of this repository (report only, exit 0): what to clean up
Only folders git does not track count (a tracked folder of that name is source). Names: gen_src (port.py overlay)."""
import os, subprocess, sys, tempfile

NAMES = ('gen_src',)
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def found(tree):
    """generated folders under TREE/src that git does not track"""
    hits = []
    for dp, dn, fs in os.walk(os.path.join(tree, 'src')):
        for n in list(dn):
            if n in NAMES:
                p = os.path.join(dp, n); dn.remove(n)
                rel = os.path.relpath(p, tree).replace('\\', '/')
                tracked = subprocess.run(['git', 'ls-files', '--', rel], cwd=tree, capture_output=True, text=True).stdout.strip() if os.path.isdir(os.path.join(tree, '.git')) or os.path.isfile(os.path.join(tree, '.git')) else ''
                if not tracked: hits.append(rel)
    return hits


def main(a):
    if a == ['--plant']:
        with tempfile.TemporaryDirectory() as t:
            os.makedirs(os.path.join(t, 'src', 'x64', 'clean', 'gen_src', 'modules')); open(os.path.join(t, 'src', 'x64', 'clean', 'gen_src', 'modules', 'x.h'), 'w').close()
            os.makedirs(os.path.join(t, 'src', 'x64', 'clean', 'own'))
            h = found(t)
        print('GEN IN SRC PLANT CAUGHT' if h == ['src/x64/clean/gen_src'] else 'GEN IN SRC PLANT MISSED (%s)' % h); return 0 if h == ['src/x64/clean/gen_src'] else 1
    if a == ['--worktrees']:
        out = subprocess.run(['git', 'worktree', 'list', '--porcelain'], cwd=REPO, capture_output=True, text=True).stdout
        for w in [l[9:] for l in out.splitlines() if l.startswith('worktree ')]:
            if os.path.isdir(w):
                for h in found(w): print('%s/%s' % (w, h))
        return 0
    if len(a) > 1 or (a and a[0].startswith('-')): print(__doc__); return 2
    tree = os.path.abspath(a[0]) if a else REPO; h = found(tree)
    for x in h: print('generated folder in the source tree: %s (remove it; lay it under out/ with port.lay())' % x)
    print('GEN IN SRC %s' % ('FAIL: %d folder(s)' % len(h) if h else 'OK')); return 1 if h else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
