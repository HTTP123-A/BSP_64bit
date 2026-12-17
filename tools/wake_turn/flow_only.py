# flow_only.py - close-up of a destroyer's stern wash at 30 kn, v10 (detail drifts 0.25 m/s) vs v11 (flow: jet + spreading, Vlachos
# two-phase), 12 frames of 0.1 s; prints how much of the picture changes per frame. usage: python flow_only.py <out dir>
import sys, os, numpy as np
from PIL import Image, ImageDraw
import wake_turn_render as w, v11_render as r
OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
r.use(115.0, 12.0, 2500.0); V = 30 * 0.5144
res = {}
for style in ('v10', 'v11'):
    w.STYLE = style; ships, hist = r.simulate([0.0], V, t_sim=40.0); p = ships[0]; new = style == 'v11'
    x0, z0, sx, sz, px_m = p['bx'] - 1.35 * w.L, -15.0, 30.0, 30.0, 0.06
    n = int(sx / px_m)
    px, pz = np.meshgrid(x0 + (np.arange(n) + 0.5) * px_m, z0 + sz - (np.arange(n) + 0.5) * px_m)
    tr = w.trail_new(p, px, pz); ux, uz = r.flow(p, tr) if new else (np.zeros_like(px) + 0.25, np.zeros_like(px))
    th, _ = hist.sample(px, pz); thick = np.clip(th, 0, 1)
    frames, prev, ch = [], None, []
    for k in range(12):
        t = 100.0 + 0.1 * k
        cb = r.churn(px, pz, 2 * (0.04 + 0.012 * V) * thick ** 0.8, t, ux, uz, new)
        b = r.bubbles(px, pz, 0.6 + 0 * px, px_m, t, ux, uz, new)
        foam = np.clip(thick * 1.1, 0, 1) * b * 0.9
        gx, gz = np.clip(0.8 * cb[1], -0.3, 0.3), np.clip(0.8 * cb[2], -0.3, 0.3)
        lit = np.clip(1.0 + 2.6 * ((0.45 * gx - 0.70 * gz) / np.sqrt(1 + gx * gx + gz * gz)), 0.3, 2.0)
        col = np.array([0.06, 0.20, 0.27])[None, None, :] * lit[..., None]
        col = col * (1 - foam[..., None]) + np.array([0.86, 0.88, 0.86])[None, None, :] * foam[..., None]
        a = np.clip(col, 0, 1) ** (1 / 1.4)
        if prev is not None: ch.append(np.abs(a - prev).mean() * 255)
        prev = a
        img = Image.fromarray((a * 255).astype(np.uint8))
        ImageDraw.Draw(img).text((6, 4), f"{'v11: wash carried by its flow' if new else 'v10: wash detail drifts 0.25 m/s'}  DD 30 kn, 30 m behind the stern, t+{0.1 * k:.1f} s", fill=(255, 255, 255))
        frames.append(img)
    frames[0].save(os.path.join(OUT, f'DD_stern_flow_{style}.gif'), save_all=True, append_images=frames[1:], duration=100, loop=0)
    frames[0].save(os.path.join(OUT, f'DD_stern_flow_{style}_f0.png')); frames[5].save(os.path.join(OUT, f'DD_stern_flow_{style}_f5.png'))
    res[style] = np.mean(ch); print(style, f'mean change per 0.1 s frame: {np.mean(ch):.2f} / 255', flush=True)
open(os.path.join(OUT, 'flow_metric.txt'), 'w').write(''.join(f'{k}: mean picture change per 0.1 s frame {v:.2f} / 255 (DD stern wash close-up)\n' for k, v in res.items()))
