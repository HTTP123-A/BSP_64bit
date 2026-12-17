# v11_render.py - wake v10 (installed) vs v11 (physics: arm angle from Fr, r^-1/3 / r^-1/2 decay into the ambient sea, breaking crests,
# flowing wash) offline. Destroyer 30 kn, cruiser 25 kn, battleship 18 kn (top-down + low camera astern), a 3-ship column, and an animated
# close-up of a destroyer's stern wash (flow). Same port of wake_s2.hlsli as wake_turn_render.py. No game, no GPU.
# usage: python v11_render.py <out dir> [Hs]
import sys, os, math
import numpy as np
from PIL import Image, ImageDraw
import wake_turn_render as w

OUT = sys.argv[1] if len(sys.argv) > 1 else 'wake_v11_out'
w.HS = float(sys.argv[2]) if len(sys.argv) > 2 else 1.0
os.makedirs(OUT, exist_ok=True)
CLASSES = [('DD', 'destroyer 30 kn', 115.0, 12.0, 2500.0, 30.0), ('CA', 'cruiser 25 kn', 186.0, 20.0, 13000.0, 25.0), ('BB', 'battleship 18 kn', 270.0, 33.0, 45000.0, 18.0)]

def use(L, B, M): w.L, w.B, w.MASS = L, B, M

def simulate(xs, V, t_sim=60.0, dt=0.2):
    """ships at x = xs[k] at the end, heading +x at V; their paths and foam history."""
    hist = w.Hist(min(xs) - 2600.0, -1100.0, int((max(xs) - min(xs) + 2900.0) / 2.0)); paths = [None] * len(xs)
    for i in range(int(t_sim / dt) + 1):
        t = i * dt
        for k, xe in enumerate(xs):
            x = xe + V * (t - t_sim)
            if paths[k] is None: paths[k] = w.Path(x, 0.0, 1.0, 0.0, V, t)
            else: paths[k].step(x, 0.0, 1.0, 0.0, t)
            hist.step(w.prep(x, 0.0, 1.0, 0.0, V, 0.0, paths[k], t, old=False), dt, decay=(k == 0))
    return [w.prep(xe, 0.0, 1.0, 0.0, V, 0.0, paths[k], t_sim, old=False) for k, xe in enumerate(xs)], hist

# ---- the PS foam look (ocean_v5_game.hlsl V5_WAKE): streaks along the flow, lace, bubbles, age = 1 - thick / slick
def streak_axis(px, pz, ang, fp, stretch):
    a = (math.cos(ang), math.sin(ang)); warp = 3.0 * (w.noised(px / 9 + 40, pz / 9 + 40)[0] - 0.5)
    qx = (px * a[0] + pz * a[1]) * stretch; qz = (-px * a[1] + pz * a[0]) + warp
    n1 = w.noised(qx / 2.5 + 1, qz / 2.5 + 1)[0]; n2 = w.noised(qx / 1.1 + 8.3, qz / 1.1 + 8.3)[0]; n3 = w.noised(qx / 0.5 + 14.1, qz / 0.5 + 14.1)[0]
    o2, o3, o4 = (w.sm(fp, 3 * fp, c) for c in (1.1, 0.5, 0.22))
    return 0.45 * n1 + 0.28 * (0.5 + (n2 - 0.5) * o2) + 0.16 * (0.5 + (n3 - 0.5) * o3) + 0.11 * 0.5
def streak(px, pz, th, fp, age):   # wkStreakAged with th = flow angle / pi (one axis pair, nearest)
    ang = th * math.pi
    nF = streak_axis(px, pz, ang, fp, 0.3); nO = streak_axis(px, pz, ang, fp, 0.1)
    nf = 0.5 + ((1 - age) * (nF - 0.5) + age * (nO - 0.5)) / np.sqrt((1 - age) ** 2 + age ** 2)
    return np.clip((nf - 0.5) * 2.98 + 0.5, 0, 1)
def lace(F, n, fp, ex):   # wkLace
    Fe = np.clip(F, 0, 1) ** ex; v = w.sm(n - 0.30, n + 0.10, Fe) * w.sm(0.06, 0.30, F); core = w.sm(0.65, 1.0, F) * (0.75 + 0.25 * n)
    return np.maximum(v * 0.9, core) * (0.35 + 0.65 * np.clip(F * 1.5, 0, 1)) * (1 - 0.5 * w.sm(1.5, 6.0, fp))
def foam_look(px, pz, thick, brk, slick, near, armf, fp, th):
    Ft, Fn = thick, brk; age = np.clip(1 - thick / np.maximum(slick, 0.02), 0, 1)
    s1 = streak(px, pz, th, fp, age); s2 = streak(px + 61.7, pz + 61.7, th, fp, 0.25 + 0 * age)
    dT = np.clip(Ft * 1.4, 0, 1); dN = np.clip(np.maximum(Fn * 0.9, near), 0, 1)
    bub = 1 - (0.35 + 0.6 * age) * (1 - np.maximum(w.sm(0.75, 1, dT), w.sm(0.8, 1, dN))) * 0.22 * 2 * 0.85   # unresolved bubbles: their mean cover
    vt = lace(Ft, s1, fp, 0.6) * bub * (0.4 + 0.6 * dT)
    vn = np.maximum(lace(Fn * 0.9, s2, fp, 0.75) * 0.85, lace(np.clip(near, 0, 1), s2, fp, 0.5) * 0.95) * bub * (0.45 + 0.55 * dN)
    vn = np.maximum(vn, lace(armf, s2, fp, 0.75) * 0.8 * (0.5 + 0.5 * s1))
    return np.minimum(np.maximum(vt, vn), 0.92), np.clip(Ft, 0, 1) * (1 - np.minimum(np.maximum(vt, vn), 0.92))

def fields(ships, px, pz, aa):
    H = np.zeros_like(px); gx = np.zeros_like(px); gz = np.zeros_like(px); near = np.zeros_like(px); armf = np.zeros_like(px); sx = np.zeros_like(px); sz = np.zeros_like(px)
    for p in ships:
        tr = w.trail_new(p, px, pz)
        h, hx, hz = w.shipT(p, px, pz, aa, tr); fa, ax, az, ah = w.armT(p, aa, tr, px, pz)
        H += h + ah; gx += hx + ax; gz += hz + az; sx += hx; sz += hz
        near = np.maximum(near, w.near_foam(p, px, pz)); armf = np.maximum(armf, fa)
    if w.STYLE == 'v11':
        rf, rx, rz = w.ruffle(px, pz, np.hypot(sx, sz), aa); gx += rx; gz += rz; armf = np.maximum(armf, rf)
    return H, np.clip(gx, -0.3, 0.3), np.clip(gz, -0.3, 0.3), near, armf

def foam_at(ships, hist, px, pz, fp, near, armf):
    th, br, sl = hist.sample3(px, pz)
    ang = math.atan2(ships[0]['fz'], ships[0]['fx']) / math.pi % 1.0
    f, aer = foam_look(px, pz, th, br, sl, near, armf, fp, ang)
    return f, aer

def hull_pts(p):
    F = np.array([p['fx'], p['fz']]); n = np.array([F[1], -F[0]]); pts = []
    for s_ in (1, -1):
        for u in (np.linspace(0, w.L, 12) if s_ == 1 else np.linspace(w.L, 0, 12)):
            wd = float(w.halfbeam(np.array(u))) * s_
            pts.append((p['bx'] - F[0] * u + n[0] * wd, p['bz'] - F[1] * u + n[1] * wd))
    return pts

def top(ships, hist, x0, z0, sx, sz, res, label):
    nx_, nz_ = res, int(res * sz / sx)
    px, pz = np.meshgrid(x0 + (np.arange(nx_) + 0.5) * sx / nx_, z0 + sz - (np.arange(nz_) + 0.5) * sz / nz_)
    H, gx, gz, near, armf = fields(ships, px, pz, 0.6 * sx / nx_)
    foam, aer = foam_at(ships, hist, px, pz, sx / nx_, near, armf)
    nl = 1 / np.sqrt(gx * gx + 1 + gz * gz); Ld = np.array([-0.45, 0.55, 0.70]); Ld /= np.linalg.norm(Ld)
    lit = (-gx * Ld[0] + Ld[1] - gz * Ld[2]) * nl
    col = np.array([0.06, 0.20, 0.27])[None, None, :] * np.clip(1.0 + 2.6 * (lit - Ld[1]), 0.2, 2.0)[..., None]
    col = col + np.array([0.10, 0.16, 0.16])[None, None, :] * aer[..., None] * 0.6   # aerated water beside the foam
    col = col * (1 - foam[..., None]) + np.array([0.86, 0.88, 0.86])[None, None, :] * foam[..., None]
    img = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8)); d = ImageDraw.Draw(img)
    for p in ships: d.polygon([((a - x0) / sx * nx_, (z0 + sz - b) / sz * nz_) for a, b in hull_pts(p)], fill=(70, 70, 72))
    d.text((8, 6), label, fill=(255, 255, 255))
    return img

def low(ships, hist, cam, tgt, label, W=1280, Hh=720):
    cam = np.array(cam); tgt = np.array(tgt)
    fwd = tgt - cam; fwd /= np.linalg.norm(fwd); right = np.cross(fwd, [0.0, 1.0, 0.0]); right /= np.linalg.norm(right); up = np.cross(right, fwd)
    pa = 2 * math.tan(math.radians(30.0)) / W
    U, Vv = np.meshgrid((np.arange(W) + 0.5 - W / 2) * pa, (Hh / 2 - np.arange(Hh) - 0.5) * pa)
    dirs = fwd[None, None, :] + U[..., None] * right[None, None, :] + Vv[..., None] * up[None, None, :]; dirs /= np.linalg.norm(dirs, axis=2, keepdims=True)
    sea = dirs[..., 1] < -1e-3; tt = np.where(sea, -cam[1] / np.minimum(dirs[..., 1], -1e-3), 0.0)
    px = cam[0] + dirs[..., 0] * tt; pz = cam[2] + dirs[..., 2] * tt
    aa = 0.6 * tt * pa / np.sqrt(np.maximum(-dirs[..., 1], 0.03))
    H, gx, gz, near, armf = fields(ships, np.where(sea, px, 1e7), np.where(sea, pz, 1e7), np.where(sea, aa, 1.0))
    foam, aer = foam_at(ships, hist, px, pz, np.where(sea, aa / 0.6, 1.0), near, armf)
    foam = np.where(sea, foam, 0.0)
    n = np.stack([-gx, np.ones_like(gx), -gz], axis=2); n /= np.linalg.norm(n, axis=2, keepdims=True)
    fres = 0.02 + 0.98 * (1 - np.clip((n * -dirs).sum(2), 0.02, 1)) ** 5
    r = dirs - 2 * (dirs * n).sum(2)[..., None] * n
    sky = lambda d: np.array([0.62, 0.72, 0.82])[None, None, :] * (1 - 0.35 * np.clip(d[..., 1:2], 0, 1))
    sun = np.array([-0.5, 0.35, 0.8]); sun /= np.linalg.norm(sun)
    col = np.array([0.04, 0.13, 0.17])[None, None, :] * (1 - fres[..., None]) + sky(r) * fres[..., None] + (np.clip((r * sun).sum(2), 0, 1) ** 400 * 3.0)[..., None]
    col = col * (1 - foam[..., None]) + np.array([0.85, 0.87, 0.86])[None, None, :] * foam[..., None]
    fog = 1 - np.exp(-tt / 9000.0); col = col * (1 - fog[..., None]) + np.array([0.66, 0.74, 0.82])[None, None, :] * fog[..., None]
    col = np.where(sea[..., None], col, sky(dirs))
    img = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8)); d = ImageDraw.Draw(img)
    def proj(xw, zw, yw):
        q = np.array([xw, yw, zw]) - cam; zc = q @ fwd
        return (W / 2 + (q @ right) / zc / pa, Hh / 2 - (q @ up) / zc / pa)
    for p in ships:
        pts = hull_pts(p); d.polygon([proj(a, b, 0.0) for a, b in pts], fill=(60, 62, 66)); d.polygon([proj(a, b, 0.08 * w.L) for a, b in pts], fill=(88, 90, 94))
    d.text((8, 6), label, fill=(20, 20, 20))
    return img

# ---- flow close-up (wkFlow, wkWorley, wkBubbles, wkChurnFlow)
def flow(p, tr):
    x, y, age, tg = tr[0], tr[1], tr[4], tr[5]
    V = p['V']; t = np.maximum(age - 0.55 * w.L / max(V, 1.0), 0); D = 0.008 * w.B * V + 0.2; w0 = 0.6 * w.B * (1 + p['plane']); w2 = w0 * w0 + 4 * D * t
    on = w.sm(0.9 * w.L, w.L, x) * p['sw']; n = (tg[1], -tg[0])
    ux = (-tg[0] * 0.3 * V * np.exp(-t / 6.0) + n[0] * (y * 2 * D / w2)) * on; uz = (-tg[1] * 0.3 * V * np.exp(-t / 6.0) + n[1] * (y * 2 * D / w2)) * on
    return ux, uz

def worley(px, pz, cell, seed):
    qx, qz = px / cell, pz / cell; ix, iz = np.floor(qx), np.floor(qz); f1 = np.full_like(px, 9.0); idv = np.zeros_like(px)
    for dz in (-1, 0, 1):
        for dx in (-1, 0, 1):
            cx, cz = ix + dx, iz + dz; hx = w.whash(cx + seed, cz + seed); hz = w.whash(cx + seed + 17.3, cz + seed + 17.3)
            ddx = qx - (cx + 0.15 + 0.7 * hx); ddz = qz - (cz + 0.15 + 0.7 * hz); dd = ddx * ddx + ddz * ddz
            m = dd < f1; f1 = np.where(m, dd, f1); idv = np.where(m, hx * 0.618 + hz * 0.382, idv)
    return np.sqrt(f1), idv

def bubbles(px, pz, age, fp, t, ux, uz, new):
    amt = 0.35 + 0.6 * age; out = np.zeros_like(px); ph0 = w.noised(px / 7 + 3.1, pz / 7 + 3.1)[0] if new else 0.0
    for ph in (0, 1):
        f = np.mod(t + ph0 + 0.5 * ph, 1.0) if new else np.mod(t * 0.25 + 0.5 * ph, 1.0)
        wgt = 1 - np.abs(2 * f - 1); qx = px - ux * f + 37.0 * ph; qz = pz - uz * f; b = np.ones_like(px)
        for o in (0, 1):
            cell, w8 = (0.45, 1.0) if o == 0 else (0.18, 0.7); res = float(w.sm(fp, 3 * fp, cell))
            d1, idv = worley(qx, qz, cell, 3.0 + 4 * o); r = (0.10 + 0.32 * np.mod(idv * 7.13, 1.0)) * (0.7 + 0.6 * age)
            hole = (idv > 0.35) * (1 - w.sm(r - 0.06, r + 0.04, d1)); b = b * (1 - w8 * amt * (res * hole + (1 - res) * 0.22))
        out = out + wgt * b
    return out

def churn1(px, pz, a):
    n1 = w.noised(px / 4, pz / 4); n2 = w.noised(px / 1.7 + 17, pz / 1.7 + 17)
    return a * (0.6 * n1[0] + 0.4 * n2[0] - 0.5), a * (0.6 / 4 * n1[1] + 0.4 / 1.7 * n2[1]), a * (0.6 / 4 * n1[2] + 0.4 / 1.7 * n2[2])

def churn(px, pz, a, t, ux, uz, new):
    if not new: return churn1(px, pz, a)
    ph0 = w.noised(px / 7 + 3.1, pz / 7 + 3.1)[0]; o = [0.0, 0.0, 0.0]
    for ph in (0, 1):
        f = np.mod(t + ph0 + 0.5 * ph, 1.0); wg = 1 - np.abs(2 * f - 1); c = churn1(px - ux * f, pz - uz * f + 29.0 * ph, a)
        o = [o[k] + wg * c[k] for k in range(3)]
    return o

def flow_frames(p, hist, new, n=12, dt=0.1, res=0.15):
    x0, z0, sx, sz = p['bx'] - 1.6 * w.L, -40.0, 1.6 * w.L - 0.95 * w.L, 80.0
    nx_, nz_ = int(sx / res), int(sz / res)
    px, pz = np.meshgrid(x0 + (np.arange(nx_) + 0.5) * res, z0 + sz - (np.arange(nz_) + 0.5) * res)
    tr = w.trail_new(p, px, pz); ux, uz = flow(p, tr) if new else (np.zeros_like(px) + 0.25, np.zeros_like(px))
    th, br = hist.sample(px, pz); thick = np.clip(th, 0, 1); age = np.clip(1 - thick / np.maximum(thick + 0.05, 0.02), 0, 1) * 0.5
    frames = []
    for k in range(n):
        t = 100.0 + k * dt
        cb = churn(px, pz, 2 * (0.04 + 0.012 * p['V']) * thick ** 0.8, t, ux, uz, new)
        b = bubbles(px, pz, age, res, t, ux, uz, new)
        foam = np.clip(thick * 1.3, 0, 1) * b * 0.92
        gx, gz = np.clip(0.8 * cb[1], -0.3, 0.3), np.clip(0.8 * cb[2], -0.3, 0.3)
        lit = np.clip(1.0 + 2.6 * ((-gx * -0.45 - gz * 0.70) / np.sqrt(1 + gx * gx + gz * gz)), 0.3, 2.0)
        col = np.array([0.06, 0.20, 0.27])[None, None, :] * lit[..., None]
        col = col * (1 - foam[..., None]) + np.array([0.86, 0.88, 0.86])[None, None, :] * foam[..., None]
        img = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8))
        ImageDraw.Draw(img).text((6, 4), f"{'v11 flowing wash' if new else 'v10 (wash detail drifts 0.25 m/s)'}  DD stern, {sx:.0f} x {sz:.0f} m, t+{k * dt:.1f}s", fill=(255, 255, 255))
        frames.append(img)
    return frames

def turn_scene(t_shot):
    """Iowa 30 kn, the 90 deg left turn of wake_turn_render (R 600 m, speed down to 24 kn): ship, path and foam history at t_shot."""
    use(270.0, 33.0, 45000.0)
    xs, zs, ps, Vs = w.manoeuvre(t_shot); snd = w.Sender(); path = None; hist = w.Hist(-400.0, -900.0, 1300)
    for i in range(len(xs)):
        t = i * w.DT; x, z, psi, V = xs[i], zs[i], ps[i], Vs[i]; fx, fz = math.cos(psi), math.sin(psi)
        om = snd.yaw(x, z, fx, fz, V)
        if path is None: path = w.Path(x, z, fx, fz, V, t)
        else: path.step(x, z, fx, fz, t)
        p = w.prep(x, z, fx, fz, V, om, path, t, old=False)
        if i % 3 == 0: hist.step(p, 3 * w.DT)
    return [p], hist

def main():
    for style in ('v10', 'v11'):
        w.STYLE = style; tag = 'before (v10)' if style == 'v10' else 'after (v11)'
        ships, hist = turn_scene(110.0); p = ships[0]
        top(ships, hist, p['bx'] - 1300.0, p['bz'] - 1000.0, 1600.0, 1300.0, 1000, f"{tag}: Iowa hard turn (R 600 m, 30 -> 24 kn), Hs {w.HS:.1f} m, top-down 1.6 km").save(os.path.join(OUT, f'turn_top_{style}.png'))
        F = np.array([p['fx'], p['fz']]); n = np.array([F[1], -F[0]])
        cam = (p['bx'] - F[0] * 900 - n[0] * 500, 60.0, p['bz'] - F[1] * 900 - n[1] * 500)
        low(ships, hist, cam, (p['bx'] - F[0] * 300, 0.0, p['bz'] - F[1] * 300), f"{tag}: Iowa hard turn, camera 60 m up astern").save(os.path.join(OUT, f'turn_low_{style}.png'))
        print(style, 'turn', flush=True)
    for style in ('v10', 'v11'):
        w.STYLE = style; tag = 'before (v10)' if style == 'v10' else 'after (v11)'
        for cid, cname, L, B, M, kn in CLASSES:
            use(L, B, M); V = kn * 0.5144; ships, hist = simulate([0.0], V)
            ang = math.degrees(math.atan(ships[0]['tanArm']))
            lab = f"{tag}: {cname} (L {L:.0f} m, Fr {ships[0]['Fr']:.2f}, arm {ang:.1f} deg), Hs {w.HS:.1f} m, top-down 1.6 x 1.0 km"
            top(ships, hist, -1450.0, -500.0, 1600.0, 1000.0, 1000, lab).save(os.path.join(OUT, f'{cid}_top_{style}.png'))
            low(ships, hist, (-6.5 * L, 0.25 * L, -2.2 * L), (-0.4 * L, 0.0, 0.0), f"{tag}: {cname}, low camera astern").save(os.path.join(OUT, f'{cid}_low_{style}.png'))
            print(style, cid, f"arm {ang:.1f} deg", flush=True)
            if cid == 'DD':
                fr = flow_frames(ships[0], hist, style == 'v11'); fr[0].save(os.path.join(OUT, f'DD_stern_flow_{style}.gif'), save_all=True, append_images=fr[1:], duration=100, loop=0)
                fr[0].save(os.path.join(OUT, f'DD_stern_flow_{style}_f0.png')); fr[5].save(os.path.join(OUT, f'DD_stern_flow_{style}_f5.png'))
        use(270.0, 33.0, 45000.0); V = 30 * 0.5144; gap = 2.2 * 270.0
        ships, hist = simulate([0.0, -gap, -2 * gap], V)
        top(ships, hist, -3000.0, -1000.0, 3100.0, 2000.0, 1100, f"{tag}: 3 x Iowa in column, 30 kn, Hs {w.HS:.1f} m, top-down 3.1 km").save(os.path.join(OUT, f'column_top_{style}.png'))
        low(ships, hist, (-2 * gap - 900.0, 45.0, -380.0), (-gap - 135.0, 0.0, 0.0), f"{tag}: 3 x Iowa in column, camera 45 m up astern").save(os.path.join(OUT, f'column_low_{style}.png'))
        print(style, 'column', flush=True)
    for name in ['DD_top', 'CA_top', 'BB_top', 'column_top', 'turn_top']:
        a, b = Image.open(os.path.join(OUT, f'{name}_v10.png')), Image.open(os.path.join(OUT, f'{name}_v11.png'))
        c = Image.new('RGB', (a.width, a.height + b.height)); c.paste(a, (0, 0)); c.paste(b, (0, a.height)); c.save(os.path.join(OUT, f'{name}_before_after.png'))
    for name in ['DD_low', 'CA_low', 'BB_low', 'column_low', 'turn_low']:
        a, b = Image.open(os.path.join(OUT, f'{name}_v10.png')), Image.open(os.path.join(OUT, f'{name}_v11.png'))
        c = Image.new('RGB', (a.width, a.height + b.height)); c.paste(a, (0, 0)); c.paste(b, (0, a.height)); c.save(os.path.join(OUT, f'{name}_before_after.png'))

if __name__ == '__main__':
    main()
