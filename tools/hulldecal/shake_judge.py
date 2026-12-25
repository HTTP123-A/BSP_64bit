# shake_judge.py RUN [--expect-fail] [--mark X,Y,R[;X,Y,R...]] [--no-pictures] [--out DIR]   |   --plant            the judge of the hull decal shake flight (SHAKE: shake_fly.sh, shake_tail.lua)
# RUN = the run folder (run/*.log, shots/frame_N_clockC.png). Two independent measures of the same thing, a mark against the plate it lies on, px per frame:
#  1 the renderer's meter ([render] hull_decals_probe): its lines "hdshake frame F ms T marks n hull X px parts Y px" and its last line. Gate: >= 1000 samples,
#    >= 120 frames in a row, hull at most 0.1 px in every frame; no STOP / fault / script error; the ship made >= 12 m/s while she was looked at (>= 8 from the view "turrets" on: her own gun fight turns her). Turned parts (turrets, guns): no sample over 0.1 px either; a flight
#    whose shells hit none of them says so ("not measured") and proves nothing about them.
#  2 the pictures (burst_every=1): around a dark mark the plate's own fine detail gives plate motion from picture to picture (least squares, affine, robust, the
#    mark left out); the next picture is laid back on the plate and the mark's soft shape (plate detail blurred away) is searched there: what is left is the mark's
#    slide. Marks: --mark (pixels of the first picture, R = its radius) or the darkest blobs found near the middle of the picture. Gate on the median mark: 99 % of the frames under PIC px
#    (the pictures' own noise, --plant shows it: tone mapping, water glints and 8 bits make a still mark read 0.02 .. 0.2 px, so the pictures tell pixels, the meter tells tenths).
# Exit 0 PASS, 1 FAIL (with --expect-fail the other way round), 2 no verdict. --plant: made pictures with known slides and made logs with one fault each: every one must be told right.
import glob, os, re, sys
for _k in ("OPENBLAS_NUM_THREADS", "OMP_NUM_THREADS", "MKL_NUM_THREADS"): os.environ[_k] = "1"     # the A40 is a shared machine
import numpy as np
from PIL import Image
from scipy import ndimage as nd
GATE, LEAST, ROW, SPEED, TURNING, PIC = 0.1, 1000, 120, 12.0, 8.0, 0.5

# ---- 1 the meter
def meter(text, lua):
    why, out = [], {}
    fr = [(int(m[1]), float(m[2]), int(m[3]), float(m[4]), float(m[5])) for m in re.finditer(r'hdshake frame (\d+) ms ([0-9.]+) marks (\d+) hull ([0-9.]+) px parts ([0-9.]+) px', text)]
    for name, key in (('hull', 'the hull'), ('parts', 'turned parts')):
        m = re.search(r'shake of the marks on %s: (\d+) samples in (\d+) frames, mean ([0-9.]+) px a frame, 99 %% under ([0-9.]+), most ([0-9.]+) px \(([0-9.]+) m\), over 0\.1 px: (\d+)' % key, text)
        if m: out[name] = dict(samples=int(m[1]), frames=int(m[2]), mean=float(m[3]), p99=float(m[4]), most=float(m[5]), metres=float(m[6]), over=int(m[7]))
    row = best = 0; last = None
    for f in fr: row = row + 1 if last is not None and f[0] == last + 1 else 1; best = max(best, row); last = f[0]
    out['row'] = best; out['frames'] = fr
    if 'hull' not in out: why.append('no last line of the meter')
    else:
        h = out['hull']
        if h['samples'] < LEAST: why.append('%d samples, %d needed' % (h['samples'], LEAST))
        if h['most'] > GATE: why.append('a mark slid %.3f px in one frame (gate %.1f), %d samples over it' % (h['most'], GATE, h['over']))
    p = out.get('parts')
    if p and p['most'] > GATE: why.append('a mark on a turned part slid %.3f px in one frame (gate %.1f), %d samples over it' % (p['most'], GATE, p['over']))
    if best < ROW: why.append('%d frames in a row, %d needed' % (best, ROW))
    if fr and max(f[4] for f in fr) > GATE and not (p and p['most'] > GATE): why.append('a frame line of the turned parts over the gate that the last line does not have')
    if fr and max(f[3] for f in fr) > GATE and not any('slid' in w for w in why): why.append('a frame line over the gate that the last line does not have')
    bad = sorted(set(re.findall(r'STOP:[^\n]*|guest fault[^\n]*|SHK ERROR[^\n]*|[Ll]ua error[^\n]*|hull decals: [^\n]*(?:, off|, ignored)', text + lua)))[:4]
    if bad: why.append('faults: ' + ' | '.join(b[:120] for b in bad))
    views = [(float(m[1]), m[2]) for m in re.finditer(r'SHK t ([0-9.]+) view (\w+)', lua)]; go = [(float(m[1]), float(m[2])) for m in re.finditer(r'SHK t ([0-9.]+) go ([0-9.]+)', lua)]
    if not views: why.append('the script reached no view')
    else:
        v = [s for t, s in go if t >= views[0][0]]; out['speed'] = (min(v), max(v)) if v else (0.0, 0.0)
        guns = min([t for t, w in views if w == 'turrets'], default=1e9)
        for need, part in ((SPEED, [s for t, s in go if views[0][0] <= t < guns + 3]), (TURNING, [s for t, s in go if t >= guns + 3])):
            if (not part and need == SPEED) or min(part, default=99) < need: why.append('the ship made %.1f m/s, %.0f needed' % (min(part, default=0.0), need))
    return why, out

# ---- 2 the pictures
def lum(p):
    a = np.asarray(Image.open(p).convert('RGB'), np.float32); return np.log(a @ np.array([0.299, 0.587, 0.114], np.float32) + 6.0)
def sample(img, A, ys, xs):      # img at A(point), A = 2 x 3 about the window's middle
    cy, cx = (img.shape[0] - 1) / 2, (img.shape[1] - 1) / 2; dy, dx = ys, xs          # ys, xs count from the middle of the window
    return nd.map_coordinates(img, [cy + A[0, 0] * dy + A[0, 1] * dx + A[0, 2], cx + A[1, 0] * dy + A[1, 1] * dx + A[1, 2]], order=1, mode='nearest')
def fit_plate(a, b, ys, xs, w, guess):     # the affine motion a -> b of the fine detail, weights w, robust
    A = np.array([[1, 0, guess[0]], [0, 1, guess[1]]], np.float64); cy, cx = ys.mean(), xs.mean(); r = max(ys.max() - cy, xs.max() - cx)
    gy0, gx0 = np.gradient(a); gy, gx = gy0, gx0; dy, dx = (ys - cy) / r, (xs - cx) / r
    J = np.stack([gy, gy * dy, gy * dx, gx, gx * dy, gx * dx], -1).reshape(-1, 6); err = 1.0
    for it in range(12):
        e = (a - sample(b, A, ys, xs)).ravel(); s = 1.48 * np.median(np.abs(e[w.ravel() > 0])) + 1e-6; k = w.ravel() * (1 - np.clip(e / (4.0 * s), -1, 1) ** 2) ** 2
        H = (J * k[:, None]).T @ J + 1e-9 * np.eye(6); d = np.linalg.solve(H, (J * k[:, None]).T @ e)
        A[0, 2] += d[0]; A[0, 0] += d[1] / r; A[0, 1] += d[2] / r; A[1, 2] += d[3]; A[1, 0] += d[4] / r; A[1, 1] += d[5] / r
        if abs(d).max() < 1e-4: break
    e = (a - sample(b, A, ys, xs)); m = w > 0; q = float(np.corrcoef(a[m], (a - e)[m])[0, 1]); return A, q
def coarse(a, b, w, most):       # whole-pixel start: phase correlation of the fine detail
    F = np.fft.rfft2(a * w); G = np.fft.rfft2(b * w); c = np.fft.irfft2(np.conj(F) * G / (np.abs(F) * np.abs(G) + 1e-9), a.shape); c = np.fft.fftshift(c); h, x = c.shape[0] // 2, c.shape[1] // 2
    c = nd.gaussian_filter(c, 0.8)[h - most:h + most + 1, x - most:x + most + 1]; i = np.unravel_index(np.argmax(c), c.shape); return i[0] - most, i[1] - most
def slide(a, b, R, most, oy=0, ox=0):        # a, b: the mark's soft shape on the same plate; in a the mark is oy, ox off the middle: where it went, by its shape (mean and gain free)
    n = a.shape[0] // 2; k = int(1.5 * R); a = nd.shift(a, (-oy, -ox), order=0, mode='nearest'); b = nd.shift(b, (-oy, -ox), order=0, mode='nearest'); T = a[n - k:n + k + 1, n - k:n + k + 1]; yy, xx = np.mgrid[-k:k + 1, -k:k + 1]; W = np.clip(1.5 - np.hypot(yy, xx) / R, 0, 1) ** 0.5; W /= W.sum()
    def cost(dy, dx):
        q = nd.shift(b, (-dy, -dx), order=1, mode='nearest')[n - k:n + k + 1, n - k:n + k + 1] if (dy % 1 or dx % 1) else b[n - k + int(dy):n + k + 1 + int(dy), n - k + int(dx):n + k + 1 + int(dx)]
        t, u = T - (W * T).sum(), q - (W * q).sum(); return 1 - (W * t * u).sum() / np.sqrt((W * t * t).sum() * (W * u * u).sum() + 1e-12)
    most = min(most, n - k - 1); step = max(1, int(R / 8)); best = min(((cost(y, x), y, x) for y in range(-most, most + 1, step) for x in range(-most, most + 1, step)), key=lambda c: c[0])
    while step > 1: step = max(1, step // 2); best = min(((cost(y, x), y, x) for y in (best[1] - step, best[1], best[1] + step) for x in (best[2] - step, best[2], best[2] + step) if max(abs(y), abs(x)) <= most), key=lambda c: c[0])
    y0, x0 = best[1], best[2]; dy, dx = float(y0), float(x0)
    for _ in range(8):           # least squares on the shape, gain and mean free
        q = nd.shift(b, (-dy, -dx), order=1, mode='nearest')[n - k:n + k + 1, n - k:n + k + 1]; gy, gx = np.gradient(q)
        J = np.stack([gy, gx, -(q - q.mean()), -np.ones_like(q)], -1).reshape(-1, 4); w = W.ravel(); e = (T - q).ravel(); d = np.linalg.lstsq(J * np.sqrt(w)[:, None], e * np.sqrt(w), rcond=None)[0]
        dy += d[0]; dx += d[1]
        if abs(d[0]) + abs(d[1]) < 1e-3: break
    if abs(dy - y0) > R / 2 or abs(dx - x0) > R / 2: dy, dx = float(y0), float(x0)
    return dy, dx, 1 - best[0]
def track(pics, x, y, R, most=48):          # the mark (x, y, R of the first picture) through the row: [(slide px, plate motion px, how alike the plate, the mark)]
    out = []; half = int(3.0 * R) + most; a = None; cy, cx = float(y), float(x); my = mx = 0.0          # my, mx: where the mark is now on the plate, from where it was in the first picture
    for i, get in enumerate(pics):
        b = get()
        if a is not None:
            iy, ix = int(round(cy)), int(round(cx)); fy, fx = cy - iy, cx - ix
            if min(iy, ix) < half or iy + half >= b.shape[0] or ix + half >= b.shape[1]: break
            sl = (slice(iy - half, iy + half + 1), slice(ix - half, ix + half + 1)); p, q = a[sl], b[sl]; fine = lambda z: nd.gaussian_filter(z, 1.0) - nd.gaussian_filter(z, 4.0)
            yy, xx = np.mgrid[-half:half + 1, -half:half + 1].astype(np.float64); rr = np.hypot(yy, xx); w = ((rr > 1.35 * R) & (rr < 2.9 * R) & (np.hypot(yy - my, xx - mx) > 1.35 * R)).astype(np.float64); pf, qf = fine(p), fine(q)
            g = coarse(pf, qf, nd.gaussian_filter(w, 3.0), most // 2); A, alike = fit_plate(pf, qf, yy, xx, w, g)
            back = sample(q, A, yy, xx); s = max(2.0, R / 6.0); dy, dx, same = slide(nd.gaussian_filter(p, s), nd.gaussian_filter(back, s), R, most, int(round(my)), int(round(mx))); my += dy; mx += dx
            if np.hypot(my, mx) > most: my = mx = 0.0
            out.append((float(np.hypot(dy, dx)), float(np.hypot(A[0, 2], A[1, 2])), alike, same)); cy += A[0, 2]; cx += A[1, 2]
        a = b
    return out
def find_marks(img, most=6):                # dark round spots with brighter plate on every side (8 of them), near the middle of the picture: a scorch, not a funnel top or a shadowed corner
    h, w = img.shape; f = 2; s = img[:h // f * f, :w // f * f].reshape(h // f, f, w // f, f).mean((1, 3)); out = []
    for R in (h / 100.0, h / 75.0, h / 55.0):
        r = R / f; a = nd.gaussian_filter(s, 0.35 * r); g = nd.gaussian_filter(s, 0.45 * r); side = np.full(s.shape, 1e9, np.float32); top = np.full(s.shape, -1e9, np.float32)
        for k in range(8): q = np.roll(g, (-int(round(2.1 * r * np.sin(k * np.pi / 4))), -int(round(2.1 * r * np.cos(k * np.pi / 4)))), (0, 1)); side = np.minimum(side, q); top = np.maximum(top, q)
        d = side - a - 0.5 * (top - side); pk = (d == nd.maximum_filter(d, int(2 * r) | 1)) & (d > 0.25); pk[:int(h * 0.3 / f)] = pk[int(h * 0.72 / f):] = False; pk[:, :int(w * 0.08 / f)] = pk[:, int(w * 0.92 / f):] = False
        out += [(float(d[p]), p[1] * f, p[0] * f, 1.5 * R) for p in map(tuple, np.argwhere(pk))]
    out.sort(reverse=True); keep = []
    for d, x, y, R in out:
        if all(np.hypot(x - k[1], y - k[2]) > 1.2 * (R + k[3]) for k in keep): keep.append((d, x, y, R))
        if len(keep) == most: break
    return [(x, y, R) for d, x, y, R in keep]
def pictures(d, marks, out, fr):
    S = sorted((int(re.search(r'frame_(\d+)', p)[1]), p) for p in glob.glob(os.path.join(d, 'shots', 'frame_*.png'))); row = []
    for f, p in S:                          # the longest row of neighbouring frames
        if row and row[-1][-1][0] == f - 1: row[-1].append((f, p))
        else: row.append([(f, p)])
    if not row: return None
    row = max(row, key=len); print('pictures: %d, the longest row %d (frame %d .. %d)' % (len(S), len(row), row[0][0], row[-1][0]))
    if len(row) < 10: return None
    first = lum(row[0][1]); marks = marks or find_marks(first)
    keep = {}
    def get(i):
        if i not in keep:
            keep.pop(i - 1, None); keep[i] = lum(row[i][1])
        return keep[i]
    n = len(row); from concurrent.futures import ProcessPoolExecutor
    if not marks: print('  no mark found in the first picture'); return None
    with ProcessPoolExecutor(min(len(marks), 6)) as ex: res = list(ex.map(_one, [([p for f, p in row], m) for m in marks]))
    good = []; by = {}
    for (x, y, R), t in zip(marks, res):
        a = np.array([v[0] for v in t]) if t else np.zeros(0); al = float(np.median([v[2] for v in t])) if t else 0.0; sm = float(np.median([v[3] for v in t])) if t else 0.0; ok = len(t) >= 0.9 * (n - 1) and al > 0.6 and sm > 0.9
        print('  mark at %d,%d radius %d: %d frames, slide mean %.3f median %.3f 99 %% %.3f most %.3f px a frame; over 1 px: %d | plate moves %.2f px, alike %.3f, mark alike %.3f%s' % (
            x, y, R, len(a), a.mean() if len(a) else 0, np.median(a) if len(a) else 0, np.percentile(a, 99) if len(a) else 0, a.max() if len(a) else 0, (a > 1).sum(), np.median([v[1] for v in t]) if t else 0, al, sm, '' if ok else ' (not used)'))
        if ok: good.append((x, y, R, a))
    if out:                                 # a picture with the marks that were followed, and a strip of one of them, 12 pictures in a row
        os.makedirs(out, exist_ok=True); from PIL import ImageDraw; im = Image.open(row[0][1]).convert('RGB'); dr = ImageDraw.Draw(im)
        for (x, y, R) in marks: dr.ellipse([x - 1.5 * R, y - 1.5 * R, x + 1.5 * R, y + 1.5 * R], outline=(255, 60, 60), width=3)
        im.resize((1920, 1920 * im.size[1] // im.size[0]), Image.LANCZOS).save(os.path.join(out, 'marks.jpg'), quality=92)
        if good:
            x, y, R, a = max(good, key=lambda g: np.percentile(g[3], 99)); k = int(np.argmax(a[:-12])) if len(a) > 24 else 0; k = max(0, min(k - 3, n - 12)); H = int(2.2 * R); st = Image.new('RGB', (6 * (2 * H + 4), 2 * (2 * H + 4)))
            for j in range(12): c = Image.open(row[k + j][1]).convert('RGB').crop((int(x) - H, int(y) - H, int(x) + H, int(y) + H)); ImageDraw.Draw(c).text((6, 4), 'frame %d' % row[k + j][0], fill=(255, 255, 0)); st.paste(c, ((j % 6) * (2 * H + 4), j // 6 * (2 * H + 4)))
            st.save(os.path.join(out, 'strip.jpg'), quality=93)
    if not good: return None
    worst = max(good, key=lambda g: g[3].mean()); med = np.median(np.array([g[3][:min(len(g[3]) for g in good)] for g in good]), 0)     # what all marks do together
    m = {f: h for f, ms, k, h, q in fr}; line = {}
    for off in range(-3, 4):                # the picture N shows the renderer's frame N + off: the shift at which both agree best, and how well
        p = [(med[i], m[row[i + 1][0] + off]) for i in range(len(med)) if row[i + 1][0] + off in m]
        if len(p) >= 30 and np.std([q[0] for q in p]) > 0 and np.std([q[1] for q in p]) > 0: line[off] = (float(np.corrcoef(np.array(p).T)[0, 1]), len(p), float(np.mean([q[0] for q in p])), float(np.mean([q[1] for q in p])))
    if line: off = max(line, key=lambda o: line[o][0]); print('  against the meter, frame by frame (offset %d): correlation %.3f over %d frames, pictures mean %.3f px, meter (worst mark of the frame) mean %.3f px' % ((off,) + line[off]))
    print('  all marks together (median of %d): mean %.3f, 99 %% %.3f, most %.3f px a frame' % (len(good), med.mean(), np.percentile(med, 99), med.max()))
    return med
def _one(job):
    P, (x, y, R) = job; return track([lambda p=p: lum(p) for p in P], x, y, R)

# ---- made pictures and logs
def made(slides, seed=3, size=700, R=40):   # a riveted plate that drifts and rolls, a soft scorch on it that slides by slides[i] in frame i
    rng = np.random.default_rng(seed); N = size + 200; P = nd.gaussian_filter(rng.normal(0, 1, (N, N)), 1.2) * 0.12; P[::37] -= 0.25; P[:, ::61] -= 0.2; P = nd.gaussian_filter(P, 0.7); yy, xx = np.mgrid[0:size, 0:size].astype(np.float64); out = []; py = px = 0.0
    for i, (sy, sx) in enumerate(slides):
        py += 0.31 * np.sin(i * 0.3); px += 0.17; an = 0.0004 * np.sin(i * 0.2); c = size / 2
        Y = c + (yy - c) * np.cos(an) - (xx - c) * np.sin(an) - py; X = c + (yy - c) * np.sin(an) + (xx - c) * np.cos(an) - px
        d = np.hypot(Y - c - sy, X - c - sx) / R; th = np.arctan2(Y - c - sy, X - c - sx); M = np.exp(-1.5 * np.clip(1.25 + 0.15 * np.sin(3 * th) - d, 0, 1)); v = 110 * np.exp(nd.map_coordinates(P, [Y + 100, X + 100], order=1)) * M
        out.append(np.log(np.clip(np.round(v + rng.normal(0, 0.7, v.shape)), 0, 255).astype(np.float32) + 6.0))
    return out
def plant():
    bad = 0
    def say(name, ok, more=''):
        nonlocal bad; bad += not ok; print('%-66s %s %s' % (name, 'ok' if ok else 'WRONG', more))
    n = 14
    for name, jump in (('a still mark', 0.0), ('a mark that jumps 0.6 px every third frame', 0.6), ('4 px', 4.0), ('30 px', 30.0)):
        s = [(0.35 * jump * (i % 3 == 1), 0.937 * jump * (i % 3 == 1)) for i in range(n)]; want = np.array([np.hypot(s[i][0] - s[i - 1][0], s[i][1] - s[i - 1][1]) for i in range(1, n)]); t = track([lambda p=p: p for p in made(s)], 350, 350, 40); got = np.array([v[0] for v in t])
        say('pictures: %s' % name, len(got) == n - 1 and np.abs(got - want).max() < 0.12 + 0.05 * jump, 'told %.3f most, true %.3f; error at most %.3f px' % (got.max(), want.max(), np.abs(got - want).max()))
    L = ''.join('hdshake frame %d ms 16.70 marks 12 hull 0.0031 px parts 0.0000 px\n' % (500 + i) for i in range(400)); E = 'hull decals: shake of the marks on the hull: %d samples in 400 frames, mean 0.0030 px a frame, 99 %% under 0.01, most %.3f px (0.000 m), over 0.1 px: %d -> BSPCHECK hull_shake_hull ok\n'
    lua = 'SHK t 98.0 view beam hp 0.80\n' + ''.join('SHK t %d.0 go %.1f hp 0.8 y 0.1\n' % (t, 14.9) for t in range(60, 190, 5)); T = L + E % (4800, 0.009, 0)
    say('log: a good flight passes', not meter(T, lua)[0], str(meter(T, lua)[0]))
    for name, a, b in (('one mark that slid 0.31 px once', L + E % (4800, 0.31, 1), lua), ('a frame line over the gate only', T.replace('520 ms 16.70 marks 12 hull 0.0031', '520 ms 16.70 marks 12 hull 0.4100'), lua), ('no meter at all', '', lua), ('a turret whose few marks slide 0.73 px', T + E.replace('the hull:', 'turned parts:') % (352, 0.731, 352), lua), ('700 samples', L + E % (700, 0.009, 0), lua),
                       ('every tenth frame without marks', ''.join(x + '\n' for i, x in enumerate(T.splitlines()) if i % 10), lua), ('a ship that lies still', T, lua.replace('go 14.9', 'go 0.4')), ('a program that stopped', T + 'STOP: address 0\n', lua), ('no view', T, '')):
        say('log: %s fails' % name, bool(meter(a, b)[0]), str(meter(a, b)[0])[:110])
    print('SHAKE JUDGE PLANT %s' % ('CAUGHT' if not bad else 'MISSED (%d)' % bad)); return 1 if bad else 0

def main(argv):
    if '--plant' in argv: return plant()
    arg = lambda k: argv[argv.index(k) + 1] if k in argv else None
    if not argv or argv[0].startswith('--'): print(__doc__ or 'shake_judge.py RUN | --plant'); return 2
    d = argv[0]; read = lambda *n: '\n'.join(open(p, errors='replace').read() for k in n for p in sorted(glob.glob(os.path.join(d, 'run', k)) or glob.glob(os.path.join(d, k))))
    env = os.path.join(d, 'job', 'job.env'); up = 'hull_decals_plant=1' in (open(env).read() if os.path.exists(env) else ''); want = '--expect-fail' in argv
    text, lua = read('bsp_r4lib.log') or read('bsp_r4host.log'), read('guest64.log')       # out.txt repeats the renderer's log
    why, o = meter(text, lua + read('engine.log'))
    for k in ('hull', 'parts'):
        if k in o: s = o[k]; print('meter %-5s: %d samples in %d frames, mean %.4f, 99 %% under %.2f, most %.3f px (%.3f m), over 0.1 px: %d' % (k, s['samples'], s['frames'], s['mean'], s['p99'], s['most'], s['metres'], s['over']))
    fr = o['frames']
    if fr:
        h = np.array([f[3] for f in fr]); ms = np.array([f[1] for f in fr]); q = np.array([f[4] for f in fr])
        print('frame lines: %d, %d in a row; worst hull mark of a frame: mean %.4f, 99 %% %.4f, most %.4f px; turned parts: mean %.3f, most %.3f px; frame time ms 1 %% %.1f, median %.1f, 99 %% %.1f; ship %.1f .. %.1f m/s' % ((len(fr), o['row'], h.mean(), np.percentile(h, 99), h.max(), q.mean(), q.max()) + tuple(np.percentile(ms, (1, 50, 99))) + o.get('speed', (0, 0))))
    med = None
    if '--no-pictures' not in argv:
        mk = arg('--mark'); med = pictures(d, [tuple(float(v) for v in m.split(',')) for m in mk.split(';')] if mk else None, arg('--out') or os.path.join(d, 'judge'), fr)
        if med is not None and np.percentile(med, 99) > PIC: why.append('pictures: the marks slide %.2f px (99 %%), gate %.1f' % (np.percentile(med, 99), PIC))
        if med is None and glob.glob(os.path.join(d, 'shots', '*.png')): why.append('pictures: no mark could be followed')
    bad = bool(why); ok = not bad if not want else any(' slid ' in w for w in why) and not any(w.startswith(('faults', 'no last', 'the script')) for w in why)      # a plant whose program stopped proves nothing
    print('SHAKE %s%s %s%s' % ('PASS' if ok else 'FAIL', ' (a fault was expected%s)' % (', hull_decals_plant=1' if up else '') if want else '', os.path.basename(os.path.normpath(d)), ': ' + '; '.join(why) if why else ''))
    return 0 if ok else 1
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
