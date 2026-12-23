# dup_files.py - check (tidy1, 22.12): tracked files of the same bytes under two paths (size > 2 KB), outside _retired and vendor.
# Key = the sorted paths of one group, value = number of copies. A new group is a WARN (it would have caught miniaudio.h x3 and k3/batch1*.tsv).
# Bookkeeping: warns, never blocks (see tidy_common.py).
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T
MIN = 2048

def compute(root):
    groups = {}
    for ln in T.git(root, 'ls-files', '-s', '-z').split('\0'):
        if not ln: continue
        meta, _, p = ln.partition('\t')
        if meta.split()[0] == '160000': continue   # submodule
        if '_retired' in p or p.startswith('vendor/'): continue
        try: sz = os.path.getsize(os.path.join(root, p))
        except OSError: continue
        if sz > MIN: groups.setdefault(meta.split()[1], []).append(p)
    return {'|'.join(sorted(v)): len(v) for v in groups.values() if len(v) > 1}

def selftest():
    big = 'line of text\n' * 400
    return T.selftest(compute, {'a/x.txt': big, 'b/y.txt': big + 'different\n', 'c/small.txt': 'same\n', 'd/small.txt': 'same\n'},
                      {'e/copy.txt': big}, 'a/x.txt|e/copy.txt', 'dup_files')

if __name__ == '__main__': T.main('dup_files', compute, 'groups of tracked files with identical bytes (> 2 KB, outside _retired and vendor)', selftest)
