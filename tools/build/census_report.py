"""census_report.py - Step 2a S0: run object_census.py --exe and print / write the 5-line step-2 summary.

  python -B tools/build/census_report.py [--exe bsp_hybrid.exe] [--out out/object_census.tsv] [--summary-only TSV]
Writes out/object_census.tsv (object_census.py's table) and out/object_census_summary.txt, prints the summary:
  classes N | cost bins 0 / 1-3 / 4-10 / 11-30 / 31+ | made only by our code | no lifted user | free now (cost 0)
cost = functions still to make readable before the class is free (object_census.py); made only by ours = the class's constructors are
called from readable C++ only; no lifted user = no lifted exe function calls a method of it from outside. --summary-only reads a finished TSV."""
import os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

def summarize(tsv):
    rows = [l.rstrip('\n').split('\t') for l in open(tsv, encoding='utf-8')]
    h = rows[0]; col = {n: i for i, n in enumerate(h)}
    bins = [0] * 5; ours_only = no_lifted = 0; n = 0
    for r in rows[1:]:
        if len(r) < len(h) - 3: continue
        n += 1
        c = int(r[col['cost']])
        bins[0 if c == 0 else 1 if c <= 3 else 2 if c <= 10 else 3 if c <= 30 else 4] += 1
        mo, mg, ml = (int(x) for x in r[col['made_by']].split('/'))
        if mo > 0 and mg == 0 and ml == 0: ours_only += 1
        if int(r[col['users']].split('/')[2]) == 0: no_lifted += 1
    return ['classes %d (methods %d)' % (n, sum(int(r[col['methods']]) for r in rows[1:] if len(r) >= len(h) - 3)),
            'cost bins (functions left before the class is free): 0: %d | 1-3: %d | 4-10: %d | 11-30: %d | 31+: %d' % tuple(bins),
            'made only by our code (constructors called from readable C++ only): %d' % ours_only,
            'no lifted user (no lifted exe function calls it from outside): %d' % no_lifted,
            'free now (cost 0): %d of %d' % (bins[0], n)]

def main():
    a = sys.argv[1:]
    exe = None; out = ROOT + '/out/object_census.tsv'; only = None
    while a:
        if a[0] == '--exe': exe = a[1]; a = a[2:]
        elif a[0] == '--out': out = os.path.abspath(a[1]); a = a[2:]
        elif a[0] == '--summary-only': only = a[1]; a = a[2:]
        else: print(__doc__); return 2
    if only: print('\n'.join(summarize(only))); return 0
    if not exe:
        for c in (ROOT + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe'):
            if os.path.exists(c): exe = c; break
    if not exe or not os.path.exists(exe): print('census_report: no bsp_hybrid.exe (pass --exe)'); return 2
    os.makedirs(os.path.dirname(out), exist_ok=True)
    r = subprocess.run([sys.executable, '-B', ROOT + '/tools/build/object_census.py', '--exe', exe, '--out', out], cwd=ROOT, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('mbcs', 'replace')[-800:]); return 1
    s = summarize(out)
    open(os.path.splitext(out)[0] + '_summary.txt', 'w', encoding='utf-8', newline='\n').write('\n'.join(s) + '\n')
    print('\n'.join(s)); return 0

if __name__ == '__main__': sys.exit(main())
