r"""judge.py - do runways and roads flicker? A flight with a slow camera and every frame kept; the layers' textures are painted magenta (test overlay only), so each pixel says whether
the layer or the ground under it won. Measure: share of the layer's pixels that go, or come, for ONE frame. Linux, hidden, with fly.sh and film.lua:
  python3 judge.py job DIR MISSION SCRIPT TARGET [LAYER_DIR] [k=v ..]   makes the job folder (LAYER_DIR: what groundbias_layer.py stage wrote; without it the game as it is = the planted fault)
  bash fly.sh NAME DIR                                                  flies it: runs/NAME
  python3 judge.py runs/NAME                                            PASS under 1 % at every distance (800, 1500, 3000, 5000 m), exit 1 else
25.12, L20.15, BSM06, 1080p MSAA: without the layer 1.0 / 8.1 / 52 / 49 %, with it 0.09 % and less to 3 km (4K, FSR 2: 7.6 / 21 / 52 / 83 % and 0.6 % at most). The copies for the map screen show only when they
alone are painted: 76 % (BSM06), 75 % (BSM10), 80 % (BSM04) with FSR 2, none without it."""
import glob, os, re, shutil, struct, sys
import numpy as np
GAME = os.environ.get('BSP_GAME') or os.path.expanduser('~/bsp_ci/game_data'); LIMIT = 1.0; LEAST = 200; JUMP = 10   # JUMP: a pixel whose colour moves less has not changed layers (thin cloud over it: 3 of 255; layer against ground: 38); LEAST: a layer of fewer pixels says nothing
PAINT = ('repterb_00?', 'foldut_05', 'foldut_ijn1', 'airfield_ful*', 'homokos_reptera_00?', 'repterg_00?')
PATH = '{800,12,30,790,12,31}, {1500,15,30,1480,15,31}, {3000,20,30,2980,20,31}, {5000,15,60,4980,15,61}'         # distance, height angle, bearing: from, to (3 s each)


def magenta(n=64):
    d, m = b'', 0
    while n >> m: k = max(1, ((n >> m) + 3) // 4); d += struct.pack('<HHI', 0xF81F, 0xF81F, 0) * k * k; m += 1
    return struct.pack('<4s7I44x', b'DDS ', 124, 0xA1007, n, n, n * n // 2, 0, m) + struct.pack('<2I4s5I', 32, 4, b'DXT1', 0, 0, 0, 0, 0) + struct.pack('<5I', 0x401008, 0, 0, 0, 0) + d


def job(d, mission, script, target, *more):
    kv = dict(a.split('=', 1) for a in more if '=' in a); lay = [a for a in more if '=' not in a]; text = open(os.path.join(GAME, script), encoding='latin-1').read(); path = kv.pop('PATH', PATH)
    think = re.findall(r'SetThink\(\s*\w+\s*,\s*"(\w+)"', text)[0]; tex = os.path.join(d, 'save', 'models', 'textures'); shutil.rmtree(d, ignore_errors=True); os.makedirs(tex)
    for l in lay: shutil.copytree(l, os.path.join(d, 'save'), dirs_exist_ok=True)
    for p in PAINT:
        for f in glob.glob(os.path.join(GAME, 'models', 'textures', p + '.dds')): open(os.path.join(tex, os.path.basename(f)), 'wb').write(magenta())
    env = dict(MISSION=mission, SCRIPT=script, PLAY='43', BURST='30:12', W='1920', HH='1080', GAME=GAME); env.update(kv); open(os.path.join(d, 'job.env'), 'w').write(''.join('%s="%s"\n' % x for x in env.items()))
    open(os.path.join(d, 'head.lua'), 'w').write('RW = { think = "%s", target = "%s", t0 = 28, secs = 3, path = { %s } }\n' % (think, target, path))


def magentas(f):
    from PIL import Image
    im = np.asarray(Image.open(f).convert('RGB')).astype(np.int16); return np.minimum(im[..., 0], im[..., 2]) - im[..., 1]               # > 18: the painted layer


def judge(d):
    log = open(os.path.join(d, 'run', 'guest64.log'), errors='ignore').read(); t = sorted({float(x) for x in re.findall(r'RW pose \d+ t ([\d.]+)', log)}); bad = seen = 0
    shots = sorted((int(re.search(r'frame_(\d+)', f)[1]), int(re.search(r'clock(\d+)', f)[1]) / 10, f) for f in glob.glob(os.path.join(d, 'shots', 'frame_*.png')))
    for k, a in enumerate(t):
        m = [magentas(f) for _, c, f in shots if a + 0.4 <= c < a + 2.9]                                               # not the cut to the new pose
        if len(m) < 5: continue
        v = np.stack(m); m = v > 18; n = m.sum((1, 2)); one = ((m[:-2] == m[2:]) & (m[1:-1] != m[:-2]) & (abs(2 * v[1:-1] - v[:-2] - v[2:]) > 2 * JUMP)).sum((1, 2)); share = 100 * one.sum() / max(n[1:-1].sum(), 1); say = np.median(n) >= LEAST; seen += say; bad += say and share > LIMIT
        print('%s pose %d: %d frames, layer %d px, least / most %.3f, one-frame flicker %.3f %% %s' % (os.path.basename(d), k + 1, len(m), np.median(n), n.min() / max(n.max(), 1), share, 'too small to judge' if not say else 'FAIL' if share > LIMIT else 'ok'))
    print('ground layers %s: %s' % (d, 'NO VERDICT, no layer in the pictures' if not seen else 'FAIL' if bad else 'PASS')); return 1 if bad else 0 if seen else 2


if __name__ == '__main__':
    a = sys.argv[1:]
    if a and a[0] == 'job': job(*a[1:])
    elif len(a) == 1 and os.path.isdir(a[0]): sys.exit(judge(a[0].rstrip('/')))
    else: sys.exit(__doc__)
