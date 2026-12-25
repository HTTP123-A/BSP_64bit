"""v4 item 2 checks (imported by check2.py): Ka-Chi texture tone + single snorkel. Active only for units whose merged cfg has hook 'kachi4'.
checks(u, P, T):
  tone     - overlay DDS sampled with the overlay mmod LOD0 UVs on the Tripo body faces (UV inside the 2048x1792 Tripo area, normal y > -0.3),
             painted texels (lum >= 6), area-weighted; same rule on the stock body (kachi4.stock_samples):
             luminance p25/p50/p75 within +-15 % of stock, hue of the mean colour within 15 deg, saturation >= 0.6 x stock
  snorkel  - behind the turret (z -4.2..-1.2, |x| < 1.3) every triangle reaching y >= 3.0 is rasterised (x, z, 4 cm cells): exactly one
             stack footprint; its horizontal vertex rings (>= 24 verts at one height that close a circle; >= 3 needed) are all centred within 5 cm of
             the stock snorkel (stock stack comp centre), radial rms <= 2 % r, angular gaps <= 12.5 deg (30+ segments); it sits on the deck:
             lowest ring vs the surface under a circle at 1.3 x the largest ring radius within -8..+5 cm
plants(u, P, T): tone 'v3 texture' (overlay_v3 mmod + DDS), tone 'darkened x0.75', snorkel 'second stack' (copy at x + 1.3 m),
  'offset' (snorkel moved 8 cm along z), 'v3 merged stack' (overlay_v3 LOD0 geometry) -> each must FAIL"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import json, numpy as np
from PIL import Image
from scipy import ndimage
import mmodio, kachi4
OVL3 = 'D:/BSP_work/models_1222/stock_upgrade/overlay_v3/'     # the shipped v3 files (plants)

def applicable(u):
    try: return 'kachi4' in merged(json.load(open(R + u + '/cfg.json'))).get('hooks', [])
    except Exception: return False

def su_lod0(ovl, u):
    """LOD0 SU_ subsets of <ovl> mmod (same traversal as check2.body) with UV and vertex normals"""
    m = mmodio.Model(ovl + 'models/vehicles/%s.mmod' % u); Ps, Us, Ns, Ts, o = [], [], [], [], 0
    for it in m.items:
        if any(k in it['name'].lower() for k in (':lod 4', ':layer')): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name != 'Mesh': continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c); L = lods[0] if lods else (0, 1, 0, len(subs) - 1)
            for si in range(L[2], L[3] + 1):
                s = subs[si]
                if not s['tex'][0][1].startswith('SU_'): continue
                _, a, _, _ = mmodio.decode_stream(*st[s['stream']]); T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
                u_ = np.unique(T); rm = np.full(len(a['p']), -1); rm[u_] = np.arange(len(u_))
                Ps.append(a['p'][u_, :3]); Us.append(a['u0'][u_, :2]); Ns.append(a['n'][u_, :3]); Ts.append(rm[T] + o); o += len(u_)
    return np.vstack(Ps), np.vstack(Us), np.vstack(Ns), np.vstack(Ts)

def body_tone(P, UV, N, T, img):
    body = (UV[T][:, :, 1].max(1) < kachi4.TOP / kachi4.S - 1e-4) & (UV[T][:, :, 1].min(1) >= 0)
    n = kachi4.face_n(P, T, N); T = T[body & (n[:, 1] > -0.3)]
    return kachi4.stats(*kachi4.painted(*kachi4.sample(P, UV, T, img)))

def tone_verdict(s, st):
    rel = [s['p'][i] / st['p'][i] - 1 for i in (1, 2, 3)]; dh = abs((s['hue'] - st['hue'] + 180) % 360 - 180)
    ok = all(abs(r) <= 0.15 for r in rel) and dh <= 15 and s['sat'] >= 0.6 * st['sat']
    info = 'p25/50/75 %s vs stock %s (%s %%), hue %.0f vs %.0f, sat %.2f vs %.2f, meanRGB %s vs %s' % (
        [round(x, 1) for x in s['p'][1:4]], [round(x, 1) for x in st['p'][1:4]], '/'.join('%+.0f' % (100 * r) for r in rel),
        s['hue'], st['hue'], s['sat'], st['sat'], [round(x) for x in s['rgb']], [round(x) for x in st['rgb']])
    return ok, info

def stock_stats(): return kachi4.stats(*kachi4.stock_samples())

def load_dds(ovl, u): return np.asarray(Image.open(ovl + 'models/textures/SU_%s.dds' % u).convert('RGB')).astype('f4')

def stack_check(P, T):
    pl = kachi4.stock_place(); sx, sz = (0.0 if abs(pl['x']) < 0.05 else pl['x']), pl['z']
    C = P[T].mean(1); my = P[T][:, :, 1].max(1)
    reg = (C[:, 2] > -4.2) & (C[:, 2] < -1.2) & (np.abs(C[:, 0]) < 1.3) & (my >= 3.0)
    if not reg.any(): return False, 'no stack (nothing reaches y 3.0 behind the turret)'
    pts = np.vstack([P[T[reg]].reshape(-1, 3), C[reg], ((P[T[reg][:, 0]] + P[T[reg][:, 1]]) / 2), ((P[T[reg][:, 1]] + P[T[reg][:, 2]]) / 2), ((P[T[reg][:, 2]] + P[T[reg][:, 0]]) / 2)])
    pts = pts[pts[:, 1] >= 2.6]; g = 0.04; x0, z0 = -1.4, -4.4; img = np.zeros((int(2.8 / g) + 1, int(3.4 / g) + 1), bool)
    ix = np.clip(((pts[:, 0] - x0) / g).astype(int), 0, img.shape[0] - 1); iz = np.clip(((pts[:, 2] - z0) / g).astype(int), 0, img.shape[1] - 1); img[ix, iz] = True
    lab, n = ndimage.label(ndimage.binary_dilation(img, iterations=2)); sz_ = ndimage.sum(np.ones_like(lab), lab, np.arange(1, n + 1)); comps = [k + 1 for k in range(n) if sz_[k] >= 20]
    if len(comps) != 1: return False, '%d stacks behind the turret (want 1)' % len(comps)
    fm = lab == comps[0]; vx = np.clip(((P[:, 0] - x0) / g).astype(int), 0, img.shape[0] - 1); vz = np.clip(((P[:, 2] - z0) / g).astype(int), 0, img.shape[1] - 1)
    inside = fm[vx, vz] & (P[:, 0] > x0) & (P[:, 2] > z0) & (P[:, 1] > 2.3)
    rings = []      # horizontal vertex rings (same y within 5 mm, >= 24 verts) that close a circle (gap < 30 deg, rms < 5 %)
    key = np.round(P[:, 1] * 200).astype(int)
    def fit(x, z):
        A = np.c_[x, z, np.ones(len(x))]; sol = np.linalg.lstsq(A, x ** 2 + z ** 2, rcond=None)[0]
        cx, cz = sol[0] / 2, sol[1] / 2; return cx, cz, np.sqrt(max(sol[2] + cx ** 2 + cz ** 2, 1e-9))
    for k in np.unique(key[inside]):
        sel = np.where(inside & (key == k))[0]
        if len(sel) < 24: continue
        cx, cz, r = fit(P[sel, 0], P[sel, 2]); rad = np.hypot(P[sel, 0] - cx, P[sel, 2] - cz); o = np.argsort(rad)
        for grp in np.split(sel[o], np.where(np.diff(rad[o]) > 0.01)[0] + 1):     # concentric rings at one height (cowl lip, pipe + skirt)
            if len(grp) < 24: continue
            x, z = P[grp, 0], P[grp, 2]; cx, cz, r = fit(x, z); rad = np.hypot(x - cx, z - cz)
            rms = np.sqrt(np.mean((rad - r) ** 2)) / r; th = np.sort(np.arctan2(z - cz, x - cx)); gap = np.degrees(np.max(np.r_[np.diff(th), th[0] + 2 * np.pi - th[-1]]))
            if gap < 30 and rms < 0.05: rings.append((float(P[grp, 1].mean()), cx, cz, r, rms, gap))
    if len(rings) < 3: return False, '1 stack footprint but %d round rings (not a round stack)' % len(rings)
    R_ = np.array(rings); cx, cz = np.median(R_[:, 1]), np.median(R_[:, 2]); off = float(np.max(np.hypot(R_[:, 1] - sx, R_[:, 2] - sz)))
    rms, gap = float(R_[:, 4].max()), float(R_[:, 5].max()); yb = float(R_[:, 0].min())
    a = np.linspace(0, 2 * np.pi, 24, endpoint=False); rp = np.c_[cx + 1.3 * R_[:, 3].max() * np.cos(a), cz + 1.3 * R_[:, 3].max() * np.sin(a)]
    import post; ys = float(np.median(post.surface(dict(P=P, T=T), rp, 1, 1))); gapy = yb - ys
    ok = off <= 0.05 and rms <= 0.02 and gap <= 12.5 and -0.08 <= gapy <= 0.05
    return ok, '1 stack, %d rings y %.2f..%.2f, centre (%.3f, %.3f) vs stock (%.3f, %.3f): worst ring off %.3f m, ring r %.3f..%.3f, rms %.2f %% r, gap %.1f deg, base %.3f vs deck %.3f (%+.3f m)' % (
        len(rings), yb, R_[:, 0].max(), cx, cz, sx, sz, off, R_[:, 3].min(), R_[:, 3].max(), 100 * rms, gap, yb, ys, gapy)

def snorkel_verts(P):
    pl = kachi4.stock_place(); return (np.hypot(P[:, 0] - pl['x'], P[:, 2] - pl['z']) < 0.6) & (P[:, 1] > 2.47)

def checks(u, P, T):
    if not applicable(u): return []
    Pm, UV, N, Tm = su_lod0(OVL, u); okt, it = tone_verdict(body_tone(Pm, UV, N, Tm, load_dds(OVL, u)), stock_stats())
    oks, is_ = stack_check(P, T)
    return [('texture tone = stock (body texel luminance p25/p50/p75 +-15 %, mean hue +-15 deg, sat >= 0.6x)', okt, it),
            ('single round snorkel at the stock place (one stack, centre < 5 cm, round 30+ seg, on the deck)', oks, is_)]

def plants(u, P, T):
    if not applicable(u): return []
    out = []; st = stock_stats(); Pm, UV, N, Tm = su_lod0(OVL, u); img = load_dds(OVL, u)
    P3, U3, N3, T3 = su_lod0(OVL3, u); ok, info = tone_verdict(body_tone(P3, U3, N3, T3, load_dds(OVL3, u)), st); out.append(('tone v3 texture', not ok, info[:110]))
    ok, info = tone_verdict(body_tone(Pm, UV, N, Tm, img * 0.75), st); out.append(('tone darkened x0.75', not ok, info[:110]))
    sv = snorkel_verts(P); ts = sv[T].all(1); P2 = np.vstack([P, P[sv] + [1.3, 0, 0]]); mp = np.full(len(P), -1); mp[sv] = len(P) + np.arange(sv.sum())
    ok, info = stack_check(P2, np.vstack([T, mp[T[ts]]])); out.append(('snorkel second stack', not ok, info))
    P2 = P.copy(); P2[sv, 2] += 0.08; ok, info = stack_check(P2, T); out.append(('snorkel offset 8 cm', not ok, info))
    ok, info = stack_check(P3, T3); out.append(('snorkel v3 merged stack', not ok, info))
    return out
