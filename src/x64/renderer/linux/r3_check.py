"""r3_check.py OUT.txt LOG [--golden DIR] [--expect-fail] - verdict of a replay_linux run (R3, linux_native 21.12.2026).
FAIL if: no SUMMARY line; a shot not written; a shader cache miss (the Linux build has no compiler: every miss is a shader the picture
lacks, named in LOG); a shot blank (fewer than 16 colours at 16 levels, or one colour over 95 %, as Windows replay.exe judges); with
--golden, a shot whose Windows golden <DIR>/<name> differs (mean > 2.0 or more than 1 % of channels off by more than 8).
Plant: a run with BSP_SHADER_CACHE_DIR pointing at an empty folder must FAIL (--expect-fail prints PLANT CAUGHT)."""
import re, sys, os
from PIL import Image, ImageChops
a = sys.argv[1:]; exp = '--expect-fail' in a; gold = a[a.index('--golden') + 1] if '--golden' in a else None
out, log = open(a[0], errors='replace').read(), open(a[1], errors='replace').read()
bad = []
m = re.search(r'SUMMARY .*shots=(\d+)/(\d+) shader_cache_misses=(\d+)', out)
if not m: bad.append('no SUMMARY')
else:
    if m[1] != m[2]: bad.append('shots %s of %s' % (m[1], m[2]))
    if int(m[3]): bad.append('%s shader cache misses: %s' % (m[3], ', '.join(sorted(set(re.findall(r'SHADER CACHE MISS (\S+)', log)))[:8])))
for png in re.findall(r'SHOT (\S+) frame \d+\n', out):
    im = Image.open(png).convert('RGB'); n = [0] * 4096
    for c, (r, g, b) in im.getcolors(1 << 24): n[r >> 4 | (g >> 4) << 4 | (b >> 4) << 8] += c
    most = max(n) / (im.size[0] * im.size[1]); cols = sum(1 for v in n if v)
    if cols < 16 or most > 0.95: bad.append('%s blank (%d colours, %.0f %%)' % (os.path.basename(png), cols, most * 100))
    if gold:
        g = os.path.join(gold, os.path.basename(png))
        if not os.path.exists(g): bad.append('no golden ' + g); continue
        d = ImageChops.difference(im, Image.open(g).convert('RGB')); h = [sum(x) for x in zip(*[c.histogram() for c in d.split()])]; t = sum(h)
        mean, off = sum(i * v for i, v in enumerate(h)) / t, 100 * sum(h[9:]) / t
        print('golden %s: mean %.3f, channels off by more than 8: %.3f %%' % (os.path.basename(png), mean, off))
        if mean > 2.0 or off > 1.0: bad.append('%s differs from the Windows golden' % os.path.basename(png))
print('R3 %s%s' % ('FAIL: ' if bad else 'PASS', '; '.join(bad)))
if exp: print('PLANT CAUGHT' if bad else 'PLANT MISSED'); sys.exit(0 if bad else 1)
sys.exit(1 if bad else 0)
