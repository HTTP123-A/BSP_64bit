"""Where the men of every warship class stand and walk, chosen from the ship's own model ([crew], own/ships/crew_places.h).

  python -B tools/mod/crew/places.py write [-j N]          write src/x64/clean/own/ships/crew_places_classes.h
  python -B tools/mod/crew/places.py check [-j N]          the header is what the models give now (exit 1 if not)
  python -B tools/mod/crew/places.py verify [--plant] [-j N]   the header against the models by rays through the real triangles (not how it was chosen)
  python -B tools/mod/crew/places.py png DIR [ids..]       top view of classes from the header as it is (stock models: private, never into the repo)
Models, class tables and cache: as tools/mod/fire_team/stations.py (BSP_FT_ROOTS, BSP_FT_CACHE). N processes (default 1), about 1 GB each at most.

How the places are chosen: the surface of the whole ship (LOD0, without wrecks and rigging) as points about 0.1 m apart.
  man      stands at (x, y, z) when there is deck within TOL_M all over a disc 0.23 m wide, nothing higher under his feet, and no point of the ship in
           his body: a cylinder BODY_R wide from STEP_M to MAN_H above the deck (so there is no roof on his head either).
  mounts   guns with men in the open (MANNED, no big turret, no missile launcher: its Function is a gun's, but nobody stands at a rail or on a hatch). Ring: the deck height and radius with the most free directions of 16, the smallest such radius; outside
           what the mount itself sweeps below a man's head (its barrels left out: the crew stands behind them), outside the sweep of every other
           mount, and on this mount's side of the line between two manned mounts (their men stay kApart from each other).
  posts    the model's "idle" points: right as they are, else the nearest right place within MOVE_M, else left out.
  walks    on the open deck (nothing over it), WALK_CLEAR from walls, rails and edges, outside every gun sweep (barrels too where there is room), 0.8 m
           from the crew rings and posts; from wall to wall (WALL_H high, closed, of something
           WALL_AREA big, not a turret's trunk), WALK_MIN long (WALK_SHORT where a class has hardly any), never in a carrier's landing strip.
verify: reads the header back. Feet: rays down on the triangles. Body: segments across it at four heights and one up the middle. Sweep: the
vertices of the gun models. Walk: the same man every 0.25 m, and the segment between two steps at three heights. Ends: rays all round to a wall.
"""
import os
import re
import sys
import numpy as np
from scipy import ndimage, sparse
from scipy.sparse import csgraph

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path[:0] = [os.path.join(REPO, 'tools', 'mod', 'fire_team'), os.path.join(REPO, 'tools', 'mod', 'validate'), os.path.join(REPO, 'tools', 'airgroup')]
import lua_tables  # noqa: E402
import mmodio  # noqa: E402
import stations as S  # noqa: E402

OUT = os.environ.get('CREW_OUT') or os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ships', 'crew_places_classes.h')      # CREW_OUT: a try beside the tree
DIRS = 16
ANG = np.arange(DIRS) * 2 * np.pi / DIRS
DX, DZ = np.sin(ANG), np.cos(ANG)
MANNED = ('AAMACHINEGUN', 'LIGHTARTILLERYFLAK', 'LIGHTARTILLERY', 'MEDIUMARTILLERY', 'FLAK')
TURRET_M = 4.5                                                                  # a mount that sweeps more is a closed turret, whatever its Function: 46 cm with flak shells is LIGHTARTILLERYFLAK
BODY_R, STEP_M, MAN_H, TOL_M = 0.3, 0.28, 1.75, 0.12
RING_MIN, RING_MAX, RING_STEP = 0.9, 5.0, 0.2
MOVE_M, APART_M = 4.0, 0.7
WALKS = {'dd': 2, 'c': 3, 'bb': 4, 'cv': 4}
WALK_MIN, WALK_SHORT, WALK_MAX, WALK_CLEAR, WALK_NARROW, WALL_H, WALL_AREA, RING_CLEAR = 12.0, 7.0, 60.0, 0.4, 0.3, 1.9, 4.0, 0.8
C = S.CELL
W, WALL_M = 0.125, 0.6                                                           # the grid of the walks; how near a wall is
G = 0.1                                                                         # the fine grid round a mount or post


# ---- the classes
def navy_of(c, model):
    """Japanese uniform or not. The game's own deck men (Idle / Traffic templates JP.. / US..) follow the folder of the model on every class but the
    German and Soviet ones that sail for Japan in the campaign; a ship of another navy is not Japanese, whoever sails her."""
    return model.split('/')[0].lower() == 'japan'


def own_navy(c):
    "the uniforms the class table itself gives: a set of JP / US"
    return {m[1] for q in ('Idle', 'Traffic') for r in (c.get(q) or {}).values() if isinstance(r, dict) for x in (r.get('templates') or {}) for m in [re.match(r'(US|JP)', str(x))] if m}


def classes(memo=[]):
    "[dict(id, name, model, kind, slots {slot: [gun meshes]}, manned {slot}, japan, own)] of every warship in the class table"
    if memo: return memo
    text = open(S.root_file('tables', 'autoload/vehicleclasses.lua'), encoding='latin-1').read()
    dev = lua_tables.read_tables(open(S.root_file('tables', 'classtables/arcade/deviceclasses.lua'), encoding='latin-1').read(), 'ArcadeTable')
    mesh = lambda v, d: (re.search(r'%s/([^"]+?\.mmod)' % d, str(v), re.I) or [None, None])[1]
    shots = lua_tables.read_tables(open(S.root_file('tables', 'classtables/arcade/bulletclasses.lua'), encoding='latin-1').read(), 'ArcadeTable')
    missiles = {i for i, b in shots.items() if str(b.get('Type')) == 'DummyKamikazePlane'}                              # a shot that is a flying vehicle of its own
    launches = lambda d: any(isinstance(b, dict) and b.get('Bullet') in missiles for b in (d.get('Bullet') or {}).values())
    guns = {i: (mesh(d.get('Mesh'), 'models'), None if launches(d) else str(d.get('Function'))) for i, d in dev.items()}  # a missile launcher is no gun with men, whatever its Function
    for i, c in sorted(lua_tables.read_tables(text, 'VehicleClass').items()):
        kind, model = S.KINDS.get(str(c.get('Type'))), mesh(c.get('Mesh'), 'models/ships')
        if not kind or not model: continue
        slots, manned = {}, set()
        for s, p in (c.get('Platforms') or {}).items():
            if not isinstance(s, int) or not isinstance(p, dict): continue
            for g in (p.get('Gun') or {}).values():
                g = guns.get(int((re.search(r'\d+', str(g)) or [-1])[0]))
                if not g or not g[0]: continue
                slots.setdefault(s, []).append(g[0])
                if g[1] in MANNED: manned.add(s)
        memo.append(dict(id=i, name=re.sub(r'[^\x20-\x7e]', '?', str(c.get('Name'))), model=model[:-5], kind=kind, slots=slots, manned=manned,
                         japan=navy_of(c, model), own=own_navy(c)))
    return memo


# ---- the ship as points
def triangles(model):
    m = mmodio.Model(S.root_file('models', 'ships/' + model + '.mmod'))
    V = np.concatenate([S.tris_of(m, d) for d in m.items if not S.SKIP.search(d['name'])] or [np.zeros((0, 3, 3))]).astype(np.float32)
    return V[V[:, :, 1].max(1) > 0.8]


def points_of(V, most=0.17):
    "points on the triangles, no hole wider than about 0.1 m: (x, y, z), lies flat"
    out, flat = [], []
    n = np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]); l = np.linalg.norm(n, axis=1); up = np.abs(n[:, 1]) > 0.6 * np.maximum(l, 1e-12)
    for _ in range(40):
        e = np.stack([((V[:, (k + 1) % 3] - V[:, k]) ** 2).sum(1) for k in range(3)], 1); k = e.argmax(1); big = e[np.arange(len(V)), k] > most * most
        s = ~big
        if s.any(): out.append(V[s].mean(1)); flat.append(up[s])
        if not big.any(): break
        V, k, up = V[big], k[big], up[big]; i = np.arange(len(V))
        a, b, c = V[i, k], V[i, (k + 1) % 3], V[i, (k + 2) % 3]; mid = (a + b) / 2
        V = np.concatenate([np.stack([a, mid, c], 1), np.stack([mid, b, c], 1)]); up = np.concatenate([up, up])
        q = V[:, :, 1].max(1) > 0.8; V, up = V[q], up[q]
    P, F = np.concatenate(out), np.concatenate(flat); q = np.floor((P - P.min(0)) / (0.08, 0.04, 0.08)).astype(np.int64)             # one of a kind in 8 x 4 x 8 cm
    k = np.unique((q[:, 0] << 42) | (q[:, 1] << 22) | (q[:, 2] << 2) | F, return_index=True)[1]
    return P[k], F[k]


class Cloud:
    "the points in bins of 1 m"
    def __init__(s, V):
        P, F = points_of(V)
        s.x0, s.z0 = np.floor(P[:, 0].min()) - 1, np.floor(P[:, 2].min()) - 1; s.nx = int(P[:, 0].max() - s.x0) + 3; s.nz = int(P[:, 2].max() - s.z0) + 3
        b = (P[:, 2] - s.z0).astype(int) * s.nx + (P[:, 0] - s.x0).astype(int); o = np.argsort(b, kind='stable')
        s.P, s.F = P[o], F[o]; s.at = np.searchsorted(b[o], np.arange(s.nx * s.nz + 1))

        n = np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]); V = V[np.abs(n[:, 1]) > 0.6 * np.maximum(np.linalg.norm(n, axis=1), 1e-12)].astype(float)      # the plates
        s.V, s.lo, s.hi = V, V.min(1), V.max(1)

    def soles(s, x, y, z):
        "every one of the SOLES on a plate within TOL_M of y (seen from above: inside the triangle)"
        q = (s.lo[:, 0] < x + 0.2) & (s.hi[:, 0] > x - 0.2) & (s.lo[:, 2] < z + 0.2) & (s.hi[:, 2] > z - 0.2) & (s.lo[:, 1] < y + TOL_M) & (s.hi[:, 1] > y - TOL_M); V = s.V[q]
        if not len(V): return False
        a, b, c = V[:, 0], V[:, 1], V[:, 2]; px, pz = x + SOLES[:, None, 0], z + SOLES[:, None, 1]
        d = (b[:, 0] - a[:, 0]) * (c[:, 2] - a[:, 2]) - (c[:, 0] - a[:, 0]) * (b[:, 2] - a[:, 2]); d = np.where(np.abs(d) < 1e-9, np.nan, d)
        u = ((px - a[:, 0]) * (c[:, 2] - a[:, 2]) - (c[:, 0] - a[:, 0]) * (pz - a[:, 2])) / d; v = ((b[:, 0] - a[:, 0]) * (pz - a[:, 2]) - (px - a[:, 0]) * (b[:, 2] - a[:, 2])) / d
        h = a[:, 1] + u * (b[:, 1] - a[:, 1]) + v * (c[:, 1] - a[:, 1])
        with np.errstate(invalid='ignore'): return bool(((u >= -1e-6) & (v >= -1e-6) & (u + v <= 1 + 1e-6) & (np.abs(h - y) <= TOL_M)).any(1).all())

    def near(s, x, z, r):
        "the points in the square of half side r round (x, z)"
        c0, c1 = (int(np.clip(v - s.x0, 0, s.nx - 1)) for v in (x - r, x + r)); r0, r1 = (int(np.clip(v - s.z0, 0, s.nz - 1)) for v in (z - r, z + r))
        q = [slice(s.at[k * s.nx + c0], s.at[k * s.nx + c1 + 1]) for k in range(r0, r1 + 1)]
        P = np.concatenate([s.P[i] for i in q]); F = np.concatenate([s.F[i] for i in q]); k = (np.abs(P[:, 0] - x) <= r) & (np.abs(P[:, 2] - z) <= r)
        return P[k], F[k]


def disc(r):
    k = int(np.ceil(r / G)); a, b = np.mgrid[-k:k + 1, -k:k + 1]; q = np.hypot(a, b) * G <= r + 1e-6
    return np.c_[a[q], b[q]]


def spread(M, D):
    out = np.zeros_like(M); k = int(np.abs(D).max()); p = np.pad(M, k)
    for a, b in D: out |= p[k + a:k + a + M.shape[0], k + b:k + b + M.shape[1]]
    return out


BODY, FOOT, SOLE = disc(BODY_R), disc(0.2), disc(0.23)


def free_grid(P, F, x, z, half, deck):
    "grid of G cells round (x, z) (odd side, [dz, dx]): can a man stand there on a deck at height `deck`"
    n = int(round(half / G)); N = 2 * n + 1
    c, r = np.round((P[:, 0] - x) / G).astype(int) + n, np.round((P[:, 2] - z) / G).astype(int) + n
    ok = (c >= 0) & (r >= 0) & (c < N) & (r < N); h = P[:, 1] - deck
    body = np.zeros((N, N), bool); q = ok & (h > STEP_M) & (h < MAN_H); body[r[q], c[q]] = True
    plate = np.zeros((N, N), bool); q = ok & (h > TOL_M) & (h <= STEP_M); plate[r[q], c[q]] = True                 # something on the deck under his feet
    floor = np.zeros((N, N), bool); q = ok & F & (np.abs(h) <= TOL_M); floor[r[q], c[q]] = True
    hole = ~ndimage.binary_closing(np.pad(floor, 2), np.ones((3, 3)))[2:-2, 2:-2]                                  # closed: the gaps between points
    return ~spread(hole, SOLE) & ~spread(plate, FOOT) & ~spread(body, BODY)


def heights(P, F, lo, hi, least, apart=0.06):
    "the heights of flat surface between lo and hi, the biggest first (a floor may be two plates 0.14 m apart: both)"
    y = P[F & (P[:, 1] >= lo) & (P[:, 1] <= hi), 1]; out = []
    if not len(y): return out
    h, e = np.histogram(y, bins=np.arange(lo - 0.05, hi + 0.1, 0.05)); h = h + np.r_[h[1:], 0]
    for k in np.argsort(-h):
        if h[k] < least or len(out) >= 10: break
        v = float(np.median(y[(y >= e[k]) & (y <= e[k] + 0.1)]))
        if all(abs(v - w) >= apart for w in out): out.append(v)
    return out


# ---- the guns
def sweep(rels, slot_y, deck_y): return max([S.sweep_at(r, slot_y, deck_y) for r in rels] or [0.0])


def barrel_sweep(rel, memo={}):
    "as stations.sweep_of, the barrels too: what passes lower than k * 0.25 m above the base"
    if rel not in memo:
        fn = S.root_file('models', rel); r = np.zeros(17)
        if fn:
            m = mmodio.Model(fn)
            for d in m.items:
                if S.SKIP.search(d['name']): continue
                T = S.tris_of(m, d); T = T[T[:, :, 1].min(1) > -1.0]
                if not len(T): continue
                low, far = T[:, :, 1].min(1), np.hypot(T[:, :, 0], T[:, :, 2]).max(1)
                for k in range(17):
                    q = low < 0.25 * k
                    if q.any(): r[k] = max(r[k], float(far[q].max()))
        memo[rel] = r
    return memo[rel]


def gun_reach(s, x, z, y, barrels):
    "how deep (x, z) lies in the sweep of any mount for a man on a deck at y (> 0: inside)"
    out = np.full(np.shape(x), -9.0)
    for _, gx, gy, gz, rels in s['guns']:
        k = np.clip(np.ceil((np.asarray(y) + S.HEAD_M - gy) / 0.25), 0, 16).astype(int)
        r = np.max([(barrel_sweep(q) if barrels else S.sweep_of(q))[k] for q in rels], 0)
        out = np.maximum(out, np.where((gy <= y + S.HEAD_M + 0.5) & (gy >= y - 2.5) & (r > 0), r - np.hypot(x - gx, z - gz), -9.0))
    return out


# ---- a ship
def survey(c):
    slots = {n: max(r, key=lambda q: S.sweep_of(q)[16]) for n, r in c['slots'].items()}
    s = S.survey(c['id'], c['name'], c['model'], c['kind'], slots)
    if s is None: return None
    s['guns'] = [(n, float(p[0]), float(p[1]), float(p[2]), c['slots'][n]) for k, n, p in s['aux'] if k == 'slot' and n in c['slots']]
    big = lambda g: max(S.sweep_of(q)[16] for q in g[4]) > TURRET_M
    s['turrets'] = [g for g in s['guns'] if big(g)]; s['manned'] = [g for g in s['guns'] if g[0] in c['manned'] and not big(g)]
    return s


def mounts_of(s, cl):
    "[(x, y, z, r, deckY, free)], [slots without a place]"
    out, none = [], []; M = s['manned']
    for g in M:
        n, x, y, z, rels = g; P, F = cl.near(x, z, RING_MAX + 0.6); L, best = [], None; x, y, z = round(x, 2), round(y, 2), round(z, 2)
        for deck in heights(P, F, y - 1.7, y + 0.45, 60):
            grid = free_grid(P, F, x, z, RING_MAX + 0.1, deck); mid = grid.shape[0] // 2
            others = [(ox, oz, sweep(r, oy, deck), (o in M) and abs(oy - y) < 1.2) for o in s['guns'] if o is not g for _, ox, oy, oz, r in [o] if oy <= deck + S.HEAD_M + 0.5 and oy >= deck - 2.5]
            least = max(RING_MIN, sweep(rels, y, deck) + BODY_R + 0.05)
            for apart in (APART_M / 2, 0.0):
                for r in np.arange(np.ceil(least * 10) / 10, RING_MAX + 0.01, RING_STEP):
                    X, Z = r * DX, r * DZ
                    ok = grid[mid + np.round(Z / G).astype(int), mid + np.round(X / G).astype(int)].copy()
                    for ox, oz, w, too in others:
                        d = np.hypot(x + X - ox, z + Z - oz)
                        if w > 0: ok &= d >= w + BODY_R
                        D = np.hypot(ox - x, oz - z)
                        if too and D > 0.3: ok &= (d * d - r * r) / (2 * D) >= apart                          # his side of the line between the two
                    k = int(ok.sum())
                    if not k: continue
                    cost = 1.6 * (r - least) + 2.5 * max(0.0, abs(y - deck) - 0.5) - k + (0.0 if apart else 3.0)
                    L.append((cost, float(r), round(deck, 2), ok))
        for cost, r, deck, was in sorted(L, key=lambda q: q[0])[:12]:             # at the very places
            if best and cost >= best[0]: break
            ok = np.array([was[k] and man_at(cl, x + r * DX[k], deck, z + r * DZ[k]) for k in range(DIRS)]); lost = int(was.sum()) - int(ok.sum())
            if ok.any() and (best is None or cost + lost < best[0]): best = cost + lost, r, deck, ok
        if best is None: none.append(n); continue
        out.append((x, y, z, best[1], best[2], int(sum(1 << i for i in range(DIRS) if best[3][i]))))
    return out, none


def ring_places(M): return np.array([(m[0] + m[3] * DX[k], m[4], m[2] + m[3] * DZ[k]) for m in M for k in range(DIRS) if m[5] >> k & 1]).reshape(-1, 3)


def posts_of(s, cl, M):
    "[(x, y, z, to x, y, z, use, what)]"
    out, taken = [], []; R = ring_places(M)
    def clear(x, y, z):                                                          # of guns, crews and the other posts
        if gun_reach(s, np.array([x]), np.array([z]), np.array([y]), False)[0] > -BODY_R: return False
        for Q in (R, np.array(taken).reshape(-1, 3)):
            if len(Q) and ((np.hypot(Q[:, 0] - x, Q[:, 2] - z) < 0.6) & (np.abs(Q[:, 1] - y) < 1.5)).any(): return False
        return True
    for x, y, z in s['idle']:
        P, F = cl.near(x, z, MOVE_M + 0.6)
        at0 = heights(P[np.hypot(P[:, 0] - x, P[:, 2] - z) < 0.45], F[np.hypot(P[:, 0] - x, P[:, 2] - z) < 0.45], y - 0.15, y + 0.15, 4, 0.05) if len(P) else []
        if any(man_at(cl, x, d, z) for d in at0) and clear(x, y, z):
            out.append((x, y, z, x, y, z, True, 'right')); taken.append((x, y, z)); continue
        best = None
        for d in heights(P, F, y - 2.5, y + 2.5, 40) if len(P) else []:
            g = free_grid(P, F, x, z, MOVE_M, d); r, c = np.where(g); mid = g.shape[0] // 2; dz, dx = (r - mid) * G, (c - mid) * G
            cost = np.sqrt(dx ** 2 + dz ** 2 + (1.5 * (d - y)) ** 2)
            for i in np.argsort(cost)[:4000:7]:
                if cost[i] > MOVE_M or (best and cost[i] >= best[0]): break
                if clear(x + dx[i], d, z + dz[i]) and man_at(cl, x + dx[i], d, z + dz[i]): best = float(cost[i]), x + dx[i], d, z + dz[i]; break
        if best: out.append((x, y, z, *best[1:], True, 'moved')); taken.append(best[1:])
        else: out.append((x, y, z, x, y, z, False, 'dropped'))
    return out


def pieces(M):
    "the connected pieces of a mask: labels 1.. (0 none)"
    return ndimage.label(M)[0]


SOLES = np.array([(0.0, 0.0)] + [(r * np.sin(k), r * np.cos(k)) for r in (0.07, 0.14) for k in np.arange(8) * np.pi / 4])


def man_at(cl, x, y, z):
    "the same at the very place, and all of his soles on plates (no slit)"
    P, F = cl.near(x, z, 0.7)
    return len(P) > 0 and bool(free_grid(P, F, x, z, 0.6, y)[6, 6]) and cl.soles(x, y, z)


def wall_at(cl, x, y, z):
    "a wall beside him, closed from the belly to over the head (no lattice, no rail), three of 16 directions wide in a row"
    P, F = cl.near(x, z, 0.9); P = P[~F]; h, d = P[:, 1] - y, np.hypot(P[:, 0] - x, P[:, 2] - z); q = (h > 0.76) & (h < 1.84) & (d < 0.85)
    k = np.floor(np.arctan2(P[q, 0] - x, P[q, 2] - z) / (2 * np.pi) * DIRS).astype(int) % DIRS; n = np.zeros((DIRS, 6), bool); n[k, ((h[q] - 0.76) / 0.18).astype(int)] = True
    one = np.array([(k == i).sum() >= 12 and d[q][k == i].std() < 0.12 for i in range(DIRS)]); n = (n.sum(1) >= 5) & n[:, 0] & n[:, 5] & one        # one surface
    return bool((n & np.roll(n, 1) & np.roll(n, 2)).any())


def height_on(cl, x, z, y):
    P, F = cl.near(x, z, 0.25); q = F & (np.abs(P[:, 1] - y) < 0.3)
    return float(np.median(P[q, 1])) if q.any() else None


def stamp(M, xs, zs, Of, x, y, z, r, dy):
    "clears the mask M within r of (x, z) where the deck is within dy of y"
    c0, c1 = np.searchsorted(xs, (x - r, x + r)); r0, r1 = np.searchsorted(zs, (z - r, z + r)); q = slice(r0, r1 + 1), slice(c0, c1 + 1)
    M[q] &= ~((np.hypot(xs[None, c0:c1 + 1] - x, zs[r0:r1 + 1, None] - z) < r) & (np.abs(Of[q] - y) < dy))


def out_of_guns(s, xs, zs, Of, barrels, more):
    "mask: the cells outside what any mount sweeps, and `more` metres"
    M = np.ones(Of.shape, bool)
    for _, gx, gy, gz, rels in s['guns']:
        t = np.max([barrel_sweep(q) if barrels else S.sweep_of(q) for q in rels], 0); w = t[16] + more
        c0, c1 = np.searchsorted(xs, (gx - w, gx + w)); r0, r1 = np.searchsorted(zs, (gz - w, gz + w)); q = slice(r0, r1 + 1), slice(c0, c1 + 1); y = Of[q]
        r = t[np.clip(np.ceil((y + S.HEAD_M - gy) / 0.25), 0, 16).astype(int)]; near = (gy <= y + S.HEAD_M + 0.5) & (gy >= y - 2.5) & (r > 0)
        M[q] &= ~(near & (np.hypot(xs[None, c0:c1 + 1] - gx, zs[r0:r1 + 1, None] - gz) < r + more))
    return M


def far_from(M): return ndimage.distance_transform_edt(~M) * W if M.any() else np.full(M.shape, 99.0)


def walks_of(s, cl, M, posts):
    "[[(x, y, z)..]], why there are not more"
    most = WALKS[s['kind']]; k = int(round(C / W)); xs = s['lo'][0] + W * np.arange(s['O'].shape[1] * k); zs = s['lo'][1] + W * np.arange(s['O'].shape[0] * k)
    rc = np.minimum(np.round((zs - s['lo'][1]) / C).astype(int), s['O'].shape[0] - 1); cc = np.minimum(np.round((xs - s['lo'][0]) / C).astype(int), s['O'].shape[1] - 1)
    H, O = (np.where(np.isfinite(s[q]), s[q], -99.0)[np.ix_(rc, cc)] for q in ('H', 'O')); shape = O.shape; nx = len(xs)
    P = cl.P; c, r = np.round((P[:, 0] - xs[0]) / W).astype(int), np.round((P[:, 2] - zs[0]) / W).astype(int); ok = (c >= 0) & (r >= 0) & (c < nx) & (r < len(zs))
    y, Fl, i, r = P[ok, 1], cl.F[ok], r[ok] * nx + c[ok], r[ok]
    def cells(q): m = np.zeros(O.size, bool); m[i[q]] = True; return m.reshape(shape)
    def feet(m): return ndimage.binary_erosion(ndimage.binary_dilation(m, iterations=1), iterations=2)
    # the main deck, also where it runs on under boats, davits and platforms
    main = s['deck'][rc]; ref = np.full(len(zs), np.nan)
    with np.errstate(invalid='ignore'): q = Fl & (np.abs(y - main[r]) < 0.6)
    D = np.full(O.size, -99.0); np.maximum.at(D, i[q], y[q]); D = D.reshape(shape)
    for a in range(len(zs)):
        v = D[a][D[a] > 0]
        if len(v) > 3: ref[a] = np.median(v)
    with np.errstate(invalid='ignore'): h = y - ref[r]; body0 = far_from(cells((h > STEP_M + 0.05) & (h < MAN_H + 0.05))); floor0 = feet(D > 0) & (np.abs(D - ref[:, None]) < 0.3)
    D = np.where(D > 0, D, ndimage.grey_dilation(D, size=3))
    # the top of the ship: flight decks, platforms
    h = y - O.ravel()[i]; up = ndimage.maximum_filter(O, 3); low = ndimage.minimum_filter(O, 3)
    body1 = far_from(cells((h > STEP_M) & (h < MAN_H + 0.05)) | (O < 1.0)); edge1 = far_from(up - low > 0.3)
    away = np.ones(shape, bool); Of = np.where(floor0 & (body0 > BODY_R), D, O)
    for A in (ring_places(M), np.array([p[3:6] for p in posts if p[6]]).reshape(-1, 3)):
        for x, v, z in A: stamp(away, xs, zs, Of, x, v, z, RING_CLEAR + 0.05, 1.7)
    if s['kind'] == 'cv':
        F, edge, _ = S.flight_deck(s); half = np.abs(edge - s['xc'])[rc]; X = xs[None, :]
        with np.errstate(invalid='ignore'):
            half = np.where(X < s['xc'], half[:, :1], half[:, 1:]); away &= ~((np.abs(O - F[rc][:, None]) < 0.9) & (np.abs(X - s['xc']) < (S.RUNWAY_HALF + 0.05) * half))
    body, far = (out_of_guns(s, xs, zs, Of, b, m) for b, m in ((False, BODY_R + 0.15), (True, BODY_R)))
    turret = np.zeros(shape, bool)                                              # no door in the trunk of a big gun
    for g in s['turrets']: turret |= np.hypot(xs[None, :] - g[1], zs[:, None] - g[3]) < 0.75 * max(S.sweep_of(q)[16] for q in g[4])
    deep = Of > np.where(np.isfinite(ref), ref, -99.0)[:, None] - 1.0            # not down in a well
    if s['kind'] != 'cv': away &= deep
    got, why = [], ''; banned = np.zeros(shape, bool); s['wallpts'] = y, i
    for hard, m, least in ((far, WALK_CLEAR, WALK_MIN), (body, WALK_CLEAR, WALK_MIN), (body, WALK_NARROW, WALK_MIN), (body, WALK_NARROW, WALK_SHORT)):
        if len(got) >= most or (least < WALK_MIN and len(got) >= (most + 1) // 2): break                          # a short beat only where there is no better
        lay0 = floor0 & (body0 > m); base = (lay0 | ((Of == O) & (body1 > m) & (edge1 > m))) & away & hard
        base, wall = walls_by(base, Of, H, y, i, turret); tries = 0
        while len(got) < most and tries < 60:
            tries += 1; free = base & ~banned
            for w in got:
                for x, v, z in along(np.array(w), 0.5): stamp(free, xs, zs, Of, x, v, z, 1.6, 1.7)
            w, bad, why = one_walk(s, cl, free, Of, wall, xs, zs, got, least)
            if w is not None: got.append(w)
            elif bad is not None:
                keep = ~banned
                for x, v, z in bad: stamp(keep, xs, zs, Of, x, v, z, 0.3, 1.0)
                banned = ~keep
            else: break
    return got, why if len(got) < most else ''


def along(a, d):
    "points every d metres of the polyline a"
    out = [a[0]]
    for p, q in zip(a, a[1:]):
        n = max(1, int(np.ceil(np.linalg.norm(q - p) / d))); out += [p + (q - p) * t / n for t in range(1, n + 1)]
    return np.array(out)


def wide(M):
    "without the pieces of less than half a metre (a post is no wall)"
    lab = ndimage.label(M, np.ones((3, 3)))[0]; n = np.bincount(lab.ravel()); n[0] = 0
    return (n >= 5)[lab]


def walls_by(free, Of, H, y, i, turret):
    "(the mask without what lies inside hollow deckhouses, its cells within WALL_M of a wall)"
    lab = pieces(free); n = np.bincount(lab.ravel()); under = np.bincount(lab.ravel(), (H > Of + 0.6).ravel()) / np.maximum(n, 1); n[0] = 0
    free = free & ((under <= 0.5) & (n * W * W >= 4))[lab]
    if not free.any(): return free, free
    a = int(WALL_M / W) + 1; g = np.hypot(*np.mgrid[-a:a + 1, -a:a + 1]) * W <= WALL_M + W
    near = ndimage.minimum_filter(np.where(free, Of, 99.0), footprint=g); h = y - near.ravel()[i]; base = np.where(near < 99, near, np.median(Of[free]))
    lo, hi = np.zeros(free.size, bool), np.zeros(free.size, bool); lo[i[(h > 0.75) & (h < 1.05)]] = True; hi[i[(h > 1.55) & (h < 1.85)]] = True
    big = pieces(ndimage.binary_opening(H >= base + WALL_H, np.ones((7, 7)))); m = np.bincount(big.ravel()); m[0] = 0
    return free, free & (far_from(ndimage.binary_dilation(m[big] * W * W >= WALL_AREA, iterations=2) & ~turret & wide((lo & hi).reshape(free.shape))) <= WALL_M)


def one_walk(s, cl, free, Of, wall, xs, zs, got, least):
    "the best walk over the mask: (points, None, '') or (None, places that are not right, '') or (None, None, why)"
    door = free & wall
    if not door.any(): return None, None, 'no open deck beside a wall'
    lab = pieces(free); n = np.bincount(lab.ravel()); n[0] = 0
    cand = []
    for l in np.argsort(-n)[:12]:
        if n[l] * W * W < 4: break
        q = np.argwhere(door & (lab == l))
        if len(q) < 2: continue
        # doors every 4 m
        pick = []
        for r, c in q[np.lexsort((q[:, 1], q[:, 0]))]:
            if all(np.hypot(r - a, c - b) * W >= 4.0 for a, b in pick): pick.append((int(r), int(c)))
        if len(pick) > 26: pick = [pick[i] for i in np.linspace(0, len(pick) - 1, 26).astype(int)]
        cand.append((int(l), pick))
    best = None; mid = [np.mean([p[2] for p in w]) for w in got]; side = [np.mean([p[0] for p in w]) for w in got]
    if not cand: return None, None, 'no deck between two walls'
    starts = [p for _, pick in cand for p in pick]; dist, back, num, cells = ways_from(free, Of, starts, WALK_MAX); at = 0
    for l, pick in cand:
        for i, a in enumerate(pick):
            for b in pick[i + 1:]:
                d = dist[at + i, num[b]]
                if not least <= d <= WALK_MAX: continue
                straight = np.hypot(a[0] - b[0], a[1] - b[1]) * W
                if straight < 5: continue
                z, x = zs[(a[0] + b[0]) // 2], xs[(a[1] + b[1]) // 2]
                new = min([abs(z - m) + 8 * (np.sign(x) != np.sign(q)) for m, q in zip(mid, side)] + [0.3 * s['L']]) / (0.3 * s['L'])
                score = min(d, 40.0) / 40.0 + 0.7 * new + 0.3 * straight / d
                if best is None or score > best[0]: best = score, at + i, num[a], num[b]
        at += len(pick)
    if best is None: return None, None, 'no way of %d m from wall to wall' % least
    _, i, a, b = best; way = [b]
    while way[-1] != a: way.append(back[i, way[-1]])
    way = [tuple(cells[q]) for q in way]
    p = np.array([(xs[c], Of[r, c], zs[r]) for r, c in way[::-1]])
    for i in range(len(p)):                                                      # the deck itself, not the highest of its cell
        y = height_on(cl, p[i, 0], p[i, 2], p[i, 1])
        if y is not None: p[i, 1] = y
    bad = [q for q in p if not man_at(cl, *q)] + [q for q in (p[0], p[-1]) if not wall_at(cl, *q)]
    if bad: return None, bad, ''
    out, i = [p[0]], 0
    while i < len(p) - 1:                                                        # the longest straight pieces that are still right
        j = min(len(p) - 1, i + 120)
        while j > i + 1 and not straight_ok(s, cl, free, Of, xs, zs, p[i], p[j], p[i:j + 1]): j -= max(1, (j - i) // 6)
        out.append(p[j]); i = j
    return np.round(np.array(out), 2), None, ''


def straight_ok(s, cl, free, Of, xs, zs, a, b, way):
    q = along(np.array([a, b]), 0.12); r, c = np.round((q[:, 2] - zs[0]) / W).astype(int), np.round((q[:, 0] - xs[0]) / W).astype(int)
    if not free[r, c].all() or (np.abs(Of[r, c] - q[:, 1]) > 0.2).any(): return False
    return all(man_at(cl, *v) for v in q[::2])


def ways_from(free, Of, starts, most):
    "(lengths [start][cell], cell before [start][cell], number of a cell (r, c) or -1, cells) of the shortest ways over the mask"
    num = np.full(free.shape, -1); cells = np.argwhere(free); num[free] = np.arange(len(cells)); A = []
    for dr, dc in ((0, 1), (1, 0), (1, 1), (1, -1)):
        r, c = cells[:, 0] + dr, cells[:, 1] + dc; k = (r < free.shape[0]) & (c >= 0) & (c < free.shape[1]); k[k] = free[r[k], c[k]]
        i = np.where(k)[0]; k = np.abs(Of[cells[i, 0], cells[i, 1]] - Of[r[i], c[i]]) <= 0.3; i = i[k]
        A.append(np.c_[i, num[r[i], c[i]], np.full(len(i), np.hypot(dr, dc) * W)])
    A = np.concatenate(A); g = sparse.csr_matrix((A[:, 2], (A[:, 0].astype(int), A[:, 1].astype(int))), shape=(len(cells),) * 2)
    d, back = csgraph.dijkstra(g, directed=False, indices=[num[p] for p in starts], return_predecessors=True, limit=most)
    return d, back, num, cells


CLOUD = {}


def several(cs): return [one(c) for c in cs]


def one(c):
    s = survey(c)
    if s is None: return dict(c, missing=True)
    if c['model'] not in CLOUD: CLOUD.clear(); CLOUD[c['model']] = Cloud(triangles(c['model']))
    cl = CLOUD[c['model']]
    M, none = mounts_of(s, cl); M = [tuple(round(float(v) + 0.0, 2) for v in m[:5]) + (m[5],) for m in M]
    P = posts_of(s, cl, M); W, why = walks_of(s, cl, M, P)
    return dict(c, mounts=M, none=none, posts=P, walks=W, why=why, missing=False)


def build(ids=None, jobs=1):
    todo = [c for c in classes() if not ids or c['id'] in ids]; out = {}
    models = {}
    for c in todo: models.setdefault(c['model'], []).append(c)
    for r in (r for q in run(several, sorted(models.values(), key=lambda q: -os.path.getsize(S.root_file('models', 'ships/' + q[0]['model'] + '.mmod') or __file__)), jobs) for r in q):
        out[r['id']] = r
        if r['missing']: print('places: VehicleClass[%d] %s: NO MODEL %s' % (r['id'], r['name'], r['model'])); continue
        n = [sum(p[7] == k for p in r['posts']) for k in ('right', 'moved', 'dropped')]
        print('places: %-4d %-30s %-2s %s mounts %2d of %2d (free %4.1f)  posts %2d right %2d moved %2d out  walks %s%s' % (
            r['id'], r['name'][:30], r['kind'], 'JP' if r['japan'] else 'US', len(r['mounts']), len(r['mounts']) + len(r['none']),
            np.mean([bin(m[5]).count('1') for m in r['mounts']] or [0]), *n, ' '.join('%.0f m' % length(w) for w in r['walks']) or '-', ' (%s)' % r['why'] if r['why'] else ''), flush=True)
    return [out[c['id']] for c in todo if not out[c['id']]['missing']]


def length(w): return float(np.linalg.norm(np.diff(np.array(w), axis=0), axis=1).sum())


def run(fn, items, jobs):
    if jobs <= 1: yield from map(fn, items); return
    import multiprocessing as mp
    with mp.get_context('fork' if os.name != 'nt' else 'spawn').Pool(jobs, maxtasksperchild=4) as p: yield from p.imap_unordered(fn, items, 1)


# ---- the header
def f2(v): return ('%.2f' % (v if abs(v) > 0.004 else 0.0)) + 'f'


def text_of(ships):
    L = ['// crew_places_classes.h - written by tools/mod/crew/places.py from the ship models: do not edit, write it again', '// (python -B tools/mod/crew/places.py write). What the numbers mean: crew_places.h.',
         '#pragma once', '#include "crew_places.h"', '', 'namespace crew_places {']; names = {}
    def array(kind, letter, items, per):
        if not items: return 'nullptr'
        t = '\n'.join('    ' + ' '.join(items[i:i + per]) for i in range(0, len(items), per))
        if (kind, t) not in names:
            names[kind, t] = '%s%d' % (letter, sum(k == kind for k, _ in names)); L.append('inline constexpr %s %s[] = {\n%s\n};' % (kind, names[kind, t], t))
        return names[kind, t]
    rows = []
    for s in ships:
        m = array('Mount', 'kMounts', ['{%s, %d},' % (', '.join(f2(v) for v in q[:5]), q[5]) for q in s['mounts']], 3)
        p = array('Post', 'kPosts', ['{%s, %s},' % (', '.join(f2(v) for v in q[:6]), 'true' if q[6] else 'false') for q in s['posts']], 2)
        q = array('Point', 'kPoints', ['{%s},' % ', '.join(f2(v) for v in x) for w in s['walks'] for x in w], 6); at, w = 0, []
        for a in s['walks']: w.append('{%d, %d},' % (at, len(a))); at += len(a)
        w = array('Walk', 'kWalks', w, 6)
        rows.append('    {%d, "%s", %s, %s, %d, %s, %d, %s, %s, %d},' % (s['id'], s['model'], 'true' if s['japan'] else 'false', m, len(s['mounts']), p, len(s['posts']), q, w, len(s['walks'])))
    return '\n'.join(L + ['inline constexpr ClassTable kClasses[] = {'] + rows + ['};', 'inline constexpr int kClassCount = static_cast<int>(sizeof(kClasses) / sizeof(kClasses[0]));',
                     '// the row of a class (VehicleClass id), none for a class not in the table', 'inline const ClassTable* classOf(int id) {', '    for (const ClassTable& c : kClasses) if (c.id == id) return &c;',
                     '    return nullptr;', '}', '}  // namespace crew_places', ''])


def read_header(fn=OUT):
    t = open(fn, encoding='utf-8').read(); A = {'nullptr': []}
    for m in re.finditer(r'inline constexpr (\w+) (k\w+?\d+)\[\] = \{\n(.*?)\n\};', t, re.S):
        A[m[2]] = [[1.0 if v == 'true' else 0.0 if v == 'false' else float(v.rstrip('f')) for v in q.split(', ')] for q in re.findall(r'\{([^{}]+)\}', m[3])]
    out = {}
    for m in re.finditer(r'^    \{(\d+), "([^"]+)", (true|false), (\w+), (\d+), (\w+), (\d+), (\w+), (\w+), (\d+)\},', t, re.M):
        p = A[m[8]]
        out[int(m[1])] = dict(id=int(m[1]), model=m[2], japan=m[3] == 'true', mounts=[q[:5] + [int(q[5])] for q in A[m[4]][:int(m[5])]], posts=[list(q) for q in A[m[6]][:int(m[7])]],
                              walks=[[list(v) for v in p[int(a):int(a + n)]] for a, n in A[m[9]][:int(m[10])]])
    return out


# ---- verify: rays through the triangles
def hits(T, a, b):
    "T: triangles; a, b: (n, 3) ends of segments -> (n, tris) parameter 0..1 of the hit (nan: none)"
    e1, e2 = T[:, 1] - T[:, 0], T[:, 2] - T[:, 0]; d = (b - a)[:, None]; h = np.cross(d, e2[None]); det = (e1[None] * h).sum(-1)
    with np.errstate(all='ignore'):
        f = 1 / np.where(np.abs(det) < 1e-9, np.nan, det); s = a[:, None] - T[None, :, 0]; u = f * (s * h).sum(-1); q = np.cross(s, e1[None]); v = f * (d * q).sum(-1); t = f * (e2[None] * q).sum(-1)
        return np.where((u >= -1e-5) & (v >= -1e-5) & (u + v <= 1 + 1e-5) & (t >= 0) & (t <= 1), t, np.nan)


def box(T, x, z, r, last=[None, None]):
    "the triangles over the square of half side r round (x, z); the bounds of the ship are kept"
    if len(T) < 5000: lo, hi = T.min(1), T.max(1)
    else:
        if last[0] is not T: last[:] = T, (T.min(1), T.max(1))
        lo, hi = last[1]
    return T[(hi[:, 0] >= x - r) & (lo[:, 0] <= x + r) & (hi[:, 2] >= z - r) & (lo[:, 2] <= z + r)]


FEET = np.array([(0, 0), (0.13, 0), (-0.13, 0), (0, 0.13), (0, -0.13)])


def man_faults(T, x, y, z, tol=0.2):
    "what is wrong with a man at (x, y, z): '' or a text"
    T = box(T, x, z, 0.4)
    a = np.array([(x + p, y + 0.27, z + q) for p, q in FEET]); t = hits(T, a, a - [0, 40.0, 0]) if len(T) else np.full((5, 1), np.nan)
    with np.errstate(all='ignore'): d = np.where(np.isnan(t).all(1), np.inf, np.nanmin(np.where(np.isnan(t), np.inf, t), 1)) * 40.0 - 0.27
    if not np.isfinite(d).all() or (y - d < 0.5).any(): return 'over the side'
    if (d > tol).any(): return 'floating %.2f m above the deck' % d.max()
    w = np.array([(np.cos(k), np.sin(k)) for k in np.arange(4) * np.pi / 4]) * 0.2
    s = [((x - p, y + h, z - q), (x + p, y + h, z + q)) for h in (0.5, 0.9, 1.3, 1.6) for p, q in w] + [((x, y + 0.32, z), (x, y + 1.7, z))]
    if not np.isnan(hits(T, np.array([q[0] for q in s]), np.array([q[1] for q in s]))).all(): return 'in a wall'
    if (d < -0.16).any(): return 'in the deck'
    return ''


def body_radius(rels, slot_y, deck_y, memo={}):
    "how far from its middle the parts of a mount (not the barrels) come that turn below a man's head: by the vertices of the models"
    best = 0.0
    for rel in rels:
        if rel not in memo:
            fn = S.root_file('models', rel); m = mmodio.Model(fn) if fn else None
            memo[rel] = np.concatenate([S.tris_of(m, d).reshape(-1, 3) for d in m.items if not S.SKIP.search(d['name'])] or [np.zeros((0, 3))]) if m else np.zeros((0, 3))
        P = memo[rel]; q = (np.abs(np.arctan2(P[:, 0], P[:, 2])) > 0.8) & (P[:, 1] + slot_y < deck_y + 1.7) & (P[:, 1] > -0.9) & (P[:, 1] + slot_y > deck_y + 0.3)
        if q.any(): best = max(best, float(np.hypot(P[q, 0], P[q, 2]).max()))
    return best


def in_gun(guns, x, y, z):
    for n, gx, gy, gz, rels in guns:
        if gy > y + 2.4 or gy < y - 2.5 or np.hypot(x - gx, z - gz) > 12: continue
        if np.hypot(x - gx, z - gz) < body_radius(rels, gy, y) + 0.15: return n
    return None


def faults_of(a):
    c, row = a; bad = []
    if row is None: return c['id'], ['class missing: no crew table']
    s = survey(c); T = triangles(c['model']); say = lambda what, p, w: bad.append('%s (%.1f, %.1f, %.1f): %s' % (what, *p, w))
    if row['japan'] != (c['model'].lower().startswith('japan/')) or (len(c['own']) == 1 and c['id'] not in FOREIGN and row['japan'] != (c['own'] == {'JP'})): bad.append('wrong navy: %s uniform' % ('Japanese' if row['japan'] else 'US'))
    if len(s['manned']) >= 4 and len(row['mounts']) * 2 < len(s['manned']) and c['id'] not in FEW: bad.append('few mounts: %d of %d have a place' % (len(row['mounts']), len(s['manned'])))
    for i, (x, y, z, r, dy, free) in enumerate(row['mounts']):
        if not any(np.hypot(x - g[1], z - g[3]) < 0.02 and abs(y - g[2]) < 0.02 for g in s['manned']): say('mount %d' % i, (x, y, z), 'no gun there')
        if not free: say('mount %d' % i, (x, y, z), 'no free place')
        N = box(T, x, z, r + 0.5)
        for k in range(DIRS):
            if not free >> k & 1: continue
            p = x + r * DX[k], dy, z + r * DZ[k]; w = man_faults(N, *p); g = in_gun(s['guns'], *p)
            if w: say('mount %d place %d' % (i, k), p, w)
            if g is not None: say('mount %d place %d' % (i, k), p, 'in the sweep of gun slot %d' % g)
    for i, q in enumerate(row['posts']):
        if not q[6]: continue
        w = man_faults(T, *q[3:6], tol=0.22); g = in_gun(s['guns'], *q[3:6])
        if w: say('post %d' % i, q[3:6], w)
        if g is not None: say('post %d' % i, q[3:6], 'in the sweep of gun slot %d' % g)
        if np.linalg.norm(np.subtract(q[3:6], q[:3])) > MOVE_M + 0.1: say('post %d' % i, q[3:6], 'moved too far')
    if len(row['posts']) != len(s['idle']): bad.append('posts: %d in the table, %d in the model' % (len(row['posts']), len(s['idle'])))
    strip = S.flight_deck(s) if c['kind'] == 'cv' else None
    for i, w in enumerate(row['walks']):
        w = np.array(w); l = length(w); p = along(w, 0.25)
        if not WALK_SHORT - 0.5 <= l <= WALK_MAX + 1: say('walk %d' % i, w[0], '%.1f m long' % l)
        for a, b in ((v, None) for v in p):
            f = man_faults(T, *a); g = in_gun(s['guns'], *a)
            if f: say('walk %d' % i, a, f); break
            if g is not None: say('walk %d' % i, a, 'in the sweep of gun slot %d' % g); break
            if strip:
                r = int(round((a[2] - s['lo'][1]) / C)); F, e, _ = strip; j = 0 if a[0] < s['xc'] else 1
                if np.isfinite(e[r, j]) and abs(a[1] - F[r]) < 0.8 and abs(a[0] - s['xc']) < 0.5 * abs(e[r, j] - s['xc']): say('walk %d' % i, a, 'in the landing strip'); break
        for a, b in zip(w, w[1:]):
            n = (a + b) / 2; N = box(T, n[0], n[2], np.abs(b - a)[[0, 2]].max() / 2 + 0.3); q = [(a + [0, h, 0], b + [0, h, 0]) for h in (0.5, 1.0, 1.5)]
            if len(N) and not np.isnan(hits(N, np.array([v[0] for v in q]), np.array([v[1] for v in q]))).all(): say('walk %d' % i, a, 'goes through a wall'); break
        for e in (w[0], w[-1]):
            N = box(T, e[0], e[2], 1.2); d = np.c_[np.sin(ANG), 0 * ANG, np.cos(ANG)] * 1.0
            if any(np.isnan(hits(N, e + [0, h, 0] + 0 * d, e + [0, h, 0] + d)).all() for h in (0.9, 1.7)): say('walk %d' % i, e, 'does not end at a wall')
    return c['id'], bad


FOREIGN = {307, 356, 875, 977, 979, 982}        # German and Soviet models that the game's own table gives Japanese deck men (Idle / Traffic)
FEW = {965: 'Hosho: the 25 mm tubs reach 1.5 m from the middle, the gun turns 1.6 m: nobody fits beside it'}


def verify(jobs=1, plant=None, ids=None):
    T = read_header(); rows = [c for c in classes() if not ids or c['id'] in ids]; bad = []
    if plant: plant(T)
    for i, b in run(faults_of, [(c, T.get(c['id'])) for c in rows], jobs): bad += ['VehicleClass[%d] %s' % (i, w) for w in b]
    return sorted(bad), {i: r for i, r in T.items() if any(c['id'] == i for c in rows)}


def plant_list():
    def on(cid, fn): fn.ids = [cid]; return fn
    def ring(T, cid, fn): m = T[cid]['mounts'][0]; fn(m)
    def everywhere(T): T[23]['mounts'] = [m[:5] + [0xFFFF] for m in T[23]['mounts']]
    def seg(T): w = T[23]['walks'][0]; p = np.array(w); T[23]['walks'][0] = [w[0], [-w[0][0], w[0][1], w[0][2]]] + w[1:]
    def end(T): w = T[59]['walks'][0]; a = along(np.array(w), 0.25); T[59]['walks'][0] = [list(v) for v in a[:int(len(a) * 0.55)]]
    def strip(T): T[256]['walks'][0] = [[0.0, S_DECK[0], -20.0], [0.0, S_DECK[0], 10.0]]
    def gunwalk(T): m = min(T[23]['mounts'], key=lambda m: m[2]); T[23]['walks'][0] = [[m[0], m[4], m[2]], [m[0], m[4], m[2] + 13.0]]     # from the middle of the aftmost gun
    def gun(T): m = T[15]['mounts'][0]; T[15]['posts'][0][3:7] = [m[0] + 0.3, m[4], m[2], 1.0]
    return [('a ring 1.2 m above the deck', on(23, lambda T: ring(T, 23, lambda m: m.__setitem__(4, m[4] + 1.2))), 'floating'),
            ('a man in a wall', on(23, everywhere), 'in a wall'),
            ('a ring over the side', on(14, lambda T: [m.__setitem__(3, 6.0) or m.__setitem__(5, 0xFFFF) for m in T[14]['mounts']]), 'over the side'),
            ('a post in a gun', on(15, gun), 'in the sweep'),
            ('a post floating', on(69, lambda T: next(q for q in T[69]['posts'] if q[6]).__setitem__(4, 30.0)), 'floating'),
            ('a walk through the ship', on(23, seg), 'goes through a wall'),
            ('a walk into a gun', on(23, gunwalk), 'in the sweep'),
            ('a walk of 3 m', on(15, lambda T: T[15]['walks'].__setitem__(0, along(np.array(T[15]['walks'][0]), 0.5)[:7].tolist())), 'm long'),
            ('a post sent 20 m away', on(69, lambda T: next(q for q in T[69]['posts'] if q[6]).__setitem__(5, 90.0)), 'moved too far'),
            ('a post forgotten', on(69, lambda T: T[69]['posts'].pop()), 'posts: '),
            ('men at a missile launcher', on(985, lambda T: T[985]['mounts'].append([0.0, 7.0, 37.8, 3.2, 6.0, 63551])), 'no gun there'),
            ('a mount that is not there', on(23, lambda T: ring(T, 23, lambda m: m.__setitem__(2, m[2] + 1.0))), 'no gun there'),
            ('a walk that ends on the open deck', on(59, end), 'does not end at a wall'),
            ('a walk down the landing strip', on(256, strip), 'in the landing strip'),
            ('the wrong navy', on(14, lambda T: T[14].update(japan=False)), 'wrong navy'),
            ('a class missing', on(257, lambda T: T.pop(257)), 'class missing'),
            ('mounts left out', on(60, lambda T: T[60].update(mounts=T[60]['mounts'][:2])), 'few mounts')]


S_DECK = [16.0]


def plants():
    n = 0; L = plant_list(); c = next(c for c in classes() if c['id'] == 256); S_DECK[0] = round(float(np.nanmedian(S.flight_deck(survey(c))[0])), 2)
    for name, fn, want in L:
        got = [b for b in verify(1, fn, fn.ids)[0] if want in b]; n += bool(got)
        print('places: plant %-36s -> %s' % (name, 'caught: ' + got[0] if got else 'NOT CAUGHT'), flush=True)
    print('places: %d of %d plants caught' % (n, len(L)))
    return n == len(L)


# ---- pictures
def picture(a):
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    c, row, d = a; s = survey(c); H = np.where(np.isfinite(s['H']) & (s['H'] > 0), s['H'], np.nan); dk = s['deck_y'] if c['kind'] != 'cv' else float(np.nanmedian(S.flight_deck(s)[0]))
    L = s['L']; n = 3 if L > 180 else 2; fig, ax = plt.subplots(n, 1, figsize=(22, 7.2 * n if c['kind'] == 'cv' else 6 * n)); th = np.linspace(0, 2 * np.pi, 40); lo = s['zmin']
    for i, x in enumerate(ax):
        x.imshow(H.T, origin='lower', extent=[s['zs'][0], s['zs'][-1], s['xs'][0], s['xs'][-1]], cmap='Greys_r', aspect='equal', vmin=dk - 6, vmax=dk + 14); x.set_xlim(lo + L * i / n - 2, lo + L * (i + 1) / n + 2)
        for q in s['guns']:
            r = max(float(S.sweep_of(v)[16]) for v in q[4]); x.plot(q[3] + r * np.cos(th), q[1] + r * np.sin(th), color='#c56fd5', lw=0.8)
        for m in row['mounts']:
            k = np.array([bool(m[5] >> j & 1) for j in range(DIRS)]); X, Z = m[0] + m[3] * DX, m[2] + m[3] * DZ; x.plot(Z[k], X[k], 'o', color='#1fa34a', ms=4); x.plot(Z[~k], X[~k], 'x', color='#d1341f', ms=3, mew=0.6)
        for g in s['manned']:
            if not any(np.hypot(g[1] - m[0], g[3] - m[2]) < 0.05 for m in row['mounts']): x.plot(g[3], g[1], 'X', color='red', ms=11)
        for q in row['posts']:
            x.plot(q[2], q[0], 's', color='#ff9a1f' if q[6] else 'red', ms=5, mfc='none')
            if q[6]: x.plot([q[2], q[5]], [q[0], q[3]], color='#ff9a1f', lw=1); x.plot(q[5], q[3], 's', color='#ff9a1f', ms=4)
        for w in row['walks']: w = np.array(w); x.plot(w[:, 2], w[:, 0], '-', color='#1f8fff', lw=2); x.plot(w[[0, -1], 2], w[[0, -1], 0], 'D', color='#0033cc', ms=6)
    ax[0].set_title('%d %s: green = a man can stand, red x = not, big red X = mount without a place, orange = post (moved), blue = walk, violet = gun body' % (c['id'], c['name']))
    os.makedirs(d, exist_ok=True); p = os.path.join(d, 'crew_%d_%s.png' % (c['id'], os.path.basename(c['model']))); fig.tight_layout(); fig.savefig(p, dpi=70); plt.close(fig)
    return p


def main():
    a = sys.argv[1:]; jobs = 1
    if '-j' in a: k = a.index('-j'); jobs = int(a[k + 1]); del a[k:k + 2]
    if not a or a[0] not in ('write', 'check', 'verify', 'png', 'try'): sys.exit(__doc__)
    if not S.ROOTS: sys.exit('places: no game data (BSP_FT_ROOTS)')
    ids = [int(v) for v in a[1:] if v.isdigit()]
    if a[0] == 'png':
        T = read_header()
        for p in run(picture, [(c, T[c['id']], a[1]) for c in classes() if c['id'] in (ids or T) and c['id'] in T], jobs): print('places: picture', p)
        return 0
    if a[0] == 'verify':
        bad, T = verify(jobs, None, ids)
        for b in bad: print('places: FAIL', b)
        for k in ('dd', 'c', 'bb', 'cv'):
            q = [T[c['id']] for c in classes() if c['kind'] == k and c['id'] in T]
            for jp in (True, False):
                r = [t for t in q if t['japan'] == jp]; print('places: %-2s %s %3d classes, %3d with mounts, %3d with walks, %d mounts, %d posts, %d walks' % (
                    k, 'JP' if jp else 'US', len(r), sum(bool(t['mounts']) for t in r), sum(bool(t['walks']) for t in r), sum(len(t['mounts']) for t in r), sum(1 for t in r for p in t['posts'] if p[6]), sum(len(t['walks']) for t in r)))
        print('places: verify %s (%d faults)' % ('FAIL' if bad else 'PASS', len(bad)))
        return 1 if bad or ('--plant' in a and not plants()) else 0
    out = build(ids, jobs); P = [p[7] for s in out for p in s['posts']]
    print('places: %d classes, %d mounts with a place, %d without; posts %d right, %d moved, %d dropped; %d walks, %d classes without' % (
        len(out), sum(len(s['mounts']) for s in out), sum(len(s['none']) for s in out), P.count('right'), P.count('moved'), P.count('dropped'), sum(len(s['walks']) for s in out), sum(not s['walks'] for s in out)))
    text = text_of(out)
    if a[0] == 'try' or ids: open(os.environ.get('CREW_OUT') or 'crew_try.h', 'w', newline='\n').write(text); return 0
    if a[0] == 'write': open(OUT, 'w', newline='\n').write(text); print('places: wrote', OUT); return 0
    same = os.path.isfile(OUT) and open(OUT, encoding='utf-8').read() == text
    print('places: header %s' % ('matches the models' if same else 'DIFFERS from the models (write again)'))
    return 0 if same else 1


if __name__ == '__main__':
    sys.exit(main())
