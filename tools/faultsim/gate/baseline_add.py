"""baseline_add.py REPORT RES.tsv [--since B10.NN] [--note TEXT] : first-sight rows of a gate go to open_baseline.tsv, sorted by class (18.12 faultsim3).
REPORT = faultsim_data/gate/g_<rev>.txt (its 'rows to triage' list), RES.tsv = the judge's result lines (big: out/gate_<rev>/res.tsv). Classes = triage_open.classify.
Appends va<TAB>verdict<TAB>class<TAB>owner<TAB>since for rows that are not yet there at that verdict; MODEL-*/NOCASE = judge work, REAL-* = read by the code owner.
Use ONLY after a re-run shows the same verdicts (not flaky) and the row's source did not change in this build (a changed row that got worse is a regression: send it to its lane)."""
import re, sys, os
a = sys.argv[1:]
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
if len(a) < 2: sys.exit(__doc__)
SINCE = opt('--since', '?'); NOTE = opt('--note', ''); FS = []
while '--fs' in a: FS.append(opt('--fs'))   # res.fs files: rows with heap findings only in our C++ go in with verdict 'heap' (tracked for heap findings only; a diff/crash verdict there still fails)
H = os.path.dirname(os.path.abspath(__file__)); src = open(os.path.join(H, 'triage_open.py'), encoding='utf-8').read(); ns = {}
exec(src[src.index('def classify'):src.index('rows = []; seen')], {'re': re}, ns)
res = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(a[1], encoding='utf-8', errors='replace') if l.count('\t') >= 3}
ob = os.path.join(H, 'open_baseline.tsv'); have = {(l.split('\t')[0], l.split('\t')[1]) for l in open(ob, encoding='utf-8') if l[:1] != '#' and l.count('\t') >= 2}
out = []; refused = []
for l in open(a[0], encoding='utf-8', errors='replace').read().split('rows to triage')[-1].splitlines()[1:]:
    p = l.strip().split('\t')
    if len(p) < 4 or (p[0], p[3]) in have: continue
    if p[3] == 'crash': refused.append(p[0]); continue                      # needs a proof (gate_verdicts.crash_proof): written by hand after the row was examined
    r = res.get(p[0]); cls = ns['classify'](r[3], r[5] if len(r) > 5 else '') if (r and p[3] in ('diff', 'crash', 'abi')) else 'NOCASE'
    out.append('%s\t%s\t%s\ttriage(%s)\t%s' % (p[0], p[3], cls, 'judge work' if cls.startswith(('MODEL', 'NOCASE')) else 'code owner: read first', SINCE))
for f in FS:
    for va in sorted({l.split('\t')[0] for l in open(f, encoding='utf-8', errors='replace') if l.count('\t') >= 3 and l.split('\t')[2] == 'CPP'}):
        if (va, 'heap') not in have and not any(x.startswith(va + '\t') for x in out): out.append('%s\theap\tHEAP\ttriage(heap finding: code owner reads first)\t%s' % (va, SINCE)); have.add((va, 'heap'))
if out: open(ob, 'a', encoding='utf-8', newline='\n').write(('# %s\n' % NOTE if NOTE else '') + '\n'.join(out) + '\n')
print('baseline_add: %d rows added' % len(out))
if refused: sys.exit('baseline_add: %d crash row(s) NOT added, each needs a written proof (gate_verdicts.py): %s' % (len(refused), ' '.join(refused)))
