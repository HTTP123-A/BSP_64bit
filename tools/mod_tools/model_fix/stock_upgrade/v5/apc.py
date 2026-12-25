"""us_apc (M3 half-track) v2: the stock hull stays the structural base (stock triangles + stock texture, all LODs); the stock
track boxes and front wheels are replaced by clean procedural running gear on the stock positions:
front wheels (lathe, stock centre/radius/width), per side a track loop (front drive sprocket, rear idler, 4 road wheels in 2 bogies,
rubber band track with steel cleats), bogie frames. Texture SU_us_apc.dds = the v2 strip (tyre, wheel face, track).
python apc.py  -> _work3/us_apc/us_apc_lod{0,1,2}.npz + us_apc_diffuse.png + post.json"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, os, json, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import post, stock, round3
from PIL import Image, ImageDraw
R = 'D:/BSP_work/vehtex/'; U = 'us_apc'; W = WORK + U; os.makedirs(W, exist_ok=True)
UVT = post.UVT

def hull2d(circles, n):
    """outline (counter-clockwise in z-y) of the convex hull of circles [(z, y, r)], sampled densely"""
    pts = []
    for z, y, r in circles:
        a = np.linspace(0, 2 * np.pi, 96, endpoint=False); pts.append(np.c_[z + r * np.cos(a), y + r * np.sin(a)])
    p = np.vstack(pts); p = p[np.lexsort((p[:, 1], p[:, 0]))]
    def cross(o, a, b): return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])
    lo, up = [], []
    for q in p:
        while len(lo) >= 2 and cross(lo[-2], lo[-1], q) <= 0: lo.pop()
        lo.append(q)
    for q in p[::-1]:
        while len(up) >= 2 and cross(up[-2], up[-1], q) <= 0: up.pop()
        up.append(q)
    h = np.array(lo[:-1] + up[:-1]); h = np.r_[h, h[:1]]
    L = np.r_[0, np.cumsum(np.linalg.norm(np.diff(h, axis=0), axis=1))]; s = np.linspace(0, L[-1], n + 1)
    return np.c_[np.interp(s, L, h[:, 0]), np.interp(s, L, h[:, 1])], s

def track(xc, w, circles, n, th=0.035):
    """band track: outer tread surface, inner surface, two side walls; axis x, loop in z-y"""
    o, s = hull2d(circles, n); c = o[:-1].mean(0)
    d = o - c; nrm2 = np.gradient(o, axis=0); nrm2 = np.c_[nrm2[:, 1], -nrm2[:, 0]]; nrm2 /= np.linalg.norm(nrm2, axis=1)[:, None]
    if (nrm2 * d).sum(1).mean() < 0: nrm2 = -nrm2
    nrm2[-1] = nrm2[0]; out = o + nrm2 * th
    P, N, UV, T = [], [], [], []; base = 0; per = 0.6   # tread texture repeat length (m) along the loop
    def band(curve, nn, x0, x1, vtex, flip):
        nonlocal base
        for k, (q, m_) in enumerate(zip(curve, nn)):
            u = 2 + (s[k] / per % 1.0) * 1019
            for x, vv in ((x0, vtex[0]), (x1, vtex[1])):
                P.append([x, q[1], q[0]]); N.append([0, m_[1] * flip, m_[0] * flip]); UV.append(UVT(u, vv))
        for k in range(len(curve) - 1):
            a = base + 2 * k; T.extend([[a, a + 2, a + 1], [a + 1, a + 2, a + 3]])
        base += 2 * len(curve)
    h = w / 2; band(out, nrm2, xc - h, xc + h, (132, 251), 1); band(o, nrm2, xc - h, xc + h, (132, 251), -1)
    for sx in (-1, 1):       # side walls (thin ring between inner and outer curve)
        x = xc + sx * h
        for k in range(len(o)):
            for q in (o[k], out[k]): P.append([x, q[1], q[0]]); N.append([sx, 0, 0]); UV.append(UVT(1700, 60))
        for k in range(len(o) - 1):
            a = base + 2 * k; T.extend([[a, a + 2, a + 1], [a + 1, a + 2, a + 3]])
        base += 2 * len(o)
    P, N, T = np.array(P, float), np.array(N, float), np.array(T)
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return P, N, np.array(UV), T

def box(lo, hi, uv=(1700, 120)):
    lo, hi = np.array(lo, float), np.array(hi, float); P, N, T = [], [], []
    for ax in range(3):
        for sg in (0, 1):
            o_ = [a for a in range(3) if a != ax]; base = len(P); nn = np.zeros(3); nn[ax] = 1 if sg else -1
            for i, j in ((0, 0), (1, 0), (1, 1), (0, 1)):
                p = np.zeros(3); p[ax] = hi[ax] if sg else lo[ax]; p[o_[0]] = hi[o_[0]] if i else lo[o_[0]]; p[o_[1]] = hi[o_[1]] if j else lo[o_[1]]; P.append(p); N.append(nn)
            T += [[base, base + 1, base + 2], [base, base + 2, base + 3]]
    P, N, T = np.array(P), np.array(N), np.array(T)
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    return P, N, np.tile(UVT(*uv), (len(P), 1)), T

def main():
    sw = stock.wheels(U); P0, T0, tl, comps = stock.body_parts(U)
    cfg = json.load(open(R + U + '/cfg.json')); v2 = cfg['v2']; tb = [c for c in comps if c['id'] in v2['track_comps']]
    body_rgb = (88, 92, 70)
    im = Image.new('RGB', (2048, 2048), (60, 62, 50)); im.paste(post.strip(body_rgb), (0, post.TOP)); d = ImageDraw.Draw(im)
    # track band texture (rows 128..255 of the strip): rubber band + transverse steel cleats + centre guide teeth
    y0 = post.TOP + 128; d.rectangle([0, y0, 1023, y0 + 127], fill=(38, 37, 35))
    for k in range(24):
        x = 2 + k * 1019 / 24; d.rectangle([x, y0 + 4, x + 22, y0 + 123], fill=(70, 68, 62)); d.rectangle([x + 3, y0 + 54, x + 19, y0 + 73], fill=(95, 92, 84))
    im.save(W + '/%s_diffuse.png' % U)
    rep = dict(track_boxes=[(c['lo'].tolist(), c['hi'].tolist()) for c in tb], wheels=sw, lods={})
    round3.ROUND.clear()
    for li, (N, nt) in enumerate(zip(v2.get('wheel_segs', [40, 20, 12]), (160, 72, 28))):
        parts = []
        ws = {}
        for w in sw: ws.setdefault(round(w['z'], 2), []).append(w)
        for z, g in ws.items():
            x = float(np.mean([abs(w['x']) for w in g])); r = float(np.mean([w['r'] for w in g])); wd = float(np.mean([w['w'] for w in g])); y = float(np.mean([w['y'] for w in g]))
            for s in (-1, 1): parts.append(round3.wheel_x([s * x, y, float(np.mean([w['z'] for w in g]))], r, wd, s, N, li))
        # track units: one per stock track box, symmetric (mean |x| range)
        xl = float(np.mean([min(abs(c['lo'][0]), abs(c['hi'][0])) for c in tb])); xh = float(np.mean([max(abs(c['lo'][0]), abs(c['hi'][0])) for c in tb]))
        zl = float(np.mean([c['lo'][2] for c in tb])); zh = float(np.mean([c['hi'][2] for c in tb])); yh = float(np.mean([c['hi'][1] for c in tb]))
        Lr = zh - zl; rs, ri, rw = 0.27, 0.25, 0.19      # sprocket, idler, road wheel radius (M3: ~0.5 m sprocket, 0.4 m bogie wheels)
        th = 0.035; ys = min(yh * 0.62, 0.62)
        circles = [(zh - rs - th, ys, rs), (zl + ri + th, ys - 0.02, ri)]
        rz = [zh - 0.42 * Lr + k for k in (0.21, -0.21)] + [zl + 0.36 * Lr + k for k in (0.21, -0.21)]
        circles += [(z, rw + th, rw) for z in rz]
        xc = (xl + xh) / 2; tw = (xh - xl) * 0.92
        for s in (-1, 1):
            Pt, Nt, Ut, Tt = round3.track_band(xc, tw, circles, nt, th, 0.6); Pt[:, 0] *= s; Nt[:, 0] *= s
            if s < 0: Tt = Tt[:, [0, 2, 1]]
            parts.append((Pt, Nt, Ut, Tt))
            for (z, y, r) in circles:     # wheels inside the loop (outer face just inside the band edge)
                ww = tw * 0.8; parts.append(round3.wheel_x([s * xc, y, z], r, ww, s, N if r > 0.22 else max(8, (30, 14, 10)[li]), li, 'road', hub=li == 0, lugs=0))
            if li < 2:
                for zz in (zh - 0.42 * Lr, zl + 0.36 * Lr):   # bogie frames between each road-wheel pair
                    parts.append(box([min(s * (xc - tw * 0.2), s * (xc + tw * 0.2)), 0.16, zz - 0.25], [max(s * (xc - tw * 0.2), s * (xc + tw * 0.2)), 0.34, zz + 0.25]))
        Pv, Nv, Uv, Tv, o = [], [], [], [], 0
        for p, n, uv, tt in parts: Pv.append(p); Nv.append(n); Uv.append(uv); Tv.append(tt + o); o += len(p)
        np.savez(W + '/%s_lod%d.npz' % (U, li), P=np.vstack(Pv).astype('f4'), N=np.vstack(Nv).astype('f4'), UV=np.vstack(Uv).astype('f4'), T=np.vstack(Tv))
        rep['lods']['lod%d' % li] = int(sum(len(t) for t in Tv))
    rep['track'] = dict(x=[xl, xh], z=[zl, zh], circles=circles); rep['round'] = round3.ROUND
    json.dump(rep, open(W + '/post.json', 'w'), indent=1, default=float); print('APC', rep['lods'])
if __name__ == '__main__': main()
