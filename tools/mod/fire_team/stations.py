"""Fire-team hose stations of a ship class, chosen from the ship's own model ([crew] fire_teams, own/ships/fire_team.h).

  python -B tools/mod/fire_team/stations.py write [--game DIR] [--png DIR]   write src/x64/clean/own/ships/fire_team_classes.h (+ previews)
  python -B tools/mod/fire_team/stations.py check [--game DIR]               the header is what the models give now (exit 1 if not)

One row per class in CLASSES (VehicleClass id, model, kind). Everything else comes from the model (nothing typed by hand unless OVERRIDES
says so):
  deck      a top-surface height map of the LOD0 meshes (0.25 m cells; the wrecked "roncs" states, LOD4, water/effect meshes and rigging left
            out), per cross-section the hull's breadth and its main deck = the lowest top surface inside the hull there. What stands on
            the deck (the hose's way, a plug's cover) leaves out the thin things more than LOW_M above it: wires and aerials, which many
            models (IJN, Clemson, Farragut) merge into the superstructure mesh; a solid body up there (an island, a platform) still counts.
  stations  KIND[kind].stations targets spread along the hull (7 % .. 93 % of its length), port and starboard in turn, each moved to the
            nearest deck cell (within 6 % of the length) that is 1.0 - 2.5 m in from the edge, flat (0.5 m around it within 12 cm), open
            (on the main deck level, not a deckhouse roof or under a platform) - where a 1943 destroyer's fire plugs stood: on the weather
            deck at both sides, about every 12-15 m, by each gun group, the torpedo mounts and the deckhouses (the fire main ran along the
            main deck, risers to the plugs). The facing of a station is inboard.
  fires     the model's own fire points: aux "fire" (where the game puts a burning ship's fire) first, then the "explosion" points inside
            the hull; each must be within REACH_M (25 m, one 50 ft length of 1.5 in hose) of a station: printed, a miss is a FAIL (a
            destroyer: none; a bigger ship: one) unless the point is aloft (more than ALOFT_M above the main deck: a bridge roof, a tower).
  idle      the model's "idle" aux points (the game's own deck posts of the class): the game side compares them with the class's places to
            make sure the places are in the model frame before it writes ours.
  hoses     KIND[kind].hoses at once per ship (destroyer 2, light cruiser 3, heavy cruiser 4, carrier 5, battleship 6: docs/proposals/fire_teams_plan.md),
            or the class row's own (CLASSES 5th field: the escort carrier Bogue 3)
--png DIR: a top and a side view per class (deck map, stations, fire points, the hose from the nearest station to each fire as the game lays
it, fire_team.h hoseLine) - previews only, not for the repo (stock models: keep the pictures private).
"""
import os
import re
import sys
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path[:0] = [os.path.join(REPO, 'tools', 'mod', 'validate')]
import mmodio  # noqa: E402

OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ships', 'fire_team_classes.h')
GAME = r'C:/BSP/BSP_Source/assets'
REACH_M = 25.0                  # plug to fire, across the deck: a 50 ft length of 1.5 in hose (15 m) + a second
SPRAY_M = 12.0                  # nozzle to fire
STANDOFF_M = 3.5                # the nozzleman stands this far short of the fire
LOW_M = 3.0                     # a thing on the deck in the hose's way: no higher above the main deck than this (wires overhead are not)
ALOFT_M = 6.0                   # a fire point this far above the main deck under it is aloft (tower, bridge top)
SEG_M = 2.0                     # one hose particle (fire_team.h kSegmentM, the layer's FireHoseSegment length)
CELL = 0.25
# kind: stations along the hull, hoses at once per ship (a hose = one team of 2: nozzleman + plugman)
KIND = {'dd': (8, 2), 'cl': (10, 3), 'ca': (10, 4), 'cv': (14, 5), 'bb': (14, 6)}
# VehicleClass id, model (assets/models/ships/...), kind, what it is[, hoses at once when not the kind's]. The id is the scene's
# "Type = E ShipClasses : X" (universe/library/global.enums), not the template name: the "Fubuki-class" template also places Kagero etc.
CLASSES = [
    (23, 'us/fletcher', 'dd', 'Fletcher 1943'),
    (48, 'us/erben', 'dd', 'ASW Fletcher 1943 (Erben)'),
    (353, 'us/kidd', 'dd', 'Fletcher 1945 (Kidd)'),
    (381, 'us/pringle', 'dd', 'Fletcher 1943 (Pringle, catapult)'),
    (19, 'us/NorthamptonREAL', 'ca', 'Northampton 1945'),
    (2, 'us/Hornet', 'cv', 'Hornet 1942 (Yorktown class)'),
    (73, 'japan/fubuki', 'dd', 'Fubuki 1942'),
    (890, 'us/yorktown', 'cv', 'Yorktown 1944'),
    (67, 'japan/mogami', 'ca', 'Mogami 1935'),
    (59, 'japan/musashi', 'bb', 'Yamato 1942 (Musashi model)'),
    (255, 'japan/yamma45', 'bb', 'Yamato 1945'),
    (388, 'japan/a150', 'bb', 'Upgunned Yamato (A-150 / Shikishima)'),
    (70, 'japan/kuma', 'cl', 'Kuma 1938'),
    (288, 'us/Farragut', 'dd', 'Farragut 1934'),
    # escort carrier: 3 hoses, not a fleet carrier's 5 - scaled by length as the plan scales the big ships (a C3 merchant hull 151 m long,
    # Hornet 246 m: 5 x 151 / 246 = 3.1), one engine room, a complement under half a Yorktown's. No CVE battle bill found yet: check.
    (24, 'us/bogue', 'cv', 'Bogue 1942 (escort carrier)', 3),
    (68, 'japan/tone', 'ca', 'Tone 1944'),
    (69, 'japan/Takao', 'ca', 'Takao 1944'),
    (25, 'us/clemson', 'dd', 'Clemson 1930'),
    (18, 'us/Cleveland', 'cl', 'Cleveland 1945'),
    (17, 'us/atlanta', 'cl', 'Atlanta 1942'),
    (71, 'japan/agano', 'cl', 'Agano 1945'),
    # round 3 (fireteam3)
    (14, 'japan/akizuki2', 'dd', 'Akizuki 1944'),
    (13, 'us/texas', 'bb', 'New York 1942 (Texas model)'),
    (256, 'us/Essex', 'cv', 'Essex 1944'),
    (61, 'japan/fuso', 'bb', 'Fuso 1943'),
    (51, 'japan/kaga', 'cv', 'Kaga 1942'),
    # light carrier: 4 hoses, length-scaled as Bogue (5 x 205 / 246 = 4.2)
    (57, 'japan/zuiho', 'cv', 'Zuiho 1944 (light carrier)', 4),
    (291, 'japan/hakuryu', 'cv', 'Hakuryu 1942'),
    (276, 'japan/kagero', 'dd', 'Kagero 1944'),
    (308, 'us/gearing', 'dd', 'Gearing 1945'),
    (15, 'us/iowa', 'bb', 'Iowa 1944'),
    (940, 'us/Iowa45', 'bb', 'Iowa 1945'),
    (7, 'us/uss_south_dakota', 'bb', 'South Dakota 1945'),
    (254, 'japan/nagato', 'bb', 'Nagato 1944'),
    (257, 'japan/Zuikaku', 'cv', 'Zuikaku 1942 (Shokaku class)'),
]
# hand overrides: (class id, station index) -> (x, z) in the model: the plug goes on the open flat main-deck cell nearest it (within 3 m),
# the height and the facing (inboard) are found again; (x None, z): no plug there. An index past the class's KIND count adds a plug.
OVERRIDES = {
    # Bogue: three plugs found on gun tubs / sponsons outboard of the flight deck (40 mm tub at z -25 starboard, sponsons at z -16 and +45
    # port): back on the flight deck's edge abreast of them
    (24, 4): (10.5, -25.0), (24, 5): (-10.5, -16.5), (24, 11): (-10.5, 45.5),
    # Hakuryu: the plugs abreast of the island sit on the gallery deck (y 7.5), 3 m under the flight deck, so the flight deck's edge stops
    # every hose; three plugs on the flight deck itself (port edge abreast of the island, starboard edge ahead of it)
    (291, 16): (-14.5, 12.0), (291, 17): (-14.5, 20.0), (291, 18): (10.5, 3.0),
}
SKIP = re.compile(r'LOD4|roncs|nolod|wire|rigg|antenn|flag|zaszlo|^vls_', re.I)


def tris_of(m, item):
    out = []
    for r in item['res']:
        c = m.resources[r]
        if c.name.lower() != 'mesh': continue
        st, idx, subs, lods, _ = mmodio.mesh_parts(c)
        js = range(lods[0][2], lods[0][3] + 1) if lods else range(len(subs))
        for j in js:
            s = subs[j]
            if s['tc'] == 0: continue
            _, at, _, _ = mmodio.decode_stream(*st[s['stream']])
            P = at['p'][:, :3]; T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(np.int64)
            out.append(P[T])
    if not out: return np.zeros((0, 3, 3))
    V = np.concatenate(out)
    return (np.c_[V.reshape(-1, 3), np.ones(len(V) * 3)] @ item['w'])[:, :3].reshape(-1, 3, 3)


def height_map(V, lo, hi, cap=None):
    """max y per (z, x) cell of the triangles V: every triangle sampled at <= CELL / 2; cap (per row): samples above it left out"""
    nz, nx = int(np.ceil((hi[1] - lo[1]) / CELL)) + 1, int(np.ceil((hi[0] - lo[0]) / CELL)) + 1
    H = np.full(nz * nx, -np.inf)
    e = np.maximum(np.linalg.norm(V[:, 1] - V[:, 0], axis=1), np.maximum(np.linalg.norm(V[:, 2] - V[:, 1], axis=1), np.linalg.norm(V[:, 0] - V[:, 2], axis=1)))
    n = np.clip(np.ceil(e / (CELL / 2)).astype(int), 1, 400)
    for k in np.unique(n):
        T = V[n == k]
        i, j = np.meshgrid(np.arange(k + 1), np.arange(k + 1)); keep = i + j <= k
        a, b = (i[keep] / k), (j[keep] / k)
        P = T[:, 0, None] * (1 - a - b)[None, :, None] + T[:, 1, None] * a[None, :, None] + T[:, 2, None] * b[None, :, None]
        P = P.reshape(-1, 3)
        cx = np.round((P[:, 0] - lo[0]) / CELL).astype(int); cz = np.round((P[:, 2] - lo[1]) / CELL).astype(int)
        ok = (cx >= 0) & (cx < nx) & (cz >= 0) & (cz < nz)
        if cap is not None: ok &= P[:, 1] <= cap[np.clip(cz, 0, nz - 1)]
        np.maximum.at(H, cz[ok] * nx + cx[ok], P[ok, 1])
    return H.reshape(nz, nx)


def opened(m):
    """binary opening of the mask m by 3 x 3 cells (erosion, then dilation)"""
    def grow(x, keep):
        p = np.pad(x, 1, constant_values=False)
        out = p[1:-1, 1:-1].copy()
        for dr in (-1, 0, 1):
            for dc in (-1, 0, 1):
                v = p[1 + dr:p.shape[0] - 1 + dr, 1 + dc:p.shape[1] - 1 + dc]
                out = (out & v) if keep else (out | v)
        return out
    return grow(grow(m, True), False)


def hose_line(s, f, run, seg=SEG_M, most=17):
    """the hose as the game lays it (fire_team.h hoseLine, the same numbers): from the plug (deck + 6 cm) along the deck towards the fire for
    `run` m (at least one strip) with a slack bow to one side, the last 1.2 m up to the nozzle 1 m above the plug's deck; as few chords as
    keep each within one strip. Returns the points (plug first), the nozzle."""
    s = np.asarray(s, float); f = np.asarray(f, float)
    d = np.array([f[0] - s[0], f[2] - s[2]]); dist = float(np.hypot(*d))
    u = d / dist if dist > 1e-3 else np.array([0.0, 1.0])
    run = max(min(run, dist), min(seg, max(dist, 0.5)))
    side = np.array([-u[1], u[0]]); bow = min(0.6, 0.06 * run)
    rise0 = max(run - 1.2, 0.0); rise = run - rise0
    k = max(1, int(np.ceil(run / seg)))
    while True:
        k = min(k, most - 1)
        pts = []
        for i in range(k + 1):
            t = i / k; along = run * t
            lift = 0.06 + 0.94 * (min(1.0, max(0.0, (along - rise0) / rise)) if rise > 1e-4 else 1.0)
            off = bow * np.sin(np.pi * t)
            pts.append([s[0] + u[0] * along + side[0] * off, s[1] + lift, s[2] + u[1] * along + side[1] * off])
        pts = np.array(pts)
        if np.linalg.norm(np.diff(pts, axis=0), axis=1).max() <= seg + 1e-6 or k == most - 1: break
        k += 1
    return pts, pts[-1]


def top_at(s, x, z, key='H'):
    c = int(round((x - s['lo'][0]) / CELL)); r = int(round((z - s['lo'][1]) / CELL))
    if r < 0 or c < 0 or r >= s[key].shape[0] or c >= s[key].shape[1]: return -np.inf
    return s[key][r, c]


def candidates(s, f):
    """the plugs a fire can be fought from, best first: (station, run). The hose runs straight from the plug to standoff short of the fire
    and stops 0.6 m before anything on the deck taller than 0.5 m above the plug (a deckhouse, a mount); the nozzle must then be within
    SPRAY_M of the fire (a 1.5 in fog / straight-stream nozzle throws 10-15 m). Score: nozzle-fire distance + 0.2 x the hose run."""
    out = []
    for k, q in enumerate(s['stations']):
        dist = float(np.hypot(f[0] - q[0], f[2] - q[2]))
        if dist > REACH_M: continue
        want = max(dist - STANDOFF_M, min(SEG_M, dist))
        u = np.array([f[0] - q[0], f[2] - q[2]]) / max(dist, 1e-3)
        clear = want
        for a in np.arange(1.0, want + 0.01, 0.25):
            if top_at(s, q[0] + u[0] * a, q[2] + u[1] * a, 'O') > q[1] + 0.5: clear = max(a - 0.6, min(SEG_M, want)); break
        _, nz = hose_line(q, f, clear)
        reach = float(np.linalg.norm(nz - f))
        if reach > SPRAY_M: continue
        out.append((reach + 0.2 * clear, k, clear, reach))
    out.sort()
    return [(k, clear, reach) for _, k, clear, reach in out[:3]]


def survey(cid, path, kind, game):
    fn = os.path.join(game, 'models', 'ships', path + '.MMOD')
    if not os.path.isfile(fn): fn = os.path.join(game, 'models', 'ships', path + '.mmod')
    m = mmodio.Model(fn)
    V = np.concatenate([tris_of(m, d) for d in m.items if not SKIP.search(d['name'])] or [np.zeros((0, 3, 3))])
    P = V.reshape(-1, 3)
    lo = np.array([P[:, 0].min() - 1, P[:, 2].min() - 1]); hi = np.array([P[:, 0].max() + 1, P[:, 2].max() + 1])
    H = height_map(V, lo, hi)
    xs = lo[0] + CELL * np.arange(H.shape[1]); zs = lo[1] + CELL * np.arange(H.shape[0])
    have = np.isfinite(H)
    # the hull's breadth per row: cells with a surface above the waterline-ish (y > 0)
    wet = have & (H > 0.5)
    half = np.full(len(zs), np.nan); deck = np.full(len(zs), np.nan)
    for r in range(len(zs)):
        c = np.where(wet[r])[0]
        if len(c) < 8: continue
        h = min(abs(xs[c[0]]), abs(xs[c[-1]])); half[r] = h
        inner = wet[r] & (np.abs(xs) < h - 0.5)
        if inner.any(): deck[r] = np.percentile(H[r][inner], 10)
    rows = np.where(np.isfinite(deck))[0]
    zmin, zmax = zs[rows[0]], zs[rows[-1]]; L = zmax - zmin
    beam = np.nanmax(half)
    # what stands on the deck (walls, mounts, deckhouses): the samples no higher than LOW_M above the main deck of their row - rigging,
    # aerials and wires overhead are not in the hose's way (models that merge their wires into the superstructure mesh: IJN ships). A solid
    # block above that (an island, a deckhouse whose walls start higher, a platform) is: the cells above LOW_M that stay after an opening by
    # 3 x 3 cells (0.75 m: a wire's line of cells goes, a body stays) keep their full height.
    cap = np.where(np.isfinite(deck), deck + LOW_M, np.inf)
    O = height_map(V, lo, hi, cap)
    high = np.isfinite(H) & (H > cap[:, None])
    O = np.where(opened(high), H, O)

    def cell_ok(r, c):
        if r < 2 or c < 2 or r >= H.shape[0] - 2 or c >= H.shape[1] - 2 or not np.isfinite(deck[r]): return False
        b = O[r - 2:r + 3, c - 2:c + 3]                                   # O: a wire overhead does not make a cell uneven or covered
        if not np.isfinite(b).all(): return False
        return b.max() - b.min() <= 0.12 and O[r, c] <= deck[r] + 0.35

    def near(x, z, reach=3.0):
        "the open flat main-deck cell nearest (x, z) within reach (an OVERRIDES plug)"
        r0, c0 = int(round((z - lo[1]) / CELL)), int(round((x - lo[0]) / CELL)); k = int(reach / CELL)
        for dr, dc in sorted(((a, b) for a in range(-k, k + 1) for b in range(-k, k + 1) if a * a + b * b <= k * k), key=lambda d: d[0] ** 2 + d[1] ** 2):
            r, c = r0 + dr, c0 + dc
            if 0 <= r < H.shape[0] and 0 <= c < H.shape[1] and cell_ok(r, c): return np.array([xs[c], O[r, c], zs[r]])
        return None

    def find(z, side, reach):
        r0 = int(round((z - lo[1]) / CELL))
        for dr in sorted(range(-int(reach / CELL), int(reach / CELL) + 1), key=abs):
            r = r0 + dr
            if r < 0 or r >= len(zs) or not np.isfinite(half[r]): continue
            for inset in np.arange(1.0, 2.51, 0.25):
                x = side * (half[r] - inset); c = int(round((x - lo[0]) / CELL))
                if cell_ok(r, c): return np.array([xs[c], O[r, c], zs[r]])
        return None

    n, hoses = KIND[kind]
    stations = []
    most = max([n] + [k + 1 for (c, k) in OVERRIDES if c == cid])
    for k in range(most):                                                       # k >= n: a plug of OVERRIDES only
        if (cid, k) in OVERRIDES:
            x, z = OVERRIDES[(cid, k)]
            if x is None: continue
            p = near(x, z)
            if p is None: print('stations: VehicleClass[%d] OVERRIDES station %d (%s, %.1f): no open flat deck within 3 m' % (cid, k, x, z)); continue
        elif k < n:
            z = zmin + L * (0.07 + 0.86 * k / (n - 1)); side = 1.0 if k % 2 == 0 else -1.0
            p = find(z, side, 0.06 * L)
            if p is None: p = find(z, -side, 0.06 * L)
            if p is None: continue
        else: continue
        if any(np.hypot(p[0] - q[0], p[2] - q[2]) < 4.0 for q in stations): continue
        stations.append(p)
    aux = m.aux()
    fires = [a['pts'][0] for a in aux if a['kind'] == 'fire'] + [a['pts'][0] for a in aux if a['kind'] == 'explosion']
    fires = [f for f in fires if zmin - 1 <= f[2] <= zmax + 1 and abs(f[0]) <= beam + 1]
    s0 = dict(H=H, lo=lo)
    def lift(f):                                                               # a point in the air comes down to 0.5 m above the top under it
        top = top_at(s0, f[0], f[2])
        return f if not np.isfinite(top) else np.array([f[0], min(f[1], top + 0.5), f[2]])
    fires = [lift(f) for f in fires]
    idle = [a['pts'][0] for a in aux if a['kind'] == 'idle']
    return dict(id=cid, path=path, kind=kind, hoses=hoses, stations=np.array(stations), fires=np.array(fires), idle=np.array(idle),
                H=H, O=O, lo=lo, xs=xs, zs=zs, half=half, deck=deck, zmin=zmin, zmax=zmax, beam=beam, find=find, L=L)


def reach_of(s):
    "per fire: the nozzle-fire distance of its best plug (1e9: none within REACH_M / SPRAY_M)"
    return [c[0][2] if c else 1e9 for c in s['cands']]


def aloft(s, f):
    "a fire point more than ALOFT_M above the main deck under it (a tower, a bridge top): no hose from the weather deck gets there"
    r = int(round((f[2] - s['lo'][1]) / CELL))
    return 0 <= r < len(s['deck']) and np.isfinite(s['deck'][r]) and f[1] > s['deck'][r] + ALOFT_M


def missed(s):
    "(fire points no plug reaches, of them aloft)"
    r = reach_of(s)
    miss = [j for j, x in enumerate(r) if x > SPRAY_M]
    return len(miss), sum(aloft(s, s['fires'][j]) for j in miss)


def header(classes):
    L = ['// fire_team_classes.h - written by tools/mod/fire_team/stations.py from the ship models: do not edit, change OVERRIDES there and write',
         '// it again (python -B tools/mod/fire_team/stations.py write). Model frame of the class (x across, starboard +, y up, z ahead), metres.',
         '// stations: hose plugs on the main deck 1.0-2.5 m in from the side, flat and open, spread along the hull port / starboard in turn;',
         '// fires: the model\'s aux "fire" point first, then its "explosion" points (no higher than 0.5 m above the top under them; one deep',
         '// inside that no plug reaches is fought on the main deck above it), each with',
         '// up to 3 plugs best first (-1 none) and the hose run from each (straight, stopped 0.6 m before a deckhouse / mount in the way);',
         '// idle: the class\'s own deck posts (frame check).',
         '#pragma once', '#include "fire_team.h"', '', 'namespace fire_team {']
    for s in classes:
        t = s['id']
        L.append('// VehicleClass[%d] %s (%s), %s: %d stations, %d hoses; worst nozzle %.1f m from its fire' % (
            t, s['name'], s['path'], s['kind'], len(s['stations']), s['hoses'], max([x for x in reach_of(s) if x < 1e8] or [0])))
        L.append('inline constexpr Station kStations%d[] = {%s};' % (t, ', '.join(
            '{%.2ff, %.2ff, %.2ff, %.2ff}' % (p[0], p[1], p[2], -1.0 if p[0] > 0 else 1.0) for p in s['stations'])))
        def spot(f, c):
            c = (c + [(-1, 0.0, 0.0)] * 3)[:3]
            return '{{%.2ff, %.2ff, %.2ff}, {%d, %d, %d}, {%.2ff, %.2ff, %.2ff}}' % (f[0], f[1], f[2], c[0][0], c[1][0], c[2][0], c[0][1], c[1][1], c[2][1])
        L.append('inline constexpr FireSpot kFires%d[] = {%s};' % (t, ', '.join(spot(f, c) for f, c in zip(s['fires'], s['cands']))))
        L.append('inline constexpr P3 kIdle%d[] = {%s};' % (t, ', '.join('{%.2ff, %.2ff, %.2ff}' % tuple(f) for f in s['idle']) or '{0.0f, 0.0f, 0.0f}'))   # none: one dummy, idleCount 0
    L.append('inline constexpr ClassTable kClasses[] = {')
    for s in classes:
        t = s['id']
        L.append('    {%d, "%s", Hull::k%s, %d, kStations%d, %d, kFires%d, %d, kIdle%d, %d, %.2ff, %.2ff, %.2ff},' % (
            t, s['path'], s['kind'].upper(), s['hoses'], t, len(s['stations']), t, len(s['fires']), t, len(s['idle']),
            s['beam'], s['zmin'], s['zmax']))
    L += ['};', 'inline constexpr int kClassCount = static_cast<int>(sizeof(kClasses) / sizeof(kClasses[0]));',
          '// the row of a class (VehicleClass id), none for a class not in the table',
          'inline const ClassTable* classOf(int id) { return tuning().classOnly ? classIn(kClasses, kClassCount, id) : &kClasses[0]; }',
          '}  // namespace fire_team', '']
    return '\n'.join(L)


def preview(s, d):
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    H = s['H'].copy(); H[~np.isfinite(H)] = np.nan
    ext = [s['lo'][0], s['xs'][-1], s['lo'][1], s['zs'][-1]]
    fig, ax = plt.subplots(2, 1, figsize=(16, 7.5), gridspec_kw={'height_ratios': [1, 1]})
    ax[0].imshow(H.T, origin='lower', extent=[ext[2], ext[3], ext[0], ext[1]], cmap='Greys_r', aspect='equal')
    ax[1].set_aspect('equal')
    # side: the top profile along the centre line and the side edge
    for r in range(0, len(s['zs']), 2):
        col = s['H'][r]; ok = np.isfinite(col)
        if ok.any(): ax[1].plot([s['zs'][r]] * 2, [s['deck'][r] if np.isfinite(s['deck'][r]) else 0, col[ok].max()], color='0.75', lw=0.6)
    ax[1].plot(s['zs'], s['deck'], color='0.3', lw=1, label='main deck')
    for i, p in enumerate(s['stations']):
        for a, (u, v) in ((ax[0], (p[2], p[0])), (ax[1], (p[2], p[1]))):
            a.plot(u, v, 'o', color='#1f6fd1', ms=7); a.annotate('S%d' % i, (u, v), textcoords='offset points', xytext=(4, 4), color='#1f6fd1', fontsize=8)
    for j, f in enumerate(s['fires']):
        for a, (u, v) in ((ax[0], (f[2], f[0])), (ax[1], (f[2], f[1]))):
            a.plot(u, v, '*', color='#d1341f', ms=11)
        if s['cands'][j]:
            k, run, _ = s['cands'][j][0]
            pts, nz = hose_line(s['stations'][k], f, run)
            ax[0].plot(pts[:, 2], pts[:, 0], color='#c98a1b', lw=1.6); ax[1].plot(pts[:, 2], pts[:, 1], color='#c98a1b', lw=1.6)
            for a, (u, v, w2) in ((ax[0], (nz[2], nz[0], f[0])), (ax[1], (nz[2], nz[1], f[1]))):
                a.annotate('', xy=(f[2], w2), xytext=(u, v), arrowprops=dict(arrowstyle='->', color='#5ab4e5', lw=1.4))
    ax[0].set_title('VehicleClass[%d] %s: top (z ahead ->, x starboard up). Blue = hose plugs, red = fire points, orange = hose, light blue = spray' % (s['id'], s['name']), fontsize=9)
    ax[1].set_title('side (y up)', fontsize=9)
    for a in ax: a.grid(alpha=0.2)
    os.makedirs(d, exist_ok=True)
    p = os.path.join(d, 'fire_team_%d_%s.png' % (s['id'], os.path.basename(s['path'])))
    fig.tight_layout(); fig.savefig(p, dpi=110); plt.close(fig)
    return p


def build(game):
    out = []
    for row in CLASSES:
        cid, path, kind, name = row[:4]
        s = survey(cid, path, kind, game); s['name'] = name; out.append(s)
        if len(row) > 4: s['hoses'] = row[4]                                    # the class's own hoses at once (CLASSES 5th field)
        s['cands'] = [candidates(s, f) for f in s['fires']]
        for j, f in enumerate(s['fires']):                                      # deep inside (an engine room) and no plug reaches it: the team
            r = int(round((f[2] - s['lo'][1]) / CELL))                          # cools the main deck over it (boundary cooling)
            if s['cands'][j] or not (0 <= r < len(s['deck'])) or not np.isfinite(s['deck'][r]) or f[1] >= s['deck'][r] - 1.0: continue
            g = np.array([f[0], s['deck'][r] + 0.3, f[2]]); c = candidates(s, g)
            if c: s['fires'][j] = g; s['cands'][j] = c
        extra = 0
        for j, f in enumerate(s['fires']):                                      # a fire no plug reaches: one more plug abreast of it (at most 4)
            if s['cands'][j] or extra >= 4: continue
            for side in ((1.0, -1.0) if f[0] >= 0 else (-1.0, 1.0)):
                p = s['find'](f[2], side, 0.08 * s['L'])
                if p is None or any(np.hypot(p[0] - q[0], p[2] - q[2]) < 3.0 for q in s['stations']): continue
                s['stations'] = np.vstack([s['stations'], p]); s['cands'] = [candidates(s, g) for g in s['fires']]; extra += 1
                if s['cands'][j]: break
        r = reach_of(s); miss, up = missed(s)
        print('stations: VehicleClass[%d] %-34s %-3s %2d stations (%d added for fires), %d hoses, beam %.1f, z %.1f..%.1f, %d fires: worst nozzle %s m from its fire, %d not reached (%d aloft)' % (
            cid, name, kind, len(s['stations']), extra, s['hoses'], 2 * s['beam'], s['zmin'], s['zmax'], len(s['fires']),
            '%.1f' % max([x for x in r if x < 1e8] or [0]), miss, up))
    return out


def main():
    a = sys.argv[1:]
    game = a[a.index('--game') + 1] if '--game' in a else GAME
    png = a[a.index('--png') + 1] if '--png' in a else None
    if not a or a[0] not in ('write', 'check'): sys.exit(__doc__)
    classes = build(game)
    # a destroyer must reach every fire point on or near its decks, a bigger ship may leave one (deep inside); a fire point aloft (a bridge
    # roof, a battleship's tower) may go unreached on any ship: no hose from the weather deck gets there, the game's own fire goes on
    bad = any(missed(s)[0] - missed(s)[1] > (0 if s['kind'] == 'dd' else 1) or len(s['stations']) < 2 for s in classes)
    text = header(classes)
    if a[0] == 'write':
        open(OUT, 'w', newline='\n').write(text); print('stations: wrote', OUT)
        if png:
            for s in classes: print('stations: preview', preview(s, png))
    else:
        same = os.path.isfile(OUT) and open(OUT, encoding='utf-8').read() == text
        print('stations: header %s' % ('matches the models' if same else 'DIFFERS from the models (write again)')); bad |= not same
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
