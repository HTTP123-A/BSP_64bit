"""guns_normandy.py [--plant] - can the ships of WW2NORM hit what they are meant to hit? The low way of a shell over the real terrain, from the places of the scene (newmis/r4_norm.py). No game runs.

A shell leaves 7 to 12 m above the water at its muzzle speed (metres per second, history) and must clear the ground on its way. Two things can stop it: a crest in between, and
the game's limit: it holds the gun at the elevation of the longest shot on flat water (branch higharc, 25.12.), so a target high above the sea and far away is out of reach.
Rules: G1 every strongpoint within reach of two ships of the gun line (stage 2) and two destroyers at the end of their way (stage 4); G2 every casemate of Pointe du Hoc within
reach of two ships of the line; G3 every column's road within reach of two destroyers at 70 % and of three from 80 % on. Needs the terrain and newmis (NM, as newmis/layer.py). Exit 1 = a rule broken."""
import math, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); sys.path[:0] = [os.path.join(os.path.dirname(KIT), 'newmis'), KIT]
os.environ.setdefault('NEWMIS_ONLY3', 'WW2NORM')
import mklib as M, numpy as np, missions as MS

G, LINE, DD = 9.81, {'Texas': (790, 6510, 12), 'Arkansas': (790, 6510, 12), 'Glasgow': (840, 7130, 9), 'Montcalm': (812, 7130, 9), 'GeorgesLeygues': (812, 7130, 9)}, ('Frankford', 'McCook', 'Carmick', 'Doyle', 'Satterlee', 'Talybont')
FIVE = (790, 5158, 7)                                                            # muzzle speed m/s, longest shot m, height of the guns m


def hits(ground, s, p, gun):
    """does the low way from ship s reach p (x, z), 2 m above the ground there"""
    v, r, h0 = gun; d = math.dist(s, p); dy = float(ground([p[0]], [p[1]])[0]) + 2 - h0; a = G * d * d / (2 * v * v); disc = d * d - 4 * a * (a + dy)
    if disc < 0 or d > r: return False
    t = (d - math.sqrt(disc)) / (2 * a)
    if t > math.tan(0.5 * math.asin(min(1, G * r / v / v))): return False           # above the elevation of the longest shot
    n = np.arange(20, d - 12, 8); y = h0 + n * t - G * n * n * (1 + t * t) / (2 * v * v)
    return bool((y > ground(s[0] + (p[0] - s[0]) * n / d, s[1] + (p[1] - s[1]) * n / d)).all())


def along(road, q):
    seg = [math.dist(a, b) for a, b in zip(road, road[1:])]; d = q * sum(seg)
    for a, b, l in zip(road, road[1:], seg):
        if d <= l: return a[0] + (b[0] - a[0]) * d / l, a[1] + (b[1] - a[1]) * d / l
        d -= l
    return road[-1]


def check(m, ground):
    at = {u['name']: (u['x'], u['z']) for u in m['units']}; F = {f['name']: (f['x'], f['z']) for f in m['forts']}; end = {s: m['paths']['NORM_' + s][-1] for s in DD}; bad = []
    for n, p in F.items():
        a, b = sum(hits(ground, at[s], p, LINE[s]) for s in LINE), sum(hits(ground, end[s], p, FIVE) for s in DD)
        if n[:2] in ('WN', 'MG') and (a < 2 or b < 2): bad.append('G1 %s: %d ships of the line and %d destroyers reach it' % (n, a, b))
        if n.startswith('Hoc_') and a < 2: bad.append('G2 %s: %d ships of the line reach it' % (n, a))
    for n, r in m['roads'].items():
        for q, want in ((0.7, 2), (0.8, 3), (0.9, 3), (0.97, 3)):
            k = sum(hits(ground, end[s], along(r, q), FIVE) for s in DD)
            if k < want: bad.append('G3 %s at %d %% of the road: %d destroyers reach it' % (n, 100 * q, k))
    return bad


def main():
    m = next(x for x in MS.MISSIONS if x['id'] == 'WW2NORM'); w = M.World.from_scene(M.parse_scene(M.game_path('universe/scenes/missions/COTP-USN/usn_14_battle_of_okinawa.scn')))
    ground = lambda x, z: np.maximum(0, np.nan_to_num(w.height(np.asarray(x, float), np.asarray(z, float)), nan=0)); bad = check(m, ground)
    for b in bad: print('FAIL', b)
    if '--plant' in sys.argv:
        lane = m['points']['Lane_A']; far = lambda n: dict(m, forts=[dict(f, x=lane[0], z=lane[1]) if f['name'] == n else f for f in m['forts']])
        def wall(x, z): h = ground(x, z); return np.where((h > 0) & (h < 12), h + 60, h)
        for name, x, g, rule in (('strongpoint behind the bluffs', far('WN65'), ground, 'G1'), ('a ridge along the shore', m, wall, 'G1'), ('casemate far inland', dict(m, forts=[dict(f, x=f['x'] - 900, z=f['z'] - 2600) if f['name'] == 'Hoc_1' else f for f in m['forts']]), ground, 'G2'),
                                 ('the destroyers stay far out', dict(m, paths={k: [(p[0] + 1500, p[1] + 3500) for p in v] for k, v in m['paths'].items()}), ground, 'G3')):
            hit = [b for b in check(x, g) if b.startswith(rule)]; print('  plant %-32s %s' % (name, 'caught: ' + hit[0] if hit else 'MISSED'))
            if not hit: bad.append(name)
    print('guns_normandy: %s' % ('FAIL' if bad else 'PASS')); return bool(bad)


if __name__ == '__main__': sys.exit(main())
