"""hub_fields.py - the fields of the hubs (Entity, Unit, Game, World) by user, from hub_flow.py and the calls of recorded flights.
   python -B tools/native64/hub_fields.py [CALLS.txt FRAMES]...     writes out/hub/fields.tsv: one line per hub and offset
Columns: hub, layer, offset, bytes, readers and writers (functions) by kind (hand C++ / generated C++ / translated), functions that take its address, functions of other classes,
uses whose object is only known as a base class ("maybe"), reads and writes a frame in each flight (calls of the function times its instructions: an upper bound, a branch may skip them)."""
import collections, os, pickle, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, ROOT + '/tools/build'); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
# layers of the exe's classes, by the constructor that makes each: where its own words begin and end
LAYERS = [('Entity', 'Entity', 0x925CE0, 0, 0x170), ('Entity', 'GameEntity', 0x928630, 0x170, 0x1D8), ('Unit', 'RoleOwner', 0x77EED0, 0x1D8, 0x310), ('Unit', 'Tickable', 0x87B670, 0x310, 0x38C),
          ('Unit', 'UnitBase', 0x95CC90, 0x38C, 0x72C), ('World', 'World', 0x4CB030, 0, 0x584), ('Game', 'Game', 0x4DDB90, 0, 0x71A0)]

def flow():
    p = ROOT + '/out/hub/flow.pickle'
    if not os.path.exists(p): sys.exit('run tools/native64/hub_flow.py first')
    return pickle.load(open(p, 'rb'))
def kinds():
    """function -> hand | generated ; everything else that is not dead is translated"""
    import object_census as oc
    readable, generated = oc.rows()[:2]
    dead = {int(l, 16) for l in open(ROOT + '/src/x64/k2/dead.txt') if re.fullmatch('[0-9A-Fa-f]{8}', l.strip())}
    return readable, generated, dead
class Hubs:
    def __init__(self):
        self.d = flow(); self.parent = self.d['parent']; self.layer = []
        for hub, name, ctor, lo, hi in LAYERS: self.layer.append((hub, name, self.d['cls_of'].get(ctor, ctor), lo, hi))
        self.line = {}
    def family(self, c):
        if c not in self.line:
            out = [c]; x = c
            while x in self.parent and self.parent[x] not in out: x = self.parent[x]; out.append(x)
            self.line[c] = out
        return self.line[c]
    def place(self, c, off):
        """-> (hub, layer, sure) of offset off in an object of class c, or None"""
        line = self.family(c)
        for hub, name, root, lo, hi in self.layer:
            if lo <= off < hi:
                if root in line: return hub, name, True
                if hub in ('Unit', 'Entity') and any(root in self.family(k) for k in ()) : return None
        for hub, name, root, lo, hi in self.layer:
            if lo <= off < hi and hub in ('Unit', 'Entity') and c in self.family(root): return hub, name, False
        return None
def main(a):
    h = Hubs(); fn = h.d['fn']; readable, generated, dead = kinds()
    flights = []
    for f, n in zip(a[::2], a[1::2]): flights.append(({int(l.split()[0], 16): int(l.split()[1]) for l in open(f)}, int(n)))
    names = sorted(fn); import bisect
    def kind(f):
        if f in dead: return 'dead'
        if f in readable: return 'hand'
        if f in generated: return 'gen'
        return 'cpp' if flights and any(f in c for c, _ in flights) else 'lifted'
    F = {}
    for c, off, size, how, f, va in h.d['known']:
        p = h.place(c, off)
        if not p: continue
        k = kind(f)
        if k == 'dead': continue
        e = F.setdefault((p[0], p[1], off), dict(size=collections.Counter(), use=collections.defaultdict(set), maybe=set(), n=collections.Counter()))
        if not p[2]: e['maybe'].add(f); continue
        e['size'][size] += how != 'a'
        for w in ('r', 'w'):
            if w in how: e['use'][w].add((k, f)); e['n'][w, f] += 1
        if 'a' in how or 'x' in how: e['use']['a'].add((k, f))
    os.makedirs(ROOT + '/out/hub', exist_ok=True); rows = []
    with open(ROOT + '/out/hub/fields.tsv', 'w', encoding='utf-8') as o:
        head = ['hub', 'layer', 'offset', 'bytes'] + [w + k for w in ('r_', 'w_', 'a_') for k in ('hand', 'gen', 'cpp', 'lifted')] + ['maybe'] + [x + str(i) for i in range(len(flights)) for x in ('reads/f_', 'writes/f_')] + ['functions']
        o.write('\t'.join(head) + '\n')
        for (hub, layer, off), e in sorted(F.items(), key=lambda x: ([l[1] for l in LAYERS].index(x[0][1]), x[0][2])):
            row = [hub, layer, '%X' % off, e['size'].most_common(1)[0][0] if e['size'] else 0]
            for w in 'rwa': row += [sum(k == q for k, _ in e['use'][w]) for q in ('hand', 'gen', 'cpp', 'lifted')]
            row.append(len(e['maybe']))
            for c, n in flights: row += ['%.1f' % (sum(e['n'][w, f] * c.get(f, 0) for k, f in e['use'][w]) / n) for w in 'rw']
            rows.append(row); fs = sorted({f for w in 'rwa' for k, f in e['use'][w]})
            o.write('\t'.join(map(str, row)) + '\t' + ' '.join('%X' % f for f in fs) + '\n')
    for hub in ('Entity', 'Unit', 'World', 'Game'):
        r = [x for x in rows if x[0] == hub]
        print(hub, 'fields', len(r), 'functions', len({f for (H, l, o2), e in F.items() if H == hub for w in 'rwa' for k, f in e['use'][w]}))
    return rows, F, h, kind
if __name__ == '__main__': main(sys.argv[1:])
