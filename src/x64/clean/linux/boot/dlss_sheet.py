"""dlss_sheet.py - image sheet of two hidden starts (dlss_fly.sh): the same frames side by side, label on each, and per frame the luma PSNR and a
global SSIM (8x8 blocks, luma) of B against A. Needs Pillow + numpy (big has both; pctest has no numpy: then the PSNR alone, by Pillow).
  python3 dlss_sheet.py OUT.png "LABEL A" DIR_A "LABEL B" DIR_B      DIR_* = shot folders (frame_<n>.png); frames present in both are used
Prints one line per frame and "SHEET <out> <n> frames, mean PSNR x dB, mean SSIM y" (or "SHEET FAIL ..." when no common frame)."""
import math
import os
import re
import sys

try: import numpy as np
except ImportError: np = None
from PIL import Image, ImageChops, ImageDraw


def compare(a, b):   # PSNR (dB) of the luma, SSIM (nan without numpy)
    if np is None:
        h = ImageChops.difference(a.convert('L'), b.convert('L')).histogram(); mse = sum(n * v * v for v, n in enumerate(h)) / sum(h)
        return (99.0 if mse == 0 else 10 * math.log10(255 ** 2 / mse)), float('nan')
    ya, yb = luma(a), luma(b); mse = float(((ya - yb) ** 2).mean())
    return (99.0 if mse == 0 else 10 * math.log10(255 ** 2 / mse)), ssim(ya, yb)


def luma(im):
    a = np.asarray(im.convert('RGB'), dtype=np.float64)
    return 0.299 * a[..., 0] + 0.587 * a[..., 1] + 0.114 * a[..., 2]


def ssim(x, y, b=8):   # mean SSIM of non-overlapping b x b blocks (enough for a look-alike number; not the Gaussian-window SSIM)
    h, w = (x.shape[0] // b) * b, (x.shape[1] // b) * b
    x = x[:h, :w].reshape(h // b, b, w // b, b).swapaxes(1, 2).reshape(-1, b * b)
    y = y[:h, :w].reshape(h // b, b, w // b, b).swapaxes(1, 2).reshape(-1, b * b)
    mx, my = x.mean(1), y.mean(1); vx, vy = x.var(1), y.var(1); cxy = ((x - mx[:, None]) * (y - my[:, None])).mean(1)
    c1, c2 = (0.01 * 255) ** 2, (0.03 * 255) ** 2
    return float((((2 * mx * my + c1) * (2 * cxy + c2)) / ((mx ** 2 + my ** 2 + c1) * (vx + vy + c2))).mean())


def frames(d):
    return {int(m.group(1)): os.path.join(d, f) for f in os.listdir(d) if (m := re.match(r'frame_(\d+)\.png$', f))} if os.path.isdir(d) else {}


def main():
    out, la, da, lb, db = sys.argv[1:6]
    fa, fb = frames(da), frames(db); common = sorted(set(fa) & set(fb))
    if not common:
        print('SHEET FAIL no common frame (%s: %s, %s: %s)' % (la, sorted(fa), lb, sorted(fb))); return 1
    tw = 1280; rows, ps, ss = [], [], []
    for n in common:
        a, b = Image.open(fa[n]).convert('RGB'), Image.open(fb[n]).convert('RGB')
        if b.size != a.size: b = b.resize(a.size, Image.BICUBIC)
        p, s = compare(a, b)
        ps.append(p); ss.append(s); print('frame %d: %dx%d, PSNR %.2f dB, SSIM %.4f' % (n, a.size[0], a.size[1], p, s))
        th = round(a.size[1] * tw / a.size[0]); row = Image.new('RGB', (2 * tw + 8, th + 28), (24, 24, 24)); d = ImageDraw.Draw(row)
        row.paste(a.resize((tw, th), Image.LANCZOS), (0, 28)); row.paste(b.resize((tw, th), Image.LANCZOS), (tw + 8, 28))
        d.text((6, 6), '%s - frame %d' % (la, n), fill=(255, 255, 255)); d.text((tw + 14, 6), '%s - frame %d (PSNR %.1f dB, SSIM %.3f)' % (lb, n, p, s), fill=(255, 255, 255))
        rows.append(row)
        # a 1:1 crop of the centre (the upscaler's detail, not hidden by the sheet's downscale)
        cx, cy, cw, ch = a.size[0] // 2 - tw // 2, a.size[1] // 2 - 180, tw, 360
        crop = Image.new('RGB', (2 * tw + 8, ch + 28), (24, 24, 24)); d = ImageDraw.Draw(crop)
        crop.paste(a.crop((cx, cy, cx + cw, cy + ch)), (0, 28)); crop.paste(b.crop((cx, cy, cx + cw, cy + ch)), (tw + 8, 28))
        d.text((6, 6), '%s - frame %d, centre 1:1' % (la, n), fill=(255, 255, 255)); d.text((tw + 14, 6), '%s - frame %d, centre 1:1' % (lb, n), fill=(255, 255, 255))
        rows.append(crop)
    sheet = Image.new('RGB', (rows[0].size[0], sum(r.size[1] for r in rows)), (24, 24, 24)); y = 0
    for r in rows: sheet.paste(r, (0, y)); y += r.size[1]
    sheet.save(out); print('SHEET %s %d frames, mean PSNR %.2f dB, mean SSIM %.4f' % (out, len(common), sum(ps) / len(ps), sum(ss) / len(ss))); return 0


if __name__ == '__main__':
    sys.exit(main())
