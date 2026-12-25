"""guns.py - weapons built with kit.py for ships whose real mounts the game does not have.  Every function draws the mount at rest (looking to +z, elevation 0) with its foot at 0; groups: base = turns, barrels = elevates
round PIVOT, A / B = barrels that run back.  Muzzles for the fire points are returned."""
import math
import numpy as np
from kit import *
import parts as p


def ak726(k):
    """twin 76 mm AK-726: closed turret, 2.35 m high"""
    piv = V(0, 1.30, .70); R = lambda w, z0, z1, r: rounded(rect(-w, z0, w, z1), r, 3); k.g = 'base'
    k.lathe((0, 0, 0), [(1.42, 0), (1.42, .10), (1.30, .16), (1.30, .30)], 28, lod=2, minseg=10); k.skin([(.22, R(1.36, -2.0, 1.45, .34)), (.42, R(1.52, -2.22, 1.72, .42)), (1.35, R(1.52, -2.26, 1.66, .42)), (1.98, R(1.34, -2.12, 1.10, .40)), (2.28, R(1.06, -1.86, .62, .34)), (2.36, R(.86, -1.66, .42, .28))], 'wall', 'wall', 'c:dgrey')
    # embrasure with the two covers
    f = [V(-.62, .78, 1.71), V(.62, .78, 1.71), V(.62, 1.42, 1.66), V(-.62, 1.42, 1.66)]; g = [f[3], f[2], V(.62, 2.02, 1.10), V(-.62, 2.02, 1.10)]
    for q in (f, g): n = unit(np.cross(q[1] - q[0], q[3] - q[0])); n = n if n[2] > 0 else -n; k.begin(); k.add([a + n * .012 for a in q], [(0, 1, 2), (0, 2, 3)], np.zeros((4, 2)), 'c:black', smooth=1, lod=2, orient=n, flat=True)
    for x in (-.66, 0, .66): k.plate([(x, .70, 1.74), (x, .70, 1.84), (x, 1.46, 1.80), (x, 2.08, 1.20), (x, 2.08, 1.06), (x, 1.44, 1.66)], .07, lod=1)
    for s in (1, -1):
        k.decal('door', (s * .56, 1.18, -2.24), (0, 0, -1), size=(.74, 1.42), depth=.04); k.decal('panel', (s * 1.53, 1.0, -.9), (s, 0, 0), size=(.7, .8), depth=.05); k.decal('grille', (s * 1.53, .95, .55), (s, 0, 0), size=(.7, .5), depth=.05); k.ladder((s * 1.44, .45, -1.65), (s, 0, 0), 1.35, .36); k.lathe((s * .62, 2.24, -1.15), [(.24, 0), (.24, .12), (.30, .14), (.30, .22), (.05, .28)], 12, lod=1); k.tube([(s * .82, 2.36, -1.5), (s * .82, 2.52, -1.4), (s * .82, 2.52, .1), (s * .82, 2.36, .2)], .018, 5, lod=0)
        for z in (-1.6, 1.0): k.lathe((s * 1.50, 1.62, z), [(.05, 0), (.05, .08), (.09, .09), (.09, .12)], 6, axis=(s, .3, 0), lod=0)
    k.box((-.55, 2.18, .15), (.62, .40, .70), lod=1, bevel=.07); k.decal('glass', (-.55, 2.40, .50), (0, 0, 1), size=(.42, .20), depth=.012, lod=1); k.decal('hatch', (.42, 2.36, -.35), UP, (0, 0, 1), size=(.62, .62), depth=.06, lod=1)
    k.g = 'barrels'; F = []
    for s in (1, -1): x = s * .33; k.box((x, piv[1] - .27, .9), (.52, .54, .95), lod=2, bevel=.12, bottom=True); k.lathe((x, piv[1], 1.84), [(.20, 0), (.20, .16), (.13, .22)], 12, axis=(0, 0, 1), lod=1)
    for g_, s in (('A', -1), ('B', 1)):
        k.g = g_; x = s * .33; k.lathe((x, piv[1], 1.7), [(.115, 0), (.115, .95), (.085, 1.02), (.070, 2.95), (.095, 2.98), (.095, 3.22), (.062, 3.24), (.045, 3.24), (.045, 3.10)], 14, axis=(0, 0, 1), mat='c:gun', lod=2, minseg=5); k.lathe((x, piv[1], 4.80), [(.045, 0), (.001, 0.0)], 10, axis=(0, 0, 1), mat='c:black', lod=1); F.append((x, piv[1], 4.95))
    return dict(pivot=piv, fire=F)


def rbu2500(k):
    """RBU-2500: 16 tubes in two rows on a turning pedestal; the tubes point 18 degrees up at rest"""
    piv = V(0, .95, 0); k.g = 'base'; k.lathe((0, 0, 0), [(.62, 0), (.62, .10), (.46, .18), (.40, .52), (.52, .60), (.52, .68)], 20, lod=2, minseg=7)
    for s in (1, -1): k.plate([(s * .42, .60, -.34), (s * .42, .60, .34), (s * .42, 1.06, .14), (s * .42, 1.06, -.14)], .09, lod=1); k.lathe((s * .36, .95, 0), [(.14, 0), (.14, .16)], 10, axis=(s, 0, 0), lod=1)
    k.box((0, .60, -.62), (.62, .42, .42), lod=1, bevel=.05); k.begin(); k.g = 'barrels'; F = []; a = math.radians(18); d = V(0, math.sin(a), math.cos(a)); u = V(0, math.cos(a), -math.sin(a)); L = 1.72
    for r in range(2):
        for i in range(8):
            x = (i - 3.5) * .262; c = piv + V(x, 0, 0) + u * (.02 + .27 * r) - d * .82; k.lathe(c, [(.001, 0), (.09, 0), (.118, .05), (.118, L - .10), (.128, L - .08), (.128, L), (.104, L), (.104, L - .16)], 10, axis=d, mat='c:tube', lod=2, minseg=5); k.lathe(c + d * (L - .16), [(.104, 0), (.001, 0.0)], 10, axis=d, mat='c:black', lod=1); F.append(c + d * (L + .02))
    for t in (.32, .98, 1.42):    # clamps across the tubes
        for h in (-.125, .425): c = piv + u * h - d * .82 + d * t; k.box(c, (2.16, .05, .10), pitch=a, mat='c:dgrey', lod=1, bottom=True)
        for s in (1, -1): c = piv + V(s * 1.07, 0, 0) + u * -.12 - d * .82 + d * t; k.box(c, (.05, .59, .10), pitch=a, mat='c:dgrey', lod=1)
    k.box(piv - u * .30 - d * .1, (.70, .20, .7), pitch=a, lod=1, bottom=True); order = [0, 15, 7, 8, 1, 14, 6, 9, 2, 13, 5, 10, 3, 12, 4, 11]
    return dict(pivot=piv, fire=[F[i] for i in order])


def pta40(k, n=5, r=.225, L=4.7, gap=.54):
    """five 400 mm torpedo tubes side by side on a turntable"""
    k.g = 'base'; y = 1.02; k.lathe((0, 0, 0), [(1.15, 0), (1.15, .14), (.92, .20), (.92, .42), (1.05, .46), (1.05, .52)], 26, lod=2, minseg=8); k.box((0, .50, 0), (n * gap - .1, .22, 1.9), lod=2, bevel=.05, bottom=True); F = []
    for i in range(n):
        x = (i - (n - 1) / 2) * gap; z0 = -L / 2 - .15; k.lathe((x, y, z0), [(.001, 0), (r * .72, 0), (r * 1.0, .10), (r * 1.0, .20), (r * 1.12, .21), (r * 1.12, .29), (r, .30), (r, L * .33), (r * 1.10, L * .335), (r * 1.10, L * .36), (r, L * .365), (r, L * .68), (r * 1.10, L * .685), (r * 1.10, L * .71), (r, L * .715), (r, L - .32), (r * 1.14, L - .30), (r * 1.14, L - .10), (r * 1.02, L), (r * .92, L), (r * .92, L - .22)], 16, axis=(0, 0, 1), mat='c:tube', lod=2, minseg=6); k.lathe((x, y, z0 + L - .22), [(r * .92, 0), (r * .5, .14), (.001, .20)], 12, axis=(0, 0, 1), mat='c:dgrey', lod=1); F.append((x, y, 1.38))
        k.box((x, y + r * .96, z0 + .62), (.17, .16, .5), mat='c:grey', lod=1, bevel=.03); k.lathe((x + .13, y + .12, z0 - .0), [(.04, -.05), (.04, 0)], 6, axis=(0, 0, -1), mat='c:brass', lod=0); k.decal('fan', (x, y, z0 - .002), (0, 0, -1), size=(r * 1.1, r * 1.1), depth=.012, lod=0)
    W = (n - 1) * gap / 2 + r
    for z in (-L * .30, 0, L * .28): k.box((0, y - r * 1.25, z), (2 * W + .04, .12, .16), lod=1, bottom=True); k.box((0, y + r * 1.02, z), (2 * W - .1, .045, .10), lod=1, bottom=True)
    # trainer's post with a shield, sight, hand wheels
    x = -(W + .42); k.box((x, .52, -.5), (.62, .07, 1.0), lod=1, bottom=True); k.lathe((x, .58, -.72), [(.05, 0), (.05, .34), (.19, .36), (.19, .42), (.001, .43)], 10, mat='c:dgrey', lod=1); k.box((x, .58, -.12), (.34, .62, .28), lod=1, bevel=.04); k.lathe((x, 1.0, -.28), [(.15, 0), (.17, .012), (.15, .025)], 12, axis=(0, 0, -1), mat='c:steel', lod=0); k.plate([(x - .32, .55, .08), (x + .32, .55, .08), (x + .32, 1.45, .02), (x - .32, 1.45, .02)], .025, lod=1); k.begin()
    k.rail([(W + .12, .60, -1.0), (W + .12, .60, 1.0)], h=.75, wires=2, step=1.0)
    return dict(pivot=V(0, y, 0), fire=F)


def mousetrap(k):
    """two Mk 22 Mousetraps side by side: each four rails with 7.2-inch rockets, laid up at 42 degrees"""
    k.g = 'base'; piv = V(0, .55, 0); a = math.radians(42); d = V(0, math.sin(a), math.cos(a)); u = V(0, math.cos(a), -math.sin(a)); F = []; L = 2.05
    for s in (1, -1): k.box((s * .82, 0, 0), (1.15, .06, 1.7), mat='c:dgrey', lod=1); k.bars([(V(s * .82 + x, .05, z), V(s * .82 + x, .55 + .15 * (z < 0), 0)) for x in (-.45, .45) for z in (-.65, .65)], .035, 4, 'c:grey', 1)
    k.box((0, .02, -.75), (.42, .6, .3), lod=2, bevel=.04); k.g = 'barrels'
    for s in (1, -1):
        for i in range(4):
            c = piv + V(s * .82 + (i - 1.5) * .27, 0, 0) - d * .85; k.box(c + d * (L / 2) - u * .03, (.10, .06, L), pitch=a, mat='c:grey', lod=1, bottom=True); q = c + u * .13 + d * .1
            k.lathe(q, [(.001, 0), (.05, .02), (.05, .72), (.092, .76), (.092, 1.18), (.07, 1.30), (.001, 1.34)], 10, axis=d, mat='c:dgrey', lod=2, minseg=5); k.lathe(q + d * .02, [(.095, 0), (.095, .16)], 8, axis=d, mat='c:grey', lod=0); F.append(q + d * 1.45)
        for t in (-.7, .1, .9): k.box(piv + V(s * .82, 0, 0) - u * .10 + d * t, (1.12, .05, .07), pitch=a, mat='c:grey', lod=1, bottom=True)
    o = [0, 7, 3, 4, 1, 6, 2, 5]
    return dict(pivot=piv, fire=[F[i] for i in o])
