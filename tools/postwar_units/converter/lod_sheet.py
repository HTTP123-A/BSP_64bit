r"""python -B lod_sheet.py out.png unit=path.mmod ...  -> one row per unit: LOD0 top | far LOD top | LOD0 side | far LOD side
(decoded from the MMOD with lod_check.lod_tris; numpy z-buffer, flat shading, LOD0 framing; label = tris LOD0/LOD1/far, worst coverage, open length)"""
import sys, os
import numpy as np
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lod_check

W, H = 300, 220
LIGHT = np.array([0.4, 0.8, -0.45]); LIGHT /= np.linalg.norm(LIGHT)


def render(t, axes, depth, sgn, frame):
    low, high = frame; scale = min((W - 10) / (high[0] - low[0]), (H - 10) / (high[1] - low[1]))
    p = (t[:, :, axes] - (low + high) / 2) * scale * np.array([1.0, -1.0]) + [W / 2, H / 2]
    z = t[:, :, depth] * sgn
    n = np.cross(t[:, 1] - t[:, 0], t[:, 2] - t[:, 0]); n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)
    shade = 0.25 + 0.75 * np.abs(n @ LIGHT)
    zb = np.full((H, W), np.inf); img = np.full((H, W), 0.0); cov = np.zeros((H, W), bool)
    x0 = np.clip(np.floor(p[:, :, 0].min(1)).astype(int), 0, W - 1); x1 = np.clip(np.ceil(p[:, :, 0].max(1)).astype(int), 0, W - 1)
    y0 = np.clip(np.floor(p[:, :, 1].min(1)).astype(int), 0, H - 1); y1 = np.clip(np.ceil(p[:, :, 1].max(1)).astype(int), 0, H - 1)
    for i in range(len(t)):
        xs, ys = np.meshgrid(np.arange(x0[i], x1[i] + 1) + 0.5, np.arange(y0[i], y1[i] + 1) + 0.5)
        (ax, ay), (bx, by), (cx, cy) = p[i]
        d = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy)
        if abs(d) < 1e-12: continue
        l1 = ((by - cy) * (xs - cx) + (cx - bx) * (ys - cy)) / d; l2 = ((cy - ay) * (xs - cx) + (ax - cx) * (ys - cy)) / d; l3 = 1 - l1 - l2
        m = (l1 >= 0) & (l2 >= 0) & (l3 >= 0)
        if not m.any(): continue
        zz = l1 * z[i, 0] + l2 * z[i, 1] + l3 * z[i, 2]
        sl = (slice(y0[i], y1[i] + 1), slice(x0[i], x1[i] + 1)); zs = zb[sl]; upd = m & (zz < zs)
        zs[upd] = zz[upd]; img[sl][upd] = shade[i]; cov[sl] |= m
    rgb = np.zeros((H, W, 3), np.uint8); rgb[:] = (38, 44, 52)
    rgb[cov] = (np.clip(img[cov], 0, 1)[:, None] * [225, 215, 195]).astype(np.uint8)
    return rgb


def main(out, pairs):
    rows = []
    for u, path in pairs:
        r, _ = lod_check.check(path); L = lod_check.lod_tris(path); t0, t2 = lod_check.tri_all(L[0]), lod_check.tri_all(L[2])
        tiles = []
        for axes, depth, sgn in (((0, 2), 1, -1), ((2, 1), 0, 1)):   # top (x across, z up the image), side (z along, y up)
            q = t0[:, :, axes].reshape(-1, 2); frame = (q.min(0), q.max(0))
            tiles += [render(t0, axes, depth, sgn, frame), render(t2, axes, depth, sgn, frame)] if len(t2) else [render(t0, axes, depth, sgn, frame)] * 2
        row = Image.fromarray(np.hstack([np.pad(x, ((0, 0), (2, 2), (0, 0)), constant_values=20) for x in tiles]))
        lab = Image.new('RGB', (row.width, 34), (20, 20, 20)); d = ImageDraw.Draw(lab)
        d.text((6, 3), '%s  %s  tris LOD0/LOD1/far %s  far/LOD1 %.2f' % (u, r['RESULT'], '/'.join(map(str, r['tris'])), r['tris'][2] / max(1, r['tris'][1])), fill=(255, 255, 255) if r['RESULT'] == 'PASS' else (255, 90, 90))
        d.text((6, 18), 'worst 6-view coverage %.4f IoU %.4f   open edge length LOD0 %.1f -> far %.1f   [LOD0 top | far top | LOD0 side | far side]' % (
            r['worst_coverage'], r['worst_iou'], *r['open_length']), fill=(200, 200, 200))
        im = Image.new('RGB', (row.width, row.height + 34)); im.paste(lab, (0, 0)); im.paste(row, (0, 34)); rows.append(im)
        print(u, r['RESULT'], r['tris'], flush=True)
    sheet = Image.new('RGB', (max(r.width for r in rows), sum(r.height + 4 for r in rows)), (10, 10, 10)); y = 0
    for r in rows: sheet.paste(r, (0, y)); y += r.height + 4
    os.makedirs(os.path.dirname(out), exist_ok=True); sheet.save(out); print('SHEET', out)


if __name__ == '__main__':
    main(sys.argv[1], [a.split('=', 1) for a in sys.argv[2:]])
