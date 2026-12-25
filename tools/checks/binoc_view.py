# binoc_view.py - check: with the binoculars up, nothing of the own ship stands in front of the eye, and the eye stays on the line of sight
# (the reticle points where the shells go). Owner 23.12 (D:\BSP_work\ops\binoc_blocked.webp): on many big ships the binocular view was filled
# by the own superstructure (an IJN pagoda while aiming at HMS Exeter 8.4 km away).
#
# Where the eye is (src/game/camera/camera64/cam_ship.h CaptainPlace, cam_mover.h ApplyZoom; the exe's 0x432ED0 / 0x42C610):
#   the captain camera stands on a seat behind the ship, (ship x, CameraMinHeight, ship z) - SeatOffset(view): the view direction cut into its part
#   along the heading (x CameraDistanceFront), across (x CameraDistanceSide) and up (x CameraDistanceVertical), all x ShipCamera.LengthMult.
#   Yamato: 240 m behind the ship's origin, 40 m over the sea, looking forward: the pagoda (top 44 m) is in the middle of the view.
#   Raising the binoculars moves the eye ALONG THE LINE OF SIGHT by ZoomOffset (1.25) x the level length of that offset (Yamato 300 m: 60 m
#   ahead of the origin, past the bridge, over turret 1). [scale] binoc_offset=0 (scale study 10.12, je -> jmp at 0x42C61D) switched that move
#   off, so the eye stayed on the seat behind the superstructure: this is the owner's picture.
#   The move keeps the line of sight: the same ray from the screen centre (Camera_PickWorldPointOnHorizontalPlane 0x43A290 picks the aim point
#   along it), so aim, reticle, range and ballistics are the same with and without it.
#
# What is tested, per playable ship class (Type BattleShip, Cruiser, Destroyer, MotherShip, Submarine, TorpedoBoat with a model):
#   eyes   the real camera steps (src/x64/clean/tests/binoc_view/binoc_view_test.cpp includes cam_ship.h) place the eye for the class's seat, ship at
#          the origin heading +z, binoculars up, zoom move on or off as the ini sets it ([scale] enabled / binoc_offset, the rule of
#          tools/lifter/patches/image.py 'scale_offset' and dll/features/inner_patch.inc), view yaw -60..+60 deg from the bow (the forward 120 deg),
#          pitch 0 (the horizon).
#   view   the binocular frame at every zoom level (FOV 40 deg x 1, 1/2, 1/4, 1/8: [scale] binoc_levels 3 with binoc_zoom 0.125; 16:9), COLS x ROWS rays,
#          counted where the ray is above the sea 2 km away (below that the own bow / hull may show at the bottom, as it should: context).
#          Own geometry = the class model's LOD0 meshes (no LOD4 / fizika / roncs / nolod / wires) and the device models on their platform slots
#          (turrets at rest), as 0.5 m voxels; a ray is blocked when it meets one before it leaves the ship's box.
#   FAIL   a frame with more than MAX_BLOCKED of its counted rays blocked, or the centre ray (the reticle) blocked, or the eye inside the own ship.
#   aim    for pitch -4..+4 deg the eye with the binoculars up lies on the seat's line of sight (< 1 cm) and looks the same way: FAIL otherwise.
#   python -B tools/checks/binoc_view.py [--game DIR] [--classes 59,60] [-v]   exit 0 = ok, 1 = findings, 2 = INFRA (no game data / compiler)
#   python -B tools/checks/binoc_view.py --classes 59,7 --picture OUT.png   offline before / after pictures of the binocular frame (own ship only)
#   python -B tools/checks/binoc_view.py --plant   the check, then plants that must FAIL: the zoom move off (binoc_offset=0, the owner's picture),
#                                                   the submarine step without ZoomOffset (Typhoon, Kilo), a tower 15 m ahead of the eye,
#                                                   an eye lifted 2 m off the line of sight
import math, os, re, subprocess, sys
import numpy as np

R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(R, 'tools', 'mod', 'validate'))
import mmodio  # noqa: E402

GAMES = [os.path.join(R, 'assets'), r'C:\BSP\BSP_Source\assets', os.path.expanduser('~/bsp/assets')]
INI = os.path.join(R, 'config', 'game', 'bsp_ultra.ini')
HARNESS = os.path.join(R, 'src', 'x64', 'clean', 'tests', 'binoc_view', 'binoc_view_test.cpp')
TYPES = {'BattleShip', 'Cruiser', 'Destroyer', 'MotherShip', 'Submarine', 'TorpedoBoat'}
SKIP = re.compile(r'LOD4|fizika|roncs|nolod|wire|:ded$', re.I)           # not solid: physics / wreck states / effect meshes / rigging lines
YAWS = (-60.0, 60.0, 5.0)                                                 # the forward 120 deg
FOV = 40.0                                                                # tables/globals.lua FOVs.Ship
LEVELS = (1.0, 0.5, 0.25, 0.125)                                          # raised, then the binoc_levels 2x 4x 8x
ASPECT = 16.0 / 9.0
COLS, ROWS = 32, 18
CELL = 0.5
SEA_FAR = 2000.0                                                          # rays below the sea at this distance are not counted (own hull at the bottom)
MAX_BLOCKED = 0.03                                                        # X: at most 3 % of a frame's counted rays on own geometry
NEAR = 1.5                                                                # lens.h binocularNear


def read(p): return open(p, encoding='latin-1').read()


def tables(game):
    "the data tables: assets/tables in the repository's layout, scripts/datatables in an installed game folder"
    t = os.path.join(game, 'tables')
    return t if os.path.isdir(t) else os.path.join(game, 'scripts', 'datatables')


def find_game(arg):
    for g in ([arg] if arg else GAMES):
        if g and os.path.isfile(os.path.join(tables(g), 'autoload', 'vehicleclasses.lua')): return g
    return None


def ci_path(game, rel):
    cur = game
    for part in re.split(r'[\\/]', rel):
        if not os.path.isdir(cur): return None
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()]
        if not hit: return None
        cur = os.path.join(cur, hit[0])
    return cur if os.path.isfile(cur) else None


def ini_value(text, section, key, default):
    sec = re.search(r'^\[%s\][^\n]*\n(.*?)(?=^\[|\Z)' % re.escape(section), text, re.M | re.S)
    m = re.search(r'^%s\s*=\s*([^\s;]+)' % re.escape(key), sec.group(1), re.M) if sec else None
    return float(m.group(1)) if m else default


def zoom_moves(ini_text):
    "the binoculars move the eye along the line of sight unless [scale] enabled=1 binoc_offset=0 (image.py scale_offset / inner_patch.inc 0x42C61D)"
    return not (ini_value(ini_text, 'scale', 'enabled', 0) and not ini_value(ini_text, 'scale', 'binoc_offset', 1))


def ship_camera(game):
    t = read(os.path.join(tables(game), 'shipglobals.lua'))
    blk = re.search(r'ShipGlobals\["ShipCamera"\]\s*=\s*\{(.*?)\}', t, re.S).group(1)
    num = lambda k, d: float(re.search(r'\["%s"\]\s*=\s*([-\d.]+)' % k, blk).group(1)) if re.search(r'\["%s"\]' % k, blk) else d
    return num('LengthMult', 1.0), num('ZoomOffset', 1.25)


def blocks(text, name):
    starts = [(m.start(), int(m.group(1))) for m in re.finditer(r'^%s\[(\d+)\]\s*=' % name, text, re.M)]
    for i, (s, n) in enumerate(starts):
        yield n, text[s:starts[i + 1][0] if i + 1 < len(starts) else len(text)]


def device_meshes(game):
    out = {}
    for rel in ('classtables/arcade/deviceclasses.lua', 'classtables/zz_iowa_abl_devices.lua'):
        p = os.path.join(tables(game), rel)
        if not os.path.isfile(p): continue
        for n, b in blocks(read(p), r'(?:ArcadeTable|DeviceClass)'):
            m = re.search(r'^\t\["Mesh"\]\s*=\s*(?:Platform\(\s*)?"([^"]+)"', b, re.M)
            if m: out[n] = m.group(1)
    return out


def ship_classes(game):
    out = []
    for cid, b in blocks(read(os.path.join(tables(game), 'autoload', 'vehicleclasses.lua')), 'VehicleClass'):
        typ = re.search(r'^\t\["Type"\]\s*=\s*"(\w+)"', b, re.M)
        mesh = re.search(r'^\t\["Mesh"\]\s*=\s*(?:Platform\(\s*)?"([^"]+)"', b, re.M)
        if not typ or typ.group(1) not in TYPES or not mesh: continue
        def num(k, d):
            m = re.search(r'^\t\["%s"\]\s*=\s*([-\d.]+)' % k, b, re.M)
            return float(m.group(1)) if m else d
        name = re.search(r'^\t\["Name"\]\s*=\s*"([^"]*)"', b, re.M)
        length = num('Length', 100.0)
        front = num('CameraDistanceFront', length)                            # 0x6D5... reader (lanec_script/xscript831840_lc1g_01.cpp): defaults
        cch = num('CaptainCameraHeight', 10.0)
        plat = re.search(r'^\t\["Platforms"\]\s*=\s*\n\t\{(.*?)^\t\}', b, re.M | re.S)
        guns = {}
        if plat:
            for k, pb in blocks(plat.group(1).replace('\n\t\t[', '\nP['), 'P'):
                g = re.search(r'\["Gun"\]\s*=\s*\{\s*\[1\]\s*=\s*(\d+)', pb)
                if g: guns[k] = int(g.group(1))
        out.append(dict(id=cid, type=typ.group(1), name=name.group(1) if name else '?', mesh=mesh.group(1), length=length,
                        along=front, aside=num('CameraDistanceSide', front), up=num('CameraDistanceVertical', front),
                        eye=num('CameraMinHeight', cch), height=cch, guns=guns))
    return out


# ---------------------------------------------------------------- geometry
def lod0_tris(m, item):
    "LOD0 triangles of an item, in its own frame"
    out = []
    for r in item['res']:
        c = m.resources[r]
        if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue        # matrixindexedmesh: the hull of some old models (Soryu, Akagi, I-400, PT boats)
        st, idx, subs, lods, _ = mmodio.mesh_parts(c)
        js = range(lods[0][2], lods[0][3] + 1) if lods else range(len(subs))
        for j in js:
            s = subs[j]
            if s['tc'] == 0: continue
            _, at, _, _ = mmodio.decode_stream(*st[s['stream']])
            P = at['p'][:, :3]; T = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(np.int64)
            T = T[(T < len(P)).all(1)]
            V = P[T]
            area = np.linalg.norm(np.cross(V[:, 1] - V[:, 0], V[:, 2] - V[:, 0]), axis=1)
            out.append(V[area > 1e-6])                                         # a triangle with two equal corners draws nothing (Jap_PT's stays are such)
    return out


def placed(V, M): return (np.c_[V.reshape(-1, 3), np.ones(V.size // 3)] @ M)[:, :3].reshape(V.shape)


CACHE = os.path.join(R, 'out', 'obj_t', 'binoc_view', 'points')


def sample(V, spacing=CELL * 0.5):
    "points on the triangles V (n, 3, 3), no two neighbours farther apart than spacing, snapped to spacing / 2 and made unique"
    e = np.linalg.norm(V - np.roll(V, 1, 1), axis=2).max(1)
    n = np.maximum(1, np.ceil(e / spacing)).astype(int)
    out = []
    for k in np.unique(n):
        T = V[n == k]
        i, j = np.meshgrid(np.arange(k + 1), np.arange(k + 1), indexing='ij'); keep = (i + j) <= k
        u, v = (i[keep] / k)[None, :, None], (j[keep] / k)[None, :, None]
        step = max(1, 400000 // u.shape[1])
        for s in range(0, len(T), step):
            A = T[s:s + step]
            Q = A[:, None, 0] + u * (A[:, None, 1] - A[:, None, 0]) + v * (A[:, None, 2] - A[:, None, 0])
            out.append(np.unique(np.round(Q.reshape(-1, 3) / (spacing / 2)).astype(np.int32), axis=0))
    return (np.unique(np.concatenate(out), axis=0) * (spacing / 2)).astype(np.float32) if out else np.zeros((0, 3), np.float32)


_models = {}
def model(path):
    "solid points of a model (its frame) and its slots; cached on disk by file size and time"
    if path in _models: return _models[path]
    st = os.stat(path)
    key = os.path.join(CACHE, '%s_%d_%d.npz' % (re.sub(r'\W', '_', os.path.relpath(path, os.path.dirname(os.path.dirname(path)))), st.st_size, int(st.st_mtime)))
    try:
        z = np.load(key); pts = z['pts']; slots = {int(k): z['slots'][i, 1:] for i, k in enumerate(z['slots'][:, 0])}
    except (OSError, KeyError, ValueError):
        m = mmodio.Model(path)
        tris = [placed(V, d['w']) for d in m.items if not SKIP.search(d['name']) for V in lod0_tris(m, d)]
        pts = sample(np.concatenate(tris)) if tris else np.zeros((0, 3), np.float32)
        slots = {}
        for a in m.aux():
            if a['kind'].lower() == 'slot': slots.setdefault(a['num'], a['pts'][0])
        os.makedirs(CACHE, exist_ok=True)
        np.savez_compressed(key, pts=pts, slots=np.array([[k] + list(v) for k, v in slots.items()], np.float64).reshape(-1, 4))
    _models[path] = (pts, slots)
    return _models[path]


def ship_points(game, c, devices):
    path = ci_path(game, c['mesh'])
    if not path: return None, 'model %s missing' % c['mesh']
    P, slots = model(path)
    parts, missing = [P], []
    for k, dev in sorted(c['guns'].items()):
        dp = ci_path(game, devices[dev]) if devices.get(dev) else None
        if k not in slots or not dp:
            missing.append(k); continue
        D, _ = model(dp)
        if len(D): parts.append(D + np.asarray(slots[k], np.float32))
    return np.concatenate(parts), ('no slot/model for platforms %s' % missing[:6] if missing else '')


class Voxels:
    def __init__(self, P, cell=CELL):
        self.cell = cell
        self.lo = P.min(0) - 1.0; self.hi = P.max(0) + 1.0
        self.shape = np.ceil((self.hi - self.lo) / cell).astype(int) + 1
        self.occ = np.zeros(self.shape, bool)
        self.mark(P)

    def mark(self, Q):
        q = np.floor((Q - self.lo) / self.cell).astype(int)
        q = q[((q >= 0) & (q < self.shape)).all(1)]
        self.occ[q[:, 0], q[:, 1], q[:, 2]] = True

    def solid(self, P):
        q = np.floor((P - self.lo) / self.cell).astype(int)
        ok = ((q >= 0) & (q < self.shape)).all(-1)
        q = np.where(ok[..., None], q, 0)
        return ok & self.occ[q[..., 0], q[..., 1], q[..., 2]]

    def span(self, E, D):
        "where each ray enters and leaves the box (enter > leave: it misses)"
        with np.errstate(divide='ignore', invalid='ignore'):
            t1 = (self.lo - E) / D; t2 = (self.hi - E) / D
        lo = np.where(np.isfinite(t1), np.minimum(t1, t2), -np.inf).max(-1)
        hi = np.where(np.isfinite(t1), np.maximum(t1, t2), np.inf).min(-1)
        return np.maximum(lo, NEAR), np.minimum(hi, 800.0)

    def first_hit(self, E, D, step=0.25):
        "per ray: True when own geometry is met between NEAR and where the ray leaves the ship's box"
        t0, t1 = self.span(E, D)
        hit = np.zeros(len(D), bool)
        live = np.where(t1 > t0)[0]
        if not len(live): return hit
        top = float((t1 - t0)[live].max())
        for a in np.arange(0, top + step, 256 * step):
            k = a + np.arange(256) * step
            t = t0[live, None] + k[None, :]
            P = E[None, None, :] + D[live, None, :] * t[..., None]
            hit[live] |= (self.solid(P) & (t <= t1[live, None])).any(1)
        return hit


def frame(E, g, level):
    "rays of the binocular frame: COLS x ROWS over FOV x level (vertical), 16:9, around the forward g; the centre ray last"
    g = g / np.linalg.norm(g)
    right = np.cross([0.0, 1.0, 0.0], g); right /= np.linalg.norm(right)
    up = np.cross(g, right)
    h = math.tan(math.radians(FOV * level) / 2)
    u = (np.arange(COLS) + 0.5) / COLS * 2 - 1; w = (np.arange(ROWS) + 0.5) / ROWS * 2 - 1
    U, W = np.meshgrid(u * h * ASPECT, w * h, indexing='ij')
    D = g[None] + U.reshape(-1, 1) * right[None] + W.reshape(-1, 1) * up[None]
    D = np.vstack([D, g[None]])
    return D / np.linalg.norm(D, axis=1, keepdims=True)


# ---------------------------------------------------------------- eyes from the camera code
def harness():
    out = os.path.join(R, 'out', 'obj_t', 'binoc_view'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'binoc_view_test' + ('.exe' if os.name == 'nt' else ''))
    srcs = [HARNESS, os.path.join(R, 'src', 'game', 'camera', 'camera64', 'cam_ship.h'), os.path.join(R, 'src', 'game', 'camera', 'camera64', 'cam_mover.h'),
            os.path.join(R, 'src', 'game', 'camera', 'camera64', 'cam_math.h')]
    if os.path.exists(exe) and os.path.getmtime(exe) > max(os.path.getmtime(s) for s in srcs): return exe, None
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(R, 'tools', 'build'))
        try:
            import toolchain
            cl, env = toolchain.tool('cl.exe'), toolchain.env()
        except SystemExit as e: return None, 'no compiler: %s' % e
        r = subprocess.run([cl, '/nologo', '/std:c++20', '/EHsc', '/O2', '/W4', '/WX', '/fp:precise', '/Fo' + out + '\\', '/Fe' + exe, HARNESS], env=env, capture_output=True)
        if r.returncode: return None, r.stdout.decode('mbcs', 'replace')[-3000:]
    else:
        r = subprocess.run(['c++', '-std=c++20', '-O2', '-Wall', '-Werror', '-o', exe, HARNESS], capture_output=True)
        if r.returncode: return None, r.stderr.decode('utf-8', 'replace')[-3000:]
    return exe, None


EXE_SHIP = os.path.join(R, 'src', 'game', 'features', 'camera64_exe_ship.h')
GIVES = 'in.zoomPerOffset = M<float>(Settings() + 0x450);'


def given(text):
    "which camera steps the exe side hands ShipCamera.ZoomOffset (camera64_exe_ship.h ReadIn of CaptainIn / SubmarineIn)"
    out = {}
    for kind, name in (('c', 'CaptainIn'), ('s', 'SubmarineIn')):
        m = re.search(r'inline void ReadIn\(cam64::%s& in[^)]*\) \{(.*?)\n\}' % name, text, re.S)
        out[kind] = bool(m and GIVES in m.group(1))
    return out


def eyes(exe, classes, scale, per_offset, moves, yaws=YAWS, pitches=(0.0,), gives=None):
    gives = gives or given(read(EXE_SHIP))
    kind = lambda c: 's' if c['type'] == 'Submarine' else 'c'
    lines = ''.join('%d %s %g %g %g %g %g %g %d\n' % (c['id'], kind(c), c['along'], c['aside'], c['up'], c['eye'], c['height'], c['length'], gives[kind(c)])
                    for c in classes)
    r = subprocess.run([exe, '%g' % scale, '%g' % per_offset, '1' if moves else '0', '%g' % yaws[0], '%g' % yaws[1], '%g' % yaws[2]] + ['%g' % p for p in pitches],
                       input=lines, capture_output=True, text=True)
    if r.returncode: raise SystemExit('binoc_view: harness failed: ' + r.stderr)
    out = {}
    for l in r.stdout.split('\n'):
        if not l.strip(): continue
        v = l.split(); cid = int(v[0]); f = [float(x) for x in v[1:]]
        out.setdefault(cid, []).append(dict(yaw=f[0], pitch=f[1], seat=np.array(f[2:5]), seatf=np.array(f[5:8]), eye=np.array(f[8:11]), f=np.array(f[11:14])))
    return out


def aim_findings(poses, tol=0.01):
    bad = []
    for cid, ps in poses.items():
        for p in ps:
            d = p['eye'] - p['seat']; s = float(d @ p['seatf'])
            off = float(np.linalg.norm(d - s * p['seatf']))
            if off > tol or float(p['f'] @ p['seatf']) < 0.999999 or s < -tol:
                bad.append('class %d yaw %+.0f pitch %+.1f: binocular eye %.3f m off the line of sight (along %.1f m)' % (cid, p['yaw'], p['pitch'], off, s))
                break
    return bad


def one_class(job):
    "(class, its poses, devices, game, tower) -> (finding or None, infra or None, worst, centre, why)"
    c, ps, devices, game, tower = job
    V, why = ship_points(game, c, devices)
    if V is None or not len(V): return None, 'class %d %s: %s' % (c['id'], c['name'], 'no solid LOD0 mesh in %s' % c['mesh'] if V is not None else why), None, None, why
    if tower:                                                               # plant: a 4 m wide tower 15 m ahead of the eye looking over the bow, 10 m higher than it
        ps = [p for p in ps if abs(p['yaw']) < 1e-3]
        E, g = ps[0]['eye'], ps[0]['f'] / np.linalg.norm(ps[0]['f'])
        right = np.cross([0, 1, 0], g); right /= np.linalg.norm(right)
        X, Y = np.meshgrid(np.arange(-2, 2.01, 0.25), np.arange(0, E[1] + 10, 0.25))
        base = (E + g * 15.0) * np.array([1, 0, 1])
        V = np.concatenate([V, (base[None] + X.reshape(-1, 1) * right[None] + Y.reshape(-1, 1) * np.array([[0, 1, 0]])).astype(V.dtype)])
    vox = Voxels(V)
    worst = (0.0, None, None); centre = []; inside = []
    for p in ps:
        E = p['eye'].copy()
        if vox.solid(E[None])[0]: inside.append(p['yaw'])
        for lv in LEVELS:
            D = frame(E, p['f'], lv)
            count = D[:, 1] >= -E[1] / SEA_FAR
            count[-1] = True
            hit = vox.first_hit(E, D)
            frac = float((hit & count).sum()) / max(1, int(count.sum()))
            if hit[-1]: centre.append((p['yaw'], lv))
            if frac > worst[0]: worst = (frac, p['yaw'], lv)
    bad = None
    if worst[0] > MAX_BLOCKED or centre or inside:
        bad = 'class %d %s (%s): worst frame %.1f %% blocked (yaw %s, level x%s)%s%s' % (
            c['id'], c['name'], c['type'], 100 * worst[0], worst[1], worst[2] and round(1 / worst[2]),
            ', reticle blocked at yaw/level %s' % centre[:4] if centre else '', ', eye inside the ship at yaw %s' % inside[:4] if inside else '')
    return bad, None, worst, centre, why


def view_findings(game, classes, poses, devices, verbose=False, tower=False, out=print):
    jobs = [(c, poses.get(c['id'], []), devices, game, tower) for c in classes]
    if len(jobs) > 4:
        from concurrent.futures import ProcessPoolExecutor
        with ProcessPoolExecutor(max_workers=max(1, min(8, (os.cpu_count() or 2) - 1))) as ex: res = list(ex.map(one_class, jobs, chunksize=2))
    else: res = [one_class(j) for j in jobs]
    bad, infra, rows = [], [], []
    for c, (b, i, worst, centre, why) in zip(classes, res):
        if i: infra.append(i); continue
        rows.append((c, worst, centre, why))
        if b: bad.append(b)
        if verbose:
            out('%-4d %-34s %-10s eye %5.0f m  worst %5.1f %% (yaw %+4s, x%s)  reticle %s %s' % (
                c['id'], c['name'][:34], c['type'], c['eye'], 100 * worst[0], worst[1], worst[2] and round(1 / worst[2]),
                'clear' if not centre else 'BLOCKED', why))
    return bad, infra, rows


def run(game, ids=None, moves=None, verbose=False, tower=False, lift=0.0, out=print, exe_ship=None):
    ini = read(INI)
    if moves is None: moves = zoom_moves(ini)
    scale, per_offset = ship_camera(game)
    classes = [c for c in ship_classes(game) if not ids or c['id'] in ids]
    exe, err = harness()
    if not exe: out('INFRA binoc_view: harness does not build:\n' + err); return 2
    gives = given(exe_ship if exe_ship is not None else read(EXE_SHIP))
    if not gives['c']: out('FAIL binoc_view: camera64_exe_ship.h ReadIn(CaptainIn) lost "%s" (the captain eye would not move)' % GIVES)
    poses = eyes(exe, classes, scale, per_offset, moves, gives=gives)
    aim = eyes(exe, classes, scale, per_offset, moves, yaws=(-180.0, 180.0, 15.0), pitches=(-4.0, -1.0, 0.0, 1.0, 4.0), gives=gives)
    if lift:
        for ps in aim.values():
            for p in ps: p['eye'] = p['eye'] + np.array([0.0, lift, 0.0])
    bad = aim_findings(aim) + ([] if gives['c'] else ['captain step gets no ZoomOffset'])
    vb, infra, rows = view_findings(game, classes, poses, device_meshes(game), verbose, tower, out)
    bad += vb
    for b in bad: out('FAIL ' + b)
    for i in infra: out('INFRA ' + i)
    out('binoc_view: %d ship classes, zoom move %s, %d findings, %d without data -> %s' % (
        len(classes), 'on' if moves else 'OFF ([scale] binoc_offset=0)', len(bad), len(infra), 'FAIL' if bad else ('INFRA' if not rows else 'ok')))
    return 1 if bad else (2 if not rows else 0)


def plants(game):
    silent = lambda s: None
    probe = [59]                                                            # Yamato 1942: the owner's picture
    no_sub = read(EXE_SHIP).replace('    ' + GIVES + '\n    if (M<u32>(cam + 0x40C)', '    if (M<u32>(cam + 0x40C)')
    results = [('zoom move off (binoc_offset=0)', run(game, probe, moves=False, out=silent)),
               ('submarine zoom = ZoomOffset x Length (exe)', run(game, [974, 987], moves=True, out=silent, exe_ship=no_sub)),
               ('tower ahead of the eye', run(game, probe, moves=True, tower=True, out=silent)),
               ('eye lifted off the line of sight', run(game, probe, moves=True, lift=2.0, out=silent))]
    missed = [n for n, rc in results if rc != 1]
    for n, rc in results: print('plant %-34s -> %s' % (n, 'caught' if rc == 1 else 'NOT CAUGHT (exit %d)' % rc))
    return missed


def picture(game, ids, out, views=((0.0, 1.0), (0.0, 0.125), (-20.0, 0.125)), w=320, h=180):
    "offline before / after pictures: per class one row, the binocular frame with zoom move off | on for each (yaw, level); own ship grey by distance"
    from PIL import Image, ImageDraw
    scale, per_offset = ship_camera(game)
    classes = [c for i in ids for c in ship_classes(game) if c['id'] == i]
    exe, err = harness()
    if not exe: raise SystemExit(err)
    devices = device_meshes(game)
    poses = {m: eyes(exe, classes, scale, per_offset, m, yaws=(-20.0, 0.0, 20.0)) for m in (False, True)}
    sheet = Image.new('RGB', (w * len(views) * 2, (h + 18) * len(classes) + 22), (16, 16, 16))
    d = ImageDraw.Draw(sheet)
    d.text((6, 5), 'binoc_view offline: own ship (grey, darker = nearer) in the binocular frame; per view: zoom move OFF (before) | ON (after)', fill=(255, 255, 0))
    for r, c in enumerate(classes):
        V, _ = ship_points(game, c, devices); vox = Voxels(V)
        for v, (yaw, lv) in enumerate(views):
            for m in (False, True):
                p = next(q for q in poses[m][c['id']] if abs(q['yaw'] - yaw) < 1e-3)
                E, g = p['eye'], p['f'] / np.linalg.norm(p['f'])
                right = np.cross([0.0, 1.0, 0.0], g); right /= np.linalg.norm(right); up = np.cross(g, right)
                t = math.tan(math.radians(FOV * lv) / 2)
                U, W = np.meshgrid((np.arange(w) + 0.5) / w * 2 - 1, 1 - (np.arange(h) + 0.5) / h * 2)
                D = g[None] + (U * t * w / h).reshape(-1, 1) * right[None] + (W * t).reshape(-1, 1) * up[None]
                D /= np.linalg.norm(D, axis=1, keepdims=True)
                hit, dist = np.zeros(len(D), bool), np.full(len(D), np.inf)
                t0, t1 = vox.span(E, D)
                for a in np.arange(0, 900, 0.5):                              # first hit distance, coarse (0.5 m)
                    live = (~hit) & (t0 + a <= t1)
                    if not live.any(): break
                    P = E[None] + D[live] * (t0[live] + a)[:, None]
                    s = vox.solid(P); idx = np.where(live)[0][s]
                    hit[idx] = True; dist[idx] = t0[idx] + a
                sky = D[:, 1] > -E[1] / 20000.0
                img = np.where(sky[:, None], [[170, 190, 210]], [[40, 70, 100]]).astype(float)
                shade = np.clip(60 + dist / 3.0, 60, 220)
                img[hit] = shade[hit, None]
                im = Image.fromarray(img.reshape(h, w, 3).astype(np.uint8))
                x0, y0 = (v * 2 + m) * w, 22 + r * (h + 18)
                sheet.paste(im, (x0, y0 + 18))
                frac = hit.reshape(h, w)[:, :].mean()
                d.text((x0 + 4, y0 + 3), '%s %d %s yaw %+.0f x%d %s: %.0f %% own' % ('AFTER ' if m else 'BEFORE', c['id'], c['name'][:16], yaw, round(1 / lv), 'on' if m else 'off', 100 * frac), fill=(255, 255, 255))
                d.line([x0 + w // 2 - 6, y0 + 18 + h // 2, x0 + w // 2 + 6, y0 + 18 + h // 2], fill=(255, 0, 0)); d.line([x0 + w // 2, y0 + 12 + h // 2, x0 + w // 2, y0 + 24 + h // 2], fill=(255, 0, 0))
    sheet.save(out)
    print('binoc_view: picture', out)


def main():
    a = sys.argv[1:]
    game = find_game(a[a.index('--game') + 1] if '--game' in a else None)
    if not game: print('INFRA binoc_view: no game data (tables/ or scripts/datatables/ autoload/vehicleclasses.lua) in %s' % GAMES); return 2
    ids = {int(x) for x in a[a.index('--classes') + 1].split(',')} if '--classes' in a else None
    if '--picture' in a: picture(game, [int(x) for x in a[a.index('--classes') + 1].split(',')], a[a.index('--picture') + 1]); return 0
    moves = {'on': True, 'off': False}[a[a.index('--moves') + 1]] if '--moves' in a else None   # exploring: override the ini
    rc = run(game, ids, moves, verbose='-v' in a)
    if '--plant' in a and rc != 2:
        missed = plants(game)
        if missed: print('FAIL binoc_view: plants not caught: %s' % missed); return 1
        print('binoc_view: %d plants caught' % 4)
    return rc


if __name__ == '__main__':
    sys.exit(main())
