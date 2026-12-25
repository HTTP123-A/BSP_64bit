"""gallery.py guns|props OUTDIR --game DIR [--ships a.mmod,b.mmod] [--ids 6,217] - the stock parts on a grid, a scene folder for render.py; the list of what stands where is printed.
props = connected pieces of the deck fittings (textures bm*, cm*, am*) of the stock ships, one of each texture."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
import scene, mmodio


def split(P, T, tol=1e-3):
    """triangles -> connected pieces (list of index arrays)"""
    w = np.unique(np.round(P / tol).astype(np.int64), axis=0, return_inverse=True)[1].ravel(); lab = np.arange(w.max() + 1); W = w[T]
    while True:
        m = lab[W].min(1); new = lab.copy(); np.minimum.at(new, W.ravel(), np.repeat(m, 3)); new = new[new]
        if (new == lab).all(): break
        lab = new
    c = lab[W[:, 0]]; return [np.flatnonzero(c == k) for k in np.unique(c)]


def groups(P, T, near=0.12):
    """pieces whose boxes lie within `near` of each other are one fitting"""
    L = split(P, T); B = np.array([np.r_[P[T[t]].reshape(-1, 3).min(0) - near / 2, P[T[t]].reshape(-1, 3).max(0) + near / 2] for t in L]); g = np.arange(len(L))
    for _ in range(30):
        ov = (B[:, None, :3] <= B[None, :, 3:]).all(2) & (B[None, :, :3] <= B[:, None, 3:]).all(2); new = np.array([g[ov[i]].min() for i in range(len(L))])
        if (new == g).all(): break
        g = new
    return [np.concatenate([L[i] for i in np.flatnonzero(g == k)]) for k in np.unique(g)]


def write(out, items, files, tex=1024):
    from PIL import Image
    os.makedirs(out, exist_ok=True); arr = {}; parts = []; seen = {}
    for i, (g, sh, tx, P, N, U0, U1, T) in enumerate(items):
        for k, v in (('P', P), ('N', N), ('A', U0), ('B', U1), ('T', T)): arr['%s%d' % (k, i)] = v.astype('f4') if k != 'T' else v.astype('i4')
        for t in tx:
            b = os.path.splitext(t)[0].lower()
            if b in seen: continue
            q = next((files.get('models/textures/' + b + e) for e in ('.dds', '.tga') if files.get('models/textures/' + b + e)), None); seen[b] = None
            if q: im = Image.open(q).convert('RGBA'); im.thumbnail((tex, tex)); seen[b] = b.replace(' ', '_') + '.png'; im.save(os.path.join(out, seen[b]), compress_level=1)
        parts.append(dict(group='hull', item=g, shader=sh, tex=[seen.get(os.path.splitext(t)[0].lower()) for t in tx], names=tx, tris=len(T)))
    np.savez(os.path.join(out, 'mesh.npz'), **arr); json.dump(dict(parts=parts), open(os.path.join(out, 'parts.json'), 'w'))


def main():
    a = sys.argv; opt = lambda k, d=None: a[a.index(k) + 1] if k in a else d
    import ship_gun_models as S
    f = S.Files(opt('--game'), []); items = []; x = z = row = 0.0; per = int(opt('--per', '8')); n = 0

    def place(name, L):
        nonlocal x, z, row, n
        A = np.vstack([l[3] for l in L]); lo, hi = A.min(0), A.max(0); s = hi - lo
        if n and n % per == 0: x = 0; z -= row + 1.0; row = 0
        off = np.array([x - lo[0], -lo[1], z - hi[2]])
        for g, sh, tx, P, N, U0, U1, T in L: items.append((name, sh, tx, P + off, N, U0, U1, T))
        print('%-3d row %d col %d  %-40s size %.2f x %.2f high x %.2f long, %d triangles' % (n, n // per, n % per, name, s[0], s[1], s[2], sum(len(l[7]) for l in L))); x += s[0] + 0.8; row = max(row, s[2]); n += 1
    if a[1] == 'guns':
        dev, _ = S.read_data(f)
        for i in opt('--ids').split(','):
            d = dev[float(i)]; p = f.get(d['Mesh'].replace('\\', '/').lower())
            if p: place('%s %s %s' % (i, d.get('Name'), os.path.basename(d['Mesh'])), scene.pieces(mmodio.Model(str(p))))
    else:
        got = {}
        for s in opt('--ships').split(','):
            m = mmodio.Model(str(f.get('models/ships/' + s.lower())))
            for nm, sh, tx, P, N, U0, U1, T in scene.pieces(m):
                b = tx[0].lower() if tx else ''
                if not b.startswith(('bm', 'cm', 'am')) or b in got: continue
                G = groups(P, T); size = [np.ptp(P[T[g]].reshape(-1, 3), 0).max() for g in G]; g = G[int(np.argsort(size)[len(size) // 2])]
                u, inv = np.unique(T[g], return_inverse=True); got[b] = s; place('%s %s x%d' % (b, s, len(G)), [(nm, sh, tx, P[u], N[u], U0[u], U1[u], inv.reshape(-1, 3))])
    write(a[2], items, f)


if __name__ == '__main__': main()
