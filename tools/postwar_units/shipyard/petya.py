"""petya.py - Project 159 escort (Petya class): hull lines, waterline and keel of the model it replaces, everything else new (kit.py, parts.py).  No geometry of the old source model is used."""
import math
import numpy as np
from kit import *
import parts as p
import guns

UNIT, FILE = 'petya', 'models/ships/ussr/petya.mmod'
CUTS = [('Bow', 18.6, 99), ('Mid', -.8, 18.6), ('Mid2', -19, -.8), ('Stern', -99, -19)]
f = lambda z: (z + 40.9) / 81.8
#            z      bw    bd     yk     yd   full flare
H = Hull([(f(z), *r) for z, *r in [
    (-40.9, 4.10, 4.50, -.55, 4.08, 1.9, 1.0), (-37.5, 4.28, 4.62, -.75, 4.03, 2.1, 1.0), (-34, 4.34, 4.68, -1.05, 3.97, 2.3, 1.0), (-30.6, 4.36, 4.70, -1.75, 3.88, 2.6, 1.0), (-26.6, 4.36, 4.74, -2.60, 2.90, 3.0, 1.0),
    (-22, 4.40, 4.86, -2.85, 2.84, 3.4, 1.0), (-12, 4.62, 5.14, -2.85, 2.88, 4.0, 1.0), (0, 4.74, 5.30, -2.85, 2.98, 4.2, 1.0), (10, 4.78, 5.38, -2.85, 3.28, 4.0, 1.0), (15.6, 4.68, 5.34, -2.85, 3.60, 3.4, 1.05), (22, 4.10, 4.96, -2.85, 4.28, 2.8, 1.15),
    (28, 3.08, 4.18, -2.85, 5.02, 2.3, 1.3), (32.5, 2.16, 3.42, -2.85, 5.50, 2.0, 1.45), (36, 1.36, 2.62, -2.80, 5.80, 1.8, 1.55), (39, .56, 1.40, -2.72, 6.05, 1.6, 1.6), (40.9, .04, .05, -2.70, 6.20, 1.5, 1.6)]],
    aft=[(-.6, -40.25), (4.1, -40.9)], fwd=[(-2.85, 35.7), (-1.5, 36.75), (0, 37.7), (2, 38.75), (4.4, 39.85), (6.7, 40.9)])

SLOTS = {1: (0, 5.72, 22.4), 2: (0, 3.15, -22.2), 21: (2.95, 6.42, 14.2), 22: (-2.95, 6.42, 14.2), 3: (2.75, 4.06, -33.4), 4: (-2.75, 4.06, -33.4), 5: (0, 3.05, -14.8), 10: (2.9, 4.25, -39.2), 11: (-2.9, 4.25, -39.2), 23: (0, 11.3, 4.0), 24: (0, 3.0, -9.0), 25: (0, 4.0, -30.0)}
MOUNTS = {1: ('ak726', 0), 2: ('ak726', math.pi), 21: ('rbu2500', 0), 22: ('rbu2500', 0), 3: ('rbu2500', math.pi), 4: ('rbu2500', math.pi), 5: ('pta40', 0)}   # slot: (gun, heading at rest)
GUNS = [('ak726', guns.ak726), ('rbu2500', guns.rbu2500), ('pta40', guns.pta40)]
FUNNEL, FLAG = [(0, 7.5, -6.7), (0, 7.5, -8.6)], (0, 14.0, -2.6)
GUNFILE = {'ak726': ('models/devices/japan/76mm_DP.mmod', 'models/devices/ussr/pw_ak726.mmod'), 'rbu2500': ('models/devices/japan/76mm_DP.mmod', 'models/devices/ussr/pw_rbu2500.mmod'), 'pta40': ('models/devices/us/us_torpedo_tube_5.mmod', 'models/devices/ussr/pw_pta40.mmod')}
SHAFTS, RUDDER = [(-2.05, -1.62, -36.6, .85), (2.05, -1.62, -36.6, .85)], (0, -1.45, -38.75)
WRECK = dict(deck=3.2, z=-7.0, box=[(-4, 12.2, -7), (4, 20, 2.0)])
CREW = dict(path=[[(-3.4, 20.6), (-2.6, 25.8), (2.6, 25.8), (3.4, 20.6)], [(4.6, 0), (4.6, 17), (0, 18.9), (-4.6, 17), (-4.6, 0), (-4.6, 17), (0, 18.9), (4.6, 17)], [(2.6, -18.6), (0, -25), (-2.6, -18.6), (0, -11.5)]],
            idle=[(1.5, 8.6, 20, 11.24), (-1.6, 7.2, -50, 11.24), (2.9, -13.2, 90), (-2.9, -16.2, -90), (1.3, 31.5, 0), (1.6, -37.6, 180), (-4.4, 4, -90), (4.3, 9, 90)])


def build(k):
    D = H.deck; loft(k, H, CUTS, cols=52, under=5, over=4)
    hull_fittings(k); house(k); bridge(k); mast(k); funnel_boats(k); foredeck(k); afterdeck(k)


def hull_fittings(k):
    for s in (1, -1):
        for z, y, name, size, g in ((31.0, 3.75, 'number', (3.5, 1.42), 'Bow'), (36.0, 1.0, 'marks', (.36, 2.2), 'Bow'), (-38.9, 1.2, 'marks', (.36, 1.9), 'Stern')): q, n = H.side(z, y, s); k.decal(name, q, n, size=size, depth=.012, lod=2 if name == 'number' else 0, g=g, flat=False)
        q, n = H.side(34.6, 4.35, s); k.lathe(q - n * .12, [(.52, 0), (.52, .16), (.40, .22), (.34, .12)], 14, axis=n, lod=1, g='Bow'); k.stock('anchor', q + n * .12 + V(0, -1.35, 0), yaw=math.atan2(n[0], n[2]), lod=1, g='Bow'); k.rust.append((q[0], 4.0, 34.6, .5, 3.4, 1.0))
        # rubbing strake, scuppers, sea chests
        z = np.linspace(-39.5, 24, 34); P = [H.side(a, H.deck(a) - .32, s) for a in z]; k.tube([q + n * .01 for q, n in P], .045, 5, 'c:grey', 1, 'Mid', caps=False)
        for a in np.arange(-36, 26, 7.3): q, n = H.side(a, D0(a) - .9, s); k.box(q - n * .02 + V(0, -.12, 0), (.10, .24, .20), mat='c:dgrey', lod=0, g='Mid'); k.rust.append((q[0], q[1] - .1, a, .16, 2.2, .8))
        for a in (-9, -4.4, 1.2, 6.5): q, n = H.side(a, 1.15, s); k.decal('grille', q, n, size=(.62, .46), depth=.03, lod=0, g='Mid')
        # bilge keel, shaft, bracket
        z = np.linspace(-14, 14, 9); P = [H.side(a, -2.05, s) for a in z]; A = [q for q, n in P]; B = [q + n * .42 - V(0, .22, 0) for q, n in P]
        for i in range(8): k.plate([A[i], A[i + 1], B[i + 1], B[i]], .04, mat='c:dred', lod=0, g='Mid')
        k.tube([V(s * 1.75, -1.75, -29.5), V(s * 2.05, -1.62, -36.4)], .12, 8, 'c:dred', 1, 'Stern'); k.bars([(V(s * 2.04, -1.6, -36.0), V(s * 1.3, -.4, -35.8)), (V(s * 2.04, -1.6, -36.0), V(s * 2.9, -.4, -35.8))], .07, 4, 'c:dred', 1, 'Stern')
    k.lathe((0, 1.9, -41.0), [(.5, 0), (.5, .02)], 4, axis=(0, 0, -1), lod=0, g='Stern')


D0 = lambda z: H.deck(z)


def house(k):
    """first level: deck house from the breakwater side to the funnel, roof = deck of the rocket launchers"""
    base = sym([(3.35, -3.2), (3.7, .2), (3.7, 12.6), (2.35, 17.7)]); top = sym([(3.3, -3.2), (3.62, .2), (3.62, 12.3), (2.2, 16.7)]); k.g = 'ep'; y0 = np.array([D0(z) - .12 for x, z in base]); Y = 6.3; W = k.block(base, y0, Y, top, roof='deck'); fr = lambda w: w.at(w.W / 2, 1)
    for w in W:
        c = fr(w)
        if abs(w.n[0]) > .97 and w.W > 8:      # long sides
            s = 1 if w.n[0] > 0 else -1; S = lambda z: abs(z - w.a[2])
            for z in (1.3, 6.6, 11.6): k.on('door' if z != 6.6 else 'door2', w, S(z), .35 + .92 + (.25 if z > 9 else 0), depth=.05)
            k.ports(w, 2.35, at=[S(z) for z in (3.0, 4.6, 8.4, 10.0)]); k.on('louvre', w, S(5.4), 1.15, size=(1.1, .8), depth=.06); k.on('panel', w, S(8.2), 1.2, depth=.12); k.on('fan', w, S(2.9), 1.2, depth=.10); k.on('panel', w, S(9.6), 1.15, size=(.5, .7), depth=.16)
            k.stock('lifebuoy', w.at(S(7.5), 1.2, .10), yaw=0, lod=0); k.tube([w.at(.3, 2.92, .07), w.at(w.W - .3, 2.92, .07)], .03, 5, lod=0); k.tube([w.at(.3, 2.8, .07), w.at(w.W * .7, 2.8, .07)], .018, 4, lod=0)
        elif w.n[2] < -.9: k.on('door', w, w.W / 2 + 1.4, 1.25, depth=.05); k.on('louvre', w, w.W / 2 - 1.2, 1.9, depth=.06); k.ladder(w.at(w.W / 2 + .2, .2), w.n, 3.1)
        elif w.n[2] > .9: k.ports(w, 2.0, n=3, margin=.8); k.on('panel', w, .6, .9, size=(.5, .6), depth=.14)
        elif w.n[2] > .2: k.ports(w, 2.05, n=2, margin=1.6); k.on('door2', w, w.W * .5, 1.15, depth=.05)
    # launcher deck: wider than the house, brackets below, rail round it
    slab = sym([(4.55, 9.4), (4.55, 14.9), (2.7, 17.25)]); k.block(slab, Y + .02, Y + .12, roof='deck', bottom=True, wall='c:grey', lip=0)
    for s in (1, -1):
        for z in (9.8, 11.6, 13.4, 14.8): k.plate([(s * 3.64, Y, z), (s * 4.5, Y, z), (s * 3.64, Y - .85, z)], .04, lod=1)
    q = [(3.0, 9.45), (4.5, 9.45), (4.5, 14.88), (2.66, 17.2), (-2.66, 17.2), (-4.5, 14.88), (-4.5, 9.45), (-3.0, 9.45)]; k.rail([(x, Y + .12, z) for x, z in q]); k.rail([(3.55, Y, 9.2), (3.55, Y, .3), (3.25, Y, -3.1), (-3.25, Y, -3.1), (-3.55, Y, .3), (-3.55, Y, 9.2)])
    for s in (1, -1):
        k.lathe((s * 2.95, Y + .1, 14.2), [(.72, 0), (.72, .10), (.6, .12)], 16, lod=1); k.stock('ammobox', (s * 1.0, Y + .12, 13.0), yaw=0, lod=1); k.stock('locker', (s * 3.9, Y + .12, 10.4), yaw=math.pi / 2, lod=0); p.vent(k, (s * 1.6, Y + .1, 16.0), .22, .6); k.begin()
        for z in (-1.9, -.1, 1.7): p.canister(k, (s * 3.1, Y, z), 1.45, .29, 0.0)
        k.steps((s * 4.15, D0(-3) + .02, -6.4), (s * 2.6, Y, -3.2))


def bridge(k):
    k.g = 'ep'; Y = 6.3; b2 = sym([(2.75, -.2), (2.75, 8.8), (1.7, 11.3)]); t2 = sym([(2.7, -.2), (2.7, 8.7), (1.65, 11.0)]); Y2 = 8.85; W = k.block(b2, Y, Y2, t2)
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97: k.on('door', w, S(1.0), 1.0, depth=.05); k.ports(w, 1.65, at=[S(z) for z in (2.7, 4.3, 5.9, 7.5)]); k.on('louvre', w, S(3.5), .75, size=(1.0, .6), depth=.05); k.on('panel', w, S(6.7), .85, size=(.6, .8), depth=.14)
        elif w.n[2] > .9: k.ports(w, 1.6, n=3, margin=.7)
        elif w.n[2] < -.9: k.on('louvre', w, w.W / 2, 1.3, size=(1.6, 1.1), depth=.06)
    # bridge house: windows all round the front
    b3 = sym([(2.6, 3.0), (2.6, 8.7), (1.65, 10.5)]); t3 = sym([(2.55, 3.0), (2.55, 8.8), (1.62, 10.65)]); Y3 = 11.15; W = k.block(b3, Y2, Y3, t3)
    for w in W:
        if w.n[2] > -.5 and not abs(w.n[0]) > .97: k.windows(w, 1.45, w=.72, t=.62, gap=.14)
        elif abs(w.n[0]) > .97: a = Wall(w.at(w.W * (0 if w.n[0] < 0 else .42), 0), w.at(w.W * (.58 if w.n[0] < 0 else 1.0), 0), w.up, w.n, w.H); k.windows(a, 1.45, w=.72, t=.62, gap=.14); k.on('door2', w, abs(4.2 - w.a[2]), 1.0, depth=.05)
        else: k.ports(w, 1.4, n=2, margin=1.2); k.ladder(w.at(w.W / 2, .1), w.n, 2.2)
    k.block(offset(t3, .16), Y3, Y3 + .09, roof='roof', wall='c:grey', bottom=True, lip=0)
    # wings with bulwark
    for s in (1, -1):
        q = [(s * 2.55, 4.9), (s * 4.25, 4.9), (s * 4.25, 8.3), (s * 2.55, 9.3)]; k.block(ccw(q), Y2 - .10, Y2 + .02, wall='c:grey', roof='roof', bottom=True, lip=0); pts = [V(x, Y2 + .02, z) for x, z in (q[0], q[1], q[2], q[3])]
        for a, b in zip(pts, pts[1:]): k.plate([a, b, b + UP * 1.02, a + UP * 1.02], .05, mat='c:grey', lod=2)
        k.stock('search24', (s * 3.65, Y2 + .02, 7.9), yaw=0, lod=1); k.stock('pelorus', (s * 3.5, Y2 + .02, 6.4), lod=0); k.stock('signal', (s * 4.05, Y2 + 1.0, 5.5), yaw=s * 1.2, lod=0); k.stock('flagbox', (s * 2.35, Y2 + .02, 1.6), yaw=math.pi, lod=0)
        for z in (5.2, 6.7, 8.1): k.plate([(s * 2.72, Y2 - .1, z), (s * 4.1, Y2 - .1, z), (s * 2.72, Y2 - 1.0, z)], .04, lod=1)
        k.decal('panel', (s * 4.29, Y2 + .5, 6.4), (s, 0, 0), size=(1.0, .5), depth=.10, lod=0); k.box((s * 4.36, Y2 + .15, 7.6), (.22, .4, .5), mat='c:green' if s > 0 else 'c:redpaint', lod=0)
        p.staff(k, (s * 2.3, Y3 + .05, 3.4), 0.01, r=.01, ball=False); k.whip((s * 2.3, Y3 + .08, 3.3), 6.4, lean=(s * .5, -.25)); k.whip((s * 2.55, Y + .02, -2.6), 7.0, lean=(s * .7, -.3))
    k.rail([(2.6, Y2, 2.8), (2.6, Y2, -.1), (-2.6, Y2, -.1), (-2.6, Y2, 2.8)]); q = [(2.5, 3.1), (2.5, 8.8), (1.6, 10.6), (-1.6, 10.6), (-2.5, 8.8), (-2.5, 3.1)]; k.rail([(x, Y3 + .09, z) for x, z in q], h=.9, wires=2, close=True)
    k.lathe((0, Y3 + .05, 6.6), [(1.0, 0), (1.0, .35), (.86, .42), (.86, .5)], 18, lod=1); p.hawk_screech(k, (0, Y3 + .5, 6.6)); p.slot_radar(k, (1.35, Y3 + .09, 9.0), 1.5, .5); k.stock('search18', (-1.5, Y3 + .09, 9.0), lod=0); k.stock('ventbox', (-1.3, Y3 + .09, 4.3), lod=0); p.vent(k, (1.4, Y3 + .09, 4.2), .2, .55); k.stock('siren', (.9, Y3 + .2, 10.1), lod=0)


def mast(k):
    k.g = 'ep'; y0, y1 = 8.85, 15.6; c = 1.0; q = lambda w, d, y, z: [(w, y, z + d), (w, y, z - d), (-w, y, z - d), (-w, y, z + d)]
    k.lattice(q(1.05, 1.05, y0, .95), q(.42, .42, y1, .55), 7, .055, .030); k.block(rect(-.95, -.55, .95, 1.6), y1, y1 + .08, wall='c:grey', roof='roof', bottom=True, lip=0); k.rail([(-.92, y1 + .08, -.5), (-.92, y1 + .08, 1.55), (.92, y1 + .08, 1.55), (.92, y1 + .08, -.5)], h=.8, wires=2, close=True); p.strut_curve(k, (0, y1 + .08, .62))
    # after arm with the topmast, yards, gaff
    k.lattice([(.38, 13.4, .1), (-.38, 13.4, .1), (0, 12.7, .1)], [(.14, 14.9, -2.0), (-.14, 14.9, -2.0), (0, 14.7, -2.0)], 4, .04, .022); k.tube([(0, 14.5, -2.0), (0, 17.2, -2.0), (0, 19.1, -2.0)], [.09, .07, .03], 8, 'c:grey', 1); k.lathe((0, 16.7, -2.0), [(.2, 0), (.2, .32), (.12, .36)], 10, mat='c:dgrey', lod=1); k.lathe((0, 17.35, -2.0), [(.16, 0), (.16, .28), (.08, .3)], 10, mat='c:dgrey', lod=1)
    for y, w in ((13.1, 2.7), (16.2, 1.3)): z = .3 if y < 15 else -2.0; k.tube([(-w, y + .12, z), (0, y, z), (w, y + .12, z)], [.03, .055, .03], 6, 'c:grey', 1)
    k.tube([(0, 13.0, -.2), (0, 14.4, -2.7)], [.05, .03], 6, 'c:lgrey', 1)
    for s in (1, -1):
        k.box((s * 1.0, 11.9, .7), (.7, .06, .7), lod=1, bottom=True); k.lathe((s * 1.05, 11.95, .7), [(.2, 0), (.28, .12), (.28, .42), (.1, .55)], 10, mat='c:dgrey', lod=1); k.bars([(V(s * .6, 11.9, .7), V(s * 1.3, 11.9, .7)), (V(s * .6, 11.3, .7), V(s * 1.3, 11.9, .7))], .03, 4, lod=1)
        k.stock('signal', (s * 2.4, 13.2, .3), lod=0)
    # rigging: signal halyards, wire aerials to the bow and the stern
    p.rigging(k, [(V(s * w, 13.2, .3), V(s * (1.5 + w * .3), 8.9, .2)) for s in (1, -1) for w in (2.5, 1.9, 1.3)] + [(V(0, 17.0, -2.0), V(s * 1.0, 8.9, -.1)) for s in (1, -1)]); p.rigging(k, [(V(s * .9, 16.3, -2.0), V(s * .6, 6.9, -30.2)) for s in (1, -1)], r=.010); p.staff(k, (0, D0(-30.2), -30.2), 3.1, r=.05, ball=False, g='Stern'); k.tube([(-.6, 6.95, -30.2), (.6, 6.95, -30.2)], .03, 5, 'c:lgrey', 1, 'Stern')


def funnel_boats(k):
    k.g = 'Det3'; b = rounded(rect(-1.95, -10.6, 1.95, -4.9), .7, 4); t = rounded(rect(-1.55, -10.1, 1.55, -5.6), .6, 4); W = p.funnel(k, b, D0(-8) - .1, 7.0, t, .6, uptakes=[(0, -6.75, 1.05, .72, .22), (0, -8.9, 1.05, .78, .22)]); k.ring(offset(b, .06), offset(b, -.05), D0(-8) - .02, D0(-8) + .14, 'c:grey')
    for w in W:
        if w.W < 1.5: continue
        if abs(w.n[0]) > .97: k.on('louvre', w, w.W * .28, 1.9, size=(1.2, 1.0), depth=.06); k.on('louvre', w, w.W * .62, 1.9, size=(1.2, 1.0), depth=.06); k.on('door', w, w.W * .86 if w.n[0] > 0 else w.W * .12, 1.1, depth=.05); k.ladder(w.at(w.W * .45, .2), w.n, 3.2, up=w.up)
        else: k.on('panel', w, w.W * .5, 1.2, depth=.12)
    y = D0(-8)
    for s, boat in ((1, 'motorboat'), (-1, 'whaler')):
        x = 3.95; p.cradle(k, (s * x, y + .02, -8.0), 5.6, 1.5, .5); k.stock(boat, (s * x, y + .34, -8.0), lod=1)
        for z in (-10.9, -5.1): p.davit(k, (s * 4.62, y - .02, z), -s, .66, 3.0)
        k.tube([(s * 3.97, y + 2.98, -10.9), (s * 3.97, y + 2.98, -5.1)], .03, 5, 'c:grey', 0)
    k.g = 'Det4'
    for s in (1, -1): k.stock('ventbox', (s * 2.7, D0(-18.6), -18.4), yaw=0, scale=1.3, lod=1); p.vent(k, (s * 3.4, D0(-19), -19.4), .26, .8); k.stock('reel2', (s * 3.7, D0(-12.4), -12.2), yaw=math.pi / 2, lod=1); k.stock('locker2', (s * 4.35, D0(-17), -16.8), lod=1); p.cowl(k, (s * 2.4, D0(-11.6), -11.6), .22, 1.2, math.pi)
    k.lathe((0, D0(-14.8) - .02, -14.8), [(1.25, 0), (1.25, .14), (1.1, .17)], 20, lod=1); p.hatch(k, (0, D0(-18.8) + .04, -18.7)); k.bars([(V(s * .35, D0(-12) + .1, -12.6), V(s * .35, D0(-12) + .1, -10.8)) for s in (1, -1)], .04, 4, 'c:steel', 0)


def foredeck(k):
    k.g = 'Bow'; bulwark(k, H, 33.6, 40.88, .16, .22, slope=.22, g='Bow'); p.breakwater(k, H, 28.2, 2.2, 3.6, .95); k.lathe((0, D0(22.4) - .08, 22.4), [(1.75, 0), (1.75, 1.39), (1.6, 1.43)], 26, lod=2, minseg=8)
    for z0, z1 in ((18.9, 33.2),):
        for s in (1, -1): z = np.linspace(z0, z1, 7); x, y = H.edge(z, .10); k.rail(np.c_[s * x, y, z])
    for s in (1, -1):
        p.windlass(k, (s * .85, D0(33.0) + .05, 33.0), .32, .46); p.chain(k, [(s * .85, D0(33.4) + .14, 33.5), (s * 1.5, D0(35) + .12, 35.0), (s * 1.95, D0(35.6) + .05, 35.4)]); k.lathe((s * 1.95, D0(35.5) - .02, 35.5), [(.28, 0), (.28, .09), (.18, .11)], 10, lod=0); p.bitts(k, (s * 2.55, D0(31.2) + .02, 31.0), .12); p.bitts(k, (s * 3.75, D0(24.6) + .02, 24.4), .08); k.stock('fairlead', (s * 1.75, D0(37.4) + .02, 37.2), yaw=s * .35, lod=0); k.stock('fairlead', (s * 3.2, D0(32.6) + .02, 32.4), yaw=s * .2, lod=0); p.vent(k, (s * 1.5, D0(29.5), 29.6), .24, .65)
        k.stock('reel', (s * 2.2, D0(27.0) + .02, 25.4), lod=0); k.stock('locker2', (s * 2.4, D0(19.8) + .02, 19.1), yaw=math.pi / 2, lod=1)
    p.hatch(k, (0, D0(30.4) + .02, 30.6)); p.hatch(k, (0, D0(36.0) + .02, 35.6), h=.28); p.staff(k, (0, D0(40.3), 40.2), 2.7, (0, .25), .04); k.g = 'Mid'
    for s in (1, -1): z = np.linspace(-26.2, 18.9, 17); x, y = H.edge(z, .10); k.rail(np.c_[s * x, y, z], g='Mid')


def afterdeck(k):
    k.g = 'Stern'; k.lathe((0, D0(-22.2) - .08, -22.2), [(1.75, 0), (1.75, .33), (1.6, .37)], 26, lod=2, minseg=8); z = np.linspace(-30.8, -40.6, 5); x, y = H.edge(z, .10); R = np.c_[x, y, z]; L = R * (-1, 1, 1); k.rail(np.vstack([R, L[::-1]])); z = np.linspace(-26.2, -30.8, 3); x, y = H.edge(z, .10)
    for s in (1, -1):
        k.rail(np.c_[s * x, y, z]); k.lathe((s * 2.75, D0(-33.4) - .02, -33.4), [(.72, 0), (.72, .10), (.6, .12)], 16, lod=1); p.dc_rails(k, (s * 2.9, D0(-37) + .03, -36.0), 4.75, 8); p.bitts(k, (s * 4.0, D0(-31.8) + .02, -31.8)); k.stock('fairlead', (s * 4.2, D0(-39.6), -39.4), lod=0); k.stock('locker2', (s * 2.0, D0(-31), -30.9), yaw=math.pi / 2, lod=1); p.vent(k, (s * 1.2, D0(-32), -32.2), .25, .7); k.stock('smokefloat', (s * .95, D0(-40), -39.7), yaw=math.pi / 2, lod=1); k.stock('reel', (s * 3.6, D0(-26), -25.8), lod=0); k.steps((s * 3.4, D0(-26) , -26.4), (s * 3.4, D0(-30.6), -30.4), .8)
    p.windlass(k, (0, D0(-36.2) + .05, -36.2), .38, .75); p.hatch(k, (0, D0(-34) + .02, -34.0)); p.hatch(k, (0, D0(-26.4) + .02, -25.9)); p.staff(k, (0, D0(-40.6), -40.7), 3.0, (0, -.5), .04)
