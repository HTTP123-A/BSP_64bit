# pop_check.py EXE POPS.txt: the bytes each adapter takes off the guest stack (GUI_POPS=<file> ./sim ..., gui_rows.h) against the exe's ret N
# (the Linux side of tests/gui_pops.py). Run where capstone is installed, not with python -I.
import os
import subprocess, sys
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[2]) if l.strip()]
out = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'exe_rets.py'), sys.argv[1]] + [r[0] for r in rows], capture_output=True, text=True).stdout.splitlines()
bad = 0
for (va, pop, name), line in zip(rows, out):
    rets = eval(line.split('ret ', 1)[1])
    if rets and rets != [int(pop)]: bad += 1; print('WRONG', va, name, 'adapter', pop, 'exe', rets)
    if not rets: print('no ret seen', va, name)
print(len(rows), 'rows,', bad, 'wrong')
