"""slotview.py MMOD out.png [title] (pwunits; labels = {slot: platform name}, '-' = slot without a platform) - ship check sheet: top heightmap + side profile of the LOD0 hull with every slot (number) and prop/rudder."""
import sys, numpy as np
import os
sys.path.insert(0, os.environ.get('PW_MMOD_TOOLS') or os.path.join(os.path.dirname(os.path.abspath(__file__)), 'converter'))   # mmodio of the conversion
import mmodio, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt

def hull_points(m):
    res = m.root.one('Resource').kids; out = []; parts = []
    for it in m.items:
        if 'fizika' in it['name'].lower() and 'ep_fizika' not in it['name'].lower(): continue   # wreck / debris: hidden until the bridge is destroyed
        for r in it['res']:
            c = res[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            use = range(lods[0][2], lods[0][3] + 1) if lods else range(len(subs))
            for si in use:
                s = subs[si]; _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
                if not len(T): continue
                P = a['p'][:, :3]
                P = P if c.name.lower() == 'matrixindexedmesh' else mmodio.xf(P, it['w'])[:, :3]
                nm = it['name'].lower()
                (parts if any(k in nm for k in ('prop', 'rudder', 'csavar')) else out).append((it['name'], P[T.reshape(-1, 3)]))
    return out, parts

def slots(m):
    res = m.root.one('Resource').kids; out = []
    for it in m.items:
        for r in it['res']:
            c = res[r]
            if c.name == 'Aux':
                d = c.one('Identifier').data; k = mmodio._str(d, 0)[0]
                if k in ('slot', 'kemeny', 'zaszlo'):
                    n = int.from_bytes(d[4 + len(k):8 + len(k)], 'little') if len(d) >= 8 + len(k) else 0
                    P = mmodio.xf(np.frombuffer(c.one('Points').data, '<f4').reshape(-1, 3).astype('f8'), it['w'])[:, :3]
                    out.append((k, n, P[0]))
    return out

def sheet(path, png, title='', labels=None):
    labels = labels or {}
    from matplotlib.collections import PolyCollection
    m = mmodio.Model(path); H, parts = hull_points(m); F = np.vstack([p for _, p in H]); S = slots(m)
    N = np.cross(F[:, 1] - F[:, 0], F[:, 2] - F[:, 0]); N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
    hmax = max(8, np.percentile(F[:, :, 1], 97)); cm = plt.get_cmap('viridis')
    fig, ax = plt.subplots(2, 1, figsize=(26, 13))
    def draw(a, ix, iy, depth, light):
        o = np.argsort(depth); sh = 0.35 + 0.65 * np.abs(N[o] @ light)
        col = cm(np.clip(F[o, :, 1].mean(1) / hmax, 0, 1))[:, :3] * sh[:, None]
        a.add_collection(PolyCollection(F[o][:, :, [ix, iy]], facecolors=col, edgecolors='none', antialiased=False))
        a.set_xlim(F[:, :, 2].min() - 2, F[:, :, 2].max() + 2); a.set_aspect('equal'); a.grid(True, lw=0.3, color='w')
        a.set_xticks(np.arange(np.floor(F[:, :, 2].min() / 5) * 5, F[:, :, 2].max() + 5, 5))
    a = ax[0]; draw(a, 2, 0, F[:, :, 1].max(1), np.array([0.3, 0.9, 0.3])); a.set_ylim(F[:, :, 0].min() - 1, F[:, :, 0].max() + 1)
    a.set_title('%s  TOP (x beam vs z length; colour = height, bow right)' % title)
    b = ax[1]; draw(b, 2, 1, -F[:, :, 0].min(1), np.array([0.9, 0.3, 0.3])); b.set_ylim(min(-6, F[:, :, 1].min() - 1), F[:, :, 1].max() + 1); b.set_title('SIDE (z vs y, seen from +x)')
    b.axhline(0, color='c', lw=0.8)
    for _, q in parts: q = q.reshape(-1, 3); b.scatter(q[:, 2], q[:, 1], c='m', s=2); a.scatter(q[:, 2], q[:, 0], c='m', s=2)
    for k, n, q in S:
        col = 'r' if k == 'slot' else 'orange'
        a.plot(q[2], q[0], 'o', mfc='none', mec=col, ms=9, mew=2); a.text(q[2] + .4, q[0] + .4, ('%d %s' % (n, labels.get(n, '-')) if k == 'slot' else k[0]), color=col, fontsize=8, weight='bold')
        b.plot(q[2], q[1], 'o', mfc='none', mec=col, ms=9, mew=2); b.text(q[2] + .4, q[1] + .4, str(n) if k == 'slot' else k[0], color=col, fontsize=9, weight='bold')
    fig.tight_layout(); fig.savefig(png, dpi=80); print(png)

if __name__ == '__main__':
    sheet(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else '')
