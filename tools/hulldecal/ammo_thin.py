# ammo_thin.py RUN_DIR [--delete]: of an ammo flight's pictures (shot_clock=1, 5 MB PNG each) keep those the judge and the eye use: 1.2 .. 4.9 game s after
# each "HDA ... view" line, as JPEG (quality 94, 4:4:4). The attack views keep one picture in five seconds. Runs where the flight ran (A40, Windows result folder).
import glob, os, re, sys
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
d = sys.argv[1]; lua = ''.join(open(p, errors='replace').read() for n in ('guest64.log', 'engine.log') for p in glob.glob(d + '/' + n) + glob.glob(d + '/run/' + n) + glob.glob(d + '/logs/' + n))
V = sorted({(float(m[1]), m[3]) for m in re.finditer(r'HDA t ([0-9.]+) view (\w+) (\w+) ', lua)})
def keep(t):
    at = [v for v in V if v[0] <= t]
    return bool(at) and ((at[-1][1] != 'attack' and at[-1][0] + 1.2 <= t <= at[-1][0] + 4.9) or (at[-1][1] == 'attack' and int(t) % 5 == 0))
def one(p):
    if keep(int(re.search(r'clock(\d+)', p)[1]) / 10.0): Image.open(p).convert('RGB').save(p[:-4] + '.jpg', quality=94, subsampling=0); n = 1
    else: n = 0
    if '--delete' in sys.argv: os.remove(p)
    return n
S = glob.glob(d + '/shots/*.png')
with ThreadPoolExecutor(6) as ex: print('thin: %d of %d pictures kept' % (sum(ex.map(one, S)), len(S)))
