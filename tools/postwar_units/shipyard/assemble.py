"""assemble.py UNIT SHIP.pkl SRC.mmod TEXDIR OUTDIR - the geometry of build.py -> the .mmod of the ship and of her own guns, textures beside them.
SRC = the ship as the layer pwships leaves it (its items, notes, outlines, hit mesh and points stay; what is drawn is replaced).
The ship module gives SLOTS, MOUNTS, GUNS, FUNNEL, FLAG, SHAFTS, RUDDER, WRECK = dict(deck=y of the deck under the bridge, z=aft end of the bridge (aerials behind it are not in the wreck), box=[lo, hi] of the piece that is thrown off), GUNFILE {gun: (template, new file)}.
Points: the old box map stood X0 beside the centre line: every point, the hit mesh and the hulls move by -X0 in x; heights and lengths stay (tools/checks/ship_float.py)."""
import importlib, os, pickle, shutil, struct, sys
import crew
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'converter')]
import numpy as np
import conv, mmodio, ship_parts
from conv import Chunk
GAME = os.environ.get('BSP_GAME', 'C:/BSP/BSP_Source/out/game') + '/'; FMT = 'pssn4nubn4ussn2ussn2.mvfm'; PHASES = [(0.0, 0.4), (0.4, 0.8), (0.8, 0.92)]
WRECKTEX = ['destroyed.dds', 'Blank.dds', 'Blank.dds']


def own_tex(u): return ['pw_%s_%s.dds' % (u, c) for c in 'cwlsn']


def flat(q): return dict(P=np.asarray(q['P'], float), N=np.asarray(q['N'], float), UV=np.c_[q['U0'], q['U1']], T=np.asarray(q['T'], int))


def template():
    """(mesh chunk, subset chunk) of a stock hull part with the ship shader"""
    e = conv.Edit(GAME + 'models/ships/rn/Vampire.MMOD'); c = e.res[e.res_of(e.item('Vampire:Bow'), ('mesh',))[0]]; s = next(s for s in mmodio.mesh_parts(c)[2] if s['shader'].lower() == 'ship.mshd' and len(s['tex']) == 5); return c, s['chunk']


def mesh(T, lods, phases=PHASES, org=(0, 0, 0)):
    """T: template(); lods: per LOD a list of (textures, shader, part) -> Mesh chunk: one vertex stream per LOD, one subset per texture"""
    st, sub, ph = [], [], []; org = np.asarray(org, float)
    for k, L in enumerate(lods):
        L = [x for x in L if len(x[2]['T'])]; m = ship_parts.cat([x[2] for x in L]); o = first = 0; first = len(sub); st.append((FMT, m['P'] - org, m['N'], m['UV'], None))
        for tex, sh, q in L: sub.append((T[1], sh, list(tex), k, q['T'] + o)); o += len(q['P'])
        ph.append((*(phases or PHASES)[k], first, len(sub) - 1))
    return conv.mk_mesh(T[0], st, sub, ph if phases else None)


def put(E, item, chunk):
    """the mesh of an item (None: draws nothing)"""
    i = E.item(item); keep = [r for r in E.m.items[i]['res'] if E.res[r].name.lower() not in conv.MESHES]; E.set_res(i, ([E.add_res(chunk)] if chunk is not None else []) + keep)


def aux(E, i, kind=None):
    for r in E.m.items[i]['res']:
        c = E.res[r]
        if c.name == 'Aux' and (kind is None or conv.aux_kind(c) == kind): yield c


def number(c): d = c.one('Identifier').data; n = struct.unpack_from('<I', d, 0)[0]; return struct.unpack_from('<I', d, 4 + n)[0]
def points(c, P): c.one('Points').data = np.asarray(P, '<f4').tobytes()
def getp(c): return np.frombuffer(c.one('Points').data, '<f4').reshape(-1, 3).astype(float)
def frame(o, a=3.36, b=3.54): o = np.asarray(o, float); return [o, o + (a, 0, 0), o + (0, 0, b)]


def ship(unit, m, LOD, src, out):
    T = template(); E = conv.Edit(src); own = own_tex(unit); ver = E.m.version; pre = 'Vampire:'; log = []
    part = lambda L, g: [(own, 'ship.mshd', flat(LOD[L][0][g]))] if g in LOD[L][0] else []
    stock = lambda L, gs: [(list(tx), sh, flat(q)) for (g, tx, sh), q in LOD[L][1].items() if g in gs]
    lay = {'Bow': (['Bow'], []), 'Mid': (['Mid'], []), 'Mid2': (['Mid2'], []), 'Stern': (['Stern'], []), 'Det1': ([], ['Bow']), 'Det2': ([], ['Mid', 'Mid2']), 'Det3': (['Det3'], ['Det3']), 'Det4': (['Det4'], ['Det4']), 'Det5': ([], ['Stern']), 'bridge-ep_fizika_00': (['ep'], ['ep'])}; seen = set()
    for it, (o, s) in lay.items():
        L = [sum((part(k, g) for g in o), []) + stock(k, s) for k in range(3)]; seen |= {('o', g) for g in o} | {('s', g) for g in s}
        while L and not sum(len(x[2]['T']) for x in L[-1]): L.pop()
        put(E, pre + it, mesh(T, L) if L else None); log.append('%s %s' % (it, [sum(len(x[2]['T']) for x in q) for q in L]))
    left = [g for g in LOD[0][0] if ('o', g) not in seen] + [g for g, _, _ in LOD[0][1] if ('s', g) not in seen]
    if left: raise SystemExit('assemble: groups without an item: %s' % left)
    W = m.WRECK; ep = [ship_parts.cat([x[2] for x in part(k, 'ep') + stock(k, ['ep'])]) for k in range(3)]; ep = [ship_parts.zcut(q, W['z'])[1] for q in ep]; H = float(ep[0]['P'][:, 1].max() - W['deck']); wr = [ship_parts.wreck(q, (W['deck'], 0.0), H, W['box'], lean=.17) for q in ep]
    for q in wr: q['UV'] = np.c_[q['UV'][:, :2], q['UV'][:, :2]]
    put(E, pre + 'bridge-roncs_fizika_00', mesh(T, [[(WRECKTEX, 'ship.mshd', q)] for q in wr]))
    piece = ship_parts.debris(part(0, 'ep')[0][2], W['box']); i = E.item(pre + 'bridge-fizika_00'); put(E, pre + 'bridge-fizika_00', mesh(T, [[(own, 'ship.mshd', piece)]], None)); cv = ship_parts.kdop_vertices(piece['P'])
    far = sum((part(2, g) for g in LOD[2][0]), []); far = ship_parts.cat([x[2] for x in far]); put(E, pre + 'LOD4', mesh(T, [[(own, 'ship.mshd', far)]], [(0.92, 0.97)]))
    x0 = float(getp(next(aux(E, 0, 'deckline')))[:, 0].mean()); shift = lambda P: P - (x0, 0, 0)
    for r in E.m.items[0]['res']:
        c = E.res[r]
        if c.name == 'GeomMesh': conv.map_geom(c, shift, ver)
        elif c.name == 'ConvexObject': conv.map_convex(c, shift, lambda n: n, ver)
        elif c.name == 'Aux' and conv.aux_kind(c) != 'slot': points(c, shift(getp(c)))
    for r in E.m.items[i]['res']:
        if E.res[r].name == 'ConvexObject': E.res[r].data = ship_parts.convex_chunk_data(cv, ver)
    have = {number(c): c for c in aux(E, 0, 'slot')}
    for n in set(m.SLOTS) - set(have):    # a mount the model had no slot for
        c = have[1]; q = Chunk(c.name, data=c.data, head=c.head, kids=[Chunk(x.name, data=x.data, head=x.head, kids=x.kids) for x in c.kids]); d = q.one('Identifier'); o = 4 + struct.unpack_from('<I', d.data, 0)[0]; d.data = d.data[:o] + struct.pack('<I', n) + d.data[o + 4:]; E.set_res(0, E.m.items[0]['res'] + [E.add_res(q)])
    got = set()
    for c in aux(E, 0):
        k, n = conv.aux_kind(c), number(c)
        if k == 'slot':
            if n in m.SLOTS: points(c, frame(m.SLOTS[n])); got.add(n)
            else: raise SystemExit('assemble: slot %d of the model is not in SLOTS' % n)
        elif k == 'kemeny': f = np.asarray(m.FUNNEL, float); points(c, frame(f[min(n, len(f)) - 1] if f.ndim == 2 else f, 3.65, 2.97))
        elif k == 'zaszlo': points(c, frame(m.FLAG, 4.0, 2.97))
    if got != set(m.SLOTS): raise SystemExit('assemble: slots missing in the model: %s' % (set(m.SLOTS) - got))
    place = crew.places(m, LOD[0])    # the crew: walks and standing places found on the new decks
    if place:
        E.set_res(0, [r for r in E.m.items[0]['res'] if not (E.res[r].name == 'Aux' and conv.aux_kind(E.res[r]) in ('idle', 'path'))]); like = next(c for c in aux(E, 0, 'slot'))
        for k, n, P in place: q = Chunk(like.name, data=like.data, head=like.head, kids=[Chunk(x.name, data=x.data, head=x.head, kids=x.kids) for x in like.kids]); q.one('Identifier').data = struct.pack('<I', len(k)) + k.encode() + struct.pack('<I', n); points(q, P); E.set_res(0, E.m.items[0]['res'] + [E.add_res(q)])
        log.append('walks %s m, %d standing places' % ([round(float(np.linalg.norm(np.diff(P, axis=0), axis=1).sum())) for k, n, P in place if k == 'path'], sum(k == 'idle' for k, _, _ in place)))
    for it, p in list(zip(('PropA', 'PropB'), m.SHAFTS)) + [('Rudder', m.RUDDER)]:
        j = E.item(pre + it)
        if p is None: put(E, pre + it, None); continue
        M = E.m.items[j]['m'].copy(); s = p[3] if len(p) > 3 else 1.0; M[:3, :3] = np.eye(3) * s; M[3, :3] = p[:3]; E.set_matrix(j, M)
    E.gc(); E.save(out); print(unit, 'x moved by %.3f;' % -x0, '; '.join(log), '; far %d, wreck %s, piece %d' % (len(far['T']), [len(q['T']) for q in wr], len(piece['T'])))


def gun(unit, name, info, LOD, tmpl, out):
    """LOD: per LOD {group: part}; groups base / barrels / A / B"""
    T = template(); E = conv.Edit(GAME + tmpl); own = own_tex(unit); names = [d['name'] for d in E.m.items]; piv = np.asarray(info['pivot'], float); F = np.asarray(info['fire'], float); ph = [(0.0, 0.4), (0.4, 0.8), (0.8, 1.0)]
    base = next(n for n in names if n.endswith(':base')); dead = next(n for n in names if n.lower().endswith((':dead', ':ded'))); L = [{g: flat(q) for g, q in x.items()} for x in LOD]; one = lambda g, org=(0, 0, 0): mesh(T, [[(own, 'ship.mshd', x[g])] for x in L if g in x], ph, org)
    put(E, base, one('base'))
    if 'barrels' in L[0]:
        b = E.item(next(n for n in names if n.endswith(':barrels'))); M = np.eye(4); M[3, :3] = piv; E.set_matrix(b, M); put(E, names[b], one('barrels', piv)); ab = [E.item(next(n for n in names if n.endswith(':barrel ' + c))) for c in 'AB']
        for j, c, f in zip(ab, 'AB', F): E.set_matrix(j, np.eye(4)); put(E, names[j], one(c, piv) if c in L[0] else None); [points(a, f - piv + (getp(a) - getp(a)[0])) for a in aux(E, j, 'fire')]
        if 'A' not in L[0]:    # launcher: all fire points on the elevating part, numbered as the game's Hedgehog (24 shots a salvo)
            h = conv.Edit(GAME + 'models/devices/Us/hedgehog.mmod'); g = h.item('hedgehog:barrel'); new = []
            for a in aux(h, g, 'fire'): points(a, [F[(number(a) - 1) % len(F)] - piv]); new.append(E.add_res(a))
            E.set_res(b, E.m.items[b]['res'] + new); E.set_res(0, [E.add_res(next(c for c in h.res if c.name == 'GroupParams'))]); [E.set_res(j, []) for j in ab]
    else:
        for a in aux(E, E.item(base), 'fire'): p = getp(a); points(a, F[number(a) - 1] + (p - p[0]))
    d = [ship_parts.cat(list(x.values())) for x in L]; H = float(d[0]['P'][:, 1].max()); d = [ship_parts.wreck(q, (0.0, 0.0), H, None) for q in d]
    for q in d: q['UV'] = np.c_[q['UV'][:, :2], q['UV'][:, :2]]
    put(E, dead, mesh(T, [[(WRECKTEX, 'ship.mshd', q)] for q in d], ph)); E.gc(); E.save(out); print(name, 'triangles', [sum(len(q['T']) for q in x.values()) for x in L], 'fire', len(F))


def main(unit, pkl, src, tex, out):
    m = importlib.import_module(unit); LOD = pickle.load(open(pkl, 'rb')); os.makedirs(out + '/models/textures', exist_ok=True); ship(unit, m, LOD, src, os.path.join(out, m.FILE))
    for name, (tmpl, rel) in m.GUNFILE.items(): gun(unit, name, LOD[0][2][name][2], [x[2][name][0] for x in LOD], tmpl, os.path.join(out, rel))
    for t in own_tex(unit): shutil.copyfile(os.path.join(tex, t), os.path.join(out, 'models/textures', t))


if __name__ == '__main__': main(*sys.argv[1:6])
