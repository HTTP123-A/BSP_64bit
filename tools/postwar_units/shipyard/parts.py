"""parts.py - things several of the ships carry, built with kit.py: radars, directors, funnels, racks, davits, chests, staffs.  p = foot of the part, yaw 0 = looks to the bow."""
import math
import numpy as np
from kit import V, unit, UP, rot, rect, rounded, circle, offset, ccw
from kit import quads, facing, rect, rounded, ccw


def place(p, yaw=0.0, pitch=0.0): R = rot(yaw, pitch); p = np.asarray(p, 'f8'); return lambda x, y, z: V(x, y, z) @ R + p


def mesh_reflector(k, f, w, h, depth, nx=10, ny=5, r=.02, mat='c:radar', g=None, taper=.55):
    """open lattice reflector, parabola in x and y; f = place() with the vertex at 0, looks to +z"""
    H = lambda x: h / 2 * (1 - (1 - taper) * (2 * abs(x) / w) ** 2); P = lambda x, y: f(x, y, depth * ((2 * x / w) ** 2 + .35 * (2 * y / h) ** 2)); X = np.linspace(-w / 2, w / 2, nx + 1); T = np.linspace(-1, 1, ny + 1)
    k.bars([(P(a, t * H(a)), P(b, t * H(b))) for t in T for a, b in zip(X, X[1:])] + [(P(a, s * H(a)), P(a, t * H(a))) for a in X for s, t in zip(T, T[1:])], r, 4, mat, 1, g)
    k.bars([(P(x, y * H(x)), f(0, 0, -.35)) for x in (-w * .3, w * .3) for y in (-.8, .8)], r * 1.3, 4, mat, 1, g)


def dish(k, f, r, depth, mat='c:radar', g=None, seg=20):
    """solid dish that looks to +z of f, front and back"""
    a = f(0, 0, 1) - f(0, 0, 0); n = 5; pr = [(r * i / n, depth * (i / n) ** 2) for i in range(n + 1)]; k.lathe(f(0, 0, 0), pr[::-1][:-1] + [(.001, 0.0)], seg, axis=a, mat=mat, g=g, smooth=40); k.lathe(f(0, 0, 0), [(.001, -.03)] + [(x, y - .03) for x, y in pr[1:]] + [(r, depth)], seg, axis=a, mat=mat, g=g, smooth=40)


def hawk_screech(k, p, g=None):
    """Soviet gun director: 1.8 m dish on a turning head, optical box beside"""
    p = np.asarray(p, 'f8'); f = place(p); k.lathe(p, [(.62, 0), (.62, .12), (.42, .2), (.42, .85), (.55, .95), (.55, 1.15), (.3, 1.2)], 16, lod=2, g=g, minseg=6); k.box(p + V(0, 1.15, 0), (1.0, .95, .9), lod=1, g=g, bevel=.1); k.box(p + V(-.78, 1.35, .05), (.5, .55, 1.1), lod=1, g=g, bevel=.05); k.box(p + V(.72, 1.4, .1), (.38, .42, .8), lod=1, g=g, bevel=.05)
    q = place(p + V(0, 1.72, .75), 0, math.radians(8)); dish(k, q, .95, .32, 'c:lgrey', g); k.lathe(q(0, 0, 0), [(.09, 0), (.09, .62), (.14, .66), (.14, .8), (.04, .84)], 8, axis=q(0, 0, 1) - q(0, 0, 0), mat='c:dgrey', lod=1, g=g); k.bars([(q(.8 * math.cos(a), .8 * math.sin(a), .24), q(0, 0, .7)) for a in (.5, 2.6, 4.7)], .02, 4, 'c:dgrey', 0, g); k.on_eye = None


def strut_curve(k, p, g=None, yaw=0.35):
    """Soviet air search radar: wide mesh reflector with a feed horn below"""
    p = np.asarray(p, 'f8'); k.lathe(p, [(.42, 0), (.42, .5), (.3, .6), (.3, 1.0), (.36, 1.05), (.36, 1.3), (.2, 1.38)], 14, lod=1, g=g); f = place(p + V(0, 1.75, 0), yaw, .06); mesh_reflector(k, lambda x, y, z: f(x, y, z - .3), 5.2, 1.7, .75, 14, 6, .018, 'c:radar', g, .5)
    k.bars([(f(0, -.45, -.2), f(0, -.75, 1.6)), (f(-.3, -.45, -.2), f(0, -.75, 1.6)), (f(.3, -.45, -.2), f(0, -.75, 1.6))], .035, 4, 'c:radar', 1, g); k.box(f(0, -.8, 1.55), (.9, .28, .22), yaw=yaw, mat='c:dgrey', lod=1, g=g)


def slot_radar(k, p, w=1.6, yaw=0.0, g=None):
    """small navigation radar: a bar aerial on a gear box"""
    p = np.asarray(p, 'f8'); k.lathe(p, [(.2, 0), (.2, .25), (.13, .3), (.13, .42)], 10, lod=1, g=g); k.box(p + V(0, .42, 0), (w, .2, .24), yaw=yaw, mat='c:lgrey', lod=1, g=g, bevel=.05, bottom=True)


def rolled_net(k, p, n, w, g=None): pass


def funnel(k, poly, y0, y1, top, cap=.55, g=None, uptakes=(), rake=0.0, wall='wall'):
    """casing with a black cap, a rim, and the uptakes inside; top polygon given; returns the walls of the casing"""
    p, q = np.asarray(poly, 'f8'), np.asarray(top, 'f8'); t = 1 - cap / (y1 - float(np.max(y0))); m = p + (q - p) * t; ym = np.asarray(y0) + (y1 - np.asarray(y0)) * t; W = k.block(p, y0, ym, m, wall=wall, roof=None, g=g, smooth=50); k.block(m, ym, y1, q, wall='c:cap', roof=None, g=g, smooth=50); k.ring(offset(q, .05), offset(q, -.10), y1 - .10, y1 + .06, 'c:cap', lod=1, g=g); k.ring(offset(m, .035), offset(m, -.05), float(np.min(ym)) - .06, float(np.min(ym)) + .02, 'c:grey', lod=0, g=g); k.flatpoly(offset(q, -.09), y1 - .35, 'c:black', g=g, flat=True)
    # inner side of the casing
    i = offset(q, -.09); n = len(i); a = np.r_[np.arange(n), 0]; P = np.stack([np.c_[i[:, 0], np.full(n, y1), i[:, 1]][a], np.c_[i[:, 0], np.full(n, y1 - .35), i[:, 1]][a]]); F = P.reshape(-1, 3); import kit; e = np.roll(i, -1, 0) - i; d = np.c_[-e[:, 1], np.zeros(n), e[:, 0]]; k.begin(); k.add(F, kit.facing(F, kit.quads(2, n + 1), np.vstack([d, d])), np.zeros((len(F), 2)), 'c:black', smooth=30, lod=1, g=g, flat=True)
    for x, z, rx, rz, h in uptakes: c = circle(x, z, rx, 14, rz); k.block(c, y1 - .4, y1 + h, wall='c:cap', roof='c:black', lip=0.03, g=g, lod=1, smooth=50)
    return W


def staff(k, p, h, lean=(0, 0), r=.035, g=None, ball=True):
    p = np.asarray(p, 'f8'); t = p + V(lean[0], h, lean[1]); k.tube([p, t], [r, r * .7], 6, 'c:lgrey', 1, g)
    if ball: k.lathe(t, [(.02, 0), (.06, .03), (.06, .09), (.01, .13)], 6, lod=0, g=g)


def breakwater(k, H, z, back, w, h, g=None):
    """V-shaped water breaker: point at z on the centre line, ends `back` metres aft at x = w"""
    for s in (1, -1):
        a, b = V(0, H.deck(z) - .05, z), V(s * w, H.deck(z - back) - .05, z - back); k.plate([a, b, b + UP * h * .8, a + UP * h], .05, lod=2, g=g)
        for t in (.12, .37, .62, .87): c = a + (b - a) * t; n = V(0, 0, -1); k.plate([c, c + n * .5, c + UP * h * .75], .03, lod=0, g=g)


def davit(k, p, side, out=1.3, h=2.9, r=.08, g=None):
    """curved boat davit: foot p, swings out to `side`"""
    p = np.asarray(p, 'f8'); a = np.linspace(0, math.pi * .5, 6); R = out; P = [p, p + UP * (h - R * .55)] + [p + V(side * R * (1 - math.cos(t)), h - R * .55 + R * .55 * math.sin(t), 0) for t in a[1:]]; k.tube(P, r, 8, 'c:grey', 1, g); k.lathe(p, [(.2, 0), (.2, .1), (.12, .14), (.12, .5)], 10, lod=0, g=g); e = P[-1]; k.bars([(e, e - UP * (h * .42))], .018, 4, 'c:rope', 0, g); k.box(e - UP * (h * .46), (.12, .22, .12), mat='c:dgrey', lod=0, g=g)


def cradle(k, p, l=4.0, w=1.2, h=.45, g=None):
    """chocks under a boat"""
    p = np.asarray(p, 'f8')
    for z in (-l * .3, l * .3):
        q = [(-w / 2, 0), (w / 2, 0), (w / 2, h), (w * .3, h * .55), (0, h * .4), (-w * .3, h * .55), (-w / 2, h)]; k.plate([p + V(x, y, z) for x, y in q], .1, lod=1, g=g)


def canister(k, p, l=1.5, r=.3, yaw=0.0, g=None, mat='c:white'):
    """inflatable raft in its drum on a stand"""
    p = np.asarray(p, 'f8'); a = V(math.sin(yaw), 0, math.cos(yaw)); c = p + UP * (r + .18); k.lathe(c - a * l / 2, [(r * .8, 0), (r, .06), (r, l * .47), (r * 1.06, l * .48), (r * 1.06, l * .52), (r, l * .53), (r, l - .06), (r * .8, l), (.001, l)], 12, axis=a, mat=mat, lod=1, g=g); k.lathe(c - a * l / 2, [(.001, -.001), (r * .8, 0)], 12, axis=a, mat=mat, lod=1, g=g)
    for s in (-.28, .28): k.box(p + a * l * s, (r * 2.1, .2, .1), yaw=yaw, lod=1, g=g)


def dc_rails(k, p, l=5.0, n=8, g=None, w=.62, yaw=math.pi):
    """two rails with depth charges lying across, dropping end at yaw"""
    f = place(p, yaw); k.bars([(f(x, y, 0), f(x, y, l)) for x in (-w / 2, w / 2) for y in (.18, .62)] + [(f(x, 0, z), f(x, .62, z)) for x in (-w / 2, w / 2) for z in np.linspace(.1, l - .1, 6)] + [(f(-w / 2, .0, z), f(w / 2, .0, z)) for z in np.linspace(.1, l - .1, 6)], .03, 4, 'c:grey', 1, g)
    for i in range(n): z = .3 + i * min(.5, (l - .5) / n); a = f(1, 0, 0) - f(0, 0, 0); k.lathe(f(-w * .42, .42, z), [(.001, 0), (.2, 0), (.2, w * .84), (.001, w * .84)], 10, axis=a, mat='c:gundark', lod=1, g=g)


def vent(k, p, r=.28, h=.8, g=None):
    """mushroom ventilator"""
    k.lathe(p, [(r * .62, 0), (r * .62, h * .72), (r, h * .72), (r, h * .84), (r * .6, h * .98), (.001, h)], 12, lod=1, g=g, smooth=40)


def cowl(k, p, r=.25, h=1.1, yaw=0.0, g=None):
    """goose-neck ventilator"""
    f = place(p, yaw); k.tube([f(0, 0, 0), f(0, h * .7, 0), f(0, h * .95, r * .5), f(0, h, r * 1.4), f(0, h * .86, r * 2.1)], [r * .7, r * .7, r * .75, r * .9, r], 10, 'c:grey', 1, g); k.lathe(p, [(r, 0), (r, .06), (r * .7, .08)], 10, lod=0, g=g)


def bitts(k, p, yaw=0.0, r=.17, d=.75, h=.55, g=None):
    f = place(p, yaw); k.box(p, (.55, .06, d + .7), yaw=yaw, lod=0, g=g)
    for s in (-1, 1): k.lathe(f(0, .05, s * d / 2), [(r, 0), (r * .9, h * .5), (r * 1.05, h * .85), (r * 1.3, h * .88), (r * 1.3, h), (.001, h)], 10, lod=1, g=g)


def windlass(k, p, r=.42, h=.75, g=None):
    k.lathe(p, [(r * 1.4, 0), (r * 1.4, .1), (r, .16), (r * .72, h * .45), (r * .78, h * .75), (r * 1.05, h * .84), (r * 1.05, h), (.001, h)], 16, lod=2, g=g, smooth=30)


def chain(k, pts, g=None, r=.05):
    """anchor chain on the deck: short links as beads"""
    pts = np.asarray(pts, 'f8')
    for a, b in zip(pts, pts[1:]): k.tube([a, b], r, 5, 'c:gundark', 0, g, caps=False)


def skylight(k, p, size=(1.3, .5, 1.8), g=None): k.box(p, size, mat='c:grey', lod=1, g=g, bevel=.08); k.decal('hatch', np.asarray(p) + V(0, size[1], 0), UP, (0, 0, 1), size=(size[0] * .72, size[2] * .42), depth=.05, lod=0, g=g)


def hatch(k, p, g=None, yaw=0.0, h=.35):
    p = np.asarray(p, 'f8'); f = place(p, yaw); k.box(p, (1.0, h, 1.0), yaw=yaw, lod=1, g=g, bevel=.05); k.decal('hatch', p + UP * h, UP, f(0, 0, 1) - p, size=(.94, .94), depth=.05, lod=1, g=g)


def flagstaff_gaff(k, a, b, g=None): k.tube([a, b], [.05, .03], 6, 'c:lgrey', 1, g)


def rigging(k, segs, g=None, r=.012): k.bars(segs, r, 3, 'c:dgrey', 0, g)


def tub(k, c, r, h, a0=0.0, a1=2 * math.pi, g=None, n=20, t=.05, mat='c:grey', lod=2):
    """gun tub: a splinter shield round c, outside, rim, inside"""
    n = (n, n // 2 + 2, 8)[k.L]; a = np.linspace(a0, a1, n + 1); c = np.asarray(c, 'f8'); k.begin(); d = np.c_[np.cos(a), np.zeros(n + 1), np.sin(a)]; s = r * (a - a0)
    P = np.stack([c + d * r, c + d * r + UP * h, c + d * (r - t) + UP * h, c + d * (r - t)]); F = P.reshape(-1, 3); T = quads(4, n + 1)
    W = np.stack([d[:-1], np.broadcast_to(UP, d[:-1].shape), -d[:-1]]).reshape(-1, 3); cen = F[T].mean(1); band = np.clip(((T.min(1)) // (n + 1)), 0, 2); col = np.clip(T.min(1) % (n + 1), 0, n - 1); st = np.stack(np.broadcast_arrays(s[None], np.array([0, h, h + t, 2 * h + t])[:, None]), -1)
    k.add(F, facing(F, T, W[band * n + col]), st, mat, smooth=40, lod=lod, g=g)


def screen(k, pts, h, y, inside, flare=.08, g=None, t=.05, wind=0.0):
    """splinter screen of an open bridge along points (x, z) at the height y; inside = a point (x, z) it stands round; wind = width of the deflector on top"""
    for a, c in zip(pts, pts[1:]):
        A, B = V(a[0], y, a[1]), V(c[0], y, c[1]); n = unit(np.cross(B - A, UP)); n = n if n @ (A - V(inside[0], y, inside[1])) > 0 else -n; o = n * flare; k.plate([A, B, B + UP * h + o, A + UP * h + o], t, lod=2, g=g)
        if wind: k.plate([A + UP * h + o, B + UP * h + o, B + UP * (h + wind * .6) + o + n * wind, A + UP * (h + wind * .6) + o + n * wind], .03, lod=0, g=g)


def sl_radar(k, p, g=None, r=.62):
    """US surface search radar SL: the drum on its stand"""
    k.lathe(p, [(.22, 0), (.22, .25), (r * .9, .34), (r, .42), (r, .92), (r * .86, 1.12), (r * .5, 1.24), (.001, 1.28)], 16, mat='c:lgrey', lod=2, g=g, minseg=6)


def stick_mast(k, z, y0, y1, yard, w, foot=.17, legs=1.15, g=None):
    """US pole mast with two struts aft, yard with halyard blocks, ladder, platform with the SL drum, topmast"""
    k.tube([(0, y0, z), (0, (y0 + y1) / 2, z), (0, y1, z)], [foot, foot * .8, foot * .55], 12, 'c:grey', 2, g, minseg=5); k.bars([(V(s * legs, y0, z - 1.5), V(s * .08, yard - .9, z - .05)) for s in (1, -1)], .075, 8, 'c:grey', 1, g)
    k.tube([(-w, yard + .08, z + .16), (0, yard, z + .16), (w, yard + .08, z + .16)], [.03, .06, .03], 6, 'c:grey', 1, g); k.bars([(V(s * w * .55, yard + .05, z + .16), V(0, yard - .75, z + .05)) for s in (1, -1)], .025, 4, 'c:grey', 0, g); k.ladder((0, y0 + .3, z + foot), (0, 0, 1), yard - y0 - .4, .32, g=g)
    k.block(rect(-.55, z - .45, .55, z + .75), y1 - .9, y1 - .84, wall='c:grey', roof='roof', bottom=True, lip=0, g=g); k.tube([(0, y1 - .1, z), (0, y1 + .1, z)], .3, 10, 'c:grey', 1, g); sl_radar(k, (0, y1 + .05, z), g); q = V(0, y1 + 1.2, z); k.tube([q, q + UP * 1.5], [.045, .025], 6, 'c:lgrey', 1, g)
    for s in (1, -1): k.stock('signal_us', (s * w * .8, yard + .1, z + .16), lod=0, g=g); k.whip((s * w * .95, yard + .1, z + .16), 1.6, r=.02, base=False, g=g); k.lathe((s * .5, y1 - .84, z + .5), [(.08, 0), (.11, .05), (.11, .24), (.04, .3)], 8, mat='c:dgrey', lod=0, g=g)
