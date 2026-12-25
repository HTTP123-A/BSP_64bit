"""weather.py UNIT WORKDIR TEXDIR - bake.npz of bake.py -> pw_<unit>_l (light map, open = 129 like the game's Blank.dds) and pw_<unit>_w (camouflage slot, 128 = no change: grime, runs, rust, worn deck), png + dds."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
from PIL import Image
import atlas


def noise3(P, seed):
    """value noise -1..1 at the points P (any shape, 3)"""
    r = np.random.RandomState(seed).uniform(-1, 1, 4096).astype('f4'); i = np.floor(P).astype(np.int64); f = P - i; f = f * f * (3 - 2 * f); h = lambda a, b, c: r[(a * 73856093 ^ b * 19349663 ^ c * 83492791) & 4095]; v = 0
    for a in (0, 1):
        for b in (0, 1):
            for c in (0, 1): v = v + h(i[..., 0] + a, i[..., 1] + b, i[..., 2] + c) * (f[..., 0] if a else 1 - f[..., 0]) * (f[..., 1] if b else 1 - f[..., 1]) * (f[..., 2] if c else 1 - f[..., 2])
    return v


def spread(a, m, n=6):
    """values into the empty texels round the places (mips do not pick up black)"""
    a, m = a.copy(), m.copy()
    for _ in range(n):
        s = np.zeros_like(a); c = np.zeros(m.shape, 'f4')
        for d, x in ((1, 0), (-1, 0), (1, 1), (-1, 1)): q = np.roll(m, d, x); s += np.roll(a, d, x) * (q[..., None] if a.ndim == 3 else q); c += q
        k = ~m & (c > 0); a[k] = (s[k] / (c[k][:, None] if a.ndim == 3 else c[k])); m |= k
    return a


def main(unit, work, tex):
    Z = np.load(os.path.join(work, 'bake.npz')); J = json.load(open(os.path.join(work, 'scene0', 'parts.json'))); ao, m, P, N = Z['ao'].copy(), Z['a'], Z['pos'], Z['nor']; n = ao.shape[0]; up = N[..., 1]; side = np.abs(up) < .6
    for (x, y), f, v in zip(J['places'], J['flat'], Z['flat']):
        if f: ao[int(y):int(y) + 4, int(x):int(x) + 4] = v
    M = m.copy()
    for (x, y), f in zip(J['places'], J['flat']):
        if f: M[int(y):int(y) + 4, int(x):int(x) + 4] = True
    lit = np.where(M, .38 + .62 * np.clip(ao, 0, 1) ** .85, 1.0); lit = spread(lit, M); L = 129 * lit ** (1 / 1.35); L[n - 12:] = 129    # the shader raises the map to 2.2: contact shade about half as strong as the plain open-sky value
    big = noise3(P * (.16, .5, .16), 1); mid = noise3(P * (.9, .9, .9), 2); fine = noise3(P * (5, 5, 5), 3); run = noise3(P * (5.5, .32, 5.5), 4) * .65 + noise3(P * (12, .55, 12), 5) * .35; run2 = noise3(P * (9, .22, 9), 6); W = np.zeros((n, n, 3), 'f4'); d = (.035 * big + .03 * mid + .018 * fine)[..., None]
    W += d; r = np.clip((run - .22) * 2.2, 0, 1) * side; W -= r[..., None] * np.array((.055, .070, .085)); q = np.clip((run2 - .52) * 3.2, 0, 1) * side * np.clip(mid + .5, 0, 1); W += q[..., None] * np.array((.05, -.055, -.13)); W -= ((1 - np.clip(ao, 0, 1)) * (.07 + .05 * mid))[..., None] * np.array((.9, 1.0, 1.15))
    hull = side & (P[..., 1] < 1.35) & (P[..., 1] > -.35); s = np.clip((1.15 - P[..., 1] + .35 * run) / .9, 0, 1) * hull; W -= s[..., None] * np.array((.07, .055, .085)); red = P[..., 1] <= -.28; W += (red * (.05 * mid + .05 * fine))[..., None] * np.array((1, .9, .8)); deck = up > .8; W += (deck * (.05 * noise3(P * (1.6, 1, .5), 8) - .02))[..., None]
    for x, y, z, w, l, a in J.get('rust', []):    # runs below anchors, scuppers, hawse pipes
        dx = np.abs(P[..., 2] - z) / w; dy = (y - P[..., 1]) / l; k = side & (dy > 0) & (dy < 1) & (dx < 1.6) & (np.sign(P[..., 0]) == np.sign(x)) & (np.abs(P[..., 0] - x) < 1.2); v = np.where(k, np.exp(-(dx * 1.6) ** 2) * np.clip(1 - dy, 0, 1) ** 1.3 * (.65 + .6 * run), 0) * a; W += np.clip(v, 0, 1)[..., None] * np.array((.04, -.13, -.24))
    W = np.where(M[..., None], W, 0); C = np.clip(.5 + spread(W, M), .2, .8) * 255; C[n - 12:] = 128
    for (x, y), f in zip(J['places'], J['flat']):
        if f: C[int(y):int(y) + 4, int(x):int(x) + 4] = 128
    for k, a in (('l', np.repeat(L[..., None], 3, 2)), ('w', C)): im = Image.fromarray(np.clip(np.round(a), 0, 255).astype('u1')); im.save(os.path.join(tex, 'pw_%s_%s.png' % (unit, k)), compress_level=1); atlas.dds(im, os.path.join(tex, 'pw_%s_%s.dds' % (unit, k)))
    print('light map: used %.0f %%, mean %.0f' % (100 * M.mean(), L[M].mean()))


if __name__ == '__main__': main(*sys.argv[1:4])
