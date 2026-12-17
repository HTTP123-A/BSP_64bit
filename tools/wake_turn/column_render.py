# column_render.py - three Iowas in a column at 30 kn (owner photo B10.50: their Kelvin arms crossed into a big X / W far behind).
# Renders the arms before (STYLE v9b) and after (v10: x0.75 angle, thin, gone by 4 L, foam only on the first ~L), top-down and from a
# low camera behind the column. Same shader port as wake_turn_render.py (trail map, Kelvin, arms, near foam, foam history seeds).
# usage: python column_render.py <out dir>      (no game, no GPU)
import sys, os, math
import numpy as np
from PIL import Image, ImageDraw
import wake_turn_render as w

OUT = sys.argv[1] if len(sys.argv) > 1 else 'wake_column_out'
os.makedirs(OUT, exist_ok=True)
V = w.V0; GAP = 2.2 * w.L; T_SIM = 80.0; DT = 0.1

def simulate():
    """three ships heading east (+x), lead at x = V t, the others GAP behind; their paths and the foam history after T_SIM s."""
    hist = w.Hist(-3400.0, -1700.0, 1900)
    paths = [None, None, None]
    n = int(T_SIM / DT)
    for i in range(n + 1):
        t = i * DT
        for k in range(3):
            x = V * (t - T_SIM) - k * GAP; z = 0.0   # the lead ends at x = 0
            if paths[k] is None: paths[k] = w.Path(x, z, 1.0, 0.0, V, t)
            else: paths[k].step(x, z, 1.0, 0.0, t)
            p = w.prep(x, z, 1.0, 0.0, V, 0.0, paths[k], t, old=False)
            hist.step(p, DT, decay=(k == 0))
    ships = [w.prep(-k * GAP, 0.0, 1.0, 0.0, V, 0.0, paths[k], T_SIM, old=False) for k in range(3)]
    return ships, hist

def fields(ships, px, pz, aa):
    H = np.zeros_like(px); gx = np.zeros_like(px); gz = np.zeros_like(px); foam = np.zeros_like(px)
    for p in ships:
        tr = w.trail_new(p, px, pz)
        h, hx, hz = w.shipT(p, px, pz, aa, tr); fa, ax, az, ah = w.armT(p, aa, tr)
        H += h + ah; gx += hx + ax; gz += hz + az
        foam = np.maximum.reduce([foam, fa * 0.8, w.near_foam(p, px, pz) * 0.95])
    return H, np.clip(gx, -0.3, 0.3), np.clip(gz, -0.3, 0.3), foam

def hulls(ships):
    out = []
    for p in ships:
        F = np.array([p['fx'], p['fz']]); n = np.array([F[1], -F[0]]); pts = []
        for s_ in (1, -1):
            for u in (np.linspace(0, w.L, 12) if s_ == 1 else np.linspace(w.L, 0, 12)):
                wd = float(w.halfbeam(np.array(u))) * s_
                pts.append((p['bx'] - F[0] * u + n[0] * wd, p['bz'] - F[1] * u + n[1] * wd))
        out.append(pts)
    return out

def topdown(ships, hist, label):
    x0, z0, size, res = ships[0]['bx'] - 3000.0, -1500.0, 3100.0, 1000
    px, pz = np.meshgrid(x0 + (np.arange(res) + 0.5) * size / res, z0 + size - (np.arange(res) + 0.5) * size / res)
    H, gx, gz, foam = fields(ships, px, pz, 0.6 * size / res)
    th, br = hist.sample(px, pz); foam = np.clip(np.maximum.reduce([foam, th * 0.9, br * 0.85]), 0, 0.95)
    nx, ny, nz = -gx, np.ones_like(gx), -gz; nl = 1 / np.sqrt(nx * nx + ny * ny + nz * nz)
    Ld = np.array([-0.45, 0.55, 0.70]); Ld /= np.linalg.norm(Ld)
    lit = (nx * Ld[0] + ny * Ld[1] + nz * Ld[2]) * nl
    shade = np.clip(1.0 + 2.6 * (lit - Ld[1]), 0.2, 2.0)
    col = np.array([0.06, 0.20, 0.27])[None, None, :] * shade[..., None]
    col = col * (1 - foam[..., None]) + np.array([0.86, 0.88, 0.86])[None, None, :] * foam[..., None]
    img = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8)); d = ImageDraw.Draw(img)
    for pts in hulls(ships): d.polygon([((a - x0) / size * res, (z0 + size - b) / size * res) for a, b in pts], fill=(70, 70, 72))
    d.text((8, 6), f"{label}: 3 x Iowa in column, 30 kn, {GAP:.0f} m apart, top-down 3.1 km", fill=(255, 255, 255))
    return img

def lowcam(ships, hist, label, W=1280, Hh=720):
    # camera behind and to the left of the column, 45 m up, looking at the middle ship (a player's view from astern)
    tgt = np.array([ships[1]['bx'] - 0.5 * w.L, 0.0, 0.0]); cam = np.array([ships[2]['bx'] - 900.0, 45.0, -380.0])
    fwd = tgt - cam; fwd /= np.linalg.norm(fwd); right = np.cross(fwd, [0.0, 1.0, 0.0]); right /= np.linalg.norm(right); up = np.cross(right, fwd)
    tanh = math.tan(math.radians(60.0) / 2); pa = 2 * tanh / W
    u = (np.arange(W) + 0.5 - W / 2) * pa; v = (Hh / 2 - np.arange(Hh) - 0.5) * pa
    U, Vv = np.meshgrid(u, v)
    dirs = fwd[None, None, :] + U[..., None] * right[None, None, :] + Vv[..., None] * up[None, None, :]
    dirs /= np.linalg.norm(dirs, axis=2, keepdims=True)
    sea = dirs[..., 1] < -1e-3
    tt = np.where(sea, -cam[1] / np.minimum(dirs[..., 1], -1e-3), 0.0)
    px = cam[0] + dirs[..., 0] * tt; pz = cam[2] + dirs[..., 2] * tt
    graze = np.maximum(-dirs[..., 1], 0.03)
    aa = 0.6 * tt * pa / np.sqrt(graze)
    H, gx, gz, foam = fields(ships, np.where(sea, px, 1e7), np.where(sea, pz, 1e7), np.where(sea, aa, 1.0))
    th, br = hist.sample(px, pz); foam = np.clip(np.maximum.reduce([foam, th * 0.9, br * 0.85]), 0, 0.95)
    n = np.stack([-gx, np.ones_like(gx), -gz], axis=2); n /= np.linalg.norm(n, axis=2, keepdims=True)
    vv = -dirs; ndv = np.clip((n * vv).sum(2), 0.02, 1)
    fres = 0.02 + 0.98 * (1 - ndv) ** 5
    r = dirs - 2 * (dirs * n).sum(2)[..., None] * n
    sky = lambda d: np.array([0.62, 0.72, 0.82])[None, None, :] * (1 - 0.35 * np.clip(d[..., 1:2], 0, 1)) + np.array([0.0, 0.0, 0.0])
    sun = np.array([-0.5, 0.35, 0.8]); sun /= np.linalg.norm(sun)
    spec = np.clip((r * sun).sum(2), 0, 1) ** 400 * 3.0
    deep = np.array([0.04, 0.13, 0.17])[None, None, :]
    col = deep * (1 - fres[..., None]) + sky(r) * fres[..., None] + spec[..., None]
    col = col * (1 - foam[..., None]) + np.array([0.85, 0.87, 0.86])[None, None, :] * foam[..., None]
    fog = 1 - np.exp(-tt / 9000.0)
    col = col * (1 - fog[..., None]) + np.array([0.66, 0.74, 0.82])[None, None, :] * fog[..., None]
    col = np.where(sea[..., None], col, sky(dirs))
    img = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8)); d = ImageDraw.Draw(img)
    def proj(xw, zw, yw=0.0):
        q = np.array([xw, yw, zw]) - cam; zc = q @ fwd
        return (W / 2 + (q @ right) / zc / pa, Hh / 2 - (q @ up) / zc / pa)
    for pts in hulls(ships):
        d.polygon([proj(a, b, 0.0) for a, b in pts], fill=(60, 62, 66))
        d.polygon([proj(a, b, 9.0) for a, b in pts], fill=(88, 90, 94))
    d.text((8, 6), f"{label}: 3 x Iowa in column, 30 kn, camera 45 m up astern", fill=(20, 20, 20))
    return img

def main():
    imgs = {}
    for style in ('v9b', 'v10'):
        w.STYLE = style
        ships, hist = simulate()
        lab = 'before (v9b)' if style == 'v9b' else 'after (v10)'
        a = topdown(ships, hist, lab); a.save(os.path.join(OUT, f'column_top_{style}.png'))
        b = lowcam(ships, hist, lab); b.save(os.path.join(OUT, f'column_low_{style}.png'))
        imgs[style] = (a, b); print(style, 'done', flush=True)
    top = Image.new('RGB', (2000, 1000)); top.paste(imgs['v9b'][0], (0, 0)); top.paste(imgs['v10'][0], (1000, 0)); top.save(os.path.join(OUT, 'column_top_before_after.png'))
    low = Image.new('RGB', (1280, 1440)); low.paste(imgs['v9b'][1], (0, 0)); low.paste(imgs['v10'][1], (0, 720)); low.save(os.path.join(OUT, 'column_low_before_top_after_bottom.png'))

if __name__ == '__main__':
    main()
