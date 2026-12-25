"""Fire hydrants (hose plugs) of every warship class, chosen from the ship's own model ([crew] fire_teams, own/ships/fire_team.h).

  python -B tools/mod/fire_team/stations.py write  write src/x64/clean/own/ships/fire_team_classes.h
  python -B tools/mod/fire_team/stations.py check                        the header is what the models give now (exit 1 if not)
  python -B tools/mod/fire_team/stations.py verify [--plant]             the header against the models, not using how the points were chosen (below)
  python -B tools/mod/fire_team/stations.py png DIR [ids..]              top + side view of classes from the header as it is
Models and class tables: every root of ROOTS that exists, the release data first (BSP_FT_ROOTS=dir;dir replaces the list). What is read from the
models is kept in CACHE (BSP_FT_CACHE), by the size and time of the model, so that a second run takes seconds.

Classes: every VehicleClass of Type Destroyer / Cruiser / BattleShip / MotherShip in the class table (both sides); EXCLUDED says which have
no fire teams and why. Everything comes from the model; nothing is typed by hand unless OVERRIDES says so.
  heights   top-surface maps of the LOD0 meshes in 0.25 m cells (wrecked "roncs" states, LOD4, rigging left out). H: every surface; O: without
            the thin things more than LOW_M above the main deck (aerials, wires merged into the superstructure mesh: IJN, Clemson).
  hydrant   a place on the open weather deck: flat (1.25 m square within 12 cm), 1.0-3.0 m in from the ship's side, room for the man beside it, out
            of the sweep of every gun mount (the mount's own model turned all round, its parts lower than HEAD_M above the deck), a hose run of
            >= 2 m in two directions at least, one of 4 m. PER SIDE: targets spread evenly bow to stern on each side (the two sides staggered by half a step), each
            moved to the best such place near it, the lowest deck there first (a fire main runs along the main deck).
  carrier   on the catwalk / gallery beside the flight deck (up to 3.4 m under it, the hose goes up over the edge: `lip`, `lay`), where there is
            none on the flight deck within 2.5 m of its edge; never in the landing strip (RUNWAY_HALF of the half breadth each side of it).
  free      from each hydrant the length a hose can lie straight in 32 directions: the deck under it within 0.35 m of the hose (slope `sheer`
            fore and aft), its slack bow and the man's shoulders included, 0.6 m short of a wall, a gun's sweep or the deck's edge.
  hoses     hoses_of(): destroyer 2, light cruiser 4-5, heavy cruiser 5-6, battleship / carrier 8 / 10 / 12 by length.
  fires     the model's "fire" and "explosion" points (one in the air comes down to 0.5 m above the top under it).
  idle      the model's "idle" points (the game's own deck posts): the game side checks by them that places are in the model frame.
  water     for every fire point the hydrants within FAR_M, each with the hose (direction, run) and the arc whose water gets nearest to the fire:
            the arc is followed over the height map O to the first thing it meets and ENDS there (so no stream passes through the ship; a fire
            inside a deckhouse gets its water on the wall or the roof). Aimed at the fire (raised to the deck) and at the top of what stands
            over it, LOBS high. The list is in order of fire_team.h waterCost; the game takes the first usable one (waterFor). What stands
            under an overhang counts as solid (a height map), a turret stands as the model has it.
A fire near no fire point of the table: the game takes the nearest hydrant at run time (fire_team.h plugFor).
verify: read back from the header: every class of the class table has a row; at least hoses + 2 hydrants, both sides, bow / middle / stern; each on the
deck within 0.15 m, not hanging over the side, not in a wall, not twice; on a carrier none in the landing strip; every free run really is over
deck. The water: the pieces of every stream, walked over the height map in 0.1 m steps, are at most THROUGH_M inside anything before the last
END_M; a fire point's first water ends at most SHORT_OF_M further from the fire than the nearest open place of what the fire is in (cover_of), all
but SHORT_SHARE of them, and never CHOICE_M further than another of its list; every fire point has water (but NO_WATER); the lists are in order. How the limits were chosen: THROUGH_M.
--plant: a hydrant overboard, one floating, one below deck, one twice, one side only, a class missing, too few hydrants, one in the
runway, one inside the superstructure, a free run through a wall, a stream through the bridge, a straight stream where the arc cleared the
obstacle, a stream that ends in the sea, a hose longer than its free run, a list out of order, a fire without water, every fire fought by its
worst hydrant: each must be caught.
"""
import hashlib
import os
import re
import subprocess
import sys
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path[:0] = [os.path.join(REPO, 'tools', 'mod', 'validate'), os.path.join(REPO, 'tools', 'airgroup')]
import mmodio  # noqa: E402
import lua_tables  # noqa: E402

OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ships', 'fire_team_classes.h')
# (models dir, tables dir) of the release data, then of the game
ROOTS = [r for r in (os.environ['BSP_FT_ROOTS'].split(';') if os.environ.get('BSP_FT_ROOTS') else
                     [r'D:/BSP_work/b2011/data_B2011/overlay', r'C:/BSP/BSP_Source/assets']) if os.path.isdir(r)]
CACHE = os.environ.get('BSP_FT_CACHE', r'D:/BSP_work/hoses/cache')
RASTER = 'r3'                   # part of the cache key: raise it when load_ship changes
CELL = 0.25
LOW_M = 3.0
DIRS = 32                       # directions of the free runs: k * 360 / 32 degrees from ahead (+z) to starboard (+x)
RUN_MAX = 27.0                  # the longest hose (fire_team.h kMostSegments strips with the riser)
TOL_M = 0.35                    # deck under a hose: within this of the hose's line
HEAD_M = 1.9                    # what of a gun mount turns lower than this above the deck sweeps it (a barrel higher passes over the men)
MAN_M = 0.6                     # the plugman beside the plug
SHORT_M = 60.0                  # a ship this short: a hose from either end gets amidships
RUNWAY_HALF = 0.55              # carrier: no hydrant nearer the deck's middle line than this part of its half breadth
KINDS = {'Destroyer': 'dd', 'Cruiser': 'c', 'BattleShip': 'bb', 'MotherShip': 'cv'}
EXCLUDED = {i: 'modern missile ship: the model is still being worked on, no deck hose parties' for i in (969, 971, 977, 978, 979, 982, 985, 1012, 1022, 1023)}
# hand overrides: (class id, index) -> (x, z) in the model, the nearest valid place within 4 m; (None, 0): no hydrant there
OVERRIDES = {}
SKIP = re.compile(r'LOD4|roncs|nolod|wire|rigg|antenn|flag|zaszlo|^vls_', re.I)
THETA = np.arange(DIRS) * 2 * np.pi / DIRS
DX, DZ = np.sin(THETA), np.cos(THETA)
LETTERS = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'      # a free run in half metres (fire_team.h freeRun)


# ---- the data: class table, models, gun mounts
def root_file(kind, rel):
    "a model ('models', path under it) or table of the first root that has it, any case"
    key = kind
    idx = root_file.index.get(key)
    if idx is None:
        idx = root_file.index[key] = {}
        for r in reversed(ROOTS):
            for base in ('models/ships', 'models/devices') if kind == 'models' else ('scripts/datatables', 'tables'):
                d0 = os.path.join(r, base)
                for d, _, fs in os.walk(d0):
                    for f in fs:
                        if f.lower().endswith('.mmod' if kind == 'models' else '.lua'):
                            q = os.path.relpath(os.path.join(d, f), os.path.join(r, 'models') if kind == 'models' else d0)
                            idx[q.replace('\\', '/').lower()] = os.path.join(d, f)
    return idx.get(rel.lower())


root_file.index = {}


def class_rows():
    """[(id, name, model, kind, {slot: gun mesh})] of the warships in the class table"""
    text = open(root_file('tables', 'autoload/vehicleclasses.lua'), encoding='latin-1').read()
    src = hashlib.sha1(text.encode('latin-1')).hexdigest()[:12]
    dev = open(root_file('tables', 'classtables/arcade/deviceclasses.lua'), encoding='latin-1').read()
    src += hashlib.sha1(dev.encode('latin-1')).hexdigest()[:12]
    fn = os.path.join(CACHE, 'classes_%s.npy' % src)
    if os.path.isfile(fn): return list(np.load(fn, allow_pickle=True))
    mesh = lambda v, d: (re.search(r'%s/([^"]+?\.mmod)' % d, str(v), re.I) or [None, None])[1]
    guns = {}
    for i, d in lua_tables.read_tables(dev, 'ArcadeTable').items(): guns[i] = mesh(d.get('Mesh'), 'models')
    out = []
    for i, c in sorted(lua_tables.read_tables(text, 'VehicleClass').items()):
        kind, model = KINDS.get(str(c.get('Type'))), mesh(c.get('Mesh'), 'models/ships')
        if not kind or not model: continue
        slots = {}
        for s, p in (c.get('Platforms') or {}).items():
            g = (p.get('Gun') or {}).get(1) if isinstance(p, dict) else None
            g = re.search(r'\d+', str(g))
            if isinstance(s, int) and g and guns.get(int(g[0])): slots[s] = guns[int(g[0])]
        out.append((i, re.sub(r'[^\x20-\x7e]', '?', str(c.get('Name'))), model[:-5], kind, slots))
    os.makedirs(CACHE, exist_ok=True)
    arr = np.empty(len(out), object); arr[:] = out
    np.save(fn, arr, allow_pickle=True)
    return out


def tris_of(m, item):
    out = [np.zeros((0, 3, 3))]
    for r in item['res']:
        c = m.resources[r]; kind = c.name.lower()
        if kind not in ('mesh', 'matrixindexedmesh'): continue
        st, idx, subs, lods, bones = mmodio.mesh_parts(c)
        # a MatrixIndexedMesh (Akagi, the fore half of Soryu) carries the parts of many items in one mesh: each vertex stands in the frame of the item its index names
        W = [m.items[m.byname[b]] for b in bones] if kind != 'mesh' else None
        at = {}
        for s in (subs[lods[0][2]:lods[0][3] + 1] if lods else subs):
            if s['tc'] == 0: continue
            if s['stream'] not in at:
                A = mmodio.decode_stream(*st[s['stream']])[1]; P = np.c_[A['p'][:, :3], np.ones(len(A['p']))]
                if W is None: at[s['stream']] = ((P @ item['w'])[:, :3], None)
                else:
                    k = np.floor(A['i'][:, 0] + 1e-3).astype(int)
                    at[s['stream']] = (np.einsum('ij,ijk->ik', P, np.array([d['w'] for d in W])[k])[:, :3], np.array([bool(SKIP.search(d['name'])) for d in W])[k])
            P, gone = at[s['stream']]; tri = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(np.int64)
            out.append(P[tri] if gone is None else P[tri[~gone[tri].any(1)]])
    return np.concatenate(out)


def height_map(V, lo, shape, cap=None):
    """max y per (z, x) cell: the plane of each triangle at the cell centres inside it, its edges sampled at CELL / 2; cap (per row): samples
    above it left out"""
    nz, nx = shape
    H = np.full(nz * nx, -np.inf)

    def put(x, y, z):
        cx = np.round((x - lo[0]) / CELL).astype(np.int64); cz = np.round((z - lo[1]) / CELL).astype(np.int64)
        ok = (cx >= 0) & (cx < nx) & (cz >= 0) & (cz < nz)
        if cap is not None: ok &= y <= cap[np.clip(cz, 0, nz - 1)]
        np.maximum.at(H, cz[ok] * nx + cx[ok], y[ok])
    for a, b in ((0, 1), (1, 2), (2, 0)):                                       # edges
        L = np.linalg.norm(V[:, b] - V[:, a], axis=1); n = np.clip(np.ceil(L / (CELL / 2)).astype(int), 1, 3000)
        for lo_n in (1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048):
            q = np.where((n > lo_n // 2) & (n <= lo_n) if lo_n > 1 else n == 1)[0]
            if lo_n == 2048: q = np.where(n > 1024)[0]
            if not len(q): continue
            k = int(n[q].max()); t = np.linspace(0, 1, k + 1)[None, :, None]
            for c in range(0, len(q), 200000 // (k + 1) + 1):
                w = q[c:c + 200000 // (k + 1) + 1]
                P = V[w, a][:, None] * (1 - t) + V[w, b][:, None] * t
                put(P[..., 0].ravel(), P[..., 1].ravel(), P[..., 2].ravel())
    X, Z = (V[:, :, 0] - lo[0]) / CELL, (V[:, :, 2] - lo[1]) / CELL             # faces: cell centres in the bounding box
    x0, x1 = np.ceil(X.min(1)).astype(int), np.floor(X.max(1)).astype(int); z0, z1 = np.ceil(Z.min(1)).astype(int), np.floor(Z.max(1)).astype(int)
    det = (X[:, 1] - X[:, 0]) * (Z[:, 2] - Z[:, 0]) - (X[:, 2] - X[:, 0]) * (Z[:, 1] - Z[:, 0])
    big = np.where((x1 >= x0) & (z1 >= z0) & (np.abs(det) > 1e-6))[0]
    bx, bz = np.ceil(np.log2(x1[big] - x0[big] + 1)).astype(int), np.ceil(np.log2(z1[big] - z0[big] + 1)).astype(int)
    batches = []                                                                 # triangles of like box size together
    for k in np.unique(bx * 64 + bz):
        q = big[bx * 64 + bz == k]; n = max(1, 100000 >> int(k // 64 + k % 64))
        batches += [q[c:c + n] for c in range(0, len(q), n)]
    for w in batches:
        sx, sz = int((x1 - x0)[w].max()) + 1, int((z1 - z0)[w].max()) + 1
        gx = x0[w][:, None, None] + np.arange(sx)[None, None, :]; gz = z0[w][:, None, None] + np.arange(sz)[None, :, None]
        ax, az = X[w, 0][:, None, None], Z[w, 0][:, None, None]
        ux, uz = (X[w, 1] - X[w, 0])[:, None, None], (Z[w, 1] - Z[w, 0])[:, None, None]
        vx, vz = (X[w, 2] - X[w, 0])[:, None, None], (Z[w, 2] - Z[w, 0])[:, None, None]
        D = det[w][:, None, None]
        s = ((gx - ax) * vz - (gz - az) * vx) / D; t = ((gz - az) * ux - (gx - ax) * uz) / D
        ok = (s >= -1e-6) & (t >= -1e-6) & (s + t <= 1 + 1e-6) & (gx <= x1[w][:, None, None]) & (gz <= z1[w][:, None, None])
        y = V[w, 0, 1][:, None, None] + s * (V[w, 1, 1] - V[w, 0, 1])[:, None, None] + t * (V[w, 2, 1] - V[w, 0, 1])[:, None, None]
        gx, gz = np.broadcast_to(gx, ok.shape)[ok], np.broadcast_to(gz, ok.shape)[ok]
        put(lo[0] + CELL * gx, y[ok], lo[1] + CELL * gz)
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


def stamp(fn):
    s = os.stat(fn)
    return '%s|%d|%d' % (os.path.basename(fn).lower(), s.st_size, int(s.st_mtime))


def sweep_of(rel, memo={}):
    """how wide the gun mount `rel` (models/devices/..) sweeps when it turns: radius of its parts below k * 0.25 m above its base, k = 0 .. 16. The
    barrels are left out (all within 40 degrees of its front): real hydrants too stood where a barrel passes, no gunhouse may"""
    if rel in memo: return memo[rel]
    fn = root_file('models', rel); r = np.zeros(17)
    if fn:
        c = os.path.join(CACHE, 'gun_%s.npy' % hashlib.sha1((stamp(fn) + 'p2').encode()).hexdigest()[:16])
        if os.path.isfile(c): r = np.load(c)
        else:
            m = mmodio.Model(fn)
            for d in m.items:
                if SKIP.search(d['name']): continue
                T = tris_of(m, d)
                if not len(T): continue
                body = np.where(np.abs(np.arctan2(T[:, :, 0], T[:, :, 2])) > 0.7, np.hypot(T[:, :, 0], T[:, :, 2]), 0.0)
                low, far = T[:, :, 1].min(1), body.max(1)
                T = T[low > -1.0]; far = far[low > -1.0]; low = low[low > -1.0]    # what hangs far below the base is the barbette
                for k in range(17):
                    q = low < 0.25 * k
                    if q.any(): r[k] = max(r[k], float(far[q].max()))
            np.save(c, r)
    memo[rel] = r
    return r


def sweep_at(rel, slot_y, deck_y):
    "the radius it sweeps lower than a man's head on a deck at deck_y"
    return float(sweep_of(rel)[int(np.clip(np.floor((deck_y + HEAD_M - slot_y) / 0.25), 0, 16))])


def load_ship(model):
    "the height maps, the aux points of a ship model (cached)"
    fn = root_file('models', 'ships/' + model + '.mmod')
    if not fn: return None
    c = os.path.join(CACHE, 'ship_%s.npz' % hashlib.sha1((RASTER + stamp(fn)).encode()).hexdigest()[:16])
    if os.path.isfile(c):
        z = np.load(c, allow_pickle=True); s = {k: z[k] for k in z.files}; s['aux'] = list(s['aux'])
        s['H'] = s['H'].astype(float); s['O'] = s['O'].astype(float); s['stamp'] = stamp(fn)
        return s
    m = mmodio.Model(fn)
    V = np.concatenate([tris_of(m, d) for d in m.items if not SKIP.search(d['name'])] or [np.zeros((0, 3, 3))])
    P = V.reshape(-1, 3)
    lo = np.array([np.floor(P[:, 0].min() - 1), np.floor(P[:, 2].min() - 1)])
    shape = (int(np.ceil((P[:, 2].max() + 1 - lo[1]) / CELL)) + 1, int(np.ceil((P[:, 0].max() + 1 - lo[0]) / CELL)) + 1)
    H = height_map(V, lo, shape)
    xs = lo[0] + CELL * np.arange(shape[1])
    deck = np.full(shape[0], np.nan)
    wet = np.isfinite(H) & (H > 0.5)
    for r in range(shape[0]):
        w = np.where(wet[r])[0]
        if len(w) < 8: continue
        h = min(abs(xs[w[0]]), abs(xs[w[-1]])); inner = wet[r] & (np.abs(xs) < h - 0.5)
        if inner.any(): deck[r] = np.percentile(H[r][inner], 10)
    cap = np.where(np.isfinite(deck), deck + LOW_M, np.inf)
    O = height_map(V, lo, shape, cap)
    O = np.where(opened(np.isfinite(H) & (H > cap[:, None])), H, O)
    aux = [(a['kind'], int(a['num']), a['pts'][0]) for a in m.aux() if a['kind'] in ('fire', 'explosion', 'idle', 'slot', 'runwaycenter')]
    arr = np.empty(len(aux), object); arr[:] = aux
    os.makedirs(CACHE, exist_ok=True)
    np.savez_compressed(c, H=H.astype(np.float32), O=O.astype(np.float32), lo=lo, deck=deck, aux=arr)
    return load_ship(model)


# ---- places on the deck
def shifted(A, dr, dc, fill=-np.inf):
    "A moved so that out[r, c] = A[r + dr, c + dc]"
    out = np.full(A.shape, fill)
    R, C = A.shape
    r0, r1, c0, c1 = max(0, -dr), min(R, R - dr), max(0, -dc), min(C, C - dc)
    out[r0:r1, c0:c1] = A[r0 + dr:r1 + dr, c0 + dc:c1 + dc]
    return out


def flat_mask(O, k, tol=0.12):
    "cells whose (2k + 1)^2 neighbourhood is all there and within tol"
    hi, low = O.copy(), O.copy()
    for ax in (0, 1):
        a, b = hi, low
        for s in range(-k, k + 1):
            if s: hi, low = np.maximum(hi, shifted(a, s if ax == 0 else 0, s if ax else 0, np.inf)), np.minimum(low, shifted(b, s if ax == 0 else 0, s if ax else 0))
    with np.errstate(invalid='ignore'): return np.isfinite(low) & np.isfinite(hi) & (hi - low <= tol)


def at(s, x, z, key='O'):
    c = np.round((np.asarray(x) - s['lo'][0]) / CELL).astype(int); r = np.round((np.asarray(z) - s['lo'][1]) / CELL).astype(int)
    ok = (r >= 0) & (c >= 0) & (r < s[key].shape[0]) & (c < s[key].shape[1])
    return np.where(ok, s[key][np.clip(r, 0, s[key].shape[0] - 1), np.clip(c, 0, s[key].shape[1] - 1)], -np.inf)


def in_sweep(s, x, z, y, more=0.0):
    bad = np.zeros(np.shape(x), bool)
    for gx, gy, gz, rel in s['guns']:
        if gy > y + HEAD_M + 0.5 or gy < y - 2.5: continue
        r = sweep_at(rel, gy, y)
        if r > 0: bad |= np.hypot(x - gx, z - gz) < r + more
    return bad


A_ = np.arange(0.25, RUN_MAX + 0.61, 0.25)
BOW_M, BOW_NARROW_M = 0.6, 0.1                                                  # the slack bow of a hose at most; on a side deck too narrow for it
SHEERS = np.arange(-24, 25) * 0.005


def free_runs(s, x, z, lay, bow=BOW_M):
    """(sheer, the 32 free runs) of a hose that begins at (x, z) on a deck at height lay"""
    b = np.minimum(bow, 0.19 * A_)                                               # a hose of any length
    off = np.stack([np.full(len(A_), -0.25), np.zeros(len(A_)), b, b + 0.2])                     # across the run, + = to the bow's side
    X = x + DX[:, None, None] * A_[None, None, :] - DZ[:, None, None] * off[None]
    Z = z + DZ[:, None, None] * A_[None, None, :] + DX[:, None, None] * off[None]
    Y = at(s, X, Z) - lay
    gun = in_sweep(s, X, Z, lay, 0.1)
    rise = (Z - z)
    best = None
    for sh in SHEERS[np.argsort(np.abs(SHEERS))]:
        ok = (np.abs(Y - sh * rise) <= TOL_M) & ~gun
        ok = ok.all(1)
        n = np.where(ok.all(1), len(A_), np.argmin(ok, 1))                       # clear samples from the start
        run = np.clip(n * 0.25 - 0.6, 0, RUN_MAX)
        run = np.floor(run * 2) / 2
        if best is None or run.sum() > best[0] + 1.0: best = (run.sum(), float(sh), run)
    return best[1], best[2]


def lay_for(p, f):
    "fire_team.h layFor (used here only to see which fires want one more hydrant; the test and the pictures run the C++)"
    bx, bz = p['x'] + p['inboard'] * p['lip'], p['z']
    fy = max(f[1], p['lay'] + 0.3); best = 1e9, 1e9
    for k in range(DIRS):
        r = np.arange(2.0, p['free'][k] + 1e-3, 1.0)
        if not len(r): continue
        nx, nz = bx + DX[k] * r, bz + DZ[k] * r; ny = p['lay'] + p['sheer'] * DZ[k] * r + 1.0
        fl = np.hypot(nx - f[0], nz - f[2]); d = np.sqrt(fl ** 2 + (ny - fy) ** 2)
        cost = np.where(fl < 2.5, 1e9, np.maximum(0, d - 3.5) + 0.15 * r); i = int(np.argmin(cost))
        if cost[i] < best[0]: best = float(cost[i]), float(d[i])
    return best[1]


# ---- the water: hose + arc of every (hydrant, fire point) that gets nearest to the fire without passing through the ship
FAR_M, NEAR_M, FAR_REACH_M, REACH_M = 32.0, 25.0, 30.0, 12.0                      # fire_team.h kFarM, kReachM, kFarSprayM, kSprayM
STREAM_M, STREAM_MOST = 3.0, 36.0                                               # kStreamM, kStreamMost
LOBS = np.array([0.05, 0.12, 0.22, 0.35, 0.5])                                  # the middle of the arc over the straight line, part of the distance
MISS_COST, FAR_COST, POOR_M = 3.0, 8.0, 5.0                                     # kMissCost, kFarCost, kPoorM
FAR, POOR = 1, 2                                                                # kWaterFar, kWaterPoor
CLEAR_M = 0.1                                                                   # a stream passes this much over what it passes


def as_written(p):
    "a hydrant with the numbers the header will have"
    q = {k: round(float(p[k]) + 0.0, 2) for k in ('x', 'y', 'z', 'lip', 'lay')}
    return dict(p, sheer=round(float(p['sheer']), 3), **q)


def nozzles(p, k, r): return np.stack([p['x'] + p['inboard'] * p['lip'] + DX[k] * r, p['lay'] + p['sheer'] * DZ[k] * r + 1.0, p['z'] + DZ[k] * r], -1)


def aim_of(p, f): return np.array([f[0], max(f[1], p['lay'] + 0.3), f[2]])


def water_from(s, p, f, lobs=LOBS):
    "the best water on fire f from hydrant p: dict(dir, run, far, end, lob, miss, reach) or None"
    away = np.hypot(p['x'] + p['inboard'] * p['lip'] - f[0], p['z'] - f[2])
    if away > FAR_M: return None
    riser = max(1, int(np.ceil(np.hypot(p['lip'], p['lay'] - p['y']) / 2.0))) if p['lip'] > 0 else 0
    runs = [(k, r) for k in range(DIRS) for r in np.arange(2.0, min(p['free'][k], RUN_MAX, 1.75 * (16 - riser)) + 1e-3, 1.0)]
    if not runs: return None
    K, R = np.array([a for a, _ in runs]), np.array([b for _, b in runs]); n = nozzles(p, K, R)
    low = aim_of(p, f); top = float(at(s, f[0], f[2])); aims = [low]
    if np.isfinite(top) and top + 0.3 > low[1] + 0.2: aims.append(np.array([f[0], top + 0.3, f[2]]))
    N = 120; u = np.linspace(0, 1, N + 1); best = None
    for a in aims:
        D = np.hypot(a[0] - n[:, 0], a[2] - n[:, 2]); w = np.where((D >= 2.5) & (((a - n) ** 2).sum(1) <= FAR_REACH_M ** 2))[0]
        if not len(w): continue
        q, Dw = n[w], D[w][:, None]
        X, Z, Y0 = (q[:, i][:, None] + (a[i] - q[:, i][:, None]) * u for i in (0, 2, 1)); H = at(s, X, Z)
        for li, share in enumerate(lobs):
            h = share * Dw; Y = Y0 + 4 * h * u * (1 - u); sag = np.minimum(STREAM_M ** 2 * h / Dw ** 2, h)      # the straight pieces hang under the arc
            hit = Y - sag < H + CLEAR_M; hit[:, 0] = False; hit[:, -1] = True
            i = np.argmax(hit, 1); blocked = (Y - sag < H + CLEAR_M)[np.arange(len(i)), i]; i = np.where((i == N) & ~blocked, N, i - 1); j = np.arange(len(i))
            E = np.stack([X[j, i], Y[j, i], Z[j, i]], 1); miss = np.sqrt(((E - low) ** 2).sum(1)); reach = np.sqrt(((E - q) ** 2).sum(1))
            path = np.sqrt((np.diff(np.stack([X, Y, Z]), axis=2) ** 2).sum(0)); path = np.where(np.arange(N)[None] < i[:, None], path, 0).sum(1)
            far = (reach > REACH_M) | (away > NEAR_M)
            cost = np.where((reach >= STREAM_M) & (path <= STREAM_MOST), MISS_COST * miss + 0.5 * np.maximum(0, reach - 3.5) + 0.15 * R[w] + li + FAR_COST * far, 1e9)
            b = int(np.argmin(cost))
            if cost[b] < 1e9 and (best is None or cost[b] < best['inner'] - 1e-6):
                best = dict(inner=float(cost[b]), dir=int(K[w[b]]), run=int(round(R[w[b]])), far=bool(far[b]), end=np.round(E[b], 2), lob=round(float(h[b, 0] * u[i[b]] ** 2), 2))
    if best: best['away'] = float(away)
    return best


def water_cost(p, f, w): return float(np.hypot(p['x'] + p['inboard'] * p['lip'] - f[0], p['z'] - f[2]) + MISS_COST * miss_of(p, f, w) + (FAR_COST if w['kind'] & FAR else 0.0))


def miss_of(p, f, w): return float(np.sqrt(((np.asarray(w['end']) - aim_of(p, f)) ** 2).sum()))


def water_of(s, P, fires):
    "per fire point the water of every hydrant, the best first"
    out = []
    for f in fires:
        got = []
        for i, p in enumerate(P):
            w = water_from(s, p, f)
            if w: got.append(dict(station=i, dir=w['dir'], run=w['run'], kind=FAR if w['far'] else 0, end=w['end'], lob=w['lob']))
        least = min([miss_of(P[w['station']], f, w) for w in got] or [0.0])
        for w in got: w['kind'] |= POOR if miss_of(P[w['station']], f, w) > least + POOR_M else 0
        out.append(sorted(got, key=lambda w: water_cost(P[w['station']], f, w)))
    return out


def pieces_of(n, e, lob):
    "the straight pieces of a stream (fire_team.h pieces): [(from, to)]"
    u = np.linspace(0, 1, 97)[:, None]; A = n + (e - n) * u; A[:, 1] += 4 * lob * (u * (1 - u))[:, 0]
    way = np.r_[0, np.cumsum(np.sqrt((np.diff(A, axis=0) ** 2).sum(1)))]; L = way[-1]
    k = max(1, min(int(np.ceil(L / STREAM_M)), 12)); on = lambda m: np.array([np.interp(m, way, A[:, i]) for i in range(3)])
    return [(on(m), on(min(m + STREAM_M, L))) for m in ([0.0] if k == 1 else np.linspace(0, max(L - STREAM_M, 0), k))]


# The limits (F5, 24.12, 183 classes, 1297 fire points). Metres of a stream inside the ship: the straight streams of before 65 % over 0.25 m, 59 % over
# 1 m, 45 % over 3 m, worst 27.8; now at most 0.2 (the edge of a 0.25 m cell): 0.5. First water more than 5 m short of where water can get to: the
# streams of before, stopped at the first wall, 42 % of the hoses; every fire from the worst hydrant of its list 29 %; now 5.2 %: 10 %.
WANT_M = 4.0                                                                    # more short than this: build looks for one more hydrant
THROUGH_M, END_M, SHORT_OF_M, SHORT_SHARE = 0.5, 0.6, 5.0, 0.10
CHOICE_M = 6.0                                                                  # the first water of a list against the one that gets nearest (now at most 5.7)
NO_WATER = {(25, 0): 'Clemson aft: a 4 m gun platform with no room for a hose (longest free run 3.5 m), the next deck 28 m away'}


def inside_of(s, p, w):
    "metres of the stream inside the ship before its last END_M"
    n = nozzles(p, w['dir'], float(w['run'])); e = np.asarray(w['end'], float); worst = 0.0; seen = set()
    for a, b in pieces_of(n, e, w['lob']):
        L = float(np.sqrt(((b - a) ** 2).sum())); m = int(L / 0.1) + 1; q = a + (b - a) * np.linspace(0, 1, m)[:, None]
        for x, y, z in q[(q[:, 1] < at(s, q[:, 0], q[:, 2]) - 0.05) & (np.sqrt(((q - e) ** 2).sum(1)) > END_M)]: seen.add(int(np.hypot(x - n[0], z - n[2]) / 0.1))
    return 0.1 * len(seen)


def cover_of(s, a):
    "how deep point a is in the ship: metres to the nearest open place"
    r0, c0 = int(round((a[2] - s['lo'][1]) / CELL)), int(round((a[0] - s['lo'][0]) / CELL)); k = 80
    r, c = np.mgrid[max(0, r0 - k):min(s['O'].shape[0], r0 + k + 1), max(0, c0 - k):min(s['O'].shape[1], c0 + k + 1)]
    up = np.maximum(0, np.where(np.isfinite(s['O'][r, c]), s['O'][r, c], -99) - a[1])
    return float(np.sqrt((CELL * (r - r0)) ** 2 + (CELL * (c - c0)) ** 2 + up ** 2).min())


def flight_deck(s):
    "carrier: per row the height of the flight deck (Akagi's slopes 2 m; nan: none there), its edge to port and starboard, whether the deck ends there at a drop"
    O = s['O']; F5 = s['flat5']
    y = O[F5 & (O > 4)]
    h, e = np.histogram(y, bins=np.arange(0, 40, 0.25)); k = int(np.argmax(h)); F = float(np.median(y[(y >= e[k] - 0.25) & (y <= e[k + 1] + 0.25)]))
    c0 = int(round((s['xc'] - s['lo'][0]) / CELL))
    with np.errstate(all='ignore'):
        mid = np.median(np.where(np.isfinite(O), O, -99.0)[:, max(0, c0 - 8):c0 + 9], 1); mid[~(np.abs(mid - F) < 2.5)] = np.nan
        F = np.array([np.nanmedian(mid[max(0, r - 12):r + 13]) if np.isfinite(mid[max(0, r - 1):r + 2]).any() else np.nan for r in range(len(mid))])
    on = np.abs(O - F[:, None]) < 0.6
    edge = np.full((O.shape[0], 2), np.nan); drop = np.zeros((O.shape[0], 2), bool)
    for r in range(O.shape[0]):
        if on[r, max(0, c0 - 8):c0 + 9].mean() < 0.5: continue
        for j, d in enumerate((-1, 1)):
            c, gap, last = c0, 0, c0
            while 0 <= c < O.shape[1] and gap < 5:
                if on[r, c]: last, gap = c, 0
                else: gap += 1
                c += d
            edge[r, j] = s['xs'][last]
            nxt = [O[r, last + d * q] for q in (1, 2, 3) if 0 <= last + d * q < O.shape[1]]
            drop[r, j] = not nxt or max(nxt) < F[r] + 0.6
    return F, edge, drop


def candidates(s):
    """every place a hydrant may stand: arrays x, y, z, side, lip, lay, prefer (m of distance a place is worth less)"""
    O, xs, zs = s['O'], s['xs'], s['zs']
    idle = [p for k, _, p in s['aux'] if k == 'idle']
    out = []
    man3 = flat_mask(O, 1, 0.3)

    def add(r, c, lip, lay, side, prefer, man_dx, man_dz):
        y = O[r, c]
        mr, mc = np.clip(r + int(round(man_dz / CELL)), 0, O.shape[0] - 1), np.clip(c + np.round(man_dx * -side / CELL).astype(int), 0, O.shape[1] - 1)
        ok = man3[mr, mc] & (np.abs(O[mr, mc] - y) < 0.3)
        for q in idle: ok &= (np.hypot(xs[c] - q[0], zs[r] - q[2]) > 0.9) | (np.abs(y - q[1]) > 1.5)
        for y0 in np.unique(np.round(y * 2) / 2):
            w = np.round(y * 2) / 2 == y0
            ok[w] &= ~in_sweep(s, xs[c[w]], zs[r[w]], y0, 0.6) & ~in_sweep(s, xs[mc[w]], zs[mr[w]], y0, 0.3)
        for i in np.where(ok)[0]: out.append((xs[c[i]], y[i], zs[r[i]], side[i], lip[i], lay[i], prefer[i]))
    if s['kind'] == 'cv':
        F, edge, drop = flight_deck(s); s['flight'] = F, edge, drop; s['deck_y'] = float(np.nanmedian(F)); F = F[:, None]
        flat3 = flat_mask(O, 1)
        for j, side in enumerate((-1, 1)):
            e = edge[:, j][:, None]; half = np.abs(e - s['xc'])
            outb = (xs[None, :] - e) * side                                      # m outboard of the edge
            walk = flat3 & (outb > 0.2) & (outb <= 2.6) & (O > F - 3.4) & (O < F - 0.4) & drop[:, j][:, None]
            deck = s['flat5'] & (outb <= -1.0) & (outb >= -2.5) & (np.abs(O - F) < 0.6) & (np.abs(xs[None, :] - s['xc']) >= RUNWAY_HALF * half)
            for m, catwalk in ((walk, True), (deck, False)):
                r, c = np.where(m)
                if not len(r): continue
                sd = np.full(len(r), float(side))
                if catwalk:
                    lip = outb[r, c] + 0.75
                    lay = at(s, xs[c] - side * lip, zs[r]); k = np.abs(lay - F[r, 0]) < 0.6
                    add(r[k], c[k], lip[k], lay[k], sd[k], np.zeros(k.sum()), 0.0, -MAN_M)
                else: add(r, c, np.zeros(len(r)), O[r, c], sd, np.full(len(r), 8.0), MAN_M, 0.0)
    hull = np.ones(len(zs), bool)                                                # the rows with an open weather deck
    if s['kind'] == 'cv':                                                        # a hybrid: her battleship half, not what is under the flight deck
        z = zs[np.isfinite(edge[:, 0])]; hull = (zs < z.min() - 5 if z.min() - s['zmin'] > 25 else False) | (zs > z.max() + 5 if s['zmax'] - z.max() > 25 else np.zeros(len(zs), bool))
    if hull.any():
        wet = np.isfinite(O) & (O > 0.5)
        first = np.where(wet.any(1), xs[np.argmax(wet, 1)], np.nan); last = np.where(wet.any(1), xs[O.shape[1] - 1 - np.argmax(wet[:, ::-1], 1)], np.nan)
        ref = np.nanmedian(s['deck'][hull])
        for side in (-1, 1):
            inset = np.full(O.shape, np.nan); open_ = s['flat5'].copy()
            for q in range(1, 13):
                n = shifted(O, 0, side * q)
                with np.errstate(invalid='ignore'):
                    inset = np.where(np.isnan(inset) & open_ & (n < O - 0.8), q * CELL, inset)
                    open_ &= ~(np.isnan(inset) & (n > O + 1.4))
            rim = np.abs((last if side > 0 else first)[:, None] - xs[None, :])
            with np.errstate(invalid='ignore'):
                m = s['flat5'] & (inset >= 1.0) & (inset <= 3.0) & (rim <= inset + 2.0) & (O >= 0.45 * ref) & (O > 1.0) & (np.sign(xs)[None, :] == side) & hull[:, None]
            r, c = np.where(m)
            if len(r): add(r, c, np.zeros(len(r)), O[r, c], np.full(len(r), float(side)), 0.5 * np.abs(inset[r, c] - 1.5), MAN_M, 0.0)
    return np.array(out).reshape(-1, 7)


def ways(free, longest=3.0):
    "a hose can be laid from there: two directions at least (a narrow side deck: ahead and astern), one of them for `longest` m"
    return (free >= 2.0).sum() >= 2 and free.max() >= longest


def hoses_of(kind, L):
    if kind == 'dd': return 2
    if kind == 'c': return 4 if L < 170 else 5 if L < 195 else 6
    return 8 if L < 215 else 10 if L < 245 else 12


def survey(cid, name, model, kind, slots):
    s = load_ship(model)
    if s is None: return None
    O = s['O']; s.update(id=cid, name=name, path=model, kind=kind)
    s['xs'] = s['lo'][0] + CELL * np.arange(O.shape[1]); s['zs'] = s['lo'][1] + CELL * np.arange(O.shape[0])
    rows = np.where(np.isfinite(s['deck']))[0]; s['zmin'], s['zmax'] = s['zs'][rows[0]], s['zs'][rows[-1]]; s['L'] = L = s['zmax'] - s['zmin']
    w = np.isfinite(s['H']) & (s['H'] > 0.5)
    s['beam'] = float(max(abs(s['xs'][w.any(0)][0]), abs(s['xs'][w.any(0)][-1])))
    s['xc'] = float(([p[0] for k, _, p in s['aux'] if k == 'runwaycenter'] or [0.0])[0]) if kind == 'cv' else 0.0
    if abs(s['xc']) > 3: s['xc'] = 0.0
    s['guns'] = [(p[0], p[1], p[2], slots[n]) for k, n, p in s['aux'] if k == 'slot' and n in slots]
    s['flat5'] = flat_mask(O, 2)
    s['hoses'] = hoses_of(kind, L); s['deck_y'] = float(np.nanmedian(s['deck']))
    s['idle'] = np.array([p for k, _, p in s['aux'] if k == 'idle']).reshape(-1, 3)
    fires = [p for q in ('fire', 'explosion') for k, _, p in s['aux'] if k == q]
    fires = [f for f in fires if s['zmin'] - 1 <= f[2] <= s['zmax'] + 1 and abs(f[0]) <= s['beam'] + 1]
    top = [float(at(s, f[0], f[2], 'H')) for f in fires]                         # a point in the air comes down to 0.5 m above the top under it
    s['fires'] = np.array([[f[0], min(f[1], t + 0.5) if np.isfinite(t) else f[1], f[2]] for f, t in zip(fires, top)]).reshape(-1, 3)
    return s


def narrow_candidates(s):
    s['flat5'] = flat_mask(s['O'], 1, 0.2); C = candidates(s); s['flat5'] = flat_mask(s['O'], 2)
    return C


def thirds(s, P):
    "hydrants aft, amidships, forward"
    return [sum(1 for p in P if s['zmin'] + s['L'] * a / 3 <= p['z'] <= s['zmin'] + s['L'] * (a + 1) / 3) for a in range(3)]


NARROW = dict(bow=BOW_NARROW_M, apart=3.0, longest=3.0, most=120)


def plugs(s):
    "the hydrants of the ship (list of dicts)"
    C = candidates(s); s['cands'] = len(C); L = s['L']; got = []
    n = {'dd': 8, 'c': s['hoses'] + 8}.get(s['kind'], 2 * s['hoses'])
    far = lambda x, z, m: all(np.hypot(x - p['x'], z - p['z']) >= m for p in got)

    def take(order, need=None, bow=BOW_M, apart=4.0, longest=4.0, most=25, grid=1.0):
        tried = []
        for i in order:
            x, y, z, side, lip, lay, _ = C[i]
            if not far(x, z, apart) or any(np.hypot(x - a, z - b) < grid for a, b in tried): continue
            tried.append((x, z))
            sheer, free = free_runs(s, x - side * lip, z, lay, bow)
            p = dict(x=x, y=y, z=z, inboard=-side, lip=lip, lay=lay, sheer=sheer, bow=bow, free=free)
            if ways(free, longest) and (need is None or need(p)): got.append(p); return True
            if len(tried) >= most: break
        return False
    side_n = (n + 1) // 2; step = 0.86 * L / (side_n - 1)
    if len(C):
        for k in range(n):
            side = 1.0 if k % 2 == 0 else -1.0
            z = s['zmin'] + 0.07 * L + step * (k // 2) + (0.5 * step if k % 2 else 0.0)
            if (cid_k := (s['id'], k)) in OVERRIDES:
                x, z = OVERRIDES[cid_k]
                if x is None: continue
                d = np.hypot(C[:, 0] - x, C[:, 2] - z); take([i for i in np.argsort(d) if d[i] <= 4.0]); continue
            z = min(z, s['zmin'] + 0.95 * L)
            w = np.where((C[:, 3] == side) & (np.abs(C[:, 2] - z) <= 0.62 * step))[0]
            if not len(w): continue
            low = np.percentile(C[w, 1], 5) if s['kind'] != 'cv' else 0.0
            cost = np.abs(C[w, 2] - z) + C[w, 6] + (4.0 * np.maximum(0, C[w, 1] - low - 0.3) if s['kind'] != 'cv' else 0.0)
            take(w[np.argsort(cost)])
        def fill(**how):                                                         # a target with no place near it: the widest gap left on the side with fewer
            fewer = -1.0 if sum(p['x'] < 0 for p in got) <= len(got) / 2 else 1.0
            for side in (fewer, -fewer):
                w = np.where(C[:, 3] == side)[0]; have = np.array([p['z'] for p in got if p['inboard'] == -side] + [-1e3])
                if not len(w): continue
                gap = np.abs(C[w, 2][:, None] - have[None]).min(1); w, gap = w[gap >= 6.0], gap[gap >= 6.0]
                if len(w) and take(w[np.argsort(C[w, 6] - np.minimum(gap, 0.6 * step))], **how): return True
            return False
        while len(got) < n and fill(): pass
        if len(got) < n and s['kind'] != 'cv':                                   # a small ship with cluttered side decks: narrower places, a straighter hose
            wide, C = C, narrow_candidates(s); s['cands'] = len(C)
            while len(C) and len(got) < n and fill(**NARROW): pass
            C = wide
        for a in range(3):                                                       # aft, amidships and forward: each its own
            if thirds(s, got)[a]: continue
            wide, C = C, candidates(s)
            in_third = lambda: [i for i in np.argsort(C[:, 6]) if s['zmin'] + L * a / 3 <= C[i, 2] <= s['zmin'] + L * (a + 1) / 3]
            if not take(in_third(), most=200): C = narrow_candidates(s); take(in_third(), **dict(NARROW, most=600, grid=0.3))
            C = wide
        extra = 0
        for f in s['fires']:                                                     # a fire near the deck no hydrant gets at: one more by it
            if extra >= 4 or f[1] > s['deck_y'] + 6.0 or any(lay_for(p, f) <= 12.0 and np.hypot(p['x'] - f[0], p['z'] - f[2]) <= 25 for p in got): continue
            d = np.hypot(C[:, 0] - f[0], C[:, 2] - f[2]) + C[:, 6]
            extra += take([i for i in np.argsort(d) if d[i] <= 25.0], lambda p: lay_for(p, f) <= 12.0)
        more = 0
        for f in s['fires']:                                                     # a fire no water gets near to (a bridge or funnel in the way): a hydrant from where it does
            short = lambda p: (lambda w: miss_of(p, f, w) - cover_of(s, aim_of(p, f)) if w else 99.0)(water_from(s, p, f))
            now = min(short(as_written(p)) for p in got)
            if more >= 4 or now <= WANT_M: continue
            better = lambda p: short(as_written(p)) <= min(WANT_M, now - 2.0)
            for narrow in (False, True):
                N = narrow_candidates(s) if narrow else C
                if not len(N): continue
                wide, C = C, N; d = np.hypot(C[:, 0] - f[0], C[:, 2] - f[2]); near = [i for i in np.argsort(d + C[:, 6]) if 4.0 <= d[i] <= 28.0]
                done = take(near, better, grid=2.5, most=40, **({k: NARROW[k] for k in ('bow', 'apart', 'longest')} if narrow else {})); C = wide
                if done: more += 1; break
    return sorted(got, key=lambda p: p['z'])


# ---- the header
def text_of(ships):
    f2 = lambda v: '%.2ff' % (v + 0.0 if abs(v) > 0.004 else 0.0)
    L = ['// fire_team_classes.h - written by tools/mod/fire_team/stations.py from the ship models: do not edit, change OVERRIDES there and write',
         '// it again (python -B tools/mod/fire_team/stations.py write). Model frame of the class (x across, starboard +, y up, z ahead), metres.',
         '// stations: the hydrants, stern to bow: foot x, y, z; inboard; lip, lay (a catwalk: up over the flight deck\'s edge); sheer; slack bow; the free runs of',
         '// a hose in 32 directions (half metres 0-9 A-Z a-s, from ahead to starboard). fires: the model\'s "fire" point first, then its "explosion" points.',
         '// water: per fire point (a line each, waterAt: where each begins) hydrant, direction, run m, kind (1 far, 2 poor), end x y z cm, lob cm: the best first.',
         '// idle: the class\'s own deck posts (frame check).',
         '#pragma once', '#include "fire_team.h"', '', 'namespace fire_team {']
    for s in ships:
        t = s['id']; P = s['plugs']
        L.append('// VehicleClass[%d] %s (%s): %.0f m, %d hydrants (%d port, %d starboard%s), %d hoses' % (
            t, s['name'], s['path'], s['L'], len(P), sum(p['x'] < 0 for p in P), sum(p['x'] > 0 for p in P),
            ', %d on the catwalks' % sum(p['lip'] > 0 for p in P) if s['kind'] == 'cv' else '', s['hoses']))
        L.append('inline constexpr Station kStations%d[] = {' % t)
        for p in P:
            L.append('    {%s, %s, %s, %s, %s, %s, %.3ff, %.1ff, "%s"},' % (f2(p['x']), f2(p['y']), f2(p['z']), '%.1ff' % p['inboard'], f2(p['lip']), f2(p['lay']), p['sheer'], p['bow'],
                                                                      ''.join(LETTERS[int(round(r * 2))] for r in p['free'])))
        L.append('};')
        pts = lambda A: ', '.join('{%s, %s, %s}' % tuple(f2(v) for v in f) for f in A) or '{0.0f, 0.0f, 0.0f}'       # none: one dummy, count 0
        L.append('inline constexpr P3 kFires%d[] = {%s};' % (t, pts(s['fires'])))
        W = s['water']; cm = lambda v: int(round(100 * float(v)))
        for w in (w for q in W for w in q): assert w['station'] < 256 and max(abs(cm(v)) for v in (*w['end'], w['lob'])) < 32768
        L.append('inline constexpr Water kWater%d[] = {' % t)
        L += ['    ' + ' '.join('{%d, %d, %d, %d, %d, %d, %d, %d},' % (w['station'], w['dir'], w['run'], w['kind'], *(cm(v) for v in w['end']), cm(w['lob'])) for w in q) for q in W if q] or ['    {0, 0, 0, 0, 0, 0, 0, 0},']
        L.append('};')
        L.append('inline constexpr uint16_t kWaterAt%d[] = {%s};' % (t, ', '.join(str(v) for v in np.r_[0, np.cumsum([len(q) for q in W], dtype=int)])))
        L.append('inline constexpr P3 kIdle%d[] = {%s};' % (t, pts(s['idle'])))
    L.append('inline constexpr ClassTable kClasses[] = {')
    for s in ships:
        t = s['id']; hull = {'dd': 'DD', 'bb': 'BB', 'cv': 'CV'}.get(s['kind']) or ('CL' if s['hoses'] == 4 else 'CA')
        L.append('    {%d, "%s", Hull::k%s, %d, kStations%d, %d, kFires%d, %d, kWater%d, kWaterAt%d, kIdle%d, %d, %s, %s, %s},' % (
            t, s['path'], hull, s['hoses'], t, len(s['plugs']), t, len(s['fires']), t, t, t, len(s['idle']), f2(s['beam']), f2(s['zmin']), f2(s['zmax'])))
    L += ['};', 'inline constexpr int kClassCount = static_cast<int>(sizeof(kClasses) / sizeof(kClasses[0]));',
          '// the row of a class (VehicleClass id), none for a class not in the table',
          'inline const ClassTable* classOf(int id) { return tuning().classOnly ? classIn(kClasses, kClassCount, id) : &kClasses[0]; }',
          '}  // namespace fire_team', '']
    return '\n'.join(L)


def read_header(fn=OUT):
    "{id: dict(model, hull, hoses, plugs, fires)} as the header says"
    t = open(fn, encoding='utf-8').read(); out = {}
    num = lambda s: [float(v) for v in re.findall(r'(-?\d+\.\d+)f', s)]
    st = {int(m[1]): [dict(zip(('x', 'y', 'z', 'inboard', 'lip', 'lay', 'sheer', 'bow'), num(l)), free=np.array([LETTERS.index(c) / 2 for c in re.search(r'"([^"]+)"', l)[1]]))
                      for l in m[2].strip().split('\n') if l.strip()] for m in re.finditer(r'kStations(\d+)\[\] = \{\n(.*?)\n\};', t, re.S)}
    fi = {int(m[1]): np.array(num(m[2])).reshape(-1, 3) for m in re.finditer(r'kFires(\d+)\[\] = \{(.*?)\};', t)}
    wa = {int(m[1]): [dict(station=v[0], dir=v[1], run=v[2], kind=v[3], end=np.array(v[4:7]) / 100, lob=v[7] / 100) for v in ([int(q) for q in g.split(',')] for g in re.findall(r'\{([-\d, ]+)\}', m[2]))]
          for m in re.finditer(r'kWater(\d+)\[\] = \{\n(.*?)\n\};', t, re.S)}
    wi = {int(m[1]): [int(v) for v in m[2].split(',')] for m in re.finditer(r'kWaterAt(\d+)\[\] = \{(.*?)\};', t)}
    for m in re.finditer(r'^    \{(\d+), "([^"]+)", Hull::k(\w+), (\d+), kStations\d+, (\d+), kFires\d+, (\d+),', t, re.M):
        i = int(m[1]); out[i] = dict(id=i, water=[wa[i][a:b] for a, b in zip(wi[i], wi[i][1:])], path=m[2], hull=m[3], hoses=int(m[4]), plugs=st[i][:int(m[5])], fires=fi[i][:int(m[6])])
    return out


# ---- verify: the header against the models
def faults_of(row, s):
    "what is wrong with the hydrants of a class (s: survey)"
    bad = []; P = row['plugs']; h = s['flight'] if 'flight' in s else None
    say = lambda i, w: bad.append('hydrant %d (%.1f, %.1f, %.1f): %s' % (i, P[i]['x'], P[i]['y'], P[i]['z'], w))
    if len(P) < row['hoses'] + 2: bad.append('too few hydrants: %d for %d hoses' % (len(P), row['hoses']))
    port, star = sum(p['x'] < 0 for p in P), sum(p['x'] > 0 for p in P)
    if min(port, star) < max(2, len(P) // 4): bad.append('hydrants on one side: %d port, %d starboard' % (port, star))
    third = thirds(s, P)
    if min(third) < 1 and s['L'] > SHORT_M: bad.append('no hydrant aft / amidships / forward: %s' % third)
    for i, p in enumerate(P):
        y = float(at(s, p['x'], p['z']))
        if not np.isfinite(y): say(i, 'overboard'); continue
        if abs(y - p['y']) > 0.15: say(i, 'not on the deck: the deck there is at %.2f' % y); continue
        k = 0.25 if p['lip'] > 0 or p['bow'] < BOW_M else 0.5
        n = at(s, p['x'] + np.array([-k, k, 0, 0]), p['z'] + np.array([0, 0, -k, k]))
        if (n > p['y'] + 0.3).any(): say(i, 'in a wall')
        if (n < p['y'] - 0.3).any(): say(i, 'over an edge')
        if any(np.hypot(p['x'] - q['x'], p['z'] - q['z']) < 2.0 for q in P[:i]): say(i, 'twice')
        if in_sweep(s, np.array([p['x']]), np.array([p['z']]), p['y'])[0]: say(i, 'in the sweep of a gun mount')
        bx = p['x'] + p['inboard'] * p['lip']
        if abs(float(at(s, bx, p['z'])) - p['lay']) > 0.3: say(i, 'no deck where its hose begins')
        if h is not None:
            r = int(round((p['z'] - s['lo'][1]) / CELL)); half = np.abs(h[1][r] - s['xc'])[0 if p['x'] < 0 else 1]
            if np.isfinite(half) and abs(p['x'] - s['xc']) < 0.5 * half: say(i, 'in the landing strip')
        if not ways(p['free']): say(i, 'no way to lay a hose')
        for d in range(DIRS):
            a = np.arange(0, p['free'][d] + 0.01, 0.25)
            if len(a) and (np.abs(at(s, bx + DX[d] * a, p['z'] + DZ[d] * a) - (p['lay'] + p['sheer'] * DZ[d] * a)) > TOL_M + 0.1).any(): say(i, 'free run %d (%.1f m) leaves the deck' % (d, p['free'][d])); break
    return bad


def water_faults(row, s):
    """(what is wrong with the streams of a class, [(metres inside, first water) of every stream], [how far short of open water each fire's first stream ends]).
    The limits: THROUGH_M .."""
    bad, inside, short = [], [], []; P = row['plugs']
    for j, (f, q) in enumerate(zip(row['fires'], row['water'])):
        say = lambda w: bad.append('fire point %d (%.1f, %.1f, %.1f): %s' % (j, f[0], f[1], f[2], w))
        if bool(q) == ((row['id'], j) in NO_WATER): say('no water' if not q else 'has water: take it out of NO_WATER')
        if not q: continue
        for w in q:
            p = P[w['station']] if w['station'] < len(P) else None
            if p is None: say('water from hydrant %d, there is none' % w['station']); continue
            n = nozzles(p, w['dir'], float(w['run'])); reach = float(np.sqrt(((w['end'] - n) ** 2).sum())); m = inside_of(s, p, w); inside.append((m, w is q[0]))
            if w['run'] > p['free'][w['dir']] + 1e-3 or w['run'] < 2: say('hydrant %d: a hose of %d m where %.1f m are free' % (w['station'], w['run'], p['free'][w['dir']]))
            if m > THROUGH_M: say('hydrant %d: %.1f m of its stream are inside the ship' % (w['station'], m))
            if reach > FAR_REACH_M + 0.05 or reach < STREAM_M - 0.05: say('hydrant %d: a stream of %.1f m' % (w['station'], reach))
            if bool(w['kind'] & FAR) != (reach > REACH_M or np.hypot(p['x'] + p['inboard'] * p['lip'] - f[0], p['z'] - f[2]) > NEAR_M) and abs(reach - REACH_M) > 0.05: say('hydrant %d: far or not?' % w['station'])
            if not np.isfinite(float(at(s, w['end'][0], w['end'][2]))) and np.isfinite(float(at(s, f[0], f[2]))): say('hydrant %d: the stream ends over the side' % w['station'])
        if any(w['station'] >= len(P) for w in q): continue
        cost = [water_cost(P[w['station']], f, w) for w in q]
        if any(b < a - 0.1 for a, b in zip(cost, cost[1:])): say('the list is not in order')
        miss = [miss_of(P[w['station']], f, w) for w in q]
        if miss[0] > min(miss) + CHOICE_M: say('its first water ends %.1f m further from it than another' % (miss[0] - min(miss)))
        p = P[q[0]['station']]; short.append(miss_of(p, f, q[0]) - cover_of(s, aim_of(p, f)))
    return bad, inside, short


def verify(plant=None):
    "[faults] over every class; plant = a function that spoils the table first"
    T = read_header(); rows = class_rows(); bad = []; seen = {}; inside, short = [], []
    if plant: plant(T)
    for cid, name, model, kind, slots in rows:
        if plant and cid not in plant.ids: continue
        if cid in EXCLUDED:
            if cid in T: bad.append('VehicleClass[%d] %s: excluded but in the table' % (cid, name))
            continue
        if cid not in T: bad.append('VehicleClass[%d] %s: no fire-team table' % (cid, name)); continue
        s = survey(cid, name, model, kind, slots)
        if kind == 'cv': s['flight'] = flight_deck(s)
        seen.setdefault(kind, []).append(len(T[cid]['plugs']))
        w_bad, i, q = water_faults(T[cid], s); inside += i; short += q
        bad += ['VehicleClass[%d] %s: %s' % (cid, name, w) for w in faults_of(T[cid], s) + w_bad]
    if short and (n := sum(v > SHORT_OF_M for v in short)) > max(1, SHORT_SHARE * len(short)):
        bad.append('the first water of %d of %d fire points ends more than %.1f m short of where water can get to' % (n, len(short), SHORT_OF_M))
    verify.numbers = inside, short
    return bad, seen


def water_numbers():
    inside, short = verify.numbers; m = np.array([v for v, _ in inside]); q = np.array(short); pc = [50, 90, 95, 98, 99, 100]
    print('stations: water: %d streams on %d fire points; metres of a stream inside the ship: %s (limit %.1f); first water short of open water by: %s m (limit %.1f for all but %.0f %%), %d further' % (
        len(m), len(q), ' '.join('p%d %.2f' % z for z in zip(pc, np.percentile(m, pc))), THROUGH_M, ' '.join('p%d %.2f' % z for z in zip(pc, np.percentile(q, pc))), SHORT_OF_M, 100 * SHORT_SHARE, (q > SHORT_OF_M).sum()))


def verify_plants():
    def p(name, cid, fn, want):
        def run(T): fn(T)
        run.ids = set(cid) if isinstance(cid, tuple) else {cid}; run.name = name; run.want = want
        return run
    def wall(T):                                                                 # a free run through whatever stops it
        for q in T[23]['plugs']:
            q['free'][int(np.argmin(np.where(q['free'] < 2, q['free'], 99)))] = 20.0
    def first(T, cid): return next(q[0] for q in T[cid]['water'] if q)
    def bridge(T):                                                               # to the other side of the ship, straight
        w = first(T, 15); p = T[15]['plugs'][w['station']]; n = nozzles(p, w['dir'], float(w['run']))
        w.update(end=np.array([-n[0], n[1], n[2]]), lob=0.3)
    def straight(T):
        for q in T[23]['water']:
            for w in q: w['lob'] = 0.0
    def worst(T):
        for i in (15, 59, 60, 61, 69, 256, 257): T[i]['water'] = [q[::-1] for q in T[i]['water']]
    def house(T): T[15]['plugs'][8].update(x=0.0, z=0.0)
    plants = [p('hydrant overboard', 23, lambda T: T[23]['plugs'][3].update(x=9.0), 'overboard'),
              p('hydrant floating', 19, lambda T: T[19]['plugs'][4].update(y=T[19]['plugs'][4]['y'] + 1.0), 'not on the deck'),
              p('hydrant below deck', 59, lambda T: T[59]['plugs'][5].update(y=T[59]['plugs'][5]['y'] - 1.5), 'not on the deck'),
              p('hydrant twice', 70, lambda T: T[70]['plugs'].__setitem__(2, dict(T[70]['plugs'][3])), 'twice'),
              p('one side only', 73, lambda T: T[73].update(plugs=[q for q in T[73]['plugs'] if q['x'] > 0]), 'one side'),
              p('class missing', 257, lambda T: T.pop(257), 'no fire-team table'),
              p('too few hydrants', 2, lambda T: T[2].update(plugs=T[2]['plugs'][::3]), 'too few'),
              p('hydrant in the runway', 256, lambda T: T[256]['plugs'][9].update(x=1.0, y=T[256]['plugs'][9]['lay'], lip=0.0), 'landing strip'),
              p('hydrant in the superstructure', 15, house, 'not on the deck'),
              p('free run through a wall', 23, wall, 'leaves the deck'),
              p('stream through the bridge', 15, bridge, 'of its stream are inside the ship'),
              p('straight where the arc cleared', 23, straight, 'of its stream are inside the ship'),
              p('stream ends in the sea', 23, lambda T: first(T, 23).update(end=first(T, 23)['end'] + [15.0, 0, 0]), 'ends over the side'),
              p('hose longer than its free run', 19, lambda T: first(T, 19).update(run=26), 'are free'),
              p('list out of order', 59, lambda T: T[59]['water'][0].insert(0, T[59]['water'][0].pop()), 'not in order'),
              p('fire without water', 256, lambda T: T[256]['water'][1].clear(), 'no water'),
              p('every fire by its worst hydrant', (15, 59, 60, 61, 69, 256, 257), worst, 'short of where water can get to')]
    n = 0
    for q in plants:
        got = [b for b in verify(q)[0] if q.want in b]; n += bool(got)
        print('stations: plant %-30s -> %s' % (q.name, 'caught: ' + got[0] if got else 'NOT CAUGHT'))
    print('stations: %d of %d plants caught' % (n, len(plants)))
    return n == len(plants)


# ---- pictures (stock models: private, never into the repo)
def lay_lines(ids, extra=None):
    """the hoses as the game would lay them (the C++ test program, command lay): [(class, fire, k-th hose, hydrant, far, run, reach, points, stream)]"""
    exe = os.path.join(REPO, 'src', 'x64', 'clean', 'obj', 't', 'fire_team', 'fire_team_test' + ('.exe' if os.name == 'nt' else ''))
    r = subprocess.run([exe, 'lay'] + [str(i) for i in ids], capture_output=True, text=True)
    out = []
    for l in r.stdout.splitlines():
        if not l.startswith('LAY '): continue
        a, b, w = l[4:].split('|'); a = a.split(); q, w = (np.array([float(v) for v in t.split()]).reshape(-1, 3) for t in (b, w))
        out.append((int(a[0]), int(a[1]), int(a[2]), int(a[3]), a[4] == '1', float(a[5]), float(a[6]), q, w))
    return out


def preview(s, row, d, lays):
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    H = np.where(np.isfinite(s['H']) & (s['H'] > 0), s['H'], np.nan)
    ext = [s['zs'][0], s['zs'][-1], s['xs'][0], s['xs'][-1]]
    fig, ax = plt.subplots(2, 1, figsize=(20, 8), gridspec_kw={'height_ratios': [1.2, 1]})
    dk = s['deck_y']
    ax[0].imshow(H.T, origin='lower', extent=ext, cmap='Greys_r', aspect='equal', vmin=dk - 6, vmax=dk + 14)
    ax[1].set_aspect('equal')
    col = np.where(np.isfinite(H), H, -99).max(1); ok = col > -50
    ax[1].vlines(s['zs'][ok], 0, col[ok], color='0.8', lw=0.6)
    th = np.linspace(0, 2 * np.pi, 40)
    for gx, gy, gz, rel in s['guns']:
        r = float(sweep_of(rel)[16])
        if r > 0 and gy < dk + 4: ax[0].plot(gz + r * np.cos(th), gx + r * np.sin(th), color='#c56fd5', lw=0.6)
    for i, p in enumerate(row['plugs']):
        c = '#1f6fd1' if p['lip'] == 0 else '#0b9e6b'
        for a, v in ((ax[0], p['x']), (ax[1], p['y'])): a.plot(p['z'], v, 'o', color=c, ms=5)
        ax[0].annotate('%d' % i, (p['z'], p['x']), textcoords='offset points', xytext=(3, 3), color=c, fontsize=7)
        e = np.c_[p['z'] + DZ * p['free'], p['x'] + p['inboard'] * p['lip'] + DX * p['free']]
        ax[0].fill(e[:, 0], e[:, 1], color=c, alpha=0.10, lw=0)
    for f in row['fires']:
        for a, v in ((ax[0], f[0]), (ax[1], f[1])): a.plot(f[2], v, '*', color='#d1341f', ms=9)
    for cid, j, k, h, far, run, reach, q, w in lays:
        if cid != s['id']: continue
        f = row['fires'][j]; c = '#ff7f0e' if not far else '#d62728'
        ax[0].plot(q[:, 2], q[:, 0], color=c, lw=1.5); ax[1].plot(q[:, 2], q[:, 1], color=c, lw=1.5)
        for a, v in ((ax[0], 0), (ax[1], 1)):
            for i in range(0, len(w), 2): a.plot(w[i:i + 2, 2], w[i:i + 2, v], color='#38b6ff', lw=1.6)
            a.plot(w[-1, 2], w[-1, v], 'o', color='#0a6fb5', ms=3.5)
    ax[0].set_title('VehicleClass[%d] %s: %d hydrants, %d hoses. blue hydrant on deck, green on catwalk (shade = where its hose can lie), red star = fire point, orange = hose (red: far), '
                    'light blue = stream (dot: its end), violet = gun sweep' % (s['id'], s['name'], len(row['plugs']), row['hoses']), fontsize=9)
    os.makedirs(d, exist_ok=True); p = os.path.join(d, 'hydrants_%d_%s.png' % (s['id'], os.path.basename(s['path'])))
    fig.tight_layout(); fig.savefig(p, dpi=100); plt.close(fig)
    return p


def pictures(d, ids):
    T = read_header(); rows = {r[0]: r for r in class_rows()}; ids = ids or sorted(T); lays = lay_lines(ids)
    for i in ids:
        s = survey(*rows[i])
        if s['kind'] == 'cv': s['deck_y'] = float(np.nanmedian(flight_deck(s)[0]))
        print('stations: picture', preview(s, T[i], d, lays), '%d hoses drawn' % sum(l[0] == i for l in lays), flush=True)


def build():
    out = []
    for cid, name, model, kind, slots in class_rows():
        if cid in EXCLUDED: continue
        s = survey(cid, name, model, kind, slots)
        if s is None: print('stations: VehicleClass[%d] %s: NO MODEL %s' % (cid, name, model)); continue
        s['plugs'] = [as_written(p) for p in plugs(s)]; P = s['plugs']; s['fires'] = np.round(s['fires'], 2) + 0.0
        s['water'] = water_of(s, P, s['fires'])
        print('stations: %-4d %-34s %-2s %4.0f m %2d hoses %2d hydrants (%d port %d starboard %d catwalk) of %d places, %d fires, %d streams' % (
            cid, name[:34], kind, s['L'], s['hoses'], len(P), sum(p['x'] < 0 for p in P), sum(p['x'] > 0 for p in P), sum(p['lip'] > 0 for p in P), s['cands'], len(s['fires']), sum(len(q) for q in s['water'])), flush=True)
        for k in ('H', 'O', 'flat5'): s.pop(k)
        out.append(s)
    return out


def main():
    a = sys.argv[1:]
    if not a or a[0] not in ('write', 'check', 'verify', 'png'): sys.exit(__doc__)
    if not ROOTS: sys.exit('stations: no game data (BSP_FT_ROOTS)')
    ids = [int(v) for v in a if v.isdigit()]
    if a[0] == 'png': pictures(a[1], ids); return 0
    if a[0] == 'verify':
        bad, seen = verify()
        for b in bad: print('stations: FAIL', b)
        names = {'dd': 'destroyers', 'c': 'cruisers', 'bb': 'battleships', 'cv': 'carriers'}
        for k, v in seen.items(): print('stations: %-11s %3d classes, %d-%d hydrants each, %d in all' % (names[k], len(v), min(v), max(v), sum(v)))
        water_numbers()
        print('stations: verify %s (%d faults)' % ('FAIL' if bad else 'PASS', len(bad)))
        return 1 if bad or ('--plant' in a and not verify_plants()) else 0
    text = text_of(build())
    if a[0] == 'write':
        open(OUT, 'w', newline='\n').write(text); print('stations: wrote', OUT); return 0
    same = os.path.isfile(OUT) and open(OUT, encoding='utf-8').read() == text
    print('stations: header %s' % ('matches the models' if same else 'DIFFERS from the models (write again)'))
    return 0 if same else 1


if __name__ == '__main__':
    sys.exit(main())
