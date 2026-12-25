"""sun_judge.py RUN --ref OFF_RUN [--key sun_sea] [--plant-edge N] [--v] - sun glare, god rays, sun glitter (post_sun: sun_glare, sun_rays, sun_sea) in a flight of a SUN_* job,
on Linux (lx_feat.sh / fx_lx.sh) or Windows (win_feat.sh). One line: PASS / FAIL / INCONCLUSIVE. OFF_RUN = the same job with post_sun=0 (either platform).
Pictures, same mission clock and same camera pose in both runs (jobs SUN_*: the ship's course is the script's, the camera hangs on the ship):
  sun   = middle of the white disc of the OFF picture (must be in the frame, not at its edge)
  glare = mean brightness (0..255) RUN - OFF in the ring 0.12 .. 0.30 picture heights around the sun, SKY only (above the horizon line)
  outer = the same in the ring 0.36 .. 0.46: the kernel fades to 0 at 0.5 heights, so glare > outer
  far   = the same beyond 0.55 heights, where the pass draws nothing: other exposure or weather in RUN would show here
  sea   = the glitter: mean brightness RUN / OFF in the sea right below the sun beyond 0.5 heights from it or, if there is none, below the horizon
  edge  = a straight vertical or horizontal step in RUN - OFF (25.12: right of a sun that stands left the haze ended in a line from top to bottom). Light round the sun
          has no straight line. The picture is cut into 4 bands; a step counts where at least 3 of them have it at the same column (row), with the same sign, in two pictures
          a second apart (waves make steps too, never twice at one place). Judged in every pair, also with the sun at the picture's edge or just outside it. --plant-edge N adds N levels left of column 0.41:
          that must FAIL (N 2 and more), and so must a flight with the shader of before 24.12 (BW_FLASH_SOLD: a sun left of the middle)
PASS = no edge above 1.5, settings reached the renderer, sun up, >= 5 picture pairs, glare >= 4 and glare > 1.8 x outer, |far| <= max(1.5, glare / 4), 0 Lua errors, no guest fault, loaded.
What it cannot show: glare and rays are drawn in one pass and added; only an extra flight with sun_rays=0 / sun_sea=0 as --ref separates them (--key sun_rays | sun_sea
only names the part that is compared: the thresholds are then 1.0 for rays, and sea >= 1.03 for the glitter)."""
import os, re, sys
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

def text(d, n):
    for p in (os.path.join(d, n), os.path.join(d, 'run', n), os.path.join(d, 'analysis', n)):   # analysis\\: fx_win.sh (probe=)
        if os.path.isfile(p): return open(p, encoding='utf-8', errors='replace').read()
    return ''
def options(d):
    """the renderer options of the run as the renderer got them (a later key wins), or None: Windows guest64.log, Linux d3d9.ini (written by bsp.sh for this run)."""
    m = re.findall(r"ring: the player's picture settings[^\n]*?\): ([^\n]*)", text(d, 'guest64.log'))
    v = re.findall(r'V: preset [^\n]*?\(from "([^"\n]*)"\)', text(d, 'bsp_r4lib.log'))   # the renderer's own line; Linux and fx_win.sh
    s = v[-1] if v else m[-1] if m else (re.findall(r'^options=(.*)$', text(d, 'd3d9.ini'), re.M) or [None])[-1]
    return None if s is None else dict(kv.split('=', 1) for kv in s.strip().split(',') if '=' in kv)
def asked(d):
    for p in (os.path.join(d, 'job.env'), os.path.join(d, 'job', 'job.env'), os.path.join(d, '..', '..', '..', 'jobs', os.path.basename(os.path.normpath(d)), 'job.env')):
        if os.path.isfile(p):
            m = re.search(r'RENDER="([^"]*)"', open(p, encoding='utf-8', errors='replace').read())
            return dict(kv.split('=', 1) for kv in (m[1] if m else '').split())
    return {}
def health(d):
    """(what is wrong with the flight itself, why its settings are not proven)"""
    g, e = text(d, 'guest64.log'), text(d, 'engine.log'); w, inc = [], []
    if 'MISSION loaded' not in g: w.append('mission not loaded')
    n = len(re.findall(r'lua error|LUA ERR|VIS ERROR', g + e, re.I)); f = len(re.findall(r'guest fault|STOP:', g + text(d, 'out.txt')))
    if n: w.append('%d Lua errors' % n)
    if f: w.append('%d guest fault / STOP lines' % f)
    if 'VIS pose 1 ' not in g + e: w.append('no camera pose')
    o, a = options(d), asked(d)
    if o is None: inc.append('no line that shows the renderer options')
    elif not a: inc.append('no RENDER= in the job')
    else: inc += ["%s=%s did not reach the renderer (%s)" % (k, v, o.get(k)) for k, v in a.items() if o.get(k) != v]
    return w, inc
def shots(d):
    """{mission clock in 0.1 s: picture path}"""
    s, r = os.path.join(d, 'shots'), {}
    for n in sorted(os.listdir(s)) if os.path.isdir(s) else []:
        m = re.match(r'frame_(\d+)_clock(\d+)\.(png|jpg)$', n)
        if m: r[int(m[2])] = os.path.join(s, n)
    return r
def lum(p, h=540):
    m = Image.open(p).convert('RGB'); m = m.resize((m.width * h // m.height, h), Image.BOX)
    return np.asarray(m, np.float32) @ np.array([.299, .587, .114], np.float32)
def disc(L):
    """the sun of a picture: middle of the biggest white area above the middle line (x, y) or None"""
    H, W = L.shape; U = L[:H * 6 // 10]; m = U >= max(225.0, float(U.max()) - 4)
    if m.sum() < H * H * 0.0008: return None
    y, x = np.nonzero(m); cx, cy = np.median(x), np.median(y)
    for _ in range(4):
        k = (x - cx) ** 2 + (y - cy) ** 2 < (0.15 * H) ** 2
        if k.sum() < 20: return None
        cx, cy = x[k].mean(), y[k].mean()
    return (cx, cy) if 0.08 * W < cx < 0.92 * W and cy > 0.05 * H else None
def horizon(L):
    """row of the sea line: the strongest dark step downwards in the row means of the outer columns, between 25 and 75 % of the height"""
    H, W = L.shape; r = np.concatenate([L[:, :W // 8], L[:, -W // 8:]], 1).mean(1); s = np.convolve(r, np.ones(5) / 5, 'same'); a, b = H // 4, H * 3 // 4
    return a + int(np.argmax(s[a - 6:b - 6] - s[a + 6:b + 6]))

def steps(D):
    """the strongest straight step of a difference picture: (height, 'column' | 'row', place as a share)"""
    best = (0.0, '', 0.0)
    for name, A in (('column', D), ('row', D.T)):
        n, W = A.shape; k = max(8, W // 200); g = max(1, W // 960); S = []
        for i in range(4):
            m = np.median(A[n * i // 4:n * (i + 1) // 4], 0); c = np.concatenate([[0.0], np.cumsum(m)]); x = np.arange(k + g, W - k - g)
            S.append((c[x + g + k] - c[x + g]) / k - (c[x - g] - c[x - g - k]) / k)
        S = np.array(S); up, down = np.sort(S, 0)[1], -np.sort(-S, 0)[1]        # 3 of the 4 bands are at least this much up / down
        for v, sign in ((up, 1), (-down, -1)):
            j = int(np.argmax(v))
            if v[j] > abs(best[0]): best = (float(sign * v[j]), name, (j + k + g) / W)
    return best
def full(p): return np.asarray(Image.open(p).convert('RGB'), np.float32) @ np.array([.299, .587, .114], np.float32)

def main():
    a = sys.argv[1:]; v = '--v' in a; a = [x for x in a if x != '--v']; key = 'post_sun'; ref = None; planted = 0.0
    if '--plant-edge' in a: i = a.index('--plant-edge'); planted = float(a[i + 1]); del a[i:i + 2]
    for k in ('--ref', '--key'):
        if k in a: i = a.index(k); x = a[i + 1]; del a[i:i + 2]; ref, key = (x, key) if k == '--ref' else (ref, x)
    if len(a) != 1 or not ref: print(__doc__); return 2
    d = a[0]; name = os.path.basename(os.path.normpath(d)); w, inc = health(d); wr, ir = health(ref)
    inc += ['ref: ' + x for x in wr + ir]
    m = re.search(r'V5 ocean pass: draw 1 .*?sun dir (\S+) (\S+) (\S+) col (\S+) (\S+) (\S+)', text(d, 'bsp_r4lib.log')); sun = m and [float(x) for x in m.groups()]
    if not sun: inc.append('no sun dir line')
    elif sun[1] <= 0 or sum(sun[3:]) <= 0.45: inc.append('no sun in this scene (dir y %.2f, colour sum %.2f)' % (sun[1], sum(sun[3:])))
    A, B = shots(d), shots(ref); rows = []; edges = []
    for c in sorted(A):
        q = [x for x in (c, c - 1, c + 1) if x in B]
        if not q or c < 140: continue                       # the first pose is at 14 s
        P, Q = lum(A[c]), lum(B[q[0]])
        if P.shape != Q.shape: inc.append('picture sizes differ'); break
        D = full(A[c]) - full(B[q[0]])
        if planted: D[:, :int(0.41 * D.shape[1])] += planted
        edges.append((c,) + steps(D))
        s = disc(Q)
        if not s: continue
        H, W = Q.shape; hz = horizon(Q); y, x = np.mgrid[:H, :W]; r = np.hypot(x - s[0], y - s[1]) / H; D = P - Q; sky = y < hz - 6
        t = lambda k: float(D[k].mean()) if k.sum() > 500 else float('nan')
        col = (np.abs(x - s[0]) < 0.07 * H) & (y > hz + 8); z = col & (r > 0.5); z = z if z.sum() > 500 else col
        rows.append((c, s[0] / W, s[1] / H, hz / H, t(sky & (r > .12) & (r < .30)), t(sky & (r > .36) & (r < .46)), t(sky & (r > .55)), float(P[z].mean() / max(1, Q[z].mean()))))
        if v: print('  clock %5.1f sun %.2f %.2f sea line %.2f | glare %6.2f outer %6.2f far %6.2f sea x %.3f' % ((c / 10,) + rows[-1][1:]))
    if len(rows) < 5: inc.append('only %d picture pairs with the sun in them' % len(rows))
    edge = max([(min(abs(x[1]), abs(y[1])), x[2], x[3], x[0]) for x, y in zip(edges, edges[1:]) if y[0] - x[0] <= 12 and x[2] == y[2] and abs(x[3] - y[3]) < 0.006 and x[1] * y[1] > 0] or [(0.0, '', 0.0, 0)])
    if v: print('  steps', ' '.join('%d:%+.1f@%s %.2f' % x for x in edges))
    if edge[0] > 1.5: w.append('a straight edge in the light: %.1f of 255 at %s %.3f of the picture, clock %.1f' % (edge[0], edge[1], edge[2], edge[3] / 10))
    g, o, f, sea = [float(np.nanmedian([r[i] for r in rows])) if rows else float('nan') for i in (4, 5, 6, 7)]
    need = 1.0 if key == 'sun_rays' else 4.0
    if rows and key == 'sun_sea':
        if not sea >= 1.03: w.append('no brighter glitter (x %.3f, need 1.03)' % sea)
    elif rows:
        if not g >= need: w.append('no glare around the sun (%.2f, need %.1f)' % (g, need))
        if not g > 1.8 * o: w.append('the light is not around the sun (ring %.2f, outer %.2f)' % (g, o))
        if not abs(f) <= max(1.5, abs(g) / 4): w.append('the whole sky changed (far %.2f)' % f)
    opt = options(d) or {}; st = 'INCONCLUSIVE' if inc else 'FAIL' if w else 'PASS'
    print('SUN_POST %s %s [%s against %s] | %s | glare ring %+.2f, outer ring %+.2f, far sky %+.2f of 255, straight step %.2f in %d, glitter x %.3f, %d pairs | sun %.0f deg high | %s' % (st, name, key, os.path.basename(os.path.normpath(ref)),
          '; '.join(inc + w) or '0 Lua errors, no fault', g, o, f, edge[0], len(edges), sea, len(rows), np.degrees(np.arcsin(sun[1])) if sun else -1, ' '.join('%s=%s' % (k, opt.get(k)) for k in ('post_sun', 'sun_glare', 'sun_rays', 'sun_sea'))))
    return 2 if inc else 1 if w else 0
if __name__ == '__main__': sys.exit(main())
