"""pc461.py - US 173-foot submarine chaser (PC-461 class) as after the war: 52.7 x 7.0 m, flush deck, small pilot house with the open bridge above, pole mast with SL radar, stub funnel, 3-inch gun, 40 mm aft,
Mousetraps, K-guns and racks.  Everything drawn here (kit.py, parts.py) or stock fittings of the game."""
import math
import numpy as np
from kit import *
import parts as p
import guns

UNIT, FILE = 'pc461', 'models/ships/us/pc461.mmod'
CUTS = [('Bow', 11.0, 99), ('Mid', .5, 11.0), ('Mid2', -11.5, .5), ('Stern', -99, -11.5)]
f = lambda z: (z + 26.7) / 53.2
#            z      bw    bd     yk     yd   full flare
H = Hull([(f(z), *r) for z, *r in [
    (-26.7, 2.45, 2.72, -.32, 2.16, 1.9, 1.0), (-23, 2.90, 3.08, -.85, 2.08, 2.1, 1.0), (-17, 3.28, 3.38, -1.85, 2.02, 2.6, 1.0), (-9, 3.45, 3.52, -2.35, 2.05, 3.4, 1.0), (0, 3.48, 3.56, -2.45, 2.26, 3.6, 1.0),
    (7, 3.28, 3.50, -2.48, 2.64, 3.2, 1.05), (13, 2.68, 3.20, -2.48, 3.12, 2.6, 1.2), (18, 1.82, 2.64, -2.46, 3.62, 2.1, 1.4), (22, .98, 1.86, -2.42, 4.10, 1.8, 1.55), (24.6, .40, 1.06, -2.36, 4.46, 1.6, 1.6), (26.5, .03, .05, -2.30, 4.76, 1.5, 1.6)]],
    aft=[(-.4, -26.1), (2.18, -26.7)], fwd=[(-2.5, 23.4), (-1, 24.2), (0, 24.7), (2.5, 25.7), (4.8, 26.5)], boot=(-.2, .28))
D0 = lambda z: H.deck(z)
Y1, Y2 = 4.86, 7.02

SLOTS = {1: (0, 3.62, 13.6), 2: (0, 2.52, -15.8), 3: (0, 3.74, 18.6), 4: (2.55, 2.14, -20.4), 5: (-2.55, 2.14, -20.4), 10: (1.25, 2.55, -25.6), 11: (-1.25, 2.55, -25.6), 21: (2.62, Y1 + .1, -.3), 22: (-2.62, Y1 + .1, -.3), 23: (2.5, 2.20, -11.9), 24: (-2.5, 2.20, -11.9), 25: (0, 4.62, -9.0)}
MOUNTS = {3: ('mousetrap', 0)}; GUNS = [('mousetrap', guns.mousetrap)]; GUNFILE = {'mousetrap': ('models/devices/japan/76mm_DP.mmod', 'models/devices/us/pw_mousetrap.mmod')}
FUNNEL, FLAG = (0, 8.2, -3.3), (0, 13.6, 1.0)
SHAFTS, RUDDER = [(-1.25, -1.30, -22.9, .62), (1.25, -1.30, -22.9, .62)], (0, -1.05, -24.6, .72)
WRECK = dict(deck=2.7, z=-6.0, box=[(-4, 9.6, -6), (4, 20, 4)])
CREW = dict(path=[[(-1.4, 11), (-1.9, 13.6), (-1.4, 15.6), (1.4, 15.6), (1.9, 13.6), (1.4, 11)], [(2.6, -13.4), (2.6, -17.6), (0, -18.4), (-2.6, -17.6), (-2.6, -13.4)]], mount=1.15,
            idle=[(.8, 6.6, 15, Y2 + .08), (-1.0, 5.6, -50, Y2 + .08), (1.3, 15.6, 0), (-2.8, 3, -90), (0, -18.4, 180), (.3, -24.5, 180)])


def build(k):
    loft(k, H, CUTS, cols=42, under=5, over=4); hull(k); house(k); bridge(k); aft_house(k); foredeck(k); afterdeck(k)


def hull(k):
    for s in (1, -1):
        for z, y, name, size, g in ((19.0, 2.35, 'number', (3.0, 1.22), 'Bow'), (22.9, .85, 'marks', (.30, 1.8), 'Bow'), (-25.0, .9, 'marks', (.28, 1.5), 'Stern')): q, n = H.side(z, y, s); k.decal(name, q, n, size=size, depth=.010, lod=2 if name == 'number' else 0, g=g, flat=False)
        q, n = H.side(22.8, 3.05, s); k.lathe(q - n * .10, [(.36, 0), (.36, .13), (.27, .18), (.23, .1)], 12, axis=n, lod=1, g='Bow'); k.stock('anchor_us', q + n * .10 + V(0, -1.15, 0), yaw=math.atan2(n[0], n[2]), scale=.62, lod=1, g='Bow'); k.rust.append((q[0], 2.8, 22.8, .35, 2.4, 1.0))
        z = np.linspace(-26, 15, 26); P = [H.side(a, H.deck(a) - .22, s) for a in z]; k.tube([q + n * .01 for q, n in P], .05, 5, 'c:grey', 1, 'Mid', caps=False)
        for a in np.arange(-23, 18, 5.9): q, n = H.side(a, D0(a) - .62, s); g = 'Stern' if a < -11.5 else 'Mid'; k.box(q - n * .02 + V(0, -.10, 0), (.09, .2, .17), mat='c:dgrey', lod=0, g=g); k.rust.append((q[0], q[1] - .1, a, .14, 1.4, .8))
        for a in (6.5, 9.2, 12.0, 14.8): q, n = H.side(a, 1.75, s); g = 'Bow' if a > 11 else 'Mid'; k.lathe(q - n * .02, [(.20, 0), (.20, .045), (.16, .055)], 12, axis=n, lod=0, g=g); k.decal('port', q + n * .03, n, size=(.32, .32), depth=.012, lod=0, g=g)
        for a in (-7.5, -2.0): q, n = H.side(a, .95, s); k.decal('grille', q, n, size=(.55, .4), depth=.025, lod=0, g='Mid'); k.rust.append((q[0], .8, a, .25, .9, .9))
        z = np.linspace(-8, 8, 7); P = [H.side(a, -1.75, s) for a in z]; A = [q for q, n in P]; B = [q + n * .32 - V(0, .18, 0) for q, n in P]
        for i in range(6): k.plate([A[i], A[i + 1], B[i + 1], B[i]], .035, mat='c:dred', lod=0, g='Mid')
        k.tube([V(s * 1.1, -1.42, -17.5), V(s * 1.25, -1.30, -22.8)], .085, 8, 'c:dred', 1, 'Stern'); k.bars([(V(s * 1.25, -1.28, -22.5), V(s * .8, -.35, -22.3)), (V(s * 1.25, -1.28, -22.5), V(s * 1.8, -.35, -22.3))], .05, 4, 'c:dred', 1, 'Stern')


def house(k):
    """deck house: officers and radio forward, engine casing aft; the 20 mm tubs on its after corners"""
    k.g = 'ep'; b = sym([(2.45, -1.6), (2.45, 7.0), (1.75, 9.6)]); y0 = np.array([D0(z) - .12 for x, z in b]); W = k.block(b, y0, Y1, roof='deck')
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97:
            k.on('door', w, S(5.9), 1.12, size=(.74, 1.62), depth=.05); k.on('door', w, S(-.7), 1.12, size=(.74, 1.62), depth=.05); k.ports(w, 1.6, at=[S(z) for z in (1.0, 2.7, 4.3)], r=.18); k.on('louvre', w, S(1.8), .8, size=(.9, .6), depth=.05); k.on('panel', w, S(3.4), .85, size=(.5, .65), depth=.12); k.on('fan', w, S(.2), .85, size=(.55, .55), depth=.09)
            k.stock('lifebuoy', w.at(S(4.95), .7, .10), lod=0); k.tube([w.at(.2, 2.2, .06), w.at(w.W - .2, 2.2, .06)], .025, 5, lod=0)
        elif w.n[2] > .9: k.ports(w, 1.45, n=2, margin=.7, r=.18); k.on('locker', w, w.W / 2, .55, size=(1.2, .75), depth=.34)
        elif w.n[2] > .2: k.ports(w, 1.5, n=1, margin=.5, r=.18)
    for s in (1, -1):
        q = ccw([(s * 2.4, -1.9), (s * 3.72, -1.9), (s * 3.72, 1.0), (s * 3.1, 1.9), (s * 2.4, 1.9)]); k.block(q, Y1 - .02, Y1 + .08, roof='deck', bottom=True, wall='c:grey', lip=0); k.bars([(V(s * 3.4, Y1 - .02, z), V(s * 3.3, D0(z), z)) for z in (-1.6, .7)], .045, 6, 'c:grey', 1); p.tub(k, (s * 2.62, Y1 + .08, -.3), 1.08, .98)
        k.stock('ammobox_us', (s * 1.0, Y1 + .02, -1.0), yaw=math.pi / 2, scale=.9, lod=1); R = [(s * 2.38, Y1, 2.0), (s * 2.38, Y1, 6.95), (s * 1.7, Y1, 9.5), (0, Y1, 9.5)]; k.rail(R if s > 0 else R[::-1], wires=2); p.vent(k, (s * 1.4, Y1, 1.6), .17, .5); k.steps((s * 2.9, D0(4.2) + .02, 4.6), (s * 2.9, Y1 + .06, 1.9), w=.55)


def bridge(k):
    k.g = 'ep'; b = sym([(1.72, 2.4), (1.72, 6.4), (1.05, 8.0)]); t = sym([(1.70, 2.4), (1.70, 6.4), (1.05, 8.05)]); W = k.block(b, Y1, Y2, t)
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if w.n[2] > .1: k.windows(w, 1.42, w=.50, t=.46, gap=.18)
        elif abs(w.n[0]) > .97: k.on('door2', w, S(3.3), 1.0, size=(.70, 1.6), depth=.05); k.ports(w, 1.45, at=[S(4.6), S(5.6)], r=.19); k.on('panel', w, S(4.2), .6, size=(.4, .5), depth=.10)
        else: k.on('locker', w, w.W / 2, .5, size=(1.0, .7), depth=.3); k.ladder(w.at(w.W * .8, .1), w.n, 2.05)
    # open bridge
    e = sym([(2.12, 1.9), (2.12, 6.6), (1.35, 8.55)]); k.block(e, Y2, Y2 + .08, roof='roof', wall='c:grey', bottom=True, lip=0); y = Y2 + .08
    p.screen(k, [(-2.06, 1.95), (-2.06, 6.55), (-1.30, 8.45), (1.30, 8.45), (2.06, 6.55), (2.06, 1.95)], 1.12, y, (0, 4.5), wind=.22); k.rail([(-2.05, y, 1.95), (2.05, y, 1.95)], h=1.05, wires=2)
    k.stock('binnacle', (0, y, 7.2), scale=.9, lod=1); k.stock('telegraph', (.75, y, 7.5), scale=.9, lod=0); k.box((0, y, 4.9), (1.1, 1.05, .6), lod=1, bevel=.05); k.stock('director_us', (0, y, 3.6), lod=1)
    for s in (1, -1):
        k.stock('pelorus_us', (s * 1.6, y, 6.1), lod=0); k.stock('lookout_us', (s * 1.55, y, 4.6), yaw=s * 1.0, lod=0); k.stock('search_us2', (s * 1.75, y + .02, 2.7), scale=.9, lod=1); k.whip((s * 1.95, y, 2.1), 4.6, lean=(s * .3, -.2)); k.box((s * 2.18, Y2 + .3, 5.9), (.16, .32, .42), mat='c:green' if s > 0 else 'c:redpaint', lod=0)
    p.stick_mast(k, 1.35, Y1, 15.2, 12.6, 2.1); k.tube([(0, 11.0, 1.2), (0, 12.2, -.9)], [.05, .03], 6, 'c:grey', 1); k.stock('flagbox_us', (0, Y1 + .02, 2.2), yaw=math.pi, scale=.8, lod=0)
    p.rigging(k, [(V(s * w, 12.65, 1.5), V(s * (1.0 + w * .4), Y2 + .1, 2.0)) for s in (1, -1) for w in (1.9, 1.4)] + [(V(0, 14.0, 1.35), V(s * 2.2, Y1 + .1, -1.7)) for s in (1, -1)]); p.rigging(k, [(V(s * .5, 14.1, 1.3), V(s * .4, 5.6, -13.4)) for s in (1, -1)], r=.009)


def aft_house(k):
    k.g = 'Det3'; b = rect(-1.35, -10.6, 1.35, -1.6); y0 = np.array([D0(z) - .12 for x, z in b]); W = k.block(b, y0, 4.5, roof='deck')
    for w in W:
        S = lambda z: abs(z - w.a[2])
        if abs(w.n[0]) > .97: k.on('door', w, S(-9.5), 1.10, size=(.74, 1.62), depth=.05); k.on('louvre', w, S(-3.6), 1.25, size=(1.2, .9), depth=.05); k.on('louvre', w, S(-5.4), 1.25, size=(1.2, .9), depth=.05); k.ports(w, 1.55, at=[S(-7.0), S(-8.3)], r=.18); k.on('panel', w, S(-7.7), .8, size=(.5, .6), depth=.12)
        elif w.n[2] < 0: k.on('locker', w, w.W / 2, .55, depth=.34); k.ladder(w.at(w.W * .85, .1), w.n, 2.2)
    fb = rounded(rect(-.72, -4.6, .72, -2.0), .68, 5); ft = rounded(rect(-.66, -4.75, .66, -2.35), .62, 5); p.funnel(k, fb, 4.45, 8.1, ft, .5, uptakes=[(0, -3.0, .42, .4, .08), (0, -4.1, .42, .4, .08)]); k.ring(offset(fb, .07), offset(fb, -.04), 4.48, 4.64, 'c:grey')
    k.tube([(0, 4.6, -1.9), (0, 7.9, -2.25)], .055, 6, 'c:grey', 1); k.lathe((0, 7.6, -2.16), [(.06, 0), (.11, .06), (.11, .28), (.06, .34)], 8, mat='c:brass', lod=0)
    for s in (1, -1): p.cowl(k, (s * .95, 4.5, -5.6), .20, 1.0, 0.0); k.rail([(s * 1.3, 4.5, -5.2), (s * 1.3, 4.5, -7.7)], wires=2)
    p.skylight(k, (0, 4.5, -6.3), (1.1, .4, 1.2)); p.tub(k, (0, 4.52, -9.0), 1.1, .95)
    # boat to starboard with its davits, rafts to port
    y = D0(-6); p.cradle(k, (2.42, y + .02, -6.2), 3.4, 1.2, .4); k.stock('dinghy', (2.42, y + .3, -6.2), lod=1); k.tube([(2.44, y + 2.47, -8.3), (2.44, y + 2.47, -4.1)], .022, 5, 'c:grey', 0)
    for z in (-8.3, -4.1): p.davit(k, (3.2, y - .02, z), -1, .75, 2.5, .06)
    for z in (-4.4, -7.4): k.stock('raft_us', (-2.75, y + .02, z), yaw=0, roll=.22, scale=.85, lod=1); k.bars([(V(-2.3, y, z + d), V(-2.55, y + 1.5, z + d)) for d in (-.8, .8)], .03, 4, 'c:grey', 1)
    k.stock('flotanet', (-2.2, y + .02, -9.6), scale=.8, lod=1)


def foredeck(k):
    k.g = 'Bow'; bulwark(k, H, 22.6, 26.46, .10, .27, slope=.18, g='Bow'); k.lathe((0, D0(13.6) - .10, 13.6), [(1.45, 0), (1.45, .57), (1.35, .60)], 24, lod=2, minseg=8); p.breakwater(k, H, 16.6, 1.1, 2.1, .6)
    for s in (1, -1):
        z = np.linspace(9.7, 22.4, 8); x, y = H.edge(z, .10); k.rail(np.c_[s * x, y, z], wires=2); k.stock('bollard_us', (s * 1.55, D0(21) + .02, 20.9), scale=.8, yaw=s * .25, lod=0); k.stock('bollard_us', (s * 2.75, D0(11.6) + .02, 11.6), scale=.8, yaw=s * .1, lod=0); k.stock('fairlead', (s * .95, D0(24) + .02, 24.0), yaw=s * .4, scale=.9, lod=0)
        p.chain(k, [(s * .30, D0(21.6) + .12, 21.6), (s * .72, D0(22.8) + .08, 23.0)], r=.035); p.vent(k, (s * 1.9, D0(16) + .02, 15.4), .17, .5); k.stock('ammobox_us', (s * 2.1, D0(11) + .02, 10.9), yaw=0, lod=1)
    k.stock('winch', (0, D0(21) + .02, 21.0), scale=.62, lod=1); p.hatch(k, (0, D0(16) + .02, 15.6), h=.28); p.staff(k, (0, D0(26), 25.9), 2.1, (0, .2), .03); k.stock('reel_us', (0, D0(22.4) + .02, 22.6), scale=.55, lod=0)


def afterdeck(k):
    k.g = 'Stern'; k.lathe((0, D0(-15.8) - .08, -15.8), [(1.62, 0), (1.62, .46), (1.5, .50)], 26, lod=2, minseg=8); k.lathe((0, 2.28, -15.8), [(1.98, 0), (1.98, .22)], 24, lod=1)
    p.tub(k, (0, 2.5, -15.8), 1.95, .82, a0=-.35, a1=math.pi + .35); p.tub(k, (0, 2.5, -15.8), 1.95, .82, a0=math.pi + 1.0, a1=2 * math.pi - 1.0)
    z = np.linspace(-1.9, -26.4, 12); x, y = H.edge(z, .10); R = np.c_[x, y, z]; k.rail(np.vstack([R, (R * (-1, 1, 1))[::-1]]), wires=2)
    k.tube([(0, 2.1, -13.4), (0, 5.7, -13.4)], [.06, .04], 8, 'c:lgrey', 1); k.tube([(-.5, 5.6, -13.4), (.5, 5.6, -13.4)], .03, 5, 'c:lgrey', 1)
    for s in (1, -1):
        k.lathe((s * 2.5, D0(-11.9) - .02, -11.9), [(.42, 0), (.42, .14), (.36, .16)], 14, lod=1); m = 0 if s > 0 else math.pi; p.tub(k, (s * 2.5, 2.1, -11.9), .98, .95, a0=m - 1.2, a1=m + 1.2)
        k.lathe((s * 2.55, D0(-20.4) - .02, -20.4), [(.5, 0), (.5, .08), (.42, .1)], 12, lod=1); k.stock('dcrack_us', (s * 2.5, D0(-19) + .02, -18.9), scale=.9, lod=1); k.stock('dcrack_us', (s * 2.45, D0(-22) + .02, -21.9), scale=.9, lod=1); p.dc_rails(k, (s * 1.25, D0(-24) + .03, -23.0), 3.6, 6, w=.55)
        k.stock('bollard_us', (s * 2.35, D0(-24.4) + .02, -24.4), scale=.8, lod=0); k.stock('smoke', (s * 2.1, D0(-25.6) + .02, -25.8), scale=.9, lod=1); k.stock('ammobox_us', (s * 1.2, D0(-13) + .02, -12.4), lod=1); p.vent(k, (s * 1.0, D0(-18.5) + .02, -18.7), .17, .5)
    p.hatch(k, (0, D0(-20) + .02, -20.2), h=.3); k.stock('boatwinch', (0, D0(-22) + .02, -21.9), scale=.7, lod=0); p.staff(k, (0, D0(-26.4), -26.4), 2.4, (0, -.4), .03)
