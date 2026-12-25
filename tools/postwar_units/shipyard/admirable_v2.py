"""admirable_v2.py - US fleet minesweeper of the Admirable class (Pirate, Pledge 1950): 56.2 x 10.1 m, high forecastle to abaft the funnel, sweep gear on the low after deck, 3-inch gun, Hedgehog, 40 and 20 mm.
Everything drawn here (kit.py, parts.py) or stock fittings of the game."""
import math
import numpy as np
from kit import *
import parts as p

UNIT, FILE = 'admirable_v2', 'models/ships/us/admirable_v2.mmod'
BREAK = -9.0; CUTS = [('Bow', 12.0, 99), ('Mid', 0, 12.0), ('Mid2', -8.8, 0), ('Stern', -99, -8.8)]
f = lambda z: (z + 28.3) / 56.4
#            z      bw    bd     yk     yd   full flare
H = Hull([(f(z), *r) for z, *r in [
    (-28.3, 3.55, 4.15, -.38, 2.26, 1.9, 1.0), (-25, 4.25, 4.56, -.95, 2.14, 2.2, 1.0), (-18, 4.80, 4.95, -2.05, 2.03, 2.9, 1.0), (BREAK - .06, 4.96, 5.04, -2.75, 2.02, 3.8, 1.0), (BREAK, 4.96, 5.12, -2.75, 4.22, 3.8, 1.0),
    (0, 4.98, 5.16, -2.80, 4.28, 4.0, 1.0), (8, 4.62, 5.06, -2.80, 4.48, 3.4, 1.1), (14, 3.70, 4.58, -2.80, 4.84, 2.8, 1.25), (19, 2.55, 3.76, -2.78, 5.28, 2.3, 1.45), (23, 1.45, 2.68, -2.74, 5.70, 1.9, 1.6), (26, .60, 1.46, -2.70, 6.04, 1.6, 1.6), (28.1, .04, .06, -2.62, 6.32, 1.5, 1.6)]],
    aft=[(-.4, -27.4), (2.3, -28.3)], fwd=[(-2.8, 24.2), (-1, 25.2), (0, 25.8), (3, 27.1), (6.4, 28.1)])
D0 = lambda z: H.deck(z); BZ = float(H.z(f(BREAK - .06), 2.02)) - .02    # foot of the step (the stations lean with the stem)
Y1, Y2 = 6.72, 8.94

SLOTS = {1: (0, 5.50, 18.0), 3: (0, 4.98, 13.6), 2: (0, 6.86, -6.2), 4: (4.1, 2.14, -19.6), 5: (-4.1, 2.14, -19.6), 10: (1.9, 2.52, -27.2), 11: (-1.9, 2.52, -27.2), 21: (3.75, 4.34, -7.0), 22: (-3.75, 4.34, -7.0), 23: (3.95, Y1 + .1, 3.4), 24: (-3.95, Y1 + .1, 3.4), 25: (0, 2.1, -16.6)}
MOUNTS, GUNFILE = {}, {}
FUNNEL, FLAG = (0, 11.0, -2.3), (0, 16.4, 1.4)
SHAFTS, RUDDER = [(-1.9, -1.55, -23.6, .78), (1.9, -1.55, -23.6, .78)], (0, -1.25, -25.9, .85)
WRECK = dict(deck=4.4, z=-.4, box=[(-4, 11.6, -.4), (4, 25, 5.0)])
CREW = dict(path=[[(-3, 12.6), (-2.6, 19), (2.6, 19), (3, 12.6)], [(2.4, -10.6), (2.8, -17.4), (0, -20), (-2.8, -17.4), (-2.4, -10.6)]], mount=1.3,
            idle=[(1.4, 8.4, 15, Y2 + .08), (-1.6, 7.6, -50, Y2 + .08), (1.6, 21, 0), (-4.4, 4, -90), (0, -14.8, 180), (1.2, -22.6, 90), (-2.6, -20, -90), (.9, -25.8, 180)])


def build(k):
    loft(k, H, CUTS, cols=44, under=5, over=5, split=(BREAK - .06, BREAK)); hull(k); house(k); bridge(k); midships(k); foredeck(k); sweepdeck(k)


def hull(k):
    for s in (1, -1):
        for z, y, name, size, g in ((19.6, 3.3, 'number', (3.0, 1.22), 'Bow'), (24.2, 1.0, 'marks', (.32, 2.0), 'Bow'), (-26.4, 1.0, 'marks', (.30, 1.6), 'Stern')): q, n = H.side(z, y, s); k.decal(name, q, n, size=size, depth=.010, lod=2 if name == 'number' else 0, g=g, flat=False)
        q, n = H.side(23.6, 4.3, s); k.lathe(q - n * .10, [(.42, 0), (.42, .14), (.32, .19), (.27, .1)], 14, axis=n, lod=1, g='Bow'); k.stock('anchor_us', q + n * .11 + V(0, -1.35, 0), yaw=math.atan2(n[0], n[2]), scale=.75, lod=1, g='Bow'); k.rust.append((q[0], 3.9, 23.6, .42, 3.2, 1.0))
        z = np.linspace(-8.6, 18, 18); P = [H.side(a, H.deck(a) - .26, s) for a in z]; k.tube([q + n * .01 for q, n in P], .05, 5, 'c:grey', 1, 'Mid', caps=False)
        z = np.linspace(-27.9, -9.3, 12); P = [H.side(a, H.deck(a) - .22, s) for a in z]; k.tube([q + n * .01 for q, n in P], .07, 5, 'c:grey', 1, 'Stern', caps=False)
        for a in list(np.arange(13.2, 21, 2.3)) + list(np.arange(-7.4, 12, 2.6)): q, n = H.side(a, D0(a) - 1.15, s); g = 'Bow' if a > 12 else 'Mid'; k.lathe(q - n * .02, [(.22, 0), (.22, .05), (.175, .06)], 12, axis=n, lod=0, g=g); k.decal('port', q + n * .03, n, size=(.35, .35), depth=.012, lod=0, g=g)
        for a in np.arange(-26, 18, 6.3): q, n = H.side(a, D0(a) - .75, s); g = 'Stern' if a < BREAK else 'Mid'; k.box(q - n * .02 + V(0, -.10, 0), (.09, .22, .18), mat='c:dgrey', lod=0, g=g); k.rust.append((q[0], q[1] - .1, a, .15, 1.5 if a < BREAK else 2.4, .8))
        for a in (-6.4, -1.6, 3.4): q, n = H.side(a, 1.1, s); k.decal('grille', q, n, size=(.6, .45), depth=.025, lod=0, g='Mid'); k.rust.append((q[0], .9, a, .28, 1.0, .9))
        z = np.linspace(-9, 9, 7); P = [H.side(a, -2.05, s) for a in z]; A = [q for q, n in P]; B = [q + n * .38 - V(0, .2, 0) for q, n in P]
        for i in range(6): k.plate([A[i], A[i + 1], B[i + 1], B[i]], .04, mat='c:dred', lod=0, g='Mid')
        k.tube([V(s * 1.7, -1.7, -18.0), V(s * 1.9, -1.55, -23.5)], .10, 8, 'c:dred', 1, 'Stern'); k.bars([(V(s * 1.9, -1.5, -23.2), V(s * 1.2, -.4, -23.0)), (V(s * 1.9, -1.5, -23.2), V(s * 2.7, -.4, -23.0))], .06, 4, 'c:dred', 1, 'Stern')


def house(k):
    k.g = 'ep'; b = sym([(3.3, .2), (3.3, 8.2), (2.3, 11.0)]); y0 = np.array([D0(z) - .15 for x, z in b]); W = k.block(b, y0, Y1, roof='deck')
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97:
            k.on('door', w, S(1.2), 1.14, depth=.05); k.on('door', w, S(6.9), 1.14, depth=.05); k.ports(w, 1.6, at=[S(z) for z in (2.7, 4.2, 5.6)]); k.on('louvre', w, S(3.45), .8, size=(1.0, .6), depth=.05); k.on('panel', w, S(4.9), .85, size=(.55, .7), depth=.13); k.stock('lifebuoy', w.at(S(5.95), .75, .10), lod=0); k.tube([w.at(.3, 2.15, .06), w.at(w.W - .3, 2.15, .06)], .028, 5, lod=0)
        elif w.n[2] > .9: k.ports(w, 1.5, n=3, margin=.7); k.on('locker', w, w.W * .5, .55, depth=.34)
        elif w.n[2] > .2: k.ports(w, 1.5, n=1, margin=.7); k.on('fan', w, w.W * .5, .75, size=(.6, .6), depth=.1)
    for s in (1, -1):
        q = ccw([(s * 3.2, 1.4), (s * 5.1, 1.4), (s * 5.1, 5.0), (s * 4.3, 6.2), (s * 3.2, 6.2)]); k.block(q, Y1 - .02, Y1 + .08, roof='deck', bottom=True, wall='c:grey', lip=0); p.tub(k, (s * 3.95, Y1 + .08, 3.4), 1.12, 1.0)
        for z in (1.8, 3.4, 5.0): k.plate([(s * 3.32, Y1 - .02, z), (s * 5.0, Y1 - .02, z), (s * 3.32, Y1 - 1.1, z)], .04, lod=1)
        R = [(s * 3.22, Y1, 6.3), (s * 3.22, Y1, 8.15), (s * 2.25, Y1, 10.9), (0, Y1, 10.9)]; k.rail(R if s > 0 else R[::-1], wires=2); k.stock('ammobox_us', (s * 2.7, Y1 + .02, 1.2), lod=1); k.stock('raft_us', (s * 3.0, Y1 + .02, 7.0), yaw=0, roll=-s * .15, scale=.8, lod=1); p.vent(k, (s * 1.5, Y1, 10.2), .2, .55); k.steps((s * 4.35, D0(9) + .02, 9.3), (s * 4.35, Y1 + .06, 6.2), w=.6)


def bridge(k):
    # pilot house with the rounded front
    k.g = 'ep'; b = sym([(2.45, 2.8), (2.45, 7.2), (1.95, 8.7), (.95, 9.6)]); W = k.block(b, Y1, Y2)
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if w.n[2] > .1: k.windows(w, 1.42, w=.54, t=.50, gap=.16)
        elif abs(w.n[0]) > .97: k.on('door2', w, S(5.2), 1.0, depth=.05); k.ports(w, 1.45, at=[S(3.8)]); a, e = sorted((S(5.9), S(7.1))); k.windows(Wall(w.at(a, 0), w.at(e, 0), w.up, w.n, w.H), 1.42, w=.50, t=.50, gap=.12); k.on('panel', w, S(3.3), .7, size=(.5, .6), depth=.11)
        else: k.on('door', w, w.W / 2 - 1.3, 1.02, depth=.05); k.on('louvre', w, w.W / 2 + 1.2, 1.2, size=(1.2, .8), depth=.05); k.ladder(w.at(w.W / 2, .1), w.n, 2.1)
    e = sym([(2.85, 2.6), (2.85, 7.3), (2.25, 9.1), (1.1, 10.1)]); k.block(e, Y2, Y2 + .08, roof='roof', wall='c:grey', bottom=True, lip=0); y = Y2 + .08
    p.screen(k, [(-2.78, 4.2), (-2.78, 7.25), (-2.2, 9.0), (-1.06, 10.0), (1.06, 10.0), (2.2, 9.0), (2.78, 7.25), (2.78, 4.2)], 1.15, y, (0, 5.5), wind=.24); k.rail([(2.76, y, 4.2), (2.76, y, 2.7), (-2.76, y, 2.7), (-2.76, y, 4.2)], wires=2)
    k.stock('binnacle', (0, y, 8.6), lod=1); k.stock('telegraph', (.9, y, 9.0), lod=0); k.box((0, y, 6.3), (1.3, 1.1, .7), lod=1, bevel=.05); k.lathe((0, y, 4.6), [(.55, 0), (.55, .9), (.75, .95), (.75, 1.0)], 14, lod=1); k.stock('director_us', (0, y + 1.0, 4.6), lod=1)
    for s in (1, -1):
        k.stock('pelorus_us', (s * 2.2, y, 7.0), lod=0); k.stock('lookout_us', (s * 2.1, y, 5.8), yaw=s * 1.0, lod=0); k.stock('search_us', (s * 2.0, y, 3.5), scale=.8, lod=1); k.whip((s * 2.6, y, 2.8), 5.2, lean=(s * .4, -.2)); k.box((s * 2.94, y + .2, 6.6), (.18, .36, .46), mat='c:green' if s > 0 else 'c:redpaint', lod=0)
        k.stock('flagbox_us', (s * 1.4, Y1 + .02, 2.4), yaw=math.pi, scale=.8, lod=0)
    p.stick_mast(k, 1.4, Y1, 18.2, 15.0, 2.7, foot=.22, legs=1.7); k.block(rect(-.7, 1.5, .7, 3.0), 12.2, 12.27, wall='c:grey', roof='roof', bottom=True, lip=0); k.bars([(V(s * .6, 12.2, 2.8), V(s * .1, 10.9, 1.6)) for s in (1, -1)], .04, 4, lod=1); p.slot_radar(k, (0, 12.27, 2.3), 1.5, .4); k.tube([(0, 13.2, 1.2), (0, 14.9, -1.5)], [.055, .03], 6, 'c:grey', 1)
    p.rigging(k, [(V(s * w, 15.05, 1.55), V(s * (1.4 + w * .4), Y2 + .1, 2.7)) for s in (1, -1) for w in (2.4, 1.9, 1.4)] + [(V(0, 17.0, 1.4), V(s * 3.1, Y1 + .1, .4)) for s in (1, -1)]); p.rigging(k, [(V(s * .5, 17.1, 1.3), V(s * .4, 9.2, -8.5)) for s in (1, -1)], r=.009)


def midships(k):
    """casing with the funnel, 40 mm gun on its after end, boat, 20 mm guns at the break"""
    k.g = 'Det3'; b = rect(-2.1, -8.6, 2.1, .2); y0 = np.array([D0(z) - .15 for x, z in b]); W = k.block(b, y0, 6.6, roof='deck')
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97: k.on('door', w, S(-7.6), 1.12, depth=.05); k.on('louvre', w, S(-1.6), 1.3, size=(1.3, .95), depth=.05); k.on('louvre', w, S(-3.4), 1.3, size=(1.3, .95), depth=.05); k.ports(w, 1.6, at=[S(-5.2), S(-6.4)]); k.on('panel', w, S(-5.8), .85, size=(.55, .7), depth=.12)
        elif w.n[2] < 0: k.on('door', w, w.W / 2, 1.12, depth=.05); k.on('locker', w, w.W / 2 + 1.35, .5, size=(1.0, .7), depth=.32)
    fb = rounded(rect(-1.05, -3.9, 1.05, -.7), 1.0, 6); ft = rounded(rect(-1.0, -4.05, 1.0, -.95), .95, 6); p.funnel(k, fb, 6.55, 10.9, ft, .6, uptakes=[(0, -1.8, .62, .55, .1), (0, -3.2, .62, .55, .1)]); k.ring(offset(fb, .09), offset(fb, -.05), 6.58, 6.8, 'c:grey')
    k.tube([(0, 6.7, -.58), (0, 10.6, -.84)], .075, 8, 'c:grey', 1); k.lathe((0, 10.2, -.8), [(.08, 0), (.14, .08), (.14, .36), (.08, .44)], 10, mat='c:brass', lod=0); k.ladder((0, 6.7, -3.93), (0, 0, -1), 3.9)
    k.lathe((0, 6.55, -6.2), [(1.98, 0), (1.98, .28), (1.5, .30)], 26, lod=2, minseg=8); p.tub(k, (0, 6.84, -6.2), 1.95, .85); y = D0(-3)
    for s in (1, -1):
        p.cowl(k, (s * 1.65, 6.6, -.4), .24, 1.2, 0.0); p.tub(k, (s * 3.75, 4.2, -7.0), 1.12, 1.05); k.lathe((s * 3.75, 4.2, -7.0), [(.5, 0), (.5, .10), (.4, .13)], 12, lod=1); k.stock('ammobox_us', (s * 2.7, D0(-8) + .02, -8.2), lod=1)
        z = np.linspace(-8.75, 11.6, 10); x, yy = H.edge(z, .12); k.rail(np.c_[s * x, yy, z], wires=2, g='Mid')
    p.cradle(k, (3.65, y + .02, -2.2), 4.8, 1.6, .45); k.stock('usboat', (3.65, y + .32, -2.2), lod=1); k.tube([(3.7, y + 3.07, -5.0), (3.7, y + 3.07, .6)], .028, 5, 'c:grey', 0)
    for z in (-5.0, .6): p.davit(k, (4.75, y - .02, z), -1, 1.05, 3.1)
    for z in (-.4, -3.8): k.stock('raft_us', (-4.45, y + .02, z), yaw=0, roll=.16, lod=1); k.bars([(V(-3.95, y, z + d), V(-4.2, y + 1.7, z + d)) for d in (-1.0, 1.0)], .035, 4, 'c:grey', 1)
    k.stock('flotanet', (-3.0, y + .02, -2.0), lod=1); k.stock('locker2', (-2.7, y + .02, -5.0), lod=1); yb = float(D0(-8.8))
    k.rail([(4.9, yb, BZ + .35), (2.2, yb, BZ + .35)], wires=2); k.rail([(-4.9, yb, BZ + .35), (-2.2, yb, BZ + .35)], wires=2); k.g = 'Det4'
    k.block(rect(-4.95, BZ - .08, 4.95, BZ + .5), 1.95, 4.22, wall='wall', roof='c:grey', lip=0)
    for x in (2.6, -2.6): k.decal('door', (x, 3.12, BZ - .08), (0, 0, -1), depth=.05, lod=1)
    for x in (0, .9, -.9): k.decal('port', (x, 3.55, BZ - .08), (0, 0, -1), size=(.36, .36), depth=.03, lod=0)
    k.tube([(0, 6.6, -8.45), (0, 9.3, -8.45)], [.06, .04], 8, 'c:lgrey', 1); k.tube([(-.5, 9.2, -8.45), (.5, 9.2, -8.45)], .03, 5, 'c:lgrey', 1)


def foredeck(k):
    k.g = 'Bow'; bulwark(k, H, 24.0, 28.06, .15, .55, slope=.20, g='Bow'); k.lathe((0, D0(18) - .10, 18.0), [(1.55, 0), (1.55, .37), (1.42, .40)], 24, lod=2, minseg=8); p.breakwater(k, H, 21.2, 1.3, 2.5, .7); k.box((0, D0(13.6) - .04, 13.6), (3.0, .16, 2.4), mat='c:grey', lod=1)
    for s in (1, -1):
        z = np.linspace(11.6, 23.8, 8); x, y = H.edge(z, .12); k.rail(np.c_[s * x, y, z], wires=2); k.stock('bollard_us', (s * 1.9, D0(22.6) + .02, 22.3), yaw=s * .3, lod=0); k.stock('bollard_us', (s * 3.9, D0(13) + .02, 12.6), yaw=s * .15, lod=0); k.stock('fairlead', (s * 1.35, D0(25.4) + .02, 25.3), yaw=s * .4, lod=0)
        p.chain(k, [(s * .36, D0(22.9) + .12, 22.9), (s * .9, D0(24) + .1, 24.1)], r=.04); p.vent(k, (s * 2.7, D0(16) + .02, 15.9), .2, .6); k.stock('ammobox_us', (s * 2.4, D0(15) + .02, 15.0), yaw=0, lod=1); k.stock('ammobox_us', (s * 3.0, D0(12) + .02, 12.0), lod=1); k.stock('reel_us', (s * 2.2, D0(20) + .02, 19.9), scale=.6, lod=0)
    k.stock('winch', (0, D0(22.4) + .02, 22.6), scale=.8, lod=1); p.hatch(k, (0, D0(20.4) + .02, 20.6), h=.28); p.staff(k, (0, D0(27.5), 27.4), 2.3, (0, .2), .035)


def sweepdeck(k):
    """after deck: sweep winch with its drums, cable reel, paravanes, floats, the two sweep davits, depth charges"""
    k.g = 'Stern'; y = D0(-13); z = np.linspace(BZ - .3, -28.0, 11); x, yy = H.edge(z, .12); R = np.c_[x, yy, z]; k.rail(R[:9], wires=2); k.rail(R[:9] * (-1, 1, 1), wires=2)
    k.box((0, y, -12.6), (3.6, .18, 2.2), mat='c:dgrey', lod=1)
    for s in (1, -1):    # drums with the wire, warping heads
        for a in (.30, 1.52): k.plate([(s * a, y + .15, -13.5), (s * a, y + .15, -11.7), (s * a, y + 1.5, -12.2), (s * a, y + 1.5, -13.0)], .08, lod=1)
        k.lathe((s * .36, y + 1.0, -12.6), [(.001, 0), (.80, 0), (.80, .06), (.42, .07), (.42, 1.04), (.80, 1.05), (.80, 1.11), (.001, 1.11)], 20, axis=(s, 0, 0), mat='c:dgrey', lod=1); k.lathe((s * 1.55, y + 1.0, -12.6), [(.2, 0), (.16, .15), (.15, .3), (.24, .45), (.24, .5), (.001, .5)], 12, axis=(s, 0, 0), lod=1)
    k.box((0, y + .15, -13.9), (1.2, .8, .7), lod=1, bevel=.06)
    # magnetic cable reel
    k.lathe((-1.5, y + 1.35, -16.6), [(.001, 0), (1.15, 0), (1.15, .08), (.72, .09), (.72, 2.9), (1.15, 2.91), (1.15, 2.99), (.001, 2.99)], 24, axis=(1, 0, 0), mat='c:dgrey', lod=2, minseg=8)
    for s in (1, -1): k.plate([(s * 1.62, y, -17.6), (s * 1.62, y, -15.6), (s * 1.62, y + 1.55, -16.35), (s * 1.62, y + 1.55, -16.85)], .09, lod=1)
    for s in (1, -1):
        k.stock('paravane', (s * 3.7, D0(-15) + .02, -14.9), yaw=s * math.pi / 2, lod=1); k.stock('floater', (s * 3.4, D0(-17.4) + .02, -17.4), scale=1.35, lod=1); k.stock('floater', (s * 4.1, D0(-17.4) + .02, -17.4), scale=1.35, lod=1)
        k.lathe((s * 4.1, D0(-19.6) - .02, -19.6), [(.6, 0), (.6, .08), (.5, .1)], 14, lod=1); k.stock('dcrack_us', (s * 3.9, D0(-21.4) + .02, -21.4), lod=1); p.dc_rails(k, (s * 1.9, D0(-25) + .03, -24.4), 3.8, 6)
        # sweep davit: heavy goose neck that plumbs over the stern
        c = V(s * 3.45, D0(-26.2) - .02, -26.4); k.tube([c, c + UP * 1.6, c + V(-s * .05, 2.5, -.35), c + V(-s * .1, 3.0, -1.1), c + V(-s * .1, 3.05, -2.0)], [.17, .16, .15, .13, .10], 12, 'c:grey', 2, minseg=5); k.lathe(c, [(.32, 0), (.32, .35), (.2, .4)], 12, lod=1)
        k.bars([(c + V(-s * .1, 2.98, -1.95), c + V(-s * .1, 2.3, -1.95)), (c + UP * .5, c + V(-s * .07, 2.7, -.6))], .02, 4, 'c:dgrey', 0); k.box(c + V(-s * .1, 2.0, -1.95), (.16, .3, .2), mat='c:dgrey', lod=1, bottom=True)
        k.stock('bollard_us', (s * 4.1, D0(-23.5) + .02, -23.6), lod=0); k.stock('boatwinch', (s * 3.1, D0(-10.6) + .02, -10.5), yaw=s * math.pi / 2, lod=1); p.vent(k, (s * 4.2, D0(-11.6) + .02, -12.0), .22, .65)
    p.windlass(k, (0, D0(-21) + .03, -21.0), .34, .7); p.hatch(k, (0, D0(-18.9) + .02, -19.0), h=.3); k.stock('smoke', (.8, D0(-27.6) + .02, -27.6), lod=0); k.stock('smoke', (-.8, D0(-27.6) + .02, -27.6), lod=0); k.stock('locker3', (0, D0(-24.6) + .02, -24.6), scale=.5, lod=1); p.staff(k, (0, D0(-28), -28.0), 2.6, (0, -.45), .035)
