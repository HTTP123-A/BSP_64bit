"""off_pixels.py - does the new build with every look Off draw what the stock build draws? (same machine, same mission clocks)

  python -B off_pixels.py [MACHINE=win4060] [--a stock] [--b off] [--noise stock2] [--runs D:/BSP_work/lookrender/runs] [--out FILE.md]

Compares runs/<machine>/<a>/<M>_clock<c>.png with runs/<machine>/<b>/<M>_clock<c>.png for every target clock of look_lib.MISSIONS:
  max / mean absolute difference (0..255, RGB), SSIM (luma, Gaussian window sigma 1.5, as Wang 2004), mean CIE76 deltaE (sRGB D65 -> Lab) and the share of
  pixels with deltaE > 10; for the whole frame and for the centre (x 15-85 %, y 20-85 %: no HUD boxes, compass or speed dial).
Why not bit-exact: the flights are not deterministic (AI auto-play, x4 clock with real frame times, threads): ships, smoke and the camera are a little
elsewhere at the same clock, so two flights of the SAME build already differ. The verdict therefore uses the noise floor:
  --noise TAG (a second flight of the stock build, e.g. tag stock2): per shot the a-vs-noise numbers are the floor; Off passes a shot when
      SSIM_centre >= floor_SSIM_centre - 0.05  and  deltaE_centre <= floor_deltaE_centre * 1.25 + 1.0
      and mean-colour deltaE_centre <= floor + 1.5 (mean-colour dE = deltaE between the MEAN Lab colours of the two centres: blind to where ships are,
      sensitive to sea colour, sky, light and grade)
  without --noise the absolute fall-back, from two flights of the same stock build on big (23.12, noise_big_stock_vs_stock2.md):
      still camera on sea and sky (WW2SAVO, WW2RPLT): SSIM_centre 0.94-0.99, dE 0.25-0.75  -> pass when SSIM >= 0.90 and dE <= 2.0 (2.3 = just noticeable)
      camera on the player's moving ship (PW02): SSIM 0.43-0.85, dE 2-12 (the ship is elsewhere) , mean-colour dE 0.02-1.64 -> pass when mean-colour dE <= 2.5 and SSIM >= 0.40
      a lost mission (WW2SAVO lost at 711 s in one run) gives a different screen: LOOK, fly again.
A FAIL is a reason to look at the pair, not a proof: open the two PNGs (the table names them).
Writes markdown to stdout and --out (default D:/BSP_work/lookrender/off_pixels_<machine>.md).
"""
import argparse, os, sys
import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import look_lib as L


def lab(rgb):
    c = rgb.astype(np.float32) / np.float32(255.0); c = np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)
    M = np.array([[0.4124564, 0.3575761, 0.1804375], [0.2126729, 0.7151522, 0.0721750], [0.0193339, 0.1191920, 0.9503041]], np.float32)
    xyz = c @ M.T / np.array([0.95047, 1.0, 1.08883], np.float32); del c
    f = np.where(xyz > 216 / 24389, np.cbrt(xyz), (24389 / 27 * xyz + 16) / 116)
    return np.stack([116 * f[..., 1] - 16, 500 * (f[..., 0] - f[..., 1]), 200 * (f[..., 1] - f[..., 2])], -1)


def ssim(a, b):
    a = a.astype(np.float32); b = b.astype(np.float32); C1, C2 = (0.01 * 255) ** 2, (0.03 * 255) ** 2; g = lambda x: gaussian_filter(x, 1.5)
    ma, mb = g(a), g(b); va, vb, cab = g(a * a) - ma * ma, g(b * b) - mb * mb, g(a * b) - ma * mb
    return float((((2 * ma * mb + C1) * (2 * cab + C2)) / ((ma * ma + mb * mb + C1) * (va + vb + C2))).mean())


def metrics(pa, pb):
    A = np.asarray(Image.open(pa).convert('RGB')); B = Image.open(pb).convert('RGB')
    if B.size != (A.shape[1], A.shape[0]): B = B.resize((A.shape[1], A.shape[0]), Image.LANCZOS)
    B = np.asarray(B); h, w = A.shape[:2]; out = {}
    for name, (y0, y1, x0, x1) in (('full', (0, h, 0, w)), ('centre', (int(h * .20), int(h * .85), int(w * .15), int(w * .85)))):
        a, b = A[y0:y1, x0:x1].astype(np.float32), B[y0:y1, x0:x1].astype(np.float32); d = np.abs(a - b)
        la, lb = lab(a), lab(b); de = np.sqrt(((la - lb) ** 2).sum(-1)); mde = float(np.sqrt(((la.reshape(-1, 3).mean(0) - lb.reshape(-1, 3).mean(0)) ** 2).sum())); del la, lb; ya = a @ np.float32([0.299, 0.587, 0.114]); yb = b @ np.float32([0.299, 0.587, 0.114])
        out[name] = dict(max=float(d.max()), mean=float(d.mean()), ssim=ssim(ya, yb), de=float(de.mean()), mde=mde, de10=float((de > 10).mean() * 100))
    return out


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('machine', nargs='?', default='win4060'); ap.add_argument('--a', default='stock'); ap.add_argument('--b', default='off')
    ap.add_argument('--noise'); ap.add_argument('--runs', default=L.RUNS); ap.add_argument('--out')
    a = ap.parse_args(); base = os.path.join(a.runs, a.machine)
    md = ['# Off vs stock pixels - %s: `%s` vs `%s`%s' % (a.machine, a.a, a.b, ' (noise floor: `%s` vs `%s`)' % (a.a, a.noise) if a.noise else ''), '',
          'max / mean = absolute RGB difference 0..255; SSIM on luma; dE = mean CIE76 deltaE; dE>10 = % of pixels. centre = x 15-85 %, y 20-85 % (no HUD).', '',
          '| mission | clock | frame max | frame mean | frame SSIM | frame dE | centre mean | centre SSIM | centre dE | centre dE>10 % | centre mean-colour dE | noise SSIM / dE / mean-colour dE (centre) | verdict |',
          '|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|---|']
    n = bad = 0
    for m in L.ORDER:
        for c in L.MISSIONS[m]['targets']:
            pa, pb = L.find_run_shot(os.path.join(base, a.a), m, c), L.find_run_shot(os.path.join(base, a.b), m, c)
            if not pa or not pb: md.append('| %s | %.1f | %s |' % (m, c / 10, 'missing: ' + ', '.join(x for x, p in ((a.a, pa), (a.b, pb)) if not p))); continue
            r = metrics(pa, pb); f, z = r['full'], r['centre']; nz = ''
            if a.noise and L.find_run_shot(os.path.join(base, a.noise), m, c):
                q = metrics(pa, L.find_run_shot(os.path.join(base, a.noise), m, c))['centre']; nz = '%.3f / %.2f / %.2f' % (q['ssim'], q['de'], q['mde'])
                ok = z['ssim'] >= q['ssim'] - 0.05 and z['de'] <= q['de'] * 1.25 + 1.0 and z['mde'] <= q['mde'] + 1.5
            else: ok = (z['ssim'] >= 0.90 and z['de'] <= 2.0) or (z['mde'] <= 2.5 and z['ssim'] >= 0.40)
            n += 1; bad += not ok
            md.append('| %s | %.1f | %.0f | %.2f | %.3f | %.2f | %.2f | %.3f | %.2f | %.1f | %.2f | %s | %s |' % (m, c / 10, f['max'], f['mean'], f['ssim'], f['de'], z['mean'], z['ssim'], z['de'], z['de10'], z['mde'], nz or '-', 'SAME' if ok else 'LOOK'))
    md += ['', 'Rule: %s. %d of %d shots SAME, %d to look at.' % (
        'per shot, centre SSIM >= noise SSIM - 0.05, centre dE <= noise dE x 1.25 + 1, mean-colour dE <= noise + 1.5' if a.noise else 'no noise run (absolute fall-back): centre SSIM >= 0.90 and dE <= 2 (still camera on sea / sky), or mean-colour dE <= 2.5 with SSIM >= 0.40 (camera on a moving ship)', n - bad, n, bad)]
    text = '\n'.join(md) + '\n'; print(text)
    out = a.out or os.path.join(os.path.dirname(a.runs.rstrip('/\\')), 'off_pixels_%s.md' % a.machine)
    with open(out, 'w', encoding='utf-8') as h: h.write(text)
    if not n: print('no pair of shots compared: no verdict')
    print('written', out); sys.exit(1 if bad or not n else 0)


if __name__ == '__main__':
    main()
