"""black_swan_v2.py - sloop of the Black Swan class as in 1944: 91.3 x 11.7 m, long forecastle, low quarterdeck, three twin 4-inch mounts (A, B, X), open compass platform with the director and radar 285,
lattice mast with HF/DF, one raked funnel, depth charge gear.  Everything drawn here (kit.py, parts.py) or stock fittings; no geometry of the old source model."""
import math
import numpy as np
from kit import *
import parts as p

UNIT, FILE = 'black_swan_v2', 'models/ships/rn/black_swan_v2.mmod'
BREAK = -22.3; CUTS = [('Bow', 18.6, 99), ('Mid', -.8, 18.6), ('Mid2', -22.0, -.8), ('Stern', -99, -22.0)]
f = lambda z: (z + 45.66) / 91.34
#            z      bw    bd     yk     yd   full flare
H = Hull([(f(z), *r) for z, *r in [
    (-45.66, 3.50, 4.15, -.35, 2.98, 1.8, 1.0), (-42, 4.15, 4.50, -.75, 2.92, 2.0, 1.0), (-36, 4.85, 5.02, -1.70, 2.84, 2.4, 1.0), (-30, 5.25, 5.36, -2.75, 2.78, 2.9, 1.0), (BREAK - .06, 5.52, 5.62, -3.30, 2.74, 3.4, 1.0),
    (BREAK, 5.52, 5.76, -3.30, 5.06, 3.4, 1.0), (-12, 5.72, 5.86, -3.40, 5.03, 4.0, 1.0), (0, 5.76, 5.86, -3.40, 5.09, 4.2, 1.0), (12, 5.52, 5.80, -3.40, 5.26, 3.8, 1.05), (20, 4.86, 5.50, -3.40, 5.52, 3.2, 1.15),
    (27, 3.82, 4.90, -3.40, 5.86, 2.6, 1.3), (33, 2.68, 4.08, -3.36, 6.28, 2.2, 1.45), (38, 1.62, 3.06, -3.30, 6.72, 1.9, 1.55), (42, .78, 1.86, -3.20, 7.12, 1.6, 1.6), (45.68, .04, .06, -3.10, 7.55, 1.5, 1.6)]],
    aft=[(-.4, -44.5), (2.98, -45.66)], fwd=[(-3.3, 38.8), (-1.5, 40.3), (0, 41.4), (3, 43.2), (7.6, 45.7)])
D0 = lambda z: H.deck(z); BZ = float(H.z(f(BREAK - .06), 2.74)) - .02    # foot of the step (the stations lean with the stem)
Y1, Y2, Y3 = 7.62, 9.86, 12.05    # shelter deck, wheelhouse floor, compass platform

SLOTS = {1: (0, 6.40, 27.0), 6: (0, 7.80, 19.5), 2: (0, 5.24, -16.9), 21: (4.15, 7.80, 2.2), 22: (-4.15, 7.80, 2.2), 23: (4.15, Y2 + .12, 8.0), 24: (-4.15, Y2 + .12, 8.0), 25: (0, 7.62, -11.2), 3: (0, 5.02, -29.6), 4: (4.15, 2.92, -36.2), 5: (-4.15, 2.92, -36.2), 10: (1.75, 3.40, -44.6), 11: (-1.75, 3.40, -44.6)}
MOUNTS, GUNFILE = {}, {}
FUNNEL, FLAG = (0, 14.4, -2.9), (0, 16.6, 1.0)
SHAFTS, RUDDER = [(-2.1, -2.05, -38.4, .95), (2.1, -2.05, -38.4, .95)], (0, -1.55, -42.0)
WRECK = dict(deck=5.4, z=-1.0, box=[(-4, 14.6, -1), (4, 32, 6.0)])
CREW = dict(path=[[(-3.4, 24.6), (-2.4, 30.4), (2.4, 30.4), (3.4, 24.6)], [(5.2, 2.5), (4.7, 18), (0, 23.6)], [(4.2, -27), (3.2, -33.5), (-3.2, -33.5), (-4.2, -27), (-3.2, -33.5), (3.2, -33.5)]],
            idle=[(1.4, 11.8, 15, 12.12), (-1.5, 11.0, -40, 12.12), (3.0, -14.6, 160), (-3.0, -19, -150), (1.4, 38.6, 0), (0, -43, 180), (-5.0, 3, -90), (3.4, -28, 90)])


def build(k):
    loft(k, H, CUTS, cols=56, under=5, over=5, split=(BREAK - .06, BREAK)); hull_fittings(k); shelter(k); bridge(k); mast(k); midships(k); foredeck(k); quarterdeck(k)


def hull_fittings(k):
    for s in (1, -1):
        for z, y, name, size, g in ((33.2, 3.6, 'number', (4.0, 1.62), 'Bow'), (39.8, 1.05, 'marks', (.38, 2.3), 'Bow'), (-43.0, 1.1, 'marks', (.36, 1.9), 'Stern')): q, n = H.side(z, y, s); k.decal(name, q, n, size=size, depth=.012, lod=2 if name == 'number' else 0, g=g, flat=False)
        q, n = H.side(38.6, 5.1, s); k.lathe(q - n * .12, [(.50, 0), (.50, .16), (.38, .22), (.32, .12)], 14, axis=n, lod=1, g='Bow'); k.stock('anchor', q + n * .12 + V(0, -1.35, 0), yaw=math.atan2(n[0], n[2]), lod=1, g='Bow'); k.rust.append((q[0], 4.7, 38.6, .5, 3.8, 1.0))
        z = np.linspace(-21.6, 30, 30); P = [H.side(a, H.deck(a) - .30, s) for a in z]; k.tube([q + n * .01 for q, n in P], .045, 5, 'c:grey', 1, 'Mid', caps=False)
        # two rows of portholes in the forecastle, one in the hull aft
        for a in list(np.arange(20.4, 37, 2.35)) + list(np.arange(5.5, 19, 2.7)): q, n = H.side(a, D0(a) - 1.35, s); k.lathe(q - n * .02, [(.24, 0), (.24, .05), (.19, .06)], 12, axis=n, lod=0, g='Bow' if a > 18.6 else 'Mid'); k.decal('port', q + n * .03, n, size=(.38, .38), depth=.012, lod=0, g='Bow' if a > 18.6 else 'Mid')
        for a in list(np.arange(22, 34, 2.9)) + list(np.arange(-20, 0, 3.4)): q, n = H.side(a, 2.55, s); g = 'Bow' if a > 18.6 else 'Mid2'; k.lathe(q - n * .02, [(.24, 0), (.24, .05), (.19, .06)], 12, axis=n, lod=0, g=g); k.decal('port', q + n * .03, n, size=(.38, .38), depth=.012, lod=0, g=g)
        for a in np.arange(-41, 32, 8.1): q, n = H.side(a, D0(a) - .95, s); g = 'Stern' if a < BREAK else 'Mid'; k.box(q - n * .02 + V(0, -.12, 0), (.10, .24, .20), mat='c:dgrey', lod=0, g=g); k.rust.append((q[0], q[1] - .1, a, .17, 2.6 if a > BREAK else 1.5, .8))
        for a in (-9.5, -3.4, 4.2): q, n = H.side(a, 1.2, s); k.decal('grille', q, n, size=(.62, .46), depth=.03, lod=0, g='Mid')
        z = np.linspace(-14, 15, 9); P = [H.side(a, -2.5, s) for a in z]; A = [q for q, n in P]; B = [q + n * .45 - V(0, .24, 0) for q, n in P]
        for i in range(8): k.plate([A[i], A[i + 1], B[i + 1], B[i]], .04, mat='c:dred', lod=0, g='Mid')
        k.tube([V(s * 1.8, -2.2, -30.0), V(s * 2.1, -2.05, -38.2)], .13, 8, 'c:dred', 1, 'Stern'); k.bars([(V(s * 2.1, -2.0, -37.8), V(s * 1.3, -.6, -37.5)), (V(s * 2.1, -2.0, -37.8), V(s * 3.0, -.6, -37.5))], .075, 4, 'c:dred', 1, 'Stern')
        # ladder rungs up to the forecastle, accommodation ladder stowed on the side
        q, n = H.side(-20.8, 3.2, s); k.stock('gangway', q + n * .14 + V(0, .5, 0), yaw=0, lod=0, g='Mid2')


def shelter(k):
    """first level on the forecastle deck: under B mount and the bridge, narrow casing aft of it"""
    k.g = 'ep'; base = sym([(3.85, 4.4), (3.85, 15.6), (3.1, 20.6), (2.05, 22.9)]); y0 = np.array([D0(z) - .15 for x, z in base]); W = k.block(base, y0, Y1, roof='deck')
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97:
            for z, d in ((5.6, 'door'), (13.6, 'door')): k.on(d, w, S(z), 1.12, depth=.05)
            k.ports(w, 1.6, at=[S(z) for z in (7.4, 9.2, 11.0, 14.8)]); k.on('louvre', w, S(8.3), .75, size=(1.0, .6), depth=.05); k.on('panel', w, S(10.1), .8, depth=.13); k.on('fan', w, S(12.2), .85, depth=.10); k.stock('lifebuoy', w.at(S(6.6), .9, .10), lod=0)
            k.tube([w.at(.3, 2.12, .07), w.at(w.W - .3, 2.12, .07)], .03, 5, lod=0); k.tube([w.at(.3, 2.0, .06), w.at(w.W * .6, 2.0, .06)], .018, 4, lod=0)
        elif w.n[2] > .9: k.ports(w, 1.35, n=2, margin=1.0); k.on('locker', w, w.W / 2, .62, depth=.35)
        elif w.n[2] > .15: k.ports(w, 1.5, n=2 if w.W > 3 else 1, margin=1.0); k.on('panel', w, w.W * .5, .7, depth=.13)
        else: k.on('door', w, w.W / 2 + 2.6, 1.12, depth=.05); k.on('door', w, w.W / 2 - 2.6, 1.12, depth=.05)
    # deck of B mount and the guns abreast the mast: wider than the house, on brackets
    for s in (1, -1):
        q = ccw([(s * 3.8, .4), (s * 5.3, .4), (s * 5.3, 4.2), (s * 4.6, 5.6), (s * 3.8, 5.6)]); k.block(q, Y1 - .02, Y1 + .10, roof='deck', bottom=True, wall='c:grey', lip=0)
        for z in (.8, 2.4, 4.0): k.plate([(s * 2.4, Y1 - .02, z), (s * 5.2, Y1 - .02, z), (s * 3.0, Y1 - .9, z)], .04, lod=1)
        k.bars([(V(s * 5.1, Y1 - .02, z), V(s * 5.1, D0(z), z)) for z in (.7, 4.0)], .055, 6, 'c:grey', 1); p.tub(k, (s * 4.15, Y1 + .10, 2.2), 1.42, 1.0); k.stock('ammobox', (s * 4.4, Y1 + .1, 4.6), yaw=0, lod=0)
    x = [(3.75, 6.2), (3.75, 15.6), (3.02, 20.5), (2.0, 22.75), (-2.0, 22.75), (-3.02, 20.5), (-3.75, 15.6), (-3.75, 6.2)]; k.rail([(a, Y1, z) for a, z in x[:4]]); k.rail([(a, Y1, z) for a, z in x[4:]]); k.plate([(-2.0, Y1, 22.8), (2.0, Y1, 22.8), (2.0, Y1 + 1.05, 22.8), (-2.0, Y1 + 1.05, 22.8)], .05, lod=1)
    k.lathe((0, Y1 - .04, 19.5), [(1.75, 0), (1.75, .20), (1.62, .23)], 26, lod=2, minseg=8)
    for s in (1, -1):
        k.stock('ammobox_us', (s * 2.5, Y1 + .02, 17.0), lod=1); k.stock('ammobox_us', (s * 3.1, Y1 + .02, 18.2), lod=0); p.vent(k, (s * 3.3, Y1, 16.2), .22, .6); [k.stock('raft', (s * 3.42, Y1 + .86, z), yaw=math.pi / 2, roll=s * 1.25, lod=1) for z in (12.2, 8.4)]
        k.steps((s * 4.55, D0(-1.8) + .02, -2.6), (s * 4.55, Y1 + .1, .4))


def bridge(k):
    k.g = 'ep'; b = sym([(3.05, 5.2), (3.05, 13.6), (2.1, 15.7)]); W = k.block(b, Y1, Y2, sym([(3.0, 5.2), (3.0, 13.5), (2.05, 15.5)]))
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97: k.on('door', w, S(6.4), 1.02, depth=.05); k.ports(w, 1.45, at=[S(z) for z in (7.9, 9.5, 11.1, 12.7)]); k.on('panel', w, S(8.7), .7, size=(.55, .7), depth=.13); k.on('louvre', w, S(10.3), .6, size=(.9, .5), depth=.05)
        elif w.n[2] > .9: k.ports(w, 1.45, n=3, margin=.8); k.on('panel', w, w.W * .5, .62, size=(.6, .6), depth=.12)
        elif w.n[2] > .2: k.ports(w, 1.45, n=1, margin=.5)
        else: k.on('door', w, w.W / 2 + 1.7, 1.02, depth=.05); k.on('louvre', w, w.W / 2 - 1.5, 1.2, size=(1.4, 1.0), depth=.06)
    # wheelhouse and the wings with the 20 mm guns
    b = sym([(2.7, 6.4), (2.7, 13.3), (1.85, 15.1)]); t = sym([(2.7, 6.4), (2.7, 13.35), (1.88, 15.25)]); W = k.block(b, Y2, Y3, t)
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if w.n[2] > .1: k.windows(w, 1.42, w=.62, t=.56, gap=.16)
        elif abs(w.n[0]) > .97: k.on('door2', w, S(9.3), 1.0, depth=.05); a, e = sorted((S(10.4), S(13.2))); k.windows(Wall(w.at(a, 0), w.at(e, 0), w.up, w.n, w.H), 1.42, w=.62, t=.56, gap=.16); k.ports(w, 1.45, at=[S(7.6)])
        else: k.on('door', w, w.W / 2 + 1.2, 1.0, depth=.05); k.ports(w, 1.45, at=[w.W / 2 - 1.2])
    for s in (1, -1):
        q = ccw([(s * 2.65, 6.0), (s * 5.35, 6.0), (s * 5.35, 10.2), (s * 4.3, 12.0), (s * 2.65, 12.0)]); k.block(q, Y2 - .06, Y2 + .08, roof='roof', bottom=True, wall='c:grey', lip=0)
        for z in (6.4, 8.2, 10.0): k.plate([(s * 3.04, Y2 - .06, z), (s * 5.2, Y2 - .06, z), (s * 3.04, Y2 - 1.15, z)], .04, lod=1)
        p.tub(k, (s * 4.15, Y2 + .08, 8.0), 1.15, 1.0); e = [V(s * 5.3, Y2 + .08, 9.2), V(s * 5.3, Y2 + .08, 10.2), V(s * 4.28, Y2 + .08, 11.95), V(s * 2.75, Y2 + .08, 11.95)]
        for u, v in zip(e, e[1:]): k.plate([u, v, v + UP * 1.02, u + UP * 1.02], .05, lod=2)
        k.box((s * 5.42, Y2 + .2, 10.0), (.20, .4, .5), mat='c:green' if s > 0 else 'c:redpaint', lod=0); k.stock('search24', (s * 3.65, Y2 + .08, 10.75), lod=1); k.stock('flagbox', (s * 2.2, Y2 + .02, 5.75), yaw=math.pi, lod=0)
    k.rail([(2.95, Y2, 6.0), (2.95, Y2, 5.3), (-2.95, Y2, 5.3), (-2.95, Y2, 6.0)]); k.ladder((1.9, Y1 + .1, 5.2), (0, 0, -1), 2.2)
    # compass platform: slab, bulwark with the wind deflector, instruments, chart table
    e = sym([(2.95, 6.3), (2.95, 13.5), (2.05, 15.6)]); k.block(e, Y3, Y3 + .10, roof='roof', wall='c:grey', bottom=True, lip=0); y = Y3 + .10; q = [(-2.9, 10.0), (-2.9, 13.45), (-2.0, 15.5), (2.0, 15.5), (2.9, 13.45), (2.9, 10.0)]
    for a, c in zip(q, q[1:]):
        A, B = V(a[0], y, a[1]), V(c[0], y, c[1]); n = unit(np.cross(B - A, UP)); n = n if n @ (A - V(0, y, 11)) > 0 else -n; k.plate([A, B, B + UP * 1.18 + n * .08, A + UP * 1.18 + n * .08], .05, lod=2); k.plate([A + UP * 1.18 + n * .08, B + UP * 1.18 + n * .08, B + UP * 1.36 + n * .34, A + UP * 1.36 + n * .34], .03, lod=0)
    k.rail([(2.88, y, 10.0), (2.88, y, 6.4), (-2.88, y, 6.4), (-2.88, y, 10.0)]); k.stock('binnacle', (0, y, 13.6), lod=1); k.stock('telegraph', (.95, y, 14.2), lod=0); k.stock('telegraph', (-.95, y, 14.2), lod=0)
    for s in (1, -1): k.stock('pelorus', (s * 2.35, y, 12.9), lod=0); k.stock('lookout', (s * 2.3, y, 11.4), yaw=s * 1.0, lod=0); k.stock('signal', (s * 2.75, y + 1.15, 10.5), yaw=s * 1.4, lod=0); k.whip((s * 2.75, y, 6.6), 6.2, lean=(s * .5, -.3))
    k.box((0, y, 11.7), (1.5, 1.15, .7), lod=1, bevel=.05); director(k, (0, y, 8.6))


def director(k, c):
    """rangefinder director Mk III(W) on its trunk, aerials of radar 285 above"""
    c = np.asarray(c, 'f8'); k.lathe(c, [(1.05, 0), (1.05, .10), (.82, .16), (.82, 1.05), (1.15, 1.15), (1.15, 1.28)], 20, lod=2, minseg=8); b = rounded(rect(-1.05, -1.15, 1.05, 1.25), .28, 3) + (c[0], c[2]); t = rounded(rect(-1.0, -1.1, 1.0, 1.1), .28, 3) + (c[0], c[2]); y = c[1] + 1.28
    k.skin([(y, b), (y + 1.0, b), (y + 1.30, t)], 'wall', 'wall', 'c:dgrey')
    for s in (1, -1): k.tube([c + V(s * .9, 1.95, .1), c + V(s * 2.05, 1.95, .1)], .15, 10, 'c:grey', 1); k.lathe(c + V(s * 2.05, 1.95, .1), [(.19, 0), (.19, .16), (.12, .16), (.12, .05)], 12, axis=(s, 0, 0), lod=0); k.decal('glass', c + V(s * .45, 2.0, 1.25), (0, 0, 1), size=(.5, .3), depth=.03, lod=1); k.decal('hatch', c + V(s * .45, 2.58, -.2), UP, (0, 0, 1), size=(.6, .6), depth=.05, lod=0); k.decal('panel', c + V(s * 1.05, 1.75, -.6), (s, 0, 0), size=(.5, .6), depth=.06, lod=0)
    k.bars([(c + V(s * .5, 2.55, z), c + V(s * .5, 2.95, z)) for s in (1, -1) for z in (-.3, .5)], .035, 4, 'c:grey', 1); k.stock('radar285', c + V(0, 2.92, .35), lod=1)


def mast(k):
    k.g = 'ep'; y0, y1 = Y1, 20.4; q = lambda w, d, y, z: [(w, y, z + d), (w, y, z - d), (-w, y, z - d), (-w, y, z + d)]; z0 = 2.7
    k.lattice(q(1.25, 1.15, y0, z0), q(.40, .40, y1, z0), 9, .06, .032); k.block(rect(-.75, z0 - .7, .75, z0 + .75), y1, y1 + .08, wall='c:grey', roof='roof', bottom=True, lip=0); k.rail([(-.72, y1 + .08, z0 - .66), (-.72, y1 + .08, z0 + .72), (.72, y1 + .08, z0 + .72), (.72, y1 + .08, z0 - .66)], h=.8, wires=2, close=True)
    # platform ahead of the mast with the cheese aerial of radar 293
    y = 16.6; k.block(rect(-.9, z0 + .5, .9, z0 + 2.2), y, y + .07, wall='c:grey', roof='roof', bottom=True, lip=0); k.bars([(V(s * .8, y, z0 + 2.0), V(s * .7, y - 1.5, z0 + .55)) for s in (1, -1)], .045, 4, lod=1); k.lathe((0, y + .07, z0 + 1.45), [(.26, 0), (.26, .5), (.12, .55), (.12, .8)], 12, mat='c:dgrey', lod=1)
    a = np.linspace(-1.05, 1.05, 9); arc = [(1.15 * math.sin(v), z0 + 1.45 + .75 - 1.15 * math.cos(v) * .72) for v in a]; body = ccw(arc); k.block(body, y + .85, y + 1.15, wall='c:radar', roof='c:radar', bottom=True, lip=0, smooth=60)
    # topmast with the HF/DF aerial, yards
    k.tube([(0, y1 - 1.2, z0), (0, 24.6, z0), (0, 26.2, z0)], [.13, .09, .06], 10, 'c:grey', 1); k.stock('hfdf', (0, 25.6, z0), scale=.62, lod=1)
    for y, w in ((18.4, 3.3), (22.6, 1.5)): k.tube([(-w, y + .10, z0 + .42), (0, y, z0 + .42), (w, y + .10, z0 + .42)], [.03, .06, .03], 6, 'c:grey', 1)
    k.tube([(0, 17.0, z0 - .5), (0, 18.3, z0 - 2.9)], [.055, .03], 6, 'c:grey', 1); k.box((0, 14.2, z0 + .85), (.9, .06, .7), lod=1, bottom=True); k.stock('signal', (0, 14.26, z0 + .95), lod=0)
    for s in (1, -1): k.lathe((s * 1.35, 18.5, z0 + .42), [(.10, 0), (.13, .05), (.13, .28), (.05, .34)], 8, mat='c:dgrey', lod=0); k.whip((s * 3.1, 18.5, z0 + .42), 2.2, r=.022, base=False)
    p.rigging(k, [(V(s * w, 18.45, z0 + .42), V(s * (1.6 + w * .33), Y2 + .1, 5.6)) for s in (1, -1) for w in (3.0, 2.4, 1.8)] + [(V(0, 24.4, z0), V(s * 3.6, Y1 + .1, -.2)) for s in (1, -1)] + [(V(0, 24.4, z0), V(s * 2.6, Y3 + .1, 6.5)) for s in (1, -1)]); p.rigging(k, [(V(s * .9, 22.6, z0 + .42), V(s * .7, 10.6, -13.2)) for s in (1, -1)], r=.010)


def midships(k):
    """casing, funnel, boats, after house with the searchlight and the 20 mm gun, X mount"""
    k.g = 'Det3'; b = rect(-2.35, -13.6, 2.35, 4.4); y0 = np.array([D0(z) - .15 for x, z in b]); W = k.block(b, y0, 7.5, roof='deck')
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97:
            for z in (-12.4, -6.4, 3.0): k.on('door', w, S(z), 1.12, depth=.05)
            k.ports(w, 1.6, at=[S(z) for z in (-11.0, -9.6, -8.2)]); k.on('louvre', w, S(-4.6), 1.35, size=(1.4, 1.0), depth=.06); k.on('louvre', w, S(-2.4), 1.35, size=(1.4, 1.0), depth=.06); k.on('panel', w, S(-.6), 1.0, depth=.13); k.on('fan', w, S(1.0), 1.2, depth=.10); k.tube([w.at(.3, 2.2, .06), w.at(w.W - .3, 2.2, .06)], .03, 5, lod=0)
        elif w.n[2] < 0: k.on('door', w, w.W / 2 + 1.2, 1.12, depth=.05); k.on('locker', w, w.W / 2 - .9, .6, depth=.35); k.ports(w, 1.6, at=[w.W / 2])
    fb = rounded(rect(-1.32, -5.0, 1.32, -.9), 1.25, 6); ft = rounded(rect(-1.25, -5.9, 1.25, -1.9), 1.2, 6); W = p.funnel(k, fb, 7.45, 14.3, ft, .75, uptakes=[(0, -3.0, .85, .72, .10), (0, -4.8, .85, .72, .10)]); k.ring(offset(fb, .10), offset(fb, -.05), 7.48, 7.72, 'c:grey')
    k.tube([(0, 7.6, -.78), (0, 14.0, -1.72)], .09, 8, 'c:grey', 1); k.lathe((0, 13.9, -1.68), [(.09, 0), (.16, .10), (.16, .42), (.10, .5)], 10, mat='c:brass', lod=0); k.tube([(.32, 7.6, -5.05), (.32, 14.7, -6.05)], .07, 6, 'c:grey', 1); k.tube([(-.32, 7.6, -5.05), (-.32, 14.7, -6.05)], .07, 6, 'c:grey', 1); k.ladder((0, 7.6, -5.06), (0, -.14, -1), 6.3, up=(0, 1, -.14))
    for s in (1, -1): p.cowl(k, (s * 1.7, 7.5, .6), .30, 1.7, 0.0); p.cowl(k, (s * 1.75, 7.5, -6.6), .30, 1.6, 0.0); p.cowl(k, (s * 1.8, 7.5, 2.0), .24, 1.2, 0.0); k.rail([(s * 2.3, 7.5, .2), (s * 2.3, 7.5, -13.4), (0, 7.5, -13.4)])
    p.skylight(k, (0, 7.5, -7.7)); y = D0(-4)
    for s, boat in ((1, 'motorwhaler'), (-1, 'launch')):
        z = -4.6; p.cradle(k, (s * 4.35, y + .02, z), 5.2, 1.5, .5); k.stock(boat, (s * 4.35, y + .36, z), lod=1)
        for q in (-3.1, 3.1): p.davit(k, (s * 5.35, y - .02, z + q), -s, 1.0, 3.3)
        k.tube([(s * 4.36, y + 3.26, z - 3.1), (s * 4.36, y + 3.26, z + 3.1)], .03, 5, 'c:grey', 0); k.stock('boatwinch', (s * 3.2, D0(-9) + .02, -9.2), yaw=s * math.pi / 2, lod=0)
        for a in (-11.2, -13.4): k.stock('raft', (s * 4.55, D0(a) + .05, a + .3), yaw=math.pi / 2, lod=1)
    # after house: searchlight platform, 20 mm gun
    k.lathe((0, 7.48, -8.9 - .4), [(.95, 0), (.95, .1), (.62, .2), (.62, 1.5), (1.15, 1.62), (1.15, 1.72)], 18, lod=2, minseg=7); k.stock('search44', (0, 9.2, -9.3), yaw=math.pi, lod=1); p.tub(k, (0, 7.52, -11.4 + .2), 1.15, .95); k.g = 'Det4'
    # X mount on the forecastle deck, screens of the ready ammunition, rails, companion ways down to the quarterdeck
    k.lathe((0, D0(-16.9) - .10, -16.9), [(1.75, 0), (1.75, .28), (1.62, .31)], 26, lod=2, minseg=8)
    for s in (1, -1):
        k.stock('ammobox_us', (s * 3.4, D0(-14.6) + .02, -14.9), lod=1); k.stock('ammobox_us', (s * 4.3, D0(-16) + .02, -16.2), lod=1); p.vent(k, (s * 2.9, D0(-20) + .02, -20.6), .26, .75); k.stock('reel2', (s * 4.4, D0(-19) + .02, -19.6), yaw=math.pi / 2, lod=1); k.steps((s * 3.9, D0(-23) + .02, BZ - 1.35), (s * 3.9, D0(-22) + .02, BZ + .05)); k.stock('hatch', (s * 1.1, D0(-20.9) + .02, -20.8), lod=1)
    x, y = H.edge(-22.1, .12); X = float(x); k.rail([(X, float(y), BZ + .3), (4.35, float(y), BZ + .3)]); k.rail([(3.45, float(y), BZ + .3), (-3.45, float(y), BZ + .3)]); k.rail([(-4.35, float(y), BZ + .3), (-X, float(y), BZ + .3)])
    # bulkhead of the forecastle break; post of the wire aerials
    k.block(rect(-5.56, BZ - .08, 5.56, BZ + .45), 2.66, 5.05, wall='wall', roof='c:grey', lip=0)
    k.tube([(0, 7.5, -13.2), (0, 10.7, -13.2)], [.06, .04], 8, 'c:lgrey', 1); k.tube([(-.75, 10.6, -13.2), (.75, 10.6, -13.2)], .035, 6, 'c:lgrey', 1)
    for x, n in ((2.0, 'door'), (-2.0, 'door')): k.decal(n, (x, 2.78 + 1.05, BZ - .08), (0, 0, -1), depth=.05, lod=1)
    for x in (0, 1.0, -1.0): k.decal('port', (x, 4.35, BZ - .08), (0, 0, -1), size=(.4, .4), depth=.03, lod=0)
    for s in (1, -1): z = np.linspace(BZ + .3, -8.5, 7); x, y = H.edge(z, .12); k.rail(np.c_[s * x, y, z]); z = np.linspace(-.6, 18.4, 9); x, y = H.edge(z, .12); k.rail(np.c_[s * x, y, z], g='Mid')


def foredeck(k):
    k.g = 'Bow'; bulwark(k, H, 40.0, 45.64, .15, .30, slope=.20, g='Bow'); p.breakwater(k, H, 33.6, 2.3, 3.2, .85); k.lathe((0, D0(27.0) - .10, 27.0), [(1.75, 0), (1.75, .62), (1.62, .66)], 26, lod=2, minseg=8)
    for s in (1, -1):
        z = np.linspace(18.4, 39.8, 9); x, y = H.edge(z, .12); k.rail(np.c_[s * x, y, z]); p.bitts(k, (s * 2.5, D0(36) + .02, 35.9), .14); p.bitts(k, (s * 4.0, D0(28.4) + .02, 28.6), .08); p.bitts(k, (s * 4.7, D0(21) + .02, 21.4), .05); k.stock('fairlead', (s * 1.8, D0(41.4) + .02, 41.2), yaw=s * .3, lod=0); k.stock('fairlead', (s * 3.6, D0(34.8) + .02, 34.4), yaw=s * .2, lod=0)
        p.chain(k, [(s * .62, D0(37.6) + .14, 37.6), (s * 1.1, D0(39) + .12, 39.2), (s * 1.45, D0(39.8) + .05, 39.7)]); k.lathe((s * 1.45, D0(39.8) - .02, 39.8), [(.26, 0), (.26, .09), (.17, .11)], 10, lod=0); p.vent(k, (s * 1.7, D0(34.6), 34.9), .24, .65); k.stock('ammobox_us', (s * 3.0, D0(24) + .02, 24.3), lod=1); k.stock('reel', (s * 2.4, D0(30.8) + .02, 31.0), lod=0); k.stock('locker2', (s * 1.6, D0(31.6) + .02, 31.6), yaw=math.pi / 2, lod=0)
    k.stock('capstan', (0, D0(37) + .02, 37.0), lod=1); p.hatch(k, (0, D0(35.4) + .02, 34.9)); p.hatch(k, (0, D0(40.4) + .02, 40.4), h=.25); p.staff(k, (0, D0(45), 45.0), 2.6, (0, .25), .04)


def quarterdeck(k):
    k.g = 'Stern'; b = rect(-1.75, -31.9, 1.75, -26.2); y0 = np.array([D0(z) - .12 for x, z in b]); W = k.block(b, y0, 4.82, roof='deck')
    for w in W:
        if abs(w.n[0]) > .97: k.on('door', w, w.W * .25, 1.12, depth=.05); k.ports(w, 1.45, at=[w.W * .5, w.W * .7, w.W * .88])
        else: k.on('panel', w, w.W * .3, 1.0, depth=.12); k.on('louvre', w, w.W * .65, 1.3, size=(1.1, .7), depth=.05)
    k.lathe((0, 4.78, -29.6), [(1.95, 0), (1.95, .14)], 24, lod=1); p.tub(k, (0, 4.92, -29.6), 1.95, .95); k.ladder((-.9, D0(-32), -31.9), (0, 0, -1), 2.0)
    for s in (1, -1): k.bars([(V(s * 1.9, 4.8, z), V(s * 1.76, 3.9, z)) for z in (-28.8, -30.4)], .04, 4, lod=1)
    z = np.linspace(BZ - .5, -45.4, 11); x, y = H.edge(z, .12); R = np.c_[x, y, z]; k.rail(np.vstack([R, (R * (-1, 1, 1))[::-1]]))
    for s in (1, -1):
        k.lathe((s * 4.15, D0(-36.2) - .02, -36.2), [(.62, 0), (.62, .08), (.5, .1)], 14, lod=1); p.dc_rails(k, (s * 1.75, D0(-41) + .03, -40.4), 5.0, 8)
        for z in (-34.2, -38.4): k.stock('dcroll', (s * 4.1, D0(z) + .02, z), yaw=0, lod=1)
        p.bitts(k, (s * 4.35, D0(-32) + .02, -32.4)); p.bitts(k, (s * 3.7, D0(-43) + .02, -42.8), -.08); k.stock('fairlead', (s * 4.3, D0(-41) + .02, -40.6), lod=0); k.stock('smokefloat', (s * 3.1, D0(-44.4) + .02, -44.3), lod=1); k.stock('locker2', (s * 2.4, D0(-34) + .02, -34.2), lod=1); k.stock('reel_us', (s * 3.4, D0(-25) + .02, -25.2), yaw=0, lod=1); p.vent(k, (s * 2.6, D0(-27) + .02, -27.4), .24, .7)
    p.windlass(k, (0, D0(-39) + .03, -38.8), .34, .7); p.hatch(k, (0, D0(-35.6) + .02, -35.4)); p.hatch(k, (0, D0(-24.2) + .02, -24.3)); p.staff(k, (0, D0(-45.2), -45.3), 3.0, (0, -.5), .04)
