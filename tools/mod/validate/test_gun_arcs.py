"""test_gun_arcs.py - what gun_arcs.py calls blocked, against the plain question "does the line out of the muzzle meet the triangles?" (no game files needed)
A gun with its bore above / on / below the trunnion, walls and a roof at several distances; the edge of every blocked range must lie within TOL of the ray's.
--plant: the measuring from the trunnion (the fault of 25.12: 3.8 degrees too much at the tub of a 40 mm) must be found."""
import math, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
import gun_arcs as G
TOL = 0.35


def quad(z, y0, y1, w=6.0, z1=None):
    z1 = z if z1 is None else z1; a, b, c, d = (-w, y0, z), (w, y0, z), (w, y1, z1), (-w, y1, z1); return [(a, b, c), (a, c, d)]


def ray_hits(T, piv, muz, e):
    c, s = math.cos(e), math.sin(e); up, out = muz[1] - piv[1], muz[2] - piv[2]
    o = np.array([muz[0], piv[1] + up * c + out * s, piv[2] + out * c - up * s]); d = np.array([0, s, c]); e1, e2 = T[:, 1] - T[:, 0], T[:, 2] - T[:, 0]
    h = np.cross(d, e2); a = (e1 * h).sum(1); f = np.where(np.abs(a) > 1e-9, 1 / np.where(np.abs(a) > 1e-9, a, 1), 0); q = o - T[:, 0]; u = f * (q * h).sum(1); k = np.cross(q, e1); v = f * (k @ d); t = f * (e2 * k).sum(1)
    return bool(((np.abs(a) > 1e-9) & (u >= 0) & (v >= 0) & (u + v <= 1) & (t > 0)).any())


def main(plant):
    seen = G.seen; wrong = 0
    if plant: G.seen = lambda S, y0, z0, reach, bore=0.0: seen(S, y0, z0, reach)
    for bore in (0.16, 0.0, -0.12):
        for what, tri in (('tub 2.6 m', quad(2.6, 0, 2.0)), ('deckhouse 9 m', quad(9, 0, 4.0)), ('mast 40 m', quad(40, 0, 16.0)), ('overhang 6 m', quad(6, 4.0, 5.5, z1=9))):
            T = np.array(tri, float); piv = np.array([0, 1.58, 0.0]); muz = np.array([0, 1.58 + bore, 2.41]); A = G.Around(T, (np.array(['x']), np.zeros(len(T), int)), np.eye(4), piv, [muz], -30)
            B, _, _ = G.blocked_at(A, 0.0); E = np.arange(-20, 60, 0.05); r = np.array([ray_hits(T, piv, muz, math.radians(e)) for e in E]); g = np.array([any(a <= e <= b for a, b in B) for e in E]); off = float((r != g).sum() * 0.05)
            bad = off > 2 * TOL; wrong += bad; print('%s bore %+.2f m, %s: %.2f degrees judged otherwise than the ray' % ('FAIL' if bad else 'ok  ', bore, what, off))
    soft = [n for n in ('ShipAlphaTestIndexed.mshd', 'AlphaChannel.mshd', 'RopeIndexed.mshd', 'Soldiers.mshd', 'Foliage.mshd', 'WaterFlow.mshd') if not G.SOFT.search(n)] + [n for n in ('Ship.mshd', 'ShipVCIndexed.mshd', 'TexturedIndexed.mshd', 'GunVCIndexed.mshd') if G.SOFT.search(n)]
    wrong += bool(soft); print('%s shaders that stop a shell and those that do not %s' % ('FAIL' if soft else 'ok  ', soft)); G.seen = seen
    return wrong


if __name__ == '__main__':
    n = main(False); print('test_gun_arcs %s' % ('PASS' if not n else 'FAIL'))
    if '--plant' in sys.argv: k = main(True); print('planted: %s' % ('found' if k else 'NOT FOUND')); n += not k
    sys.exit(1 if n else 0)
