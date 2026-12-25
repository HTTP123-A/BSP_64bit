"""check_sky.py - holds the three overcast skies, their cubes and their scene values against the rules they were made for.

  python check_sky.py [step ...]     every rule for every sky, exit 1 if one is broken (about a minute)
  python check_sky.py --plant        breaks each rule on purpose, one after the other: every fault has to be caught, and by its own rule
                                     (--only=light,exposure: the plants of these rules, to run the parts side by side)
Reads the finished files (BSP_SKY, see skylib.py) and, for the range of the stock overcast scenes, the scenes of BSP_DATA.
"""
import os, re, struct, sys, tempfile, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import skylib as K
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'x64', 'clean', 'tests', 'sky_clouds')); import sky_mark
lum = lambda c: np.asarray(c) @ K.LUMA
E, W = ('g_Environment',), ('g_Weather',); CUBE = E + ('Lights', 'AmbientCube', 'HDR'); FOG = W + ('Fog', 'DirFogColor'); H_ANGLE = 130.0
SIDES = {'+x': 'Left', '-x': 'Right', '+y': 'Top', '-y': 'Bottom', '+z': 'Front', '-z': 'Back'}

# ---- the stock overcast scenes: day, no sun disc, a sky we can read
def block(t, name):
    i = t.find('"%s" {' % name)
    if i < 0: return {}
    out, path, deep = {}, [], 0
    for l in t[i:].split('\n'):
        l = l.strip()
        if l.endswith('{'): path.append(l[:-1].strip().strip('"')); continue
        if l.startswith('}'):
            path.pop()
            if not path: break
            continue
        m = re.match(r'"?([^"=]+?)"? = (\w) (.*?) ;', l)
        if m: out[tuple(path + [m[1]])] = float(m[3]) if m[2] in 'FI' else m[3].strip('"')
    return out
def linear(v, path, key='L', gamma=2.2): return np.array([v[path + (c,)] for c in 'RGB']) ** gamma * v[path + (key,)]
def ship_of(v):
    """the light on a ship of these scene values (skylib.ship_light), and the part of it that is the sun"""
    cube = {k: linear(v, CUBE + (n,)) for k, n in SIDES.items()}; sun = linear(v, E + ('Lights', 'Diffuse'), 'Luminance')
    to = K.direction(v.get(E + ('Lights', 'Angles', 'HorizontalAngle'), H_ANGLE), v.get(E + ('Lights', 'Angles', 'VerticalAngle'), 40.0)); zero = np.zeros(3)
    return lum(K.ship_light(cube, sun, to)), lum(K.ship_light({k: zero for k in cube}, sun, to))
def stock():
    looks, D, w = {}, K.dome('light')[0], None
    for d, _, fs in os.walk(K.ASSETS + 'universe/scenes/missions'):
        for f in fs:
            if not f.lower().endswith('.scn'): continue
            t = open(os.path.join(d, f), 'rb').read().decode('latin1')
            if 'Sun = S "" ;' not in t: continue
            v = block(t, 'g_Environment')
            if v.get(E + ('Sun',)) == '' and v.get(E + ('Skybox',)): looks[tuple(sorted((k, x) for k, x in v.items() if 'Lights' in k or 'Skybox' in k[-1]))] = v
    rows = []
    for v in looks.values():
        name, g = v[E + ('Skybox',)], v[E + ('SkyboxLuminance',)]
        if not os.path.exists(K.ASSETS + 'textures/models/hdr_%s_a.dds' % name): continue
        S = K.sample(K.small_sky(name), D) * g; mid = float(np.median(lum(S)))
        if mid < .10: continue                                                  # night and the near black storms
        sky = float(lum((S * D[:, 1:2]).sum(0) / D[:, 1].sum())); low = float(lum(S[D[:, 1] < .06].mean(0))); s, sun = ship_of(v)
        rows.append(dict(sky=name, median=mid, horizon=low, ship=s / sky, sun=sun / s, gloss=v[E + ('Lights', 'Specular', 'Luminance')] * lum([v[E + ('Lights', 'Specular', c)] ** 2.2 for c in 'RGB'])))
    return rows

# ---- the rules: each takes the state of one sky and answers (good, what it measured)
def state(step, most=4096):
    name = K.STEPS[step]; s = dict(step=step, name=name, raw={}, small={}, values=K.scene_values(step, H_ANGLE), tex=K.load_sky(name, most)); tmp = tempfile.mkdtemp(prefix='sky')
    for c in 'abc':
        s['raw'][c] = open(K.sky_file(name, c), 'rb').read()
        p = [q for q in (K.SKIES + up + 'small/hdr_%s_%s.dds' % (name, c) for up in ('../', '../../../')) if os.path.exists(q)]; s['small'][c] = open(p[0], 'rb').read() if p else b''
    a, b = K.make_cube(step, H_ANGLE, tmp); s['cube'], s['ocean'] = ([K.read_cube(p, m) for m in range(8)] for p in (a, b)); s['cube_head'] = [open(p, 'rb').read(128) for p in (a, b)]; s['cube_size'] = [os.path.getsize(p) for p in (a, b)]
    for p in (a, b): os.remove(p)
    os.rmdir(tmp); return s
def files(s):
    bad = []
    for c in 'abc':
        ref = bytearray(open(K.ASSETS + 'textures/models/hdr_sky_066_%s.dds' % c, 'rb').read(128)); want = {'a': (1024, 512)}.get(c, (2048, 1024))
        for b, n, which in ((s['raw'][c], want[0], 'big'), (s['small'][c], want[1], 'small')):
            ref[12:24] = struct.pack('<3I', n, n, n * n * 4)
            if len(b) != 128 + n * n * 4: bad.append('%s %s: %d bytes, not %d' % (which, c, len(b), 128 + n * n * 4)); continue
            if b[:128] != bytes(ref): bad.append('%s %s: header' % (which, c))
            a = np.frombuffer(b[128:], np.uint8).reshape(n, n, 4)
            if sky_mark.read(a) != (list(K.STEPS).index(s['step']) + 1, ' abc'.index(c)): bad.append('%s %s: no mark: the renderer does not know this sky' % (which, c))
            a = a.reshape(-1, 4)[sky_mark.N:]     # the mark halves the mantissas of its 24 texels on purpose
            if a[..., 3].min() < 110 or a[..., 3].max() > 134 or a[..., :3].max(-1).min() < 120: bad.append('%s %s: a texel that is black, wild or without its exponent' % (which, c))
    ref = open(K.ASSETS + 'textures/effects/hdr_rcs_scene12.dds', 'rb').read(128)
    if any(h != ref for h in s['cube_head']) or any(n != 1048688 for n in s['cube_size']): bad.append('cube header or size')
    return not bad, '; '.join(bad) or 'headers and sizes as stock (walls 2048 and 1024, cube 128 with 8 mips)'
def seams(s):
    """across the eight edges of the box: the step between the two faces against the steps between texels beside it"""
    worst, step = 0, 90 / s['tex']['b'].shape[0]; t = np.linspace(-.98, .98, 1500); el = np.degrees(np.arctan((t + 1) / 2 / np.sqrt(2)))
    for k in range(8):
        if k < 4: D = [K.direction(45 + 90 * k + o * step, el) for o in (-2.5, -1.5, -.5, .5, 1.5, 2.5)]
        else:
            P = {4: (t, 1), 5: (1, t), 6: (t, -1), 7: (-1, t)}[k]; x, z = np.broadcast_arrays(*[np.asarray(q, float) for q in P]); D = []
            for o in (-2.5, -1.5, -.5, .5, 1.5, 2.5): d = np.stack([x, np.full(x.shape, 1 + o * np.radians(step) * 2), z], -1); D.append(d / np.linalg.norm(d, axis=-1, keepdims=True))
        L = np.log(np.maximum([lum(K.sample(s['tex'], d)) for d in D], 1e-4)); d = np.abs(np.diff(L, axis=0)).mean(1); worst = max(worst, d[2] / max(np.median(d[[0, 1, 3, 4]]), .0015))
    return worst < 2.2, 'step across an edge of the box / step beside it: at most %.2f (limit 2.2)' % worst
def repeat(s):
    """the same clouds twice: around the horizon, and on the flat of the clouds (km at a height of 1)"""
    worst = 0; az = np.arange(720) / 2
    for lo in (6, 12, 24, 40, 55):
        P = np.array([np.log(lum(K.sample(s['tex'], K.direction(az, lo + e))) + 1e-4) for e in np.linspace(0, lo * .45, 12)]); P -= P.mean(1, keepdims=True)
        F = np.fft.rfft(P, axis=1); F[:, :14] = 0; q = np.fft.irfft((abs(F) ** 2).sum(0)); worst = max(worst, (q / q[0])[40:-40].max())
        M = np.fft.irfft((F ** 2).sum(0)); worst = max(worst, abs(M).max() / q[0] * .8)                             # and mirrored
    n = 384; g = (np.arange(n) / n - .5) * 7; x, z = np.meshgrid(g, g); D = np.stack([x, np.ones_like(x), z], -1).reshape(-1, 3); D /= np.linalg.norm(D, axis=1, keepdims=True)
    L = np.log(lum(K.sample(s['tex'], D)) + 1e-4).reshape(n, n); f = np.fft.fft2(L); fx, fy = np.meshgrid(np.fft.fftfreq(n) * n, np.fft.fftfreq(n) * n); L = np.fft.ifft2(f * (np.hypot(fx, fy) > 14)).real
    q = np.fft.irfft2(abs(np.fft.rfft2(L, (2 * n, 2 * n))) ** 2); o = np.fft.irfft2(abs(np.fft.rfft2(np.ones((n, n)), (2 * n, 2 * n))) ** 2); fx, fy = np.meshgrid(np.fft.fftfreq(2 * n) * 2 * n, np.fft.fftfreq(2 * n) * 2 * n)
    m = (np.hypot(fx, fy) > 55) & (o > .25 * n * n); flat = (q[m] / o[m]).max() / (q[0, 0] / o[0, 0]); return worst < .55 and flat < .55, 'same clouds again: %.2f around, %.2f on the flat (limit 0.55; the stock skies 0.10 .. 0.65, a copy 1)' % (worst, flat)
def horizon(s):
    """no line along the horizon: the change per 0.1 degree that all directions share, in the lowest 5 degrees; the haze of each direction in the lowest 2 (above that
    a single direction may well have the edge of a cloud); and stillness at the very bottom"""
    e = np.arange(.03, 5, .1); a = np.arange(0, 360, .5); L = np.log(np.maximum([lum(K.sample(s['tex'], K.direction(a, x))) for x in e], 1e-4)); d = np.diff(L, axis=0); same = abs(np.median(d, 1)).max()
    sector = abs(np.median(d[e[1:] < 2].reshape(-1, 12, d.shape[1] // 12), 2)).max(); still = abs(L[:6] - L[:1]).max()
    return same < .02 and sector < .05 and still < .05, 'per 0.1 deg: %.3f all around (limit 0.02), %.3f in one direction below 2 deg (0.05); lowest half degree within %.3f (0.05)' % (same, sector, still)
def cubes(s):
    D = K.cube_dirs(128); up = D[..., 1] > .03; S = K.sample(K.load_sky(s['name'], 256), K.turned(D[up], 180.0 - H_ANGLE)); C, O = s['cube'], s['ocean']; bad = []
    r = np.corrcoef(np.log(lum(C[0][up]) + 1e-4), np.log(lum(S) + 1e-4))[0, 1]; q = float(np.median(lum(C[0][up]) / lum(S)))
    if r < .985 or abs(q - 1) > .03: bad.append('is not the sky')
    low = O[0][[0, 1, 4, 5]]; m = abs(np.log(low[:, 64:] + 1e-4) - np.log(low[:, 63::-1] + 1e-4)).mean()
    if m > .01: bad.append('_ocean is not the mirrored sky (%.3f)' % m)
    line = abs(np.log(lum(C[0][[0, 1, 4, 5], 64])) - np.log(lum(C[0][[0, 1, 4, 5], 63]))).mean()
    if line > .05: bad.append('a line at the horizon of the plain cube (%.3f)' % line)
    for k in range(1, 8):
        for T in (C, O):
            if abs(np.log(T[k].mean() / T[0].mean())) > .06 or T[k].mean(-1).std() > T[k - 1].mean(-1).std() * 1.02: bad.append('mip %d' % k)
    return not bad, 'r %.3f, ratio %.3f%s' % (r, q, ''.join('; ' + b for b in dict.fromkeys(bad)))
def fog(s):
    """the fog of the shaders at the far end against the horizon of the turned picture, in all directions; and the scene has to stay a day"""
    v = s['values']; a = np.arange(0, 360, 5.0); d = K.direction(a); c = {n: linear(v, FOG + (n,), gamma=1) for n in ('Right', 'Left', 'Front', 'Back')}
    F = d[:, [0]] ** 2 * np.where(d[:, [0]] < 0, c['Left'], c['Right']) + d[:, [2]] ** 2 * np.where(d[:, [2]] < 0, c['Back'], c['Front'])
    H = K.sample(s['tex'], K.direction(a - v[E + ('SkyboxRotate',)], .4)); x = abs(F / H - 1); day = float(lum([v[W + ('Fog', 'FogColor', k)] for k in 'RGB'])) * v[W + ('Fog', 'FogColor', 'L')]
    return x.max() < .16 and x.mean() < .06 and day > .18, 'fog against horizon: %.1f %% off in the mean (6), %.1f %% at most (16); FogColor %.2f (night below 0.15)' % (x.mean() * 100, x.max() * 100, day)
def light(s):
    """no bright ship under a dark sky: the ship against the sky inside the range of the stock overcast scenes and well under its top, a weak sun, a low shine.
    The darker a stock sky, the brighter its ships against it (3.4 .. 5.9 under medians of 0.24 .. 0.31, 8.1 and 9.4 under 0.17 and 0.13). A first limit at the middle (3.8) made ships that
    were nearly black in flight (25.12)"""
    v = s['values']; D = K.dome(s['step'])[0]; S = K.sample({c: K.box(t, t.shape[0] // 256) for c, t in s['tex'].items()}, D); sky = float(lum((S * D[:, 1:2]).sum(0) / D[:, 1].sum())); ship, sun = ship_of(v); r = ship / sky
    lo, hi = min(x['ship'] for x in STOCK), max(x['ship'] for x in STOCK); mid = hi * .62; puff = float(lum([v[W + ('CloudLights', 'Sun', k)] ** 2.2 for k in 'RGB'])) / sky
    gloss = v[E + ('Lights', 'Specular', 'Luminance')]; most = np.median([x['gloss'] for x in STOCK])
    return lo * .85 <= r <= mid and sun / ship < .42 and gloss < most and v[E + ('Sun',)] == '' and puff < 1.2, 'ship / sky %.2f (stock %.2f .. %.2f, limit %.2f), %.0f %% of it sun, shine %.1f (stock %.1f), puffs %.2f x sky' % (r, lo, hi, mid, sun / ship * 100, gloss, most, puff)
MEDIAN = {'light': (.26, .35), 'heavy': (.11, .15), 'storm': (.065, .095)}     # each step clearly darker than the one before (first flight: the storm was as bright as the heavy sky)
def exposure(s):
    D = K.dome(s['step'])[0]; L = lum(K.sample({c: K.box(t, t.shape[0] // 256) for c, t in s['tex'].items()}, D)); m, h, top = float(np.median(L)), float(L[D[:, 1] < .06].mean()), float(L.max())
    a, b = [x['median'] for x in STOCK], [x['horizon'] for x in STOCK]; lo, hi = MEDIAN[s['step']]; H = K.sample(s['tex'], K.direction(np.arange(0, 360, 5.0), .5)); warm = float((H[:, 0] / H[:, 2]).max())
    return lo <= m <= hi and min(b) * .55 <= h <= max(b) * 1.1 and top < 3 and warm < 1.18, 'median %.3f (%s %.3f .. %.3f; stock %.3f .. %.3f), horizon %.3f (stock %.3f .. %.3f), haze red / blue %.2f at most (1.18), brightest %.2f' % (
        m, s['step'], lo, hi, min(a), max(a), h, min(b), max(b), warm, top)
RULES = [files, seams, repeat, horizon, cubes, fog, light, exposure]

# ---- planted faults: (rule that has to catch it, what is wrong, how)
def plants():
    def tex(f):
        def go(s): s['tex'] = {k: t.copy() for k, t in s['tex'].items()}; f(s['tex'], s)
        return go
    def value(k, f):
        def go(s): s['values'] = dict(s['values']); s['values'][k] = f(s['values'][k])
        return go
    def head(s): b = bytearray(s['raw']['b']); b[80] = 64; s['raw'] = dict(s['raw'], b=bytes(b))
    def short(s): s['small'] = dict(s['small'], a=s['small']['a'][:-4])
    def hole(s): b = bytearray(s['raw']['c']); b[5000:5004] = b'\0\0\0\0'; s['raw'] = dict(s['raw'], c=bytes(b))
    def nomark(s): b = bytearray(s['raw']['a']); b[128:128 + 4 * sky_mark.N] = b[640:644] * sky_mark.N; s['raw'] = dict(s['raw'], a=bytes(b))
    def edge(t, s): n = t['b'].shape[0]; t['b'][:n // 2] *= 1.06
    def roof(t, s): t['a'][:] = t['a'][::-1].copy()
    def redraw(change):
        def go(t, s):
            for k, rows, D in K.walls({k: x.shape[0] for k, x in t.items()}): t[k][rows] = K.sample(s['old'], change(D.reshape(-1, 3))).reshape(D.shape)
        return lambda s: (s.update(old=s['tex']), tex(go)(s))
    def twice(D): a, e = np.degrees(np.arctan2(D[:, 0], D[:, 2])) % 120, np.degrees(np.arcsin(np.clip(D[:, 1], -1, 1))); return K.direction(a, np.maximum(e, 0))
    def tiled(D):
        y = np.maximum(D[:, 1], 1e-3); p = np.stack([D[:, 0] / y, np.ones(len(D)), D[:, 2] / y], 1); near = np.hypot(p[:, 0], p[:, 2]) < 6; p[:, ::2] = np.where(near[:, None], (p[:, ::2] + 60) % 1.7 + .2, p[:, ::2]); return p / np.linalg.norm(p, axis=1, keepdims=True)
    def band(lo, hi, f):
        def go(t, s):
            for k, rows, D in K.walls({k: x.shape[0] for k, x in t.items()}): e = np.degrees(np.arcsin(np.clip(D[..., 1], -1, 1))); t[k][rows] = np.where(((e >= lo) & (e < hi))[..., None], t[k][rows] * f, t[k][rows])
        return tex(go)
    def cube(f):
        def go(s): s['cube'] = [c.copy() for c in s['cube']]; s['ocean'] = [c.copy() for c in s['ocean']]; f(s)
        return go
    def turn(s): s['cube'][0] = s['cube'][0][[4, 5, 2, 3, 1, 0]]
    def brighter(s): s['cube'][0] *= 1.1
    def unmirrored(s): s['ocean'][0][:, 64:] = s['cube'][0][:, 64:]
    def cut(s): s['cube'][0][[0, 1, 4, 5], 64:] = .02
    def swap(s): v = s['values'] = dict(s['values']); [v.update({FOG + ('Right', c): v[FOG + ('Left', c)] * .7, FOG + ('Left', c): v[FOG + ('Right', c)]}) for c in 'RGBL']
    def unturned(s): s['values'] = dict(K.scene_values(s['step'], 180.0)); s['values'][E + ('SkyboxRotate',)] = H_ANGLE - 180
    def times(f): return tex(lambda t, s: [t.__setitem__(k, t[k] * f) for k in 'abc'])
    LI = E + ('Lights',)
    return [(files, 'wrong pixel format', head), (files, 'a file cut short', short), (files, 'a black texel', hole), (files, 'a sky without the mark', nomark), (seams, 'one wall 6 % brighter', tex(edge)), (seams, 'roof upside down', tex(roof)),
            (repeat, 'the same 120 degrees three times', redraw(twice)), (repeat, 'clouds of one tile', redraw(tiled)), (horizon, 'a brighter strip below 1 degree', band(-1, 1, 1.05)), (horizon, 'a dark line at 2 degrees', band(2, 2.15, .93)),
            (cubes, 'cube turned by 90 degrees', cube(turn)), (cubes, 'cube 10 % brighter', cube(brighter)), (cubes, '_ocean without the mirror', cube(unmirrored)), (cubes, 'black below the horizon', cube(cut)),
            (fog, 'left and right swapped, one darker', swap), (fog, 'fog of another sun angle', unturned), (fog, 'fog so dark that the mission is a night', value(W + ('Fog', 'FogColor', 'L'), lambda x: .1)),
            (light, 'ship light of a clear day', value(LI + ('Diffuse', 'Luminance'), lambda x: 5.0)), (light, 'ambient light three times', lambda s: [value(CUBE + (n, 'L'), lambda x: 3 * x)(s) for n in SIDES.values()]),
            (light, 'the shine of a clear day', value(LI + ('Specular', 'Luminance'), lambda x: 20.0)), (light, 'a sun disc', value(E + ('Sun',), lambda x: 'SunDayTime')), (light, 'white puffs', value(W + ('CloudLights', 'Sun', 'G'), lambda x: 1.0)),
            (exposure, 'sky three times too bright', times(3.0)), (exposure, 'sky three times too dark', times(.3)),
            (exposure, 'as bright as the next step', times(1.6)), (exposure, 'haze the colour of sand', tex(lambda t, s: [t[k].__imul__(np.array([1.12, 1, .88], np.float32)) for k in 'abc'])), (light, 'ships as in the dark stock skies', value(LI + ('Diffuse', 'Luminance'), lambda x: x * 4))]

if __name__ == '__main__':
    plant = '--plant' in sys.argv; steps = [a for a in sys.argv[1:] if a in K.STEPS] or list(K.STEPS); STOCK = stock(); bad = 0
    print('stock overcast looks: ' + ', '.join('%s median %.2f horizon %.2f ship/sky %.1f sun %.0f%%' % (r['sky'], r['median'], r['horizon'], r['ship'], r['sun'] * 100) for r in STOCK))
    if plant:
        S = state(steps[1] if len(steps) > 1 else steps[0], 1024)
        only = next((x[7:].split(',') for x in sys.argv if x.startswith('--only=')), None)
        for rule, what, how in [p for p in plants() if not only or p[0].__name__ in only]:
            s = dict(S); clean = rule(s)[0]; how(s); good, said = rule(s); ok = clean and not good; bad += not ok; print('%-6s %-9s %-42s %s' % ('caught' if ok else 'MISSED' if clean else 'UNCLEAN', rule.__name__, what, said), flush=True)
    else:
        for step in steps:
            s = state(step)
            for rule in RULES: good, said = rule(s); bad += not good; print('%-4s %-6s %-9s %s' % ('ok' if good else 'BAD', step, rule.__name__, said), flush=True)
    print('%d fault(s)' % bad if bad else 'all good'); sys.exit(bad > 0)
