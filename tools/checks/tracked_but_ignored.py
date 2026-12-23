# tracked_but_ignored.py - check (tidy1, 22.12): files that git tracks although .gitignore says they are ignored (build outputs committed by accident).
# Baseline 0 after the 32 were untracked; every new one is a WARN. Bookkeeping: warns, never blocks (see tidy_common.py).
import os, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T

def compute(root):
    return {p: 1 for p in T.git(root, 'ls-files', '-z', '-ci', '--exclude-standard').split('\0') if p}

def selftest():
    root = T.plant_repo({'.gitignore': 'out/\n', 'a.txt': 'x\n'}); bad = []
    try:
        if compute(root): bad.append('clean repo reports a tracked-but-ignored file')
        os.makedirs(os.path.join(root, 'out')); open(os.path.join(root, 'out', 'r.txt'), 'w').write('x')
        T.git(root, 'add', '-f', 'out/r.txt')
        if 'out/r.txt' not in compute(root): bad.append('plant out/r.txt not caught')
    finally: shutil.rmtree(root, ignore_errors=True)
    return bad

if __name__ == '__main__': T.main('tracked_but_ignored', compute, 'tracked files that .gitignore ignores (baseline 0)', selftest)
