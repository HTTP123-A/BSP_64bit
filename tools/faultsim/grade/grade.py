"""grade.py BUILD RES.tsv [RES.fs] [--z3 FILE..] [--out DIR] : grades of every row of one build, and the CERTIFIED list over builds and flights.
Grades of one build (one row = one address, the body the game runs):
  PROVEN    z3 bounded equivalence said PROVEN (formal/eqpilot.py; PROVEN-BOUNDED counts only for loops <= the bound: kept apart as PROVEN-B)
  TESTED    equal, >= 20 cases compared, exe branch sides covered >= 90 % (the judge's |sides; a row without coverage data is WEAK), no heap finding
  WEAK      equal, but fewer cases or less coverage (what is missing is printed: cases / sides)
  FAIL      diff / crash / abi, or a heap finding only in our C++
  UNTESTED  nocase / timeout / nobody / nofunc / died (nothing proven)
CERTIFIED (criteria in MOD/docs/FAULT_SIM_PLAN.md): PROVEN or TESTED in each of the last 3 graded builds (no FAIL in any of them) AND the row was captured in
>= 2 real flights (faultsim_data/<build>/fs_cases.tsv capture cases, rows with records). Lane B may leave CERTIFIED rows out of flights.
Writes OUT/<BUILD>.tsv (va, module, grade, why) and OUT/certified.tsv; prints the table per module and the totals."""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os, re, sys, glob, collections
a = sys.argv[1:]
def opt(n, d=None, many=False):
    if n not in a: return d
    i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
OUT = opt('--out', _OPS + r'\agents\sub\faultsim_data\grades'); Z = []
while '--z3' in a: Z.append(opt('--z3'))
BUILD, RES = a[0], a[1]; FSF = a[2] if len(a) > 2 else None; NB = 3; COV = 0.90; CASES = 20
heap = {l.split('\t')[0] for l in open(FSF, encoding='utf-8', errors='replace') if '\tCPP\t' in l} if FSF and os.path.exists(FSF) else set()
z3 = {}
for f in Z:
    for l in open(f, encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 2 and re.fullmatch(r'[0-9A-F]{8}', p[0]) and '~' not in p[1]: z3[p[0]] = p[2]
G = {}
for l in open(RES, encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if len(p) < 5 or not re.fullmatch(r'[0-9A-F]{8}', p[0]): continue
    va, mod, v, n, d = p[0], p[1], p[3], int(p[4]) if p[4].isdigit() else 0, p[5] if len(p) > 5 else ''
    m = re.search(r'\|sides ([01]+)', d); sides = (m[1].count('1') / len(m[1])) if m and m[1] else None
    if va in heap or v in ('diff', 'crash', 'abi'): g, why = 'FAIL', 'heap' if va in heap else v
    elif z3.get(va) == 'PROVEN': g, why = 'PROVEN', 'z3'
    elif v == 'equal' and n >= CASES and sides is not None and sides >= COV: g, why = 'TESTED', '%d cases, sides %s' % (n, '-' if sides is None else '%.0f%%' % (100 * sides))
    elif v == 'equal': g, why = ('PROVEN-B' if z3.get(va) == 'PROVEN-BOUNDED' else 'WEAK'), '%d cases, sides %s' % (n, '-' if sides is None else '%.0f%%' % (100 * sides))
    else: g, why = 'UNTESTED', v
    G[va] = (mod, g, why)
os.makedirs(OUT, exist_ok=True)
open(os.path.join(OUT, BUILD + '.tsv'), 'w', encoding='utf-8').write(''.join('%s\t%s\t%s\t%s\n' % (va, *x) for va, x in sorted(G.items())))
# certified: the last NB graded builds (by file time) and the flights' captures
builds = sorted(glob.glob(os.path.join(OUT, '*.tsv')), key=os.path.getmtime); builds = [b for b in builds if not b.endswith('certified.tsv')][-NB:]
hist = collections.defaultdict(list)
for b in builds:
    for l in open(b, encoding='utf-8'):
        p = l.rstrip('\n').split('\t'); hist[p[0]].append(p[2])
flights = collections.Counter()
for f in glob.glob(os.path.join(os.path.dirname(OUT), '*', 'fs_cases.tsv')):
    seen = set()
    for l in open(f, encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 3 and p[1] == 'cap': seen |= set(x for x in p[3].split(',') if x)
    flights.update(seen)
cert = [va for va, h in hist.items() if len(builds) >= NB and len(h) >= NB and all(x in ('PROVEN', 'TESTED') for x in h) and flights[va] >= 2]
open(os.path.join(OUT, 'certified.tsv'), 'w', encoding='utf-8').write(''.join('%s\t%s\n' % (va, G.get(va, ('?',))[0]) for va in sorted(cert)))
by = collections.defaultdict(collections.Counter)
for va, (mod, g, why) in G.items(): by[mod][g] += 1; by[mod]['CERT'] += va in cert
K = ['PROVEN', 'PROVEN-B', 'TESTED', 'WEAK', 'FAIL', 'UNTESTED', 'CERT']; tot = collections.Counter()
print('%-28s %s' % ('module', ' '.join('%8s' % k for k in K)))
for mod in sorted(by, key=lambda m: -sum(by[m][k] for k in K[:-1]))[:int(os.environ.get('TOP', '40'))]: print('%-28s %s' % (mod[:28], ' '.join('%8d' % by[mod][k] for k in K)))
for c in by.values(): tot.update(c)
print('%-28s %s' % ('ALL (%d rows)' % len(G), ' '.join('%8d' % tot[k] for k in K)))
print('# graded builds kept: %d of the %d needed; rows captured in >= 2 flights: %d; CERTIFIED %d' % (len(builds), NB, sum(1 for v in flights.values() if v >= 2), len(cert)))
# capture skip list (16.12, lane B fps): rows already CERTIFIED, PROVEN or TESTED in this build need no more flight captures. boot\capture_calls.txt: skipfile=<this file>
sk = sorted(va for va, (mod, g, why) in G.items() if g in ('PROVEN', 'TESTED') or va in cert)
open(os.path.join(OUT, 'capture_skip.txt'), 'w', encoding='utf-8').write('# rows fault sim does not need captured any more (%s): PROVEN / TESTED / CERTIFIED\n' % BUILD + ''.join(v + '\n' for v in sk))
print('# capture_skip.txt: %d rows (skipfile=)' % len(sk))
