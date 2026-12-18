# tree_drift.py [--list] : pair every vendor/bsp_src/src file with its src/game (or src/shared) file and class the pair.
# same / eol (line ends only) / names (differs only by exe.tsv names vs hex) / real / missing (no partner)
import json, os, re, sys, collections
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
V = R + '/vendor/bsp_src/src'
mods = json.load(open(R + '/src/game/modules.json'))
root = {}
for m, d in mods.items():
    s = d['source'];
    i = s.find('/src/'); root[m] = R + '/' + (s[:i] if i >= 0 else os.path.dirname(s))
byname = collections.defaultdict(list)
for base in ('src/game', 'src/shared', 'src/x64', 'src/entry_x64', 'src/platform', 'src/runtime', 'src/start'):
    for dp, _, fs in os.walk(R + '/' + base):
        for f in fs: byname[f].append((dp + '/' + f).replace('\\', '/'))
def partner(vf):
    rel = vf[len(V) + 1:]; p = rel.split('/')
    if p[0] == 'modules' and p[1] in root:
        c = root[p[1]] + '/' + '/'.join(p[2:])
        if os.path.exists(c): return c
    cands = byname.get(p[-1], [])
    if len(cands) == 1: return cands[0]
    # longest common path suffix
    best = sorted(cands, key=lambda c: -len(os.path.commonprefix([c[::-1], vf[::-1]])))
    return best[0] if best else None
def norm(b): return b.replace(b'\r\n', b'\n')
res = collections.Counter(); rows = []
for dp, _, fs in os.walk(V):
    for f in fs:
        vf = (dp + '/' + f).replace('\\', '/'); g = partner(vf)
        if not g: res['missing'] += 1; rows.append(('missing', vf, '')); continue
        a, b = open(vf, 'rb').read(), open(g, 'rb').read()
        if a == b: c = 'same'
        elif norm(a) == norm(b): c = 'eol'
        else: c = 'real'
        res[c] += 1; rows.append((c, vf, g))
print(dict(res))
if '--list' in sys.argv:
    for c, v, g in sorted(rows):
        if c in ('real', 'missing'): print(c, v[len(R) + 1:], g[len(R) + 1:] if g else '')
