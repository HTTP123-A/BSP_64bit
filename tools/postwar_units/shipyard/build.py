"""build.py UNIT OUTDIR [--tex TEXDIR] - runs the ship script for LOD 0/1/2, packs the light map, writes OUTDIR/ship.pkl (assemble.py) and OUTDIR/scene (a folder of scene.py for render.py and bake.py).
  python3 -B build.py petya work/petya --tex tex"""
import importlib, json, os, pickle, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
import kit


def run(unit, stock):
    """-> module, per LOD: (own meshes, stock meshes, elements, places, rust, guns {name: (own, stock, info)})"""
    m = importlib.import_module(unit); out = []; places = None; guns = getattr(m, 'GUNS', [])
    for L in range(3):
        k = kit.Kit(L, stock); m.build(k); G = {}
        for i, (name, fn) in enumerate(guns): q = kit.Kit(L, stock); q.major = 100000 * (i + 1); info = fn(q); G[name] = (q, info)
        if L == 0: places, dens = kit.pack(k.E + [e for q, _ in G.values() for e in q.E])
        A = k.E + [e for q, _ in G.values() for e in q.E]; lost = [e for e in A if e['key'] not in places]
        if lost: print('LOD %d: %d elements without a place in the light map' % (L, len(lost)), [(e['mat'], e['P'].mean(0).round(1).tolist()) for e in lost[:5]])
        out.append((kit.join(k.E, places), kit.join_stock(k.S), k.E, places, k.rust, {n: (kit.join(q.E, places), kit.join_stock(q.S), info, q.E) for n, (q, info) in G.items()}))
        a = sum(len(v['T']) for v in out[-1][0].values()); b = sum(len(v['T']) for v in out[-1][1].values()); print('LOD %d: %d triangles own + %d stock = %d, %d elements, vertices %d%s; guns %s' % (L, a, b, a + b, len(k.E), sum(len(v['P']) for v in out[-1][0].values()), ', light map %.1f px/m' % dens if L == 0 else '', {n: sum(len(v['T']) for o in v3[:2] for v in o.values()) for n, v3 in out[-1][5].items()}))
    return m, out


def scene(unit, m, lod, out, tex, camo=None, light=None, bake=False):
    """folder for render.py"""
    from PIL import Image
    os.makedirs(out, exist_ok=True); arr = {}; parts = []; own = ['pw_%s_c.png' % unit, camo or 'blank.png', light or 'blank.png', 'pw_%s_s.png' % unit, 'pw_%s_n.png' % unit]; Image.new('RGBA', (4, 4), (129, 129, 129, 255)).save(os.path.join(out, 'blank.png'))
    for t in own:
        s = os.path.join(tex, t); d = os.path.join(out, t)
        if os.path.exists(s): os.path.lexists(d) and os.remove(d); os.symlink(os.path.abspath(s), d)
    G = os.path.join(tex, 'stock')
    def put(g, sh, names, files, q): i = len(parts); [arr.__setitem__(k + str(i), q[v].astype(t)) for k, v, t in (('P', 'P', 'f4'), ('N', 'N', 'f4'), ('A', 'U0', 'f4'), ('B', 'U1', 'f4'), ('T', 'T', 'i4'), ('E', 'E', 'i4')) if v in q]; parts.append(dict(group='hull', item=g, shader=sh, tex=files, names=names, tris=len(q['T'])))
    for g, q in lod[0].items(): put(g, 'ship.mshd', own, own, q)
    E = list(lod[2]); move = lambda q, W, n: dict(q, P=q['P'] @ W[0] + W[1], N=q['N'] @ W[0], **({'E': q['E'] + n} if 'E' in q else {}))
    for i, (name, (o_, s_, info, e_)) in enumerate(lod[5].items()):    # for the bake every gun stands by itself, else on its slots
        for W in ([(kit.rot(0), kit.V(200 + 50 * i, 0, 0))] if bake else [(kit.rot(y), kit.V(*m.SLOTS[n])) for n, (g, y) in m.MOUNTS.items() if g == name]):
            for g, q in o_.items(): put(name, 'ship.mshd', own, own, move(q, W, len(E)))
        E += e_
    import atlas, ship_gun_models as S
    for (g, tx, sh), q in lod[1].items():
        fs = []
        for t in tx:
            b = os.path.splitext(t)[0].lower(); d = b.replace(' ', '_') + '.png'
            if not os.path.exists(os.path.join(out, d)):
                s = next((FILES.get('models/textures/' + b + e) for e in ('.dds', '.tga') if FILES.get('models/textures/' + b + e)), None)
                if s: im = Image.open(s).convert('RGBA'); im.thumbnail((1024, 1024)); im.save(os.path.join(out, d), compress_level=1)
            fs.append(d if os.path.exists(os.path.join(out, d)) else None)
        put(g, sh, list(tx), fs, q)
    np.savez(os.path.join(out, 'mesh.npz'), **arr); json.dump(dict(parts=parts, flat=[bool(e['flat']) for e in E], places=[list(lod[3].get(e['key'], (0, 0)))[:2] for e in E], rust=lod[4]), open(os.path.join(out, 'parts.json'), 'w'))


if __name__ == '__main__':
    a = sys.argv; opt = lambda k, d: a[a.index(k) + 1] if k in a else d; unit, out = a[1], a[2]; tex = opt('--tex', 'tex'); stock = pickle.load(open(opt('--stock', 'stock.pkl'), 'rb')); sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(HERE)), 'checks')); import ship_gun_models
    FILES = ship_gun_models.Files(opt('--game', os.path.expanduser('~/bsp_ci/game_data_b2015')), []); os.makedirs(out, exist_ok=True); m, L = run(unit, stock); pickle.dump([(x[0], x[1], {n: v[:3] for n, v in x[5].items()}) for x in L], open(os.path.join(out, 'ship.pkl'), 'wb'))
    if '--noscene' in a: sys.exit()
    for i in range(3): scene(unit, m, L[i], os.path.join(out, 'scene%d' % i), tex, *(('pw_%s_w.png' % unit, 'pw_%s_l.png' % unit) if os.path.exists(os.path.join(tex, 'pw_%s_l.png' % unit)) and '--plain' not in a else ()))
    if '--plain' in a: scene(unit, m, L[0], os.path.join(out, 'scene0'), tex, bake=True)
