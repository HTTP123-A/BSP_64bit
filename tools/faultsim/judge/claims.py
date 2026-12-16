"""claims.py JUDGE OUT : results.txt for a per-build judge (16.12 fault-sim agent 4). The judge compares a row's return register only when its recipe knows it
(eax 7,705 / al 924 / st0 345 rows); for the 26,330 rows with res "?" it asks results.txt ($JUDGE/results.txt, else ../autocpp/results.txt) - which the per-build
judges never had: their return values were NEVER compared (mutation: `if (arg != 219 && ...) return 0;` dropped = equal). Here the C++ side claims it: every
adapter x32::FnT<R (*)(..)>::adapt<conv, &ns::name> in the judge (nm -C) gives R for that name; `judge list` gives va -> name. R: void -> -, bool/char/u8 -> al,
short/u16 -> ax, float/double -> st0, 32-bit integer or pointer -> eax; 64-bit, structs by value and names with two different R are left out ("?").
Only rows whose recipe says res "?" are claimed (recipes.txt, 3rd argument; "-" = the exe sets no result: claiming there would compare garbage).
Run: python3 claims.py builds/B/judge builds/B/results.txt recipes.txt ; then the judge with JUDGE=builds/B (orabatch/shard pass the environment on)."""
import sys, re, subprocess, collections
J, OUT = __import__('os').path.abspath(sys.argv[1]), sys.argv[2]; REC = sys.argv[3] if len(sys.argv) > 3 else None
Q = None
if REC:
    Q = set()
    for l in open(REC, errors='replace'):
        p = l.split(' ')
        if len(p) > 5 and p[0] == 'F' and p[5] == '?': Q.add(int(p[1], 16))
nm = subprocess.run(['nm', '-C', J], capture_output=True, text=True, errors='replace').stdout
rx = re.compile(r'x32::FnT<(.+?) \(\*\)\(.*?\)>::adapt<\(x32::Conv\)\d+, &(.+?)>\(x32::Cpu&\)$')
R = collections.defaultdict(set)
for l in nm.splitlines():
    m = rx.search(l)
    if not m: continue
    t, f = m.group(1).strip(), m.group(2).split('::')[-1]
    R[f].add(t)
def reg(t):
    t = re.sub(r'\b(const|volatile)\b', '', t).strip()
    if t == 'void': return '-'
    if t.endswith('*') or t.endswith('&'): return 'eax'
    if t in ('bool', 'char', 'signed char', 'unsigned char'): return 'al'
    if t in ('short', 'unsigned short'): return 'ax'
    if t in ('float', 'double'): return 'st0'
    if t in ('int', 'unsigned int', 'long', 'unsigned long') or re.fullmatch(r'(game::)?[su]32|x32::[su]32', t): return 'eax'
    return None
lst = subprocess.run([J, 'list'], capture_output=True, text=True, errors='replace', cwd=__import__('os').path.expanduser('~/bsp_ci/agents/faultsim')).stdout   # the judge reads recipes/dict from there
n = collections.Counter(); out = []
for l in lst.splitlines():
    p = l.split('\t')
    if len(p) < 3 or not re.fullmatch(r'[0-9A-F]{8}', p[0]): continue
    if Q is not None and int(p[0], 16) not in Q: n['recipe knows'] += 1; continue
    ts = R.get(p[2])
    if not ts or len(ts) != 1: n['unknown'] += 1; continue
    r = reg(next(iter(ts)))
    if r is None: n['other type'] += 1; continue
    out.append('%X %s\n' % (int(p[0], 16), r)); n[r] += 1
open(OUT, 'w').write(''.join(out)); print('claims:', dict(n))
