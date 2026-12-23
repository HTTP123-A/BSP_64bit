# retired_readers.py - check (tidy1, 22.12): scripts and tables outside the retired trees that still mention a path under _retired or vendor/autotrain_x.
# Key = the file, value = number of lines that mention it. A new reader is a WARN; when the count reaches 0 the retired tree can be deleted (step A1 of source_tidy_1222).
# Bookkeeping: warns, never blocks (see tidy_common.py).
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T
EXT = ('.py', '.sh', '.ps1', '.cmd', '.bat', '.json', '.cs', '.cmake', '.mk')
RX = re.compile(r'_retired|autotrain_x')
SELF = ('tools/checks/retired_readers.py', 'tools/checks/tidy_common.py')

def compute(root):
    out = {}
    for p in T.tracked(root):
        if not p.endswith(EXT) or '_retired' in p or p.startswith('vendor/autotrain_x') or p in SELF: continue
        n = sum(1 for ln in T.read_text(os.path.join(root, p)).splitlines() if RX.search(ln))
        if n: out[p] = n
    return out

def selftest():
    return T.selftest(compute, {'tools/a.py': 'print(1)\n', 'src/_retired/old.py': 'x = "_retired"\n'},
                      {'tools/b.py': "P = 'src/_retired/game_old/x'\n"}, 'tools/b.py', 'retired_readers')

if __name__ == '__main__': T.main('retired_readers', compute, 'scripts that mention a retired tree', selftest)
