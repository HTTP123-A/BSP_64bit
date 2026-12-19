"""triage_open.py RES.tsv [OPEN_BASELINE.tsv] [--out DIR] : splits the open list (gate/open_baseline.tsv) by what a fresh judge run says (criterion 3 of the fault-sim bar, 18.12 faultsim2).
RES.tsv = judge result lines of the open rows (VA, module, name, verdict, cases, detail), e.g. out/<tag>/res.tsv of a shard run over the open rows.
Classes (first match wins):
  FIXED       verdict equal now: take the row out of open_baseline.tsv
  NOCASE      nocase / timeout / died / nobody: no case compared; the judge needs a start state (setup, capture) or a callee model, not a code fix
  MODEL-WILD  'exe returns, C++ faults at address <made-up word>': C++ reads a made-up pointer the exe survives (trap/wild handler on the exe side only); judge fix: same handler on both sides
  MODEL-CALL  call sequence / virtual slot / call-argument diffs where a made-up callee answer decides the path (judge fix: answer made-up virtual calls with a mapped zero page, float returns = 0.0 on both sides)
  MODEL-LOCAL 'CALLER'S LOCAL given as argument' / stack pop / x87 depth that only differs after a made-up callee (judge: unwritten by-value args, x87 depth per call boundary now in the message)
  REAL-POOL   pool: only the exe takes / gives back a block (allocation behaviour differs: C++ code change or pool-model gap; read first)
  REAL-MEMORY memory this+N / made-up object / global / allocated memory / stop: 'before X, exe Y, C++ Z': C++ stores differ from the exe (code change)
  REAL-RESULT result eax / al / stN differs
  OTHER       anything else (read by hand)
Writes DIR/open_triage.tsv (va, name, owner, class, verdict, why) and DIR/open_by_owner.txt (a list per owner and class for the lanes that fix code: REAL-* only, model rows listed apart for the judge owner)."""
import re, sys, os, collections
a = sys.argv[1:]
def opt(n, d=None):
    if n in a: i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    return d
OUT = opt('--out', '.'); RES = a[0]; OB = a[1] if len(a) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), 'open_baseline.tsv')
ob = {}
for l in open(OB, encoding='utf-8'):
    if l.strip() and l[0] != '#': p = l.rstrip('\n').split('\t'); ob[p[0]] = p
def classify(verdict, d):
    if verdict == 'equal': return 'FIXED'
    if verdict in ('nocase', 'timeout', 'died', 'nobody', 'nofunc'): return 'NOCASE'
    t = re.sub(r'^\d+ of \d+: case \d+, \d+ bit: ', '', d).split('|')[0]
    if re.match(r'exe returns, C\+\+ (faults|divides)', t) or re.match(r'exe throws.*C\+\+ faults', t): return 'MODEL-WILD'
    if re.match(r'call \d+', t) or re.search(r'virtual slot', t): return 'MODEL-CALL'
    if 'CALLER' in t or re.match(r'stack: the exe pops', t) or re.match(r'x87 stack', t): return 'MODEL-LOCAL'
    if t.startswith('pool:'): return 'REAL-POOL'
    if re.match(r'memory ', t) or t.startswith('fresh memory'): return 'REAL-MEMORY'
    if re.match(r'result ', t): return 'REAL-RESULT'
    return 'OTHER'
rows = []; seen = set()
for l in open(RES, encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if len(p) < 4 or p[0] not in ob: continue
    seen.add(p[0]); d = p[5] if len(p) > 5 else ''
    rows.append((p[0], p[2], ob[p[0]][3] if len(ob[p[0]]) > 3 else '?', classify(p[3], d), p[3], re.sub(r'^\d+ of \d+: ', '', d)[:200]))
for va, p in ob.items():
    if va not in seen: rows.append((va, '?', p[3] if len(p) > 3 else '?', 'NORESULT', p[1], 'not in this run'))
os.makedirs(OUT, exist_ok=True)
with open(os.path.join(OUT, 'open_triage.tsv'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('# va\tname\towner\tclass\tverdict\twhy (open_baseline rows: %d, judge lines read: %d)\n' % (len(ob), len(seen)))
    for r in sorted(rows, key=lambda r: (r[3], r[2], r[0])): f.write('\t'.join(r) + '\n')
cnt = collections.Counter(r[3] for r in rows)
with open(os.path.join(OUT, 'open_by_owner.txt'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('OPEN LIST TRIAGE (%d rows): %s\n' % (len(rows), ', '.join('%s %d' % kv for kv in cnt.most_common())))
    f.write('FIXED rows can leave gate/open_baseline.tsv now; MODEL-* and NOCASE rows are judge work (fault-sim), REAL-* rows are code fixes for the owner.\n')
    for cls in sorted(cnt):
        for owner in sorted({r[2] for r in rows if r[3] == cls}):
            sel = [r for r in rows if r[3] == cls and r[2] == owner]
            f.write('\n== %s / %s: %d rows\n' % (cls, owner, len(sel)))
            for r in sel[:400]: f.write('  %s %s  %s\n' % (r[0], r[1], r[5][:120]))
print('triage: %s' % ', '.join('%s %d' % kv for kv in cnt.most_common()))
