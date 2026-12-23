# pic_check.py WIN.tsv WINRAW LIN.tsv LINRAW [EXT] [--expect-fail]   (linux_p L4, 22.12.2026)
# The d3dx picture decoder on Linux (d3d9/picture.h: libpng, libjpeg, own BMP / DDS / TGA) against Windows (the same file with WIC), every picture of
# the game (tests/d3d9/pic_dump.cpp, both lists). PASS: Linux has every picture Windows has, for argb 0 and 1 the same answer (decoded or not, size,
# levels, faces, format, image-info format, resource type, file kind, bytes) and the same hash of the decoded bytes. JPG (file kind 1) may differ by
# decoder rounding: there the raw pixels are compared, mean difference at most 1.0 a channel and at most 1 % of channels off by more than 8. --expect-fail: a plant run.
import sys, os
a = [x for x in sys.argv[1:] if not x.startswith('--')]; exp = '--expect-fail' in sys.argv
only = a.pop() if len(a) > 4 else None   # [EXT]: compare only these pictures (a plant run that streamed only them)
def load(p): return {(f[0], f[1]): f for f in (l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8', errors='replace')) if len(f) == 14}
w, l = load(a[0]), load(a[2])
if only: w = {k: v for k, v in w.items() if k[0].lower().endswith(only)}
bad = []; jpg = []; same = 0
for k, f in w.items():
    g = l.get(k)
    if not g: bad.append('%s argb %s: not on Linux' % k); continue
    if f[2:13] != g[2:13]: bad.append('%s argb %s: %s, Windows %s' % (k[0], k[1], '/'.join(g[2:13]), '/'.join(f[2:13]))); continue
    if f[13] == g[13]: same += 1; continue
    if f[11] != '1' or k[1] != '0':
        if f[11] == '1': continue   # the argb=1 line of a JPG: judged with the raw pixels of argb=0
        bad.append('%s argb %s: decoded bytes differ (file kind %s)' % (k[0], k[1], f[11])); continue
    n = k[0].replace('/', '_').replace('\\', '_').replace(':', '_') + '.raw'
    x, y = open(os.path.join(a[1], n), 'rb').read(), open(os.path.join(a[3], n), 'rb').read()
    if len(x) != len(y): bad.append('%s: raw sizes %d / %d' % (k[0], len(x), len(y))); continue
    d = [abs(i - j) for i, j in zip(x, y)]; mean, worst, off = sum(d) / len(d), max(d), sum(1 for v in d if v > 8) / len(d) * 100
    jpg.append('%s: mean %.3f, max %d, %.3f %% of channels off by more than 8' % (k[0], mean, worst, off))
    if mean > 1.0 or off > 1.0: bad.append('%s: JPG pixels differ (mean %.3f, %.3f %% off by > 8)' % (k[0], mean, off))
extra = [k for k in l if k not in w]
print('\n'.join('  jpg ' + j for j in jpg))
print('L4 PIC %s: %d pictures x 2, %d byte-equal, %d JPG within tolerance, %d only on Linux%s' % ('FAIL' if bad else 'PASS', len(w) // 2, same, len(jpg) - sum(1 for b in bad if 'JPG' in b), len(extra), ''.join('\n  - ' + b for b in bad[:15]) + ('\n  ... %d more' % (len(bad) - 15) if len(bad) > 15 else '')))
if exp: print('L4 PIC PLANT %s' % ('CAUGHT' if bad else 'MISSED')); sys.exit(0 if bad else 1)
sys.exit(1 if bad else 0)
