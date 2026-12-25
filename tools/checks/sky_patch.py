"""sky_patch.py - offline check of [v] sky_clouds (ng2_sky 25/12): drift and detail of our overcast skies. Windows, Python 3 + numpy.
  python -B tools/checks/sky_patch.py [--plant] [--bench] [--pictures DIR] [--sky PREFIX STEP] [--shaders DIR] [--textures DIR]
The real sky_patch.h (text patch, mark, cube, noise tile, constants) is compiled into src/x64/clean/tests/sky_clouds/sky_render.cpp, which draws the box
with the game's own shader texts on WARP. Pictures: hdr_sky_066 (stock overcast) and a computed sky whose value is known for every direction; --sky takes others, e.g.
  --sky D:/BSP_work/ng2_sky/sky/overlay/models/textures/hdr_sky_201 1        --bench: GPU time on the real card, 1920 x 1080, sky over the whole picture
 1 text     Off and every other shader: byte for byte the stock text; the 4 texts of the sky box are patched at Low / High and compile; a text without an anchor is refused
 2 stock    a sky without our mark through the patched text = the stock text, bit for bit; no stock picture carries the mark; what sky_mark.py writes the host reads
 3 values   finite, never negative, mean brightness within 2 % of the stock picture at any time
 4 time     no jump from picture to picture over more than a whole cycle, the same after 100 hours; clouds go 1 cloud length a minute the way of the wind (box turned or not),
            and the detail goes with them
 5 horizon  the rows below 2 degrees stand still and are the painted picture
 6 seams    no step where two faces meet; every wall and the roof show the direction they should
 7 shimmer  half a pixel of camera movement changes no more than in the stock sky (+ 0.0016)
 8 cost     instructions and texture reads
--plant [--only REGEX]: faults put into copies of sky_patch.h; each one must be caught. Last line: SKY PATCH PASS | FAIL (N)."""
import concurrent.futures, ctypes, glob, os, re, shutil, struct, subprocess, sys, tempfile
import numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'x64', 'clean', 'tests', 'sky_clouds')); import sky_mark
ctypes.windll.kernel32.SetErrorMode(3)
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); HOST = ROOT + '/src/x64/renderer/src/host_dx11'; TEST = ROOT + '/src/x64/clean/tests/sky_clouds'
A = sys.argv[1:]
def opt(name, n=1, d=None): return (A[A.index(name) + 1] if n == 1 else A[A.index(name) + 1:A.index(name) + 1 + n]) if name in A else d
SM5 = opt('--shaders', 1, 'C:/BSP/BSP_Source/assets/shaders/shaders_sm5'); TEX = opt('--textures', 1, 'C:/BSP/BSP_Source/assets/textures/models')
IDLE = 0x40 | 0x08000000
PS, VS = ('skybox0F3.pso.hlsl', 'skybox0T3.pso.hlsl'), ('skybox0F3.vso.hlsl', 'skybox0T3.vso.hlsl')
OTHERS = ('fogsurface0F3.pso.hlsl', 'ship0T3.pso.hlsl', 'bterrain0T3.vso.hlsl', 'ocean0T3.pso.hlsl')


def alpha_patch(src):
    """compileCached's patchAlphaTest, its strings read from bsp_r4host.cpp"""
    m = re.search(rb'static const std::string from = "((?:[^"\\]|\\.)*)", to = "((?:[^"\\]|\\.)*)";', open(HOST + '/bsp_r4host.cpp', 'rb').read())
    if not m: sys.exit('sky_patch: patchAlphaTest strings not found in bsp_r4host.cpp')
    return src.replace(m[1], m[2], 1) if b'oC0.w' in src else src


class Lab:
    """one build of sky_render.exe; edits = [(old, new)] in sky_patch.h"""
    def __init__(self, tmp, tag, edits=()):
        self.d = os.path.join(tmp, tag).replace('\\', '/'); os.makedirs(self.d); s = open(HOST + '/sky_patch.h', encoding='utf-8').read()
        for a, b in edits:
            if a not in s: raise SystemExit('sky_patch: plant %s: "%s" is not in sky_patch.h any more' % (tag, a))
            s = s.replace(a, b)
        open(self.d + '/sky_patch.h', 'w', encoding='utf-8', newline='\n').write(s); shutil.copy(TEST + '/sky_render.cpp', self.d)
        vc = sorted(glob.glob('C:/Program Files*/Microsoft Visual Studio/*/*/VC/Auxiliary/Build/vcvars64.bat'))
        if not vc: raise SystemExit('sky_patch: no MSVC vcvars64.bat')
        bat = self.d + '/b.bat'
        open(bat, 'w').write('@set "PATH=%%PATH%%;C:\\Program Files (x86)\\Microsoft Visual Studio\\Installer"\r\n@call "%s" >nul\r\ncl /nologo /std:c++17 /EHsc /O2 /W4 /I. sky_render.cpp /Fe:sky_render.exe >build.log 2>&1\r\n' % vc[-1])
        r = subprocess.run(['cmd', '/c', bat.replace('/', '\\')], cwd=self.d, creationflags=IDLE); log = open(self.d + '/build.log', errors='replace').read()
        if r.returncode or 'warning' in log: raise SystemExit('sky_patch: %s did not build clean:\n%s' % (tag, log[-2500:]))

    def run(self, jobs, mode='warp', name='j'):
        open('%s/%s.txt' % (self.d, name), 'w').write('\n'.join(jobs))
        r = subprocess.run([self.d + '/sky_render.exe', mode, '%s/%s.txt' % (self.d, name)], capture_output=True, text=True, errors='replace', creationflags=IDLE)
        if r.returncode or 'DONE' not in r.stdout: raise RuntimeError((r.stdout + r.stderr)[-700:].strip() or 'exit %d' % r.returncode)
        return r.stdout

    def pic(self, n):
        b = open(self.d + '/' + n, 'rb').read(); w, h = struct.unpack('<2I', b[:8]); os.remove(self.d + '/' + n); return np.frombuffer(b, np.float32, w * h * 3, 8).reshape(h, w, 3)


def lum(p): return p @ np.array([.3, .5, .2], np.float32)
def rays(yaw, pitch, fov, w, h):
    y, p = np.radians([yaw, pitch]); t = np.tan(np.radians(fov) / 2); u, v = np.meshgrid(((np.arange(w) + .5) / w * 2 - 1) * t * w / h, (1 - (np.arange(h) + .5) / h * 2) * t)
    R, U, F = np.array([np.cos(y), 0, -np.sin(y)]), np.array([-np.sin(y) * np.sin(p), np.cos(p), -np.cos(y) * np.sin(p)]), np.array([np.sin(y) * np.cos(p), np.sin(p), np.cos(y) * np.cos(p)])
    d = F + u[..., None] * R + v[..., None] * U; return d / np.linalg.norm(d, axis=-1, keepdims=True)


# ---- the computed sky: smooth, different in every direction, clouds of some degrees
def known(d):
    x, y, z = d[..., 0], np.maximum(d[..., 1], 0), d[..., 2]
    g = 1 + .35 * np.sin(5 * x + 1) * np.cos(4 * z - 2 * y) + .25 * np.sin(23 * x - 9 * z + 7 * y) + .15 * np.cos(31 * z + 13 * x)
    return np.stack([g * (1 + .3 * x), g, g * (1 - .3 * z + .2 * y)], -1) * .5


def texdirs(face, n):
    """direction through each texel centre of the three pictures (models/sky/skybox.mmod; the same table as skylib.faces)"""
    q = (np.arange(n) + .5) / n; u, v = np.meshgrid(q, q)
    if face == 'a': d = np.stack([2 * u - 1, np.ones_like(u), 1 - 2 * v], -1)
    else:
        up = v < .5; h = np.where(up, 1 - 2 * v, 2 - 2 * v); s = np.where(up, 2 * u - 1, 1 - 2 * u); o = np.where(up, 1., -1.)
        d = np.stack([o, h, s], -1) if face == 'b' else np.stack([s, h, -o], -1)
    return d / np.linalg.norm(d, axis=-1, keepdims=True)


def write_known(pre):
    for f, n in (('a', 512), ('b', 1024), ('c', 1024)):
        c = known(texdirs(f, n)); e = np.floor(np.log2(c.max(-1))) + 1; m = np.floor(c / np.exp2(e)[..., None] * 255 + .5); t = np.zeros((n, n, 4), np.uint8); t[..., :3] = np.clip(m[..., ::-1], 0, 255); t[..., 3] = e + 128
        h = bytearray(128); h[:4] = b'DDS '; struct.pack_into('<7I', h, 4, 124, 0x1007, n, n, n * 4, 0, 0); open('%s_%s.dds' % (pre, f), 'wb').write(bytes(h) + t.tobytes())


def sky(pre, step): return 'sky %s %d' % (' '.join('%s_%s.dds' % (pre, c) for c in 'abc'), step)


def check(L, report=False, skies=()):
    bad = []; say = print if report else (lambda *a: None); d = L.d
    # 1 text
    jobs, want = [], []
    for n in PS + VS + OTHERS:
        if not os.path.exists(SM5 + '/' + n): continue
        t = open(SM5 + '/' + n, 'rb').read(); open(d + '/in_' + n, 'wb').write(alpha_patch(t) if '.pso.' in n else t)
        for s in (0, 1, 2): jobs.append('patch %s %s/in_%s %s/out%d_%s %d' % (n, d, n, d, s, n, s)); want.append((n, s))
    broken = open(d + '/in_' + PS[1], 'rb').read().replace(b'r4.yyyy)).xyz;', b'r4.yyyy) + 0.0).xyz;'); open(d + '/broken.hlsl', 'wb').write(broken)
    jobs.append('patch %s %s/broken.hlsl %s/broken_out.hlsl 2' % (PS[1], d, d)); out = [l.split() for l in L.run(jobs).splitlines() if l.startswith('patch ')]
    for (n, s), l in zip(want, out):
        a, b = open(d + '/in_' + n, 'rb').read(), open('%s/out%d_%s' % (d, s, n), 'rb').read(); ours = n in PS + VS and s > 0
        if (a == b) == ours or (b'sky_clouds' in b) != ours or l[5] != 'ok': bad.append('text: %s at %d: %s, %s' % (n, s, ' '.join(l[3:]), 'unchanged' if a == b else 'changed'))
    if out[-1][5] != 'REFUSED' or open(d + '/broken_out.hlsl', 'rb').read() != broken: bad.append('text: a text without the blend line was not refused')
    if len(out) != len(want) + 1: bad.append('text: %d answers' % len(out))
    text = lambda lv: 'text %s/in_%s %s/in_%s %d' % (d, PS[1], d, VS[1], lv)
    stock = TEX + '/hdr_sky_066'; write_known(d + '/known')
    # 2 stock skies, 8 cost
    views = ((60, 25, 60, 320, 180), (200, 70, 90, 320, 180), (315, 5, 40, 320, 180)); v = lambda q, n: 'view %g %g %g %d %d %s/%s' % (*q, d, n); j = []
    for lv in (0, 1, 2):
        j += [text(lv), sky(stock, 0), 'lum 1.7', 'time 77']
        for t in (0, 1): j += ['tone %d' % t] + [v(q, 's%d%d%d' % (lv, t, i)) for i, q in enumerate(views)]
    o = L.run(j); cost = re.findall(r'level (\d) instructions (-?\d+) reads (\d+)', o); say('  instructions / reads: ' + ', '.join('%s %s / %s' % (('Off', 'Low', 'High')[int(a)], b, c) for a, b, c in cost))
    if 'WARNING' in o: bad.append('text: the compiler warns: ' + o[o.index('WARNING'):][:200])
    for a, b, c in cost:
        if not 0 < int(b) <= (60, 105, 130)[int(a)] or int(c) > (4, 6, 9)[int(a)]: bad.append('cost: level %s has %s instructions, %s reads' % (a, b, c))
    ref = {(t, i): L.pic('s0%d%d' % (t, i)) for t in (0, 1) for i in range(3)}
    for lv in (1, 2):
        for k, r in ref.items():
            if L.pic('s%d%d%d' % ((lv,) + k)).tobytes() != r.tobytes(): bad.append('stock: a sky without the mark differs at level %d (tone %d, view %d)' % (lv, *k))
    j, want = [], []   # the mark: what sky_mark.py writes the host reads; a few dark texels, a wrong check bit or no mark are nothing
    base = np.zeros((64, 64, 4), np.uint8); base[...] = (200, 210, 190, 126)
    for st in (1, 2, 3):
        for fc in (1, 2, 3): j.append(sky_mark.mark(base.copy(), st, fc)); want.append((str(st), str(fc)))
    for how in range(4):
        t = sky_mark.mark(base.copy(), 2, 1) if how == 3 else base.copy()
        if how == 1: t[0, 5, :3] //= 2
        if how == 2: t[0, :24, :3] //= 2
        if how == 3: t[0, 23, :3] //= 2   # its last check bit is a 0
        j.append(t); want.append(('0', '0'))
    for i, t in enumerate(j):
        h = bytearray(128); h[:4] = b'DDS '; struct.pack_into('<7I', h, 4, 124, 0x1007, 64, 64, 256, 0, 0); open('%s/mark%d.dds' % (d, i), 'wb').write(bytes(h) + t.tobytes())
    m = re.findall(r'^mark \S+ (\d) (\d)', L.run(['mark %s/mark%d.dds' % (d, i) for i in range(len(j))]), re.M)
    if m != want: bad.append('mark: the host reads %s, written %s' % (m, want))
    if report:
        n = sorted(p for p in glob.glob(TEX + '/hdr_sky_*.dds') if not re.search(r'sky_20[123]_', p)); m = re.findall(r'^mark \S+ (\d) (\d)', L.run(['mark ' + p.replace('\\', '/') for p in n]), re.M)
        if len(m) != len(n) or any(x != ('0', '0') for x in m): bad.append('stock: a stock picture carries our mark')
        say('  %d stock pictures, none marked' % len(n))
    # 3 values and brightness
    big = ((60, 25, 60, 480, 270), (200, 75, 90, 480, 270))
    for pre, st in [(stock, 2), (d + '/known', 1)] + list(skies):
        j = [text(0), sky(pre, 0), 'lum 1', 'tone 0'] + [v(q, 'r%d' % i) for i, q in enumerate(big)]
        for lv in (1, 2):
            j += [text(lv), sky(pre, st)]
            for t in (0, 3.3, 7.1, 360001): j += ['time %g' % t] + [v(q, 'b%d_%d_%g' % (lv, i, t)) for i, q in enumerate(big)]
        L.run(j); worst = 0
        for i in range(2):
            r = L.pic('r%d' % i)
            for lv in (1, 2):
                for t in (0, 3.3, 7.1, 360001):
                    p = L.pic('b%d_%d_%g' % (lv, i, t)); worst = max(worst, abs(p.mean() / r.mean() - 1))
                    if not np.isfinite(p).all() or p.min() < 0: bad.append('values: NaN or negative light (%s level %d time %g)' % (os.path.basename(pre), lv, t))
        say('  %s: brightness within %.2f %% of the stock picture' % (os.path.basename(pre), worst * 100))
        if not worst < .02: bad.append('brightness: %s changes by %.1f %%' % (os.path.basename(pre), worst * 100))
    # 4 time: 30 pictures a second through more than a whole cycle (12 s), straight up and at 20 degrees; then the same 100 hours later
    n = 400
    for lv in (1, 2):
        for name, t0, cnt in (('cycle', 0, n), ('100 hours', 360000, 60)):
            j = [text(lv), sky(stock, 1), 'lum 1', 'tone 0']
            for k in range(cnt): j += ['time %.5f' % (t0 + k / 30), v((40, 88, 60, 96, 54), 'u%d' % k), v((130, 20, 40, 96, 54), 'w%d' % k)]
            L.run(j)
            for q in 'uw':
                f = np.log(np.array([lum(L.pic('%s%d' % (q, k))) for k in range(cnt)]) + 1e-6); s = np.abs(np.diff(f, axis=0)); step = s.max((1, 2)); mean = s.mean((1, 2))
                if report and name == 'cycle': say('  level %d %s: largest change of a pixel from picture to picture %.4f, mean %.5f (min %.5f max %.5f)' % (lv, 'zenith' if q == 'u' else '20 deg', step.max(), mean.mean(), mean.min(), mean.max()))
                if step.max() > .05 or mean.max() > 2.5 * np.median(mean): bad.append('time: a jump at level %d, %s, %s (pixel %.3f, mean %.4f against %.4f)' % (lv, name, q, step.max(), mean.max(), np.median(mean)))
                if mean.min() < 1e-6: bad.append('time: the clouds stand still at level %d (%s)' % (lv, name))
    left = {}   # the way: straight up, 30 degrees over 360 rows; 1.2 s = 0.012 plane units = 7.9 pixels toward azimuth 70 (screen: x = +x, up = -z when looking up with yaw 0)
    for lv in (1, 2):
        for rot in (0, 90):
            j = [text(lv), sky(stock, 1), 'rotate %d' % rot, 'lum 1', 'tone 0']; ts = [k * .6 for k in range(21)]
            for k, t in enumerate(ts): j += ['time %g' % t, v((0, 90, 30, 360, 360), 'm%d' % k)]
            L.run(j + ['rotate 0']); f = [np.log(lum(L.pic('m%d' % k)) + 1e-6) for k in range(21)]; got = []
            f = [x - x.mean() for x in f]; m = 16; c = slice(m, -m)
            for k in range(0, 19):
                a, b = f[k][c, c], f[k + 2]; best = min((float(((b[m + dy:b.shape[0] - m + dy, m + dx:b.shape[1] - m + dx] - a) ** 2).mean()), dx, dy) for dy in range(-10, 11) for dx in range(-10, 11)); got.append((best[1], best[2], best[0] / (float(((b[c, c] - a) ** 2).mean()) + 1e-12)))
            px = .012 / (2 * np.tan(np.radians(15)) / 360); w = np.array([.94, .342]) * px; g = np.array(got); mid = np.median(g[:, :2], 0); way = np.array([mid[0], -mid[1]]) * [1, -1]
            say('  level %d box turned %d: 1.2 s move the clouds %d %d pixels, expected %.1f %.1f; left over after the move %.2f' % (lv, rot, mid[0], mid[1], w[0], w[1], np.median(g[:, 2])))
            if np.abs(way - w).max() > 2.1: bad.append('drift: level %d box turned %d: %s pixels, expected %s' % (lv, rot, way, w.round(1)))
            left[lv, rot] = np.median(g[:, 2])   # the cross-fade leaves something at Low too; the detail of High must not add to it
            if left[lv, rot] > .7 or left[lv, rot] > left[1, rot] + .06: bad.append('drift: level %d box turned %d: the picture does not go as a whole (%.2f left, Low %.2f)' % (lv, rot, left[lv, rot], left[1, rot]))
    # 5 horizon, 6 seams and directions (the computed sky)
    for lv in (1, 2):
        q = [(a, 6, 15, 320, 180) for a in (0, 45, 90, 180, 270)]; j = [text(lv), sky(d + '/known', 1), 'lum 1', 'tone 0', 'time 1'] + [v(x, 'h%d' % i) for i, x in enumerate(q)] + ['time 6.2'] + [v(x, 'g%d' % i) for i, x in enumerate(q)]
        e = [(45, 35.26, 20, 320, 320), (135, 35.26, 20, 320, 320), (225, 20, 20, 320, 320), (315, 20, 20, 320, 320), (0, 45, 20, 320, 320), (90, 45, 20, 320, 320), (180, 45, 20, 320, 320), (270, 45, 20, 320, 320)]
        L.run(j + ['time 2.9'] + [v(x, 'e%d' % i) for i, x in enumerate(e)]); worst = 0
        for i, x in enumerate(q):
            r = rays(*x); low = (r[..., 1] < np.sin(np.radians(2))) & (r[..., 1] > 0); a, b = L.pic('h%d' % i), L.pic('g%d' % i); worst = max(worst, np.abs(a[low] / known(r[low]) - 1).max())
            if (a[low] != b[low]).any(): bad.append('horizon: the rows below 2 degrees move (level %d, azimuth %d)' % (lv, x[0]))
            if (a[r[..., 1] > .12] == b[r[..., 1] > .12]).all(): bad.append('horizon: nothing moves above 7 degrees')
        if worst > .012: bad.append('horizon: %.1f %% off the painted picture (level %d)' % (worst * 100, lv))
        seam = far = 0
        for i, x in enumerate(e):
            r = rays(*x); p = L.pic('e%d' % i); g = np.log(lum(p)); m = np.abs(r).argmax(-1) * 2 + (np.take_along_axis(r, np.abs(r).argmax(-1)[..., None], -1)[..., 0] > 0); far = max(far, np.percentile(np.abs(np.log(p / known(r))), 99))
            for ax in (0, 1):
                s = np.abs(np.diff(g, axis=ax)); edge = np.diff(m, axis=ax) != 0
                if edge.sum() > 30: near = np.zeros_like(edge); [np.logical_or(near, np.roll(edge, k, ax), out=near) for k in (-6, -5, -4, 4, 5, 6)]; seam = max(seam, s[edge].mean() / s[near & ~edge].mean())
        say('  level %d: horizon %.2f %% off the painted picture and still; step at the edges of the box %.2f x its neighbourhood; 99 %% of the corner views within %.2f of the known sky' % (lv, worst * 100, seam, far))
        if seam > 1.35: bad.append('seams: a step at an edge of the box, %.1f x the neighbourhood (level %d)' % (seam, lv))
        if far > .35: bad.append('seams: a face shows the wrong direction (level %d: %.2f off)' % (lv, far))
    # 7 shimmer: the camera goes up by half a pixel; that picture must lie in the middle of its neighbours (a pixel as large as at 1080 rows, fov 50)
    f = 6.25; j = []; W = (5, 8, 12, 20)
    for lv, st in ((0, 0), (2, 2)): j += [text(lv), sky(stock, st), 'lum 1', 'tone 0', 'time 5'] + ['view 100 %.6f %g 240 135 %s/n%d_%d_%d' % (x + k * f / 270, f, d, lv, x, k) for x in W for k in (0, 1, 2)]
    L.run(j); err = {}
    for lv in (0, 2):
        for x in W: q = [np.log(lum(L.pic('n%d_%d_%d' % (lv, x, k)))) for k in (0, 1, 2)]; err[lv, x] = float(np.sqrt(((q[1] - (q[0] + q[2]) / 2) ** 2).mean()))
    say('  shimmer at %s degrees: stock %s, High %s' % (W, *(' '.join('%.4f' % err[lv, x] for x in W) for lv in (0, 2))))
    for x in W:
        if not err[2, x] <= err[0, x] + .0016: bad.append('shimmer: half a pixel of camera at %d degrees: High %.4f, the stock sky %.4f' % (x, err[2, x], err[0, x]))
    return bad


PLANTS = [('the patch leaks into Off', [('if (setting <= 0) return 0;', 'setting = std::max(setting, 1);')], 'text'),
          ('a syntax error in the added text', [('float3 a = d, b = d;', 'float3 a = d, b = d')], 'COMPILE'),
          ('a stock sky takes our lines', [('[branch] if (skOn.x > 0.5)', '[branch] if (skOn.x > -0.5)')], 'stock'),
          ('the mark is any dark texel', [('v == markBits(step, face)', 'v != 1u')], 'mark|MARK|stock'),
          ('the detail makes the sky brighter', [('skNoise.zw) - 1.0;', 'skNoise.zw) - 0.6;')], 'brightness'),
          ('NaN overhead', [('/ max(length(box), 1e-3); d.y', '/ sqrt(4999.0 - length(box)); d.y')], 'values|brightness'),
          ('the phases jump at full weight', [('w1 = saturate(abs(2.0 * p0 - 1.0) * 2.5 - 0.75);', 'w1 = 0.5;')], 'time: a jump'),
          ('the clock is a float', [('wrap(travel / kCycle)', 'wrap((float)travel / (float)kCycle)')], 'time'),
          ('the detail goes against the wind', [('P * 2.6 - skNoise.xy', 'P * 2.6 + skNoise.xy'), ('P.yx * 0.83 - skNoise.zw', 'P.yx * 0.83 + skNoise.zw'), ('kWarp = 0.006f, kDetail = 0.18f', 'kWarp = 0.012f, kDetail = 0.36f')], 'drift'),
          ('the wind turns with the box', [('rowX[0] * kHeading[0] + rowZ[0] * kHeading[1], rowX[2] * kHeading[0] + rowZ[2] * kHeading[1]', 'kHeading[0] + 0 * rowX[0], kHeading[1] + 0 * rowZ[0]')], 'drift'),
          ('the haze at the horizon moves', [('#define SK_LO 0.045', '#define SK_LO -0.1'), ('max(d.y, SK_LO)', 'max(d.y, 0.045)')], 'horizon'),
          ('a wall is mirrored', [('wall(5, c, 0);', 'wall(5, c, h);')], 'seams|horizon'),
          ('the roof is upside down', [('const uint32_t ty = n - 1 - y;', 'const uint32_t ty = y;')], 'seams|brightness'),
          ('the detail has no mips', [('SkTile.Sample(SkS, P * 2.6 - skNoise.xy)', 'SkTile.SampleLevel(SkS, P * 2.6 - skNoise.xy, 0)'), ('SkTile.Sample(SkS, P.yx * 0.83 - skNoise.zw)', 'SkTile.SampleLevel(SkS, P.yx * 0.83 - skNoise.zw, 0)')], 'shimmer'),
          ('the detail is grain, like cloth', [('amp *= 0.5f)', 'amp *= 1.0f)')], 'shimmer'),
          ('ten more texture reads', [('const float2 P = d.xz', 'for (int i = 0; i < 10; i++) d.x += 1e-7 * SkTile.SampleLevel(SkS, d.xz * i, 0).x;\n    const float2 P = d.xz')], 'cost')]


def pictures(L, dest, pre, step):
    """stock / Low / High, the same view; crops at full size of a 1920 and a 3840 picture; High 20 s later"""
    from PIL import Image
    os.makedirs(dest, exist_ok=True); d = L.d; n = os.path.basename(pre); k = None
    for w, h in ((1920, 1080), (3840, 2160)):
        o = Image.new('RGB', (2400, 1200))
        for i, (lv, t) in enumerate(((0, 0), (1, 5), (2, 5), (2, 25))):
            L.run(['text %s/in_%s %s/in_%s %d' % (d, PS[1], d, VS[1], lv), sky(pre, step if lv else 0), 'time %g' % t, 'view 60 27 58 %d %d %s/p' % (w, h, d)]); p = L.pic('p'); k = k or .7 / np.percentile(p, 98)
            im = Image.fromarray((np.clip(p * k, 0, 1) ** (1 / 2.2) * 255 + .5).astype(np.uint8))
            if w == 1920: im.save('%s/%s_%s.png' % (dest, n, ('stock', 'low', 'high', 'high_20s_later')[i]))
            for r, (x, y) in enumerate(((.25, .25), (.6, .62))): o.paste(im.crop((int(x * w), int(y * h), int(x * w) + 600, int(y * h) + 600)), (i * 600, r * 600))
        o.save('%s/%s_crops_%d.png' % (dest, n, h)); print('  %s/%s_crops_%d.png: stock, Low, High, High 20 s later' % (dest, n, h))


def main():
    tmp = tempfile.mkdtemp(prefix='sky_patch_'); bad = []
    try:
        L = Lab(tmp, 'real'); s = opt('--sky', 2); bad = check(L, True, [(s[0], int(s[1]))] if s else ())
        host = ''.join(open(f, encoding='utf-8', errors='replace').read() for f in glob.glob(HOST + '/*.[ich]*') if not f.endswith(('sky_patch.h', 'bsp_r4host_sky.inl')))
        for w in (r'register\((b10|t20|t21|s14)\)', r'PSSetConstantBuffers\(10,', r'PSSetShaderResources\((20|21),', r'PSSetSamplers\(14,'):
            if re.search(w, host): bad.append('slots: somebody else uses %s' % w)
        if '--pictures' in A: pictures(L, opt('--pictures'), *((s[0], int(s[1])) if s else (TEX + '/hdr_sky_066', 2)))
        if '--bench' in A:
            j = []
            for lv, st in ((0, 0), (1, 2), (2, 2), (2, 0), (0, 0)): j += ['text %s/in_%s %s/in_%s %d' % (L.d, PS[1], L.d, VS[1], lv), sky(TEX + '/hdr_sky_066', st), 'bench %s%s 60 60 1920 1080 10' % (('Off', 'Low', 'High')[lv], '' if st or not lv else '_stock_sky')]
            print('\n'.join('  ' + l for l in L.run(j, 'hw').splitlines() if l.startswith(('bench', 'adapter', 'cube'))))
        if '--plant' in A:
            def one(i):
                name, edits, word = PLANTS[i]
                try: b = check(Lab(tmp, 'plant%d' % i, edits))
                except RuntimeError as e: b = [str(e)]
                return name, [x for x in b if re.search(word, x)], b
            with concurrent.futures.ThreadPoolExecutor(3) as ex:
                for name, hit, b in ex.map(one, [i for i, p in enumerate(PLANTS) if re.search(opt('--only', 1, ''), p[0])]):
                    print('PLANT %s: %s -> %s' % ('CAUGHT' if hit else 'MISSED', name, (hit or b or ['nothing'])[0][:150].replace('\n', ' ')), flush=True)
                    if not hit: bad.append('plant not caught: ' + name)
    finally: shutil.rmtree(tmp, ignore_errors=True)
    for b in bad: print('  ' + b)
    print('SKY PATCH %s' % ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
