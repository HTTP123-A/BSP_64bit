"""v4 hook 'arch4' (cfg v4.hooks): fit the Tripo wheel arches / fenders to the stock wheels (jap_aatruck: Tripo arches were made
for r 0.66 m tyres, stock wheels are r 0.49 m -> ~0.5 m gap above the tyres).
refine.after_fit (Blender frame x right, y nose, z up; after length warp + width/height fit, before straighten/symmetrize):
  per axle, the Tripo arch underside rho_a(theta) is measured around the STOCK axle (outer x range over the tyre), then every vertex
  with |x| >= x_ramp (smooth) in the arch sector is moved radially towards the axle:
    rho <= r + keep            : unchanged (axle / suspension stay)
    r + keep .. rho_a          : compressed into r + keep .. r + clear (inner skirts / wheel-well walls end just above the tyre)
    rho_a .. rho_a + band      : shifted by delta = rho_a - (r + clear) (the fender band itself, shape kept)
    rho_a + band .. + fall     : shift fades out (smoothstep) -> hood sides / brackets stretch, bed / cab stay
  delta fades out at the sector ends (theta from vertical, + = towards the nose). Monotonic in rho -> no folds.
post.cuts: body triangles inside the stock tyre volumes are cut (Tripo suspension bits that poked into the tyres).
cfg v4.arch = {clear, keep, x_ramp: [x0, x1], axles: [{th: [a0, a1], fade, band, fall}] front -> rear (sorted by nose coordinate desc)}"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
import numpy as np, json
import stock

def wheel_list(u, v2):
    """symmetric stock wheel set as post.py builds it (game frame): x (|x|), y (centre height), z (nose), r, w"""
    sw = stock.wheels(v2.get('stock_unit', u)); groups = {}
    for w in sw: groups.setdefault(round(w['z'], 2), []).append(w)
    out = []
    for z, ws in sorted(groups.items()):
        out.append(dict(x=float(np.mean([abs(w['x']) for w in ws])), y=float(np.mean([w['y'] for w in ws])), z=float(np.mean([w['z'] for w in ws])),
                        r=float(np.mean([w['r'] for w in ws])), w=float(np.mean([w['w'] for w in ws]))))
    return out

def sstep(t):
    t = np.clip(t, 0, 1); return t * t * (3 - 2 * t)

def arch_profile(P, ya, zc, r, x0, x1, bins, rmin):
    """underside of the arch: min radius (> rmin) of vertices with |x| in [x0, x1] per angle bin (deg from vertical, + = nose)"""
    m = (np.abs(P[:, 0]) >= x0) & (np.abs(P[:, 0]) <= x1)
    d = P[m]; rho = np.hypot(d[:, 1] - ya, d[:, 2] - zc); th = np.degrees(np.arctan2(d[:, 1] - ya, d[:, 2] - zc)); out = []
    for b in bins:
        s = (np.abs(th - b) < 4) & (rho > rmin)
        out.append(float(rho[s].min()) if s.any() else np.nan)
    out = np.array(out)
    # running median over 3 bins (single stray verts), gaps filled by interpolation
    ok = np.isfinite(out)
    if ok.sum() >= 2: out = np.interp(bins, bins[ok], out[ok])
    sm = out.copy()
    for i in range(1, len(out) - 1): sm[i] = np.median(out[i - 1:i + 2])
    return sm

def after_fit(u, P, F, UV, v2, rep):
    cf = v2.get('arch')
    if not cf: return P, F, UV
    wl = sorted(wheel_list(u, v2), key=lambda w: -w['z']); P0 = P.copy(); P = P.copy(); log = []; drop = np.zeros(len(F), bool)
    clear = cf.get('clear', 0.07); keep = cf.get('keep', 0.05); xr = cf.get('x_ramp', [0.56, 0.64])
    for w, ac in zip(wl, cf['axles']):
        if ac.get('mode', 'shrink') != 'shrink': continue
        ya, zc, r = w['z'], w['y'], w['r']          # game z (nose) = blender y; game y (up) = blender z
        clear = ac.get('clear', cf.get('clear', 0.07))
        bins = np.arange(-120, 121, 5.0)
        x0 = w['x'] + w['w'] / 2 - ac.get('lip_in', 0.12); x1 = x0 + 0.5    # outer fender lip = the arch edge seen from the side
        prof = arch_profile(P, ya, zc, r, x0, x1, bins, r + 0.02)
        a0, a1 = ac['th']; fade = ac.get('fade', 20)
        prof = np.where(bins > a1, np.interp(a1, bins, prof), np.where(bins < a0, np.interp(a0, bins, prof), prof))   # hold beyond the sector
        wth_b = sstep((bins - (a0 - fade)) / fade) * sstep(((a1 + fade) - bins) / fade)
        delta_b = np.clip(prof - (r + clear), 0, cf.get('max_delta', 0.5)) * wth_b
        d = P[:, 1] - ya; e = P[:, 2] - zc; rho = np.hypot(d, e); th = np.degrees(np.arctan2(d, e))
        rk = r + keep; ra = np.interp(th, bins, prof); dl = np.interp(th, bins, delta_b)
        band = ac.get('band', 0.15); fall = ac.get('fall', 0.3)
        if ac.get('band_out'):   # outboard of the hood side (x >= band_x) everything above the fender moves with it (lamp ears, beads)
            bx = ac.get('band_x', [0.68, 0.73]); bt = ac.get('band_th', [-20, -5])
            band = band + (ac['band_out'] - band) * sstep((np.abs(P[:, 0]) - bx[0]) / (bx[1] - bx[0])) * sstep((th - bt[0]) / (bt[1] - bt[0]))
        s = np.where(rho <= rk, 0.0, np.where(rho < ra, dl * (rho - rk) / np.maximum(ra - rk, 1e-6), dl))
        out = rho > ra + band; s = np.where(out, dl * (1 - sstep((rho - ra - band) / fall)), s)
        wx = sstep((np.abs(P[:, 0]) - xr[0]) / (xr[1] - xr[0])); s = s * wx
        if ac.get('z_keep'):   # bed above the rear fender / hood side + louvres above the front fender stay (optionally only inboard of z_keep_x)
            kz = sstep((P[:, 2] - ac['z_keep'][0]) / (ac['z_keep'][1] - ac['z_keep'][0]))
            if ac.get('z_keep_x'): kz = kz * (1 - sstep((np.abs(P[:, 0]) - ac['z_keep_x'][0]) / (ac['z_keep_x'][1] - ac['z_keep_x'][0])))
            s = s * (1 - kz)
        s = np.minimum(s, np.maximum(rho - rk, 0) * 0.999)       # never past the keep radius
        k = rho > 1e-6; f = np.where(k, (rho - s) / np.maximum(rho, 1e-6), 1.0)
        P[:, 1] = ya + d * f; P[:, 2] = zc + e * f
        if ac.get('smooth'):   # transition (apron) vertices: Laplacian smoothing with the fully moved / unmoved ones fixed -> no shards
            from scipy.sparse import coo_matrix
            sm = ac['smooth']; frac = s / np.maximum(dl * wx, 1e-6); sec = (dl > 0.02) & (wx > 0.01)
            tv = sec & (frac > sm.get('lo', 0.03)) & (frac < sm.get('hi', 0.97))
            e = np.r_[F[:, [0, 1]], F[:, [1, 2]], F[:, [2, 0]]]; e = np.r_[e, e[:, ::-1]]
            A = coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), (len(P), len(P))).tocsr(); A.data[:] = 1; deg = np.asarray(A.sum(1)).ravel()
            for _ in range(sm.get('it', 10)):
                Q = A @ P / np.maximum(deg, 1)[:, None]; P[tv] = P[tv] + sm.get('lam', 0.5) * (Q[tv] - P[tv])
            rep.setdefault('arch4_smoothed', []).append(int(tv.sum()))
        if ac.get('flat_uv'):   # faces stretched into the new apron/hood-skirt get one plain paint texel (no smeared stripes)
            fu = ac['flat_uv']; uv0 = np.asarray(fu['uv'], float)
            A0 = np.linalg.norm(np.cross(P0[F[:, 1]] - P0[F[:, 0]], P0[F[:, 2]] - P0[F[:, 0]]), axis=1)
            A1 = np.linalg.norm(np.cross(P[F[:, 1]] - P[F[:, 0]], P[F[:, 2]] - P[F[:, 0]]), axis=1)
            st = (A1 > fu.get('ratio', 2.5) * A0 + 1e-5) & (np.abs(P0[F, 0]).mean(1) > xr[0])
            if ac.get('smooth'): st |= tv[F].any(1)      # every apron face (smoothed transition)
            if fu.get('min_lum'):    # only the light (painted, outer) faces; the dark wheel-well walls stay dark
                from PIL import Image
                from paths5 import WORK
                im = np.asarray(Image.open(WORK + u + '/tex.png').convert('L')).astype(float); h_, w_ = im.shape; m_ = UV.mean(1)
                lum = im[np.clip(((1 - m_[:, 1]) * h_).astype(int), 0, h_ - 1), np.clip((m_[:, 0] * w_).astype(int), 0, w_ - 1)]; st &= lum > fu['min_lum']
            UV = UV.copy(); UV[st] = uv0
            rep.setdefault('arch4_flat_uv', []).append([int(st.sum()), [float(v) for v in uv0]])
        if ac.get('drop_stretched'):   # faces that only tied the fender to the bed get stretched into webs -> dropped (brackets added in post)
            near = (np.hypot(P0[F, 1] - ya, P0[F, 2] - zc) < ac['drop_stretched'][2]).all(1)
            for a, b in ((0, 1), (1, 2), (2, 0)):
                l0 = np.linalg.norm(P0[F[:, a]] - P0[F[:, b]], axis=1); l1 = np.linalg.norm(P[F[:, a]] - P[F[:, b]], axis=1)
                drop |= near & (l1 - l0 > ac['drop_stretched'][0]) & (l1 > ac['drop_stretched'][1] * l0)
        sel = (np.abs(bins) <= 60)
        log.append(dict(axle_y=ya, r=r, arch_before_top=float(np.interp(0, bins, prof)), delta_top=float(np.interp(0, bins, delta_b)),
                        prof={int(b): round(float(p), 3) for b, p in zip(bins[sel], prof[sel])}, moved=int((s > 0.005).sum()), max_shift=float(s.max())))
    F, UV = F[~drop], UV[~drop]; rep['arch4_dropped_faces'] = int(drop.sum())
    rep['arch4'] = log; print('ARCH4', json.dumps([{k: (round(v, 3) if isinstance(v, float) else v) for k, v in l.items() if k != 'prof'} for l in log]))
    return P, F, UV

def refine_end(u, P, F, UV, v2, rep):
    """mode 'mudguard' axles: the Tripo fender region (cut_box, Blender frame on |x|) is removed before decimation"""
    cf = v2.get('arch')
    if not cf: return P, F, UV
    C = P[F].mean(1); G = np.c_[np.abs(C[:, 0]), C[:, 1], C[:, 2]]; kill = np.zeros(len(F), bool)
    for ac in cf['axles']:
        if ac.get('cut_box'): b = np.asarray(ac['cut_box'], float); kill |= ((G >= b[:3]) & (G <= b[3:])).all(1)
    rep['arch4_cut_tris'] = int(kill.sum()); F, UV = F[~kill], UV[~kill]
    u_, inv = np.unique(F, return_inverse=True); return P[u_], inv.reshape(F.shape), UV

def below_body(b0, x, z, y0):
    """lowest body surface above height y0 at game (x, z) (vertical ray up), None if nothing"""
    P, T = b0['P'], b0['T']; A, B, C = P[T[:, 0]], P[T[:, 1]], P[T[:, 2]]
    v0 = np.c_[B[:, 0] - A[:, 0], B[:, 2] - A[:, 2]]; v1 = np.c_[C[:, 0] - A[:, 0], C[:, 2] - A[:, 2]]; v2_ = np.c_[x - A[:, 0], z - A[:, 2]]
    den = v0[:, 0] * v1[:, 1] - v1[:, 0] * v0[:, 1]; ok = np.abs(den) > 1e-12; den = np.where(ok, den, 1)
    b1 = (v2_[:, 0] * v1[:, 1] - v1[:, 0] * v2_[:, 1]) / den; b2 = (v0[:, 0] * v2_[:, 1] - v2_[:, 0] * v0[:, 1]) / den
    hit = ok & (b1 >= 0) & (b2 >= 0) & (b1 + b2 <= 1); hy = A[:, 1] + b1 * (B[:, 1] - A[:, 1]) + b2 * (C[:, 1] - A[:, 1])
    h = hy[hit & (hy > y0)]; return float(h.min()) if len(h) else None

def arc_band(c, R, th, x0, x1, uv, t=0.012):
    """curved mudguard: band of radius R (inner face) around the axle (game x axis) from angle th[0] to th[-1] (deg from vertical,
    + = nose), extruded x0..x1; closed thin shell (inner face, outer face R + t, two end caps, two side edges)"""
    a = np.radians(np.asarray(th, float)); n = len(a); P, N, T = [], [], []
    def ring(rr, xx): return np.c_[np.full(n, xx), c[1] + rr * np.cos(a), c[2] + rr * np.sin(a)]
    def strip(p0, p1, n0, n1):
        b = len(P); P.extend(p0); P.extend(p1); N.extend(n0); N.extend(n1)
        for i in range(n - 1): T.extend([[b + i, b + n + i, b + i + 1], [b + i + 1, b + n + i, b + n + i + 1]])
    rad = np.c_[np.zeros(n), np.cos(a), np.sin(a)]
    strip(ring(R, x0), ring(R, x1), -rad, -rad)                       # underside (faces the tyre)
    strip(ring(R + t, x0), ring(R + t, x1), rad, rad)                 # top
    for xx, sx in ((x0, -1), (x1, 1)):                                # side edges
        nn = np.tile([sx, 0, 0], (n, 1)).astype(float); strip(ring(R, xx), ring(R + t, xx), nn, nn)
    for i, sg in ((0, -1), (n - 1, 1)):                               # end caps
        tg = np.array([0, -np.sin(a[i]), np.cos(a[i])]) * sg; b = len(P)
        P.extend([[x0, c[1] + R * np.cos(a[i]), c[2] + R * np.sin(a[i])], [x1, c[1] + R * np.cos(a[i]), c[2] + R * np.sin(a[i])],
                  [x1, c[1] + (R + t) * np.cos(a[i]), c[2] + (R + t) * np.sin(a[i])], [x0, c[1] + (R + t) * np.cos(a[i]), c[2] + (R + t) * np.sin(a[i])]])
        N.extend([tg] * 4); T.extend([[b, b + 1, b + 2], [b, b + 2, b + 3]])
    P, N, T = np.array(P, float), np.array(N, float), np.array(T)
    d = (np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]) * N[T].sum(1)).sum(1); T[d < 0] = T[d < 0][:, [0, 2, 1]]
    import post
    return P, N, np.tile(post.UVT(*uv), (len(P), 1)), T

def parts(u, li, v2, b0, pr):
    """mode 'mudguard' axles: clean curved mudguard per side sized to the stock wheel (r + clear), outer lip, brackets up to the body"""
    cf = v2.get('arch')
    if not cf: return []
    import apc
    wl = sorted(pr['wheels'], key=lambda w: -w['z']); out = []
    for w, ac in zip(wl, cf['axles']):
        if ac.get('mode') != 'mudguard': continue
        R = w['r'] + ac.get('clear', cf.get('clear', 0.07)); xi = w['x'] - w['w'] / 2 - ac.get('x_pad', [0.03, 0.04])[0]; xo = w['x'] + w['w'] / 2 + ac.get('x_pad', [0.03, 0.04])[1]
        th = np.linspace(ac['th'][0], ac['th'][1], (ac.get('segs', [36, 14, 6])[li]) + 1); c = [0, w['y'], w['z']]
        lipw = ac.get('lip', 0.05)
        for s in (-1, 1):
            a, b = sorted([s * xi, s * xo]); P, N, U, T = arc_band(c, R, th, a, b, (1900, 60)); out.append((P, N, U, T))
            if li == 0:     # outer rim: the outer edge raised into a bead (rolled edge of a pressed mudguard)
                xl0, xl1 = sorted([s * (xo - 0.014), s * (xo + 0.004)]); out.append(arc_band(c, R - 0.004, th, xl0, xl1, (1900, 60), t=lipw))
            for ang in (ac.get('brackets', [-35, 35]) if li < 2 else []):      # flat stays from the mudguard top up to the body underside
                ar = np.radians(ang); zb = w['z'] + (R + 0.012) * np.sin(ar); yb = w['y'] + (R + 0.006) * np.cos(ar)
                for xb in (w['x'] - w['w'] / 4, w['x'] + w['w'] / 4):
                    yt = below_body(b0, s * xb, zb, yb + 0.02)
                    if yt is None or yt - yb > 0.8: continue
                    x0b, x1b = sorted([s * (xb - 0.02), s * (xb + 0.02)])
                    out.append(apc.box([x0b, yb - 0.01, zb - 0.025], [x1b, yt + 0.01, zb + 0.025], uv=(1600, 60)))
                    if li == 0: pr.setdefault('arch4_brackets', []).append([s * xb, yb, zb, yt])
        if li == 0: pr.setdefault('arch4_mudguards', []).append(dict(z=w['z'], y=w['y'], R=R, th=list(ac['th']), x=[xi, xo]))
    return out

def cuts(u, li, v2, b0, pr):
    """body triangles whose centroid lies inside a stock tyre (Tripo suspension bits poking into the procedural tyres)"""
    cf = v2.get('arch')
    if not cf or not cf.get('cut_tyre', True): return []
    out = []
    for w in pr['wheels']:
        out.append(dict(cyl=[w['x'], w['y'], w['z']], axis=[1, 0, 0], r=w['r'] + cf.get('cut_pad', 0.01), a=[-w['w'] / 2 - 0.02, w['w'] / 2 + 0.02], mirror=True))
    return out
