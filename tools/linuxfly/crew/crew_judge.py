"""crew_judge.py RUNDIR|LOG [--need a,b,..] [--planted N]   judges a flight of [crew] by the "crew:" trace lines against the ship MODELS
crew_judge.py --costs RUNDIR..                              frame ms of cost flights side by side
crew_judge.py --plant                                       synthetic traces: a clean one passes, one fault per rule is caught

Independent of the table the game uses (crew_places_classes.h): every place comes from the log (read from the figure itself) and is held against the
triangles of the class's own model (tools/mod/fire_team/stations.py reads them). Of the table only the number of walks per class is read.
Rules (each prints PASS / FAIL / NOT SEEN):
  floor     feet within 0.2 m of a surface (centre or a point 0.2 m beside it), and none cutting through the shins: not floating, not sunk in
  side      something of the ship under his feet at all (not over the side)
  wall      no triangle of the ship in the middle of his body (a box 0.24 m wide, 0.45 .. 1.6 m above his feet)
  gun       no triangle of his mount, turned to its yaw, in the middle of his body
  barrel    his direction from the mount at least 0.6 rad from the barrels'
  deadmount nobody at a mount with alive=0            wet      feet more than 0.2 m over the sea
  capsized  nobody on a ship with up below 0.6        uniform  JP.. / US.. by the navy of the class
  inside    15 s after the alarm no walker and no own sailor farther than 5.5 m from a gun
  walkers   in peace a walker on every ship (within 350 m) whose class has walks          moving   they move, and never jump
            (a look counts when the ship has any man on her, or the camera is within 80 m of her for 4 s: a ship outside the picture has no figures)
  manned    at the alarm at least half of the AA mounts of the ships within 350 m have a man
  aboard    every ship the camera went along (CREW cam) had men at some time; no class was left without crew by the program
  classes   men seen on at least 4 classes of each side     harness  no Lua error, STOP or guest fault
  cost      the cost line is there, and never more men in a frame than figures_most ("at most N men" of the log, else 240)
--need: rules that must have been seen (NOT SEEN = INCONCLUSIVE); the others may be NOT SEEN. --planted N: a flight with [crew] plant=N; the rule of that
plant must FAIL ("PLANT CAUGHT", exit 0). Last line CREW PASS|FAIL|INCONCLUSIVE; exit 0 / 1 / 2. BSP_FT_ROOTS = the game data folder(s) of the flight.
"""
import hashlib, os, re, sys
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1'); os.environ.setdefault('OMP_NUM_THREADS', '1')
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
for d in (os.path.join(HERE, '../../mod/fire_team'), os.path.join(HERE, 'tools/mod/fire_team')):
    if os.path.isfile(os.path.join(d, 'stations.py')): sys.path.insert(0, d); break
import stations as S  # noqa: E402
import mmodio  # noqa: E402

FLOOR_M, BODY, BODY_LO, BODY_HI, BARREL, NEAR_M, CLOSE_M = 0.2, 0.12, 0.45, 1.6, 0.6, 350.0, 80.0
RULES = 'floor side wall gun barrel deadmount wet capsized uniform inside walkers moving manned aboard classes harness cost'.split()
PLANTED = {1: ('barrel', 'gun'), 2: ('wall', 'floor', 'side', 'gun'), 3: ('wet',), 4: ('capsized',), 5: ('inside',), 6: ('uniform',), 7: ('deadmount',), 8: ('floor', 'side'), 9: ('gun', 'floor', 'wall', 'side', 'barrel')}
num = r'(-?[\d.]+|-?nan|-?inf)'
SHIP = re.compile(r'crew: ship t=%s ship=(\w+) id=(-?\d+) side=(-?\d+) alert=(\d) up=%s sinking=%s dist=%s' % (num, num, num, num))
MOUNT = re.compile(r'crew: mount ship=(\w+) m=(-?\d+) x=%s y=%s z=%s alive=(\d) yaw=%s cat=(-?\d+) barrels=(-?\d+)' % (num, num, num, num))
MAN = re.compile(r'crew: man ship=(\w+) post=(-?\d+) kind=(\w) k=(-?\d+) m=(-?\d+) x=%s y=%s z=%s wy=%s class=(\S*) run=(\d)' % (num, num, num, num))
COST = re.compile(r'crew: cost figures=(\d+) ships=(\d+) ms_frame=%s ms_most=%s' % (num, num))


# ---- the models
class Tris:
    "triangles with a grid over (x, z) to find those near a place"
    def __init__(s, V):
        s.V = V.astype(np.float32); s.lo, s.hi = s.V.min(1), s.V.max(1); s.g = {}
        a, b = np.floor(s.lo[:, [0, 2]] / 2).astype(int), np.floor(s.hi[:, [0, 2]] / 2).astype(int); n = (b - a + 1).prod(1)
        for i in range(len(V)):
            if n[i] > 4000: continue
            for x in range(a[i, 0], b[i, 0] + 1):
                for z in range(a[i, 1], b[i, 1] + 1): s.g.setdefault((x, z), []).append(i)
        s.big = [i for i in range(len(V)) if n[i] > 4000]; s.g = {k: np.array(v) for k, v in s.g.items()}

    def near(s, x, z, r, y0, y1):
        c = [s.g[k] for k in {(int(np.floor((x + a) / 2)), int(np.floor((z + b) / 2))) for a in (-r, r) for b in (-r, r)} if k in s.g] + [np.array(s.big, int)]
        i = np.unique(np.concatenate(c)).astype(int)
        q = (s.lo[i, 0] <= x + r) & (s.hi[i, 0] >= x - r) & (s.lo[i, 2] <= z + r) & (s.hi[i, 2] >= z - r) & (s.lo[i, 1] <= y1) & (s.hi[i, 1] >= y0)
        return s.V[i[q]].astype(float)


def heights(T, x, z):
    "the heights at which the vertical through (x, z) goes through the triangles T"
    if not len(T): return np.zeros(0)
    a, u, v = T[:, 0], T[:, 1] - T[:, 0], T[:, 2] - T[:, 0]; d = u[:, 0] * v[:, 2] - u[:, 2] * v[:, 0]
    ok = np.abs(d) > 1e-9; a, u, v, d = a[ok], u[ok], v[ok], d[ok]; px, pz = x - a[:, 0], z - a[:, 2]
    s, t = (px * v[:, 2] - pz * v[:, 0]) / d, (pz * u[:, 0] - px * u[:, 2]) / d; q = (s >= -1e-4) & (t >= -1e-4) & (s + t <= 1.0001)
    return (a[:, 1] + s * u[:, 1] + t * v[:, 1])[q]


def in_box(T, c, h):
    "which triangles touch the box (centre c, half sizes h): separating axes"
    if not len(T): return False
    P = T - np.asarray(c, float); h = np.asarray(h, float); P = P[((P.min(1) <= h) & (P.max(1) >= -h)).all(1)]; ok = np.ones(len(P), bool)
    if not len(P): return False
    E = np.stack([P[:, 1] - P[:, 0], P[:, 2] - P[:, 1], P[:, 0] - P[:, 2]], 1); N = np.cross(E[:, 0], E[:, 1]); axes = [N]
    for k in range(3):
        e = np.zeros(3); e[k] = 1.0
        axes += [np.cross(e, E[:, j]) for j in range(3)]
    for A in axes:
        p = np.einsum('ijk,ik->ij', P, A); r = np.abs(A) @ h; ok &= (p.min(1) <= r + 1e-9) & (p.max(1) >= -r - 1e-9)
    return bool(ok.any())


class Models:
    def __init__(s): s.rows = {int(r[0]): r for r in S.class_rows()}; s.m = {}; s.guns = {}

    def tris(s, fn, tag):
        c = os.path.join(S.CACHE, 'judge_%s.npy' % hashlib.sha1((tag + S.stamp(fn)).encode()).hexdigest()[:16])
        if os.path.isfile(c): return np.load(c)
        m = mmodio.Model(fn); V = np.concatenate([S.tris_of(m, d) for d in m.items if not S.SKIP.search(d['name'])] or [np.zeros((0, 3, 3))]).astype(np.float32)
        os.makedirs(S.CACHE, exist_ok=True); np.save(c + '.tmp.npy', V); os.replace(c + '.tmp.npy', c); return V

    def ship(s, cid):
        if cid not in s.m:
            r = s.rows.get(cid); fn = r and S.root_file('models', 'ships/' + r[2] + '.mmod')
            if not fn: s.m[cid] = None
            else:
                aux = [(int(a['num']), np.asarray(a['pts'][0], float)[:3]) for a in mmodio.Model(fn).aux() if a['kind'] == 'slot']
                s.m[cid] = (Tris(s.tris(fn, 'ship')), aux, r[4])
        return s.m[cid]

    def gun(s, cid, at):
        "triangles of the gun that stands in the slot nearest to `at`, in its own frame"
        q = s.ship(cid)
        if not q or not q[1]: return None
        n, d = min(((n, float(np.linalg.norm(p - at))) for n, p in q[1]), key=lambda t: t[1]); rel = q[2].get(n)
        if d > 0.6 or not rel: return None
        if rel not in s.guns: fn = S.root_file('models', rel); s.guns[rel] = s.tris(fn, 'gun').astype(float) if fn else None
        return s.guns[rel]

    def slots(s, cid):
        q = s.ship(cid) if cid in s.rows else None                            # every gun of the model: the log names only the mounts with a crew
        return [p for n, p in q[1] if q[2].get(n)] if q else []

    def navy(s, cid): return 'JP' if s.rows[cid][2].lower().startswith('japan/') else 'US'


def place_faults(M, cid, kind, x, y, z, memo={}):
    "{rule: words} of a man of class cid at a place of the model"
    key = (cid, kind == 'F', round(x, 2), round(y, 2), round(z, 2))
    if key in memo: return memo[key]
    out = {}; q = M.ship(cid)
    if q:
        T = q[0].near(x, z, 0.4, y - 4.0, y + 2.0); tol = 0.35 if kind == 'F' else FLOOR_M; best, below = 1e9, False
        for a in range(9):
            dx, dz = (0.0, 0.0) if a == 8 else (0.2 * np.cos(a * np.pi / 4), 0.2 * np.sin(a * np.pi / 4)); h = heights(T, x + dx, z + dz)
            if len(h): best = min(best, float(np.abs(h - y).min())); below |= bool((h < y + tol).any())
        h = heights(T, x, z); cut = h[(h > y + tol) & (h < y + BODY_LO)]
        if not below: out['side'] = 'nothing of the ship within 4 m under his feet'
        elif best > tol: out['floor'] = 'feet %.2f m from the nearest surface' % best
        elif len(cut) and not (np.abs(h - y) <= tol).any(): out['floor'] = 'a surface %.2f m above his feet' % (cut[0] - y)
        if kind != 'F' and in_box(T, (x, y + 0.5 * (BODY_LO + BODY_HI), z), (BODY, 0.5 * (BODY_HI - BODY_LO), BODY)): out['wall'] = 'a wall in his body'
    memo[key] = out
    return out


def gun_fault(M, cid, at, yaw, p, memo={}):
    key = (cid, tuple(np.round(at, 2)), round(float(yaw), 2), tuple(np.round(p, 2)))
    if key not in memo: memo[key] = gun_look(M, cid, at, yaw, p)
    return memo[key]


def gun_look(M, cid, at, yaw, p):
    "is the middle of a man at p inside the gun that stands at `at`, turned to yaw (None: no model)"
    G = M.gun(cid, np.asarray(at, float))
    if G is None: return None
    d = np.asarray(p, float) - at; c, n = np.cos(yaw), np.sin(yaw)
    return in_box(G, (d[0] * c - d[2] * n, d[1] + 0.5 * (BODY_LO + BODY_HI), d[0] * n + d[2] * c), (0.1, 0.5 * (BODY_HI - BODY_LO), 0.1))


def wrap(a): return (a + np.pi) % (2 * np.pi) - np.pi


# ---- the log
def read(path):
    if os.path.isdir(path):
        c = [os.path.join(path, p) for p in ('run/guest64.log', 'guest64.log', 'run/engine.log', 'engine.log', 'out.txt', 'hidden_run.txt') if os.path.isfile(os.path.join(path, p))]
        main = next((p for p in c if p.endswith('guest64.log')), None); rest = [p for p in c if p != main and not (p.endswith('guest64.log'))]
        return (open(main, encoding='latin-1').read().splitlines() if main else []), [l for p in rest for l in open(p, encoding='latin-1')]
    return open(path, encoding='latin-1').read().splitlines(), []


def walks_table():
    for f in (os.environ.get('CREW_TABLE'), os.path.join(HERE, '../../../src/x64/clean/own/ships/crew_places_classes.h'), os.path.join(HERE, 'crew_places_classes.h')):
        if f and os.path.isfile(f): return {int(m[1]): int(m[2]) for m in re.finditer(r'(?m)^\s*\{(\d+), "[^"]*", (?:true|false),.*?(\d+)\},?\s*$', open(f, encoding='utf-8').read())}
    return None


def judge(lines, more, M, need=(), walks=None, out=print):
    bad = {r: [] for r in RULES}; seen = {r: 0 for r in RULES}
    ship, mounts, alarm, tracks, peace, manned, classes, cost = {}, {}, {}, {}, {}, {}, {}, []
    aa_now, close = {}, {}

    def fault(rule, text): bad[rule].append(text)
    for l in lines:
        if 'crew: ' not in l: continue
        m = SHIP.search(l)
        if m:
            t, sh, cid, side, alert, up, sinking, dist = float(m[1]), m[2], int(m[3]), int(m[4]), int(m[5]), float(m[6]), float(m[7]), float(m[8])
            if sh in ship and t < ship[sh]['t'] - 1: alarm.pop(sh, None)
            if alert: alarm.setdefault(sh, t)
            else: alarm.pop(sh, None)
            ship[sh] = dict(t=t, id=cid, side=side, alert=alert, up=up, sinking=sinking, dist=dist, age=t - alarm.get(sh, t)); mounts[sh] = {}
            close[sh] = close.get(sh, t) if 0 <= dist < CLOSE_M else None                   # since when the camera stands right beside her
            if close[sh] is None: del close[sh]
            if up < 0.6 and 0 <= dist < NEAR_M: seen['capsized'] += 1
            aa_now.pop(sh, None)
            if sinking == 0 and up > 0.9 and 0 <= dist < NEAR_M and cid in M.rows:
                L = dict(men=0, walk=0, aa=set(), at=set(), must=sh in close and t - close[sh] > 4)
                if not alert: peace.setdefault((sh, cid), []).append(L); aa_now[sh] = L
                elif t - alarm[sh] > 5: manned.setdefault((sh, cid), []).append(L); aa_now[sh] = L
            continue
        m = MOUNT.search(l)
        if m and m[1] in ship:
            mounts[m[1]][int(m[2])] = dict(p=np.array([float(m[3]), float(m[4]), float(m[5])]), alive=int(m[6]), yaw=float(m[7]), cat=int(m[8]))
            if m[1] in aa_now and int(m[8]) == 1 and int(m[6]): aa_now[m[1]]['aa'].add(int(m[2]))
            if not int(m[6]): seen['deadmount'] += 1
            continue
        m = COST.search(l)
        if m: cost.append((int(m[1]), int(m[2]), float(m[3]), float(m[4]))); continue
        m = MAN.search(l)
        if not m or m[1] not in ship: continue
        sh, post, kind, k, mt = m[1], int(m[2]), m[3], int(m[4]), int(m[5]); x, y, z, wy = (float(m[i]) for i in (6, 7, 8, 9)); cls, run = m[10], int(m[11]); s = ship[sh]; cid = s['id']
        who = 't %.1f class %d %s post %d %s (%.2f, %.2f, %.2f)' % (s['t'], cid, sh, post, kind, x, y, z)
        if not np.isfinite([x, y, z, wy]).all(): fault('floor', who + ': not a number'); continue
        if cid in M.rows:
            classes.setdefault(s['side'], set()).add(cid)
            for r in ('floor', 'side', 'wall', 'uniform'): seen[r] += 1
            for r, w in place_faults(M, cid, kind, x, y, z).items(): fault(r, who + ': ' + w)
            if cls[:2] != M.navy(cid): fault('uniform', who + ': %s on a ship of %s' % (cls, M.navy(cid)))
        seen['wet'] += 1
        if sh in aa_now: aa_now[sh]['men'] += 1
        if wy <= 0.2: fault('wet', who + ': %.2f m over the sea' % wy)
        if s['up'] < 0.6: fault('capsized', who + ': up %.2f' % s['up'])
        if kind == 'G':
            g = mounts[sh].get(mt)
            if g is None: fault('barrel', who + ': his mount %d is not in the log' % mt)
            else:
                seen['barrel'] += 1; d = np.array([x, y, z]) - g['p']
                if np.hypot(d[0], d[2]) > 0.05 and abs(wrap(np.arctan2(d[0], d[2]) - g['yaw'])) < BARREL: fault('barrel', who + ': %.2f rad from the barrels of mount %d' % (abs(wrap(np.arctan2(d[0], d[2]) - g['yaw'])), mt))
                if not g['alive']: fault('deadmount', who + ': mount %d is destroyed' % mt)
                if sh in aa_now: aa_now[sh]['at'].add(mt)
                f = gun_fault(M, cid, g['p'], g['yaw'], (x, y, z)) if cid in M.rows else None
                if f is not None:
                    seen['gun'] += 1
                    if f: fault('gun', who + ': inside mount %d' % mt)
        if s['alert'] and s['age'] > 15:
            seen['inside'] += 1
            if kind == 'W': fault('inside', who + ': a walker %.0f s after the alarm' % s['age'])
            if kind == 'O' and ('Matroz' in cls or 'Marine' in cls) and not any(np.linalg.norm(p - (x, y, z)) <= 5.5 for p in M.slots(cid) + [g['p'] for g in mounts[sh].values()]): fault('inside', who + ': a sailor away from the guns %.0f s after the alarm' % s['age'])
        if kind == 'W' and not s['alert']:
            if sh in aa_now: aa_now[sh]['walk'] += 1
            tracks.setdefault((sh, post, cid), []).append((s['t'], x, y, z))
    for (sh, cid), L in peace.items():
        L = [l for l in L if l['men'] or l['must']]                                          # (a ship outside the picture has no figures at all)
        if (walks is not None and not walks.get(cid)) or len(L) < 3: continue
        seen['walkers'] += 1
        if not any(l['walk'] for l in L): fault('walkers', 'class %d %s: nobody walks in %d looks in peace' % (cid, sh, len(L)))
    for (sh, post, cid), p in tracks.items():
        p = np.array(p)
        if len(p) < 3 or p[-1, 0] - p[0, 0] < 8: continue
        seen['moving'] += 1; way = np.linalg.norm(p[:, 1:] - p[0, 1:], axis=1).max(); dt = np.diff(p[:, 0]); st = np.linalg.norm(np.diff(p[:, 1:], axis=0), axis=1)
        if way < 1.0: fault('moving', 'class %d %s post %d: a walker stood still for %.0f s' % (cid, sh, post, p[-1, 0] - p[0, 0]))
        j = (dt > 0) & (dt <= 5) & (st > 5.0 * dt + 1.0)
        if j.any(): fault('moving', 'class %d %s post %d: jumped %.1f m in %.1f s' % (cid, sh, post, st[j][0], dt[j][0]))
    for (sh, cid), looks in manned.items():
        full = [len(l['at'] & l['aa']) / len(l['aa']) for l in looks if l['aa'] and (l['men'] or l['must'])]
        if not full: continue
        seen['manned'] += 1
        if np.median(full) < 0.5: fault('manned', 'class %d %s: %.0f %% of the AA mounts have a man at the alarm' % (cid, sh, 100 * np.median(full)))
    names, visited, count = {}, {}, {}                                                       # the script's own lines: the n-th "CREW ship US" is CrewUS<n>
    for l in list(lines) + list(more):
        m = re.search(r'CREW ship (US|JP) (.+?) class (\d+) at', l)
        if m and (m[1], m[2]) not in count: count[m[1], m[2]] = 1; names['Crew%s%d' % (m[1], sum(k[0] == m[1] for k in count))] = int(m[3])
        m = re.search(r'CREW cam t \S+ (Crew\w+) ', l)
        if m and m[1] in names: visited[names[m[1]]] = m[1]
        if 'LEFT WITHOUT CREW' in l: fault('aboard', l.strip()[-120:])
    with_men = set().union(*classes.values()) if classes else set()
    for cid, name in sorted(visited.items()):
        seen['aboard'] += 1
        if cid not in with_men: fault('aboard', 'class %d (%s): the camera was there, nobody aboard in the whole flight' % (cid, name))
    seen['classes'] = len(classes)
    n = {k: len(v) for k, v in classes.items()}
    if len([k for k in n if n[k] >= 4]) < 2:
        if 'classes' in need and n: fault('classes', 'classes with men per side: %s' % n)
        else: seen['classes'] = 0
    seen['harness'] = 1; seen['cost'] = len(cost)
    for l in list(lines) + list(more):
        if re.search(r'lua error|LUA ERR|STOP:|guest fault|CREW ERROR|crew: stray', l, re.I): fault('harness', l.strip()[:200])
    m = re.search(r'deck_crew: on, .* at most (\d+) men', '\n'.join(l for l in list(lines) + list(more) if 'deck_crew: on,' in l)); most = int(m[1]) if m else 240
    for c in cost:
        if c[0] > most: fault('cost', '%d men in a frame, at most %d' % (c[0], most))
    trace = seen['floor'] > 0; missing = [r for r in need if not seen[r] and not bad[r]]
    for r in RULES:
        v = 'FAIL' if bad[r] else 'PASS' if seen[r] else 'NOT SEEN'
        out('%-9s %-8s %5d looks %4d faults%s' % (r, v, seen[r], len(bad[r]), (' | ' + ' | '.join(bad[r][:3])) if bad[r] else ''))
    if cost: c = np.array(cost); out('cost: figures %d (most %d) on %d ships, %.4f ms a frame (median), most %.4f ms' % (np.median(c[:, 0]), c[:, 0].max(), c[:, 1].max(), np.median(c[:, 2]), c[:, 3].max()))
    out('men on classes: ' + '; '.join('side %d: %s' % (k, ', '.join('%d %s' % (i, M.rows[i][2]) for i in sorted(v))) for k, v in sorted(classes.items())))
    failed = [r for r in RULES if bad[r]]
    return ('FAIL' if failed else 'INCONCLUSIVE' if not trace or missing else 'PASS'), failed, missing


# ---- plants
def clean_trace(M):
    "a made-up flight: men put on real deck by the height map (Fletcher 23, Northampton 19, North Carolina 253, Essex 256; 276, 69, 254, 257)"
    L = []; ids = [(23, 0), (19, 0), (253, 0), (256, 0), (276, 1), (69, 1), (254, 1), (257, 1)]; put = {}
    for cid, side in ids:
        s = S.load_ship(M.rows[cid][2]); guns = [(p[0], p[1], p[2]) for n, p in M.ship(cid)[1] if M.rows[cid][4].get(n)]
        flat = S.flat_mask(s['O'], 2); R, C = np.where(flat); X, Z, Y = s['lo'][0] + S.CELL * C, s['lo'][1] + S.CELL * R, s['O'][R, C]
        ok = lambda x, y, z: not place_faults(M, cid, 'G', x, y, z)
        man = None
        for gx, gy, gz in guns:
            d = np.hypot(X - gx, Z - gz); w = np.where((d > 1.5) & (d < 5.0) & (np.abs(Y - gy) < 1.5))[0]
            for i in w[np.argsort(d[w])][:12]:
                if ok(X[i], Y[i], Z[i]) and not gun_fault(M, cid, (gx, gy, gz), np.arctan2(X[i] - gx, Z[i] - gz) + np.pi, (X[i], Y[i], Z[i])): man = (gx, gy, gz, X[i], Y[i], Z[i]); break
            if man: break
        walk = None; order = np.argsort(Z)
        for i in order[::23]:
            w = np.where((np.abs(X - X[i]) < 0.13) & (Z > Z[i]) & (Z < Z[i] + 7) & (np.abs(Y - Y[i]) < 0.4))[0]
            if len(w) >= 24 and all(ok(X[j], Y[j], Z[j]) for j in w): walk = [(X[j], Y[j], Z[j]) for j in w[np.argsort(Z[w])][::2]]; break
        assert man and walk, (cid, man, walk)
        put[cid] = man, walk
    for t in range(0, 80, 2):
        for n, (cid, side) in enumerate(ids):
            sh = '%08X' % (0x21000000 + n); al = int(t >= 40); (gx, gy, gz, x, y, z), W = put[cid]; u = M.navy(cid); yaw = np.arctan2(x - gx, z - gz) + np.pi
            L += ['crew: ship t=%.1f ship=%s id=%d side=%d alert=%d up=0.99 sinking=0.0 dist=60' % (t, sh, cid, side, al), 'crew: mount ship=%s m=0 x=%.2f y=%.2f z=%.2f alive=1 yaw=%.3f cat=1 barrels=2' % (sh, gx, gy, gz, wrap(yaw)),
                  'crew: mount ship=%s m=1 x=0.00 y=50.00 z=0.00 alive=0 yaw=0.000 cat=2 barrels=1' % sh,
                  'crew: man ship=%s post=9 kind=G k=0 m=0 x=%.2f y=%.2f z=%.2f wy=%.2f class=%sMatroz_shiptraffic run=0' % (sh, x, y, z, y, u)]
            if not al: a, b, c = W[(t // 2 * 5) % len(W)]; L.append('crew: man ship=%s post=30 kind=W k=0 m=-1 x=%.2f y=%.2f z=%.2f wy=%.2f class=%sMatroz_shiptraffic run=0' % (sh, a, b, c, b, u))
    return L + ['crew: cost figures=30 ships=8 ms_frame=0.0400 ms_most=0.2100'], put


def plants(M):
    clean, put = clean_trace(M); walks = {c: 1 for c in put}; mute = lambda *_: None; need = ('floor', 'classes', 'walkers', 'moving', 'manned', 'inside', 'cost'); fails = 0
    v, f, miss = judge(clean, [], M, need, walks, mute); print('clean trace        -> %s %s %s' % (v, f, miss)); fails += v != 'PASS'
    if v != 'PASS': judge(clean, [], M, need, walks)
    sub = lambda a, b, only='': [re.sub(a, b, l) if only in l else l for l in clean]
    gun = lambda fn: [fn(l) if 'kind=G' in l else l for l in clean]
    def at(l, dx=0.0, dy=0.0, dz=0.0): return re.sub(r'x=(\S+) y=(\S+) z=(\S+)', lambda m: 'x=%.2f y=%.2f z=%.2f' % (float(m[1]) + dx, float(m[2]) + dy, float(m[3]) + dz), l, count=1)
    inwall = None                                                                    # a place on Northampton's deck line inside the superstructure
    s = S.load_ship(M.rows[19][2]); (gx, gy, gz, x, y, z), _ = put[19]
    for zz in np.arange(-40, 40, 0.5):
        w = place_faults(M, 19, 'G', 0.13, y, float(zz))
        if 'wall' in w: inwall = float(zz); break
    turned = lambda l: re.sub(r'yaw=(\S+)', lambda m: 'yaw=%.3f' % wrap(float(m[1]) + np.pi - 0.3), l)
    script = ['lua: CREW ship US Fletcher class 23 at 1 0 1', 'lua: CREW ship US Essex class 256 at 1 0 1', 'lua: CREW cam t 9.0 CrewUS1 part 1 side 1', 'lua: CREW cam t 9.0 CrewUS2 part 1 side 1']
    v, f, miss = judge(clean + script, [], M, need + ('aboard',), walks, mute); print('clean, with script -> %s %s %s' % (v, f, miss)); fails += v != 'PASS'
    P = [('nobody on Essex', 'aboard', [l for l, c in zip(clean, ids_of(clean)) if c != '256'] + script), ('class left out', 'aboard', clean + ['deck_crew: class 1 (VehicleClass 256) LEFT WITHOUT CREW: 8 posts, 0 places']),
         ('floating', 'floor', gun(lambda l: at(l, dy=0.6))), ('sunk in', 'floor', gun(lambda l: at(l, dy=-0.4))), ('over the side', 'side', gun(lambda l: at(l, dx=60.0))),
         ('in a wall', 'wall', [re.sub(r'x=\S+ y=(\S+) z=\S+', r'x=0.13 y=\1 z=%.2f' % inwall, l, count=1) if 'ship=21000001' in l and 'kind=G' in l else l for l in clean] if inwall is not None else clean),
         ('inside the mount', 'gun', gun(lambda l: at(l, dx=0.01)) if False else [re.sub(r'x=\S+ y=\S+ z=\S+', 'x=%.2f y=%.2f z=%.2f' % (put[int(cid)][0][0] + 0.02, put[int(cid)][0][1], put[int(cid)][0][2]), l, count=1) if 'kind=G' in l else l for l, cid in zip(clean, ids_of(clean))]),
         ('in the barrels', 'barrel', [turned(l) if 'm=0 x=' in l and 'mount' in l else l for l in clean]), ('dead mount manned', 'deadmount', [l.replace('alive=1', 'alive=0') for l in clean]),
         ('under water', 'wet', sub(r'wy=\S+', 'wy=-0.40', 'kind=G')), ('capsized', 'capsized', sub('up=0.99', 'up=0.31')), ('wrong uniform', 'uniform', sub('class=JP', 'class=US')),
         ('walker outside', 'inside', clean[:-1] + [x for t in range(80, 100, 2) for x in clean[:5] if 'mount' not in x or 'm=0' in x for x in [re.sub(r'ship t=\S+', 'ship t=%.1f' % t, x).replace('alert=0', 'alert=1')]] + clean[-1:]),
         ('nobody walks', 'walkers', [l for l in clean if 'kind=W' not in l]), ('walker stands', 'moving', stand(clean)), ('walker jumps', 'moving', jump(clean)),
         ('guns unmanned', 'manned', [l for l in clean if 'kind=G' not in l or 'zz' in l]), ('3 classes', 'classes', [l for l, c in zip(clean, ids_of(clean)) if c != '257']),
         ('Lua error', 'harness', clean + ['[lua] Lua error: attempt to index a nil value']), ('STOP', 'harness', clean + ['STOP: C0000005']),
         ('too many men', 'cost', clean + ['crew: cost figures=1632 ships=6 ms_frame=0.2910 ms_most=4.9369']), ]
    for name, rule, T in P:
        v, f, miss = judge(T, [], M, need, walks, mute); ok = v == 'FAIL' and rule in f; fails += not ok
        print('plant %-18s -> %-4s %-40s %s' % (name, v, ' '.join(f), 'caught' if ok else 'NOT CAUGHT (want %s)' % rule))
    v, f, miss = judge(clean[:-1], [], M, need, walks, mute); ok = v == 'INCONCLUSIVE' and miss == ['cost']; fails += not ok; print('plant %-18s -> %-4s %s' % ('no cost line', v, 'caught' if ok else 'NOT CAUGHT'))
    print('CREW_JUDGE plants: %s' % ('all %d caught' % (len(P) + 1) if not fails else '%d WRONG' % fails)); return 1 if fails else 0


def ids_of(L):
    ids, now = {}, []
    for l in L:
        m = SHIP.search(l)
        if m: ids[m[2]] = m[3]
        q = re.search(r'ship=(\w{8})', l); now.append(ids.get(q[1], '') if q else '')
    return now


def stand(L):
    first = {}
    def one(l):
        if 'kind=W' not in l: return l
        sh = re.search(r'ship=(\w{8})', l)[1]; p = re.search(r'x=\S+ y=\S+ z=\S+', l)[0]; return re.sub(r'x=\S+ y=\S+ z=\S+', first.setdefault(sh, p), l)
    return [one(l) for l in L]


def jump(L):
    n = [0]
    def one(l):
        if 'kind=W' not in l or 'ship=21000003' not in l: return l
        n[0] += 1; return re.sub(r'z=(\S+)', lambda m: 'z=%.2f' % (float(m[1]) + (25.0 if n[0] % 2 else 0.0)), l)
    return [one(l) for l in L]


def costs(runs):
    "frame ms of flights of the cost scene: median of the renderer's windows (time_frames=100) after the first two in the mission"
    for r in runs:
        lines, _ = read(r); k = next((i for i, l in enumerate(lines) if 'CREW cam' in l or 'MISSION first simulated frame' in l), 0); ms, own, fig, ren, dr = [], [], [], [], []
        for l in lines[k:]:
            m = re.search(r'ring: frame \d+: \S+ frames a second, (\S+) ms a frame, slowest \S+ (\S+) ms of it in the renderer.*?, (\d+) draws', l)
            if m and int(m[3]) > 500: ms.append(float(m[1])); ren.append(float(m[2])); dr.append(int(m[3]))
            m = re.search(r'(\d+) post figures shown \(most in a frame (\d+)\).*? calls, (\S+) ms a frame \(most (\S+?)\)', l)
            if m: own.append((float(m[3]), float(m[4]))); fig.append(int(m[2]))
        ms = ms[2:]; q = np.percentile(ms, [25, 50, 75]) if ms else [np.nan] * 3
        print('%-10s frame %.2f ms (median of %d windows, quarters %.2f .. %.2f), %.2f in the renderer, %d draws; deck_crew %s; men in a frame %s' % (r, q[1], len(ms), q[0], q[2], np.median(ren[2:] or [0]), np.median(dr[2:] or [0]), ' '.join('%.4f ms (most %.3f)' % o for o in own) or 'no line', fig))
    return 0


def main(a):
    if not a: print(__doc__); return 2
    if a[0] == '--costs': return costs(a[1:])
    M = Models()
    if '--plant' in a: return plants(M)
    need = a[a.index('--need') + 1].split(',') if '--need' in a else []; planted = int(a[a.index('--planted') + 1]) if '--planted' in a else 0
    lines, more = read(a[0]); walks = walks_table()
    said = next((int(m[1]) for m in (re.search(r'deck_crew: .*places of (\d+) classes', l) for l in lines) if m), None)
    if walks is None or (said is not None and said != len(walks)):                 # a program built with another table
        print('walks per class from the log: the program has places of %s classes, the table file %s' % (said, 'is not there' if walks is None else 'has %d' % len(walks)))
        walks = {int(m[1]): int(m[2]) for m in (re.search(r'deck_crew: walkers: class \w+ \(VehicleClass (\d+)\) gets (\d+)', l) for l in lines) if m}
    v, failed, missing = judge(lines, more, M, need, walks)
    if planted:
        hit = [r for r in PLANTED[planted] if r in failed]; print('CREW PLANT %d %s: want %s to FAIL, failed: %s' % (planted, 'CAUGHT' if hit else 'NOT CAUGHT', ' or '.join(PLANTED[planted]), ' '.join(failed) or 'none')); return 0 if hit else 1
    print('CREW %s%s%s' % (v, ': ' + ' '.join(failed) if failed else '', ' (not seen: %s)' % ' '.join(missing) if missing else '')); return {'PASS': 0, 'FAIL': 1}.get(v, 2)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
