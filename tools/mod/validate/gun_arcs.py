"""gun_arcs.py - no gun of a ship may fire through its own ship (owner 25.12: the Perry's 76 mm shot through mast and funnel).

Why data: the game's line of fire (729670 / own/weapons/sight/sight.cpp isBlocked) asks for ground and for other units; it leaves the shooter itself
out. What keeps a gun off its own ship is only VehicleClass[n].Platforms[p].Windows (yaw / pitch ranges, Nofire = may turn, not fire).

  python -B gun_arcs.py survey  DATA.. --out DIR [--ships 985,..] [--jobs N]   measure; writes arcs.json, guns.tsv, ships.tsv
  python -B gun_arcs.py check   DATA.. [--ships ..] [--jobs N] [--allow TSV]    exit 1 when a gun can fire through its own ship,
                                                                                 or when its turret is stopped by its own pitch limits on the way
  python -B gun_arcs.py tables  DATA.. --out FILE        the class tables as JSON, for a machine without Lua (survey / check --tables FILE)
  python -B gun_arcs.py plant   DATA.. [--ships 985]                            the check must find the planted faults (exit 0 = all found)
DATA = game folders, the first one that has a file wins (overlay before game). Lua VM: BSP_LUA, D:/BSP_work/missionkit/lua/lua_vm64.exe, lua5.1, luajit.

Method. Ship: LOD0 triangles of the intact model (no wreck parts, no far meshes = notes lodp8-.. / visp50-.., no wires, no water effects), other mounts are not in it. Gun: slot frame x yaw x trunnion (the node
with the note 'barrel'), muzzles = aux 'fire'. For a yaw the ship is cut by the vertical plane through each muzzle line (and 15 cm to its sides); each cut
gives segments in (distance, height), each segment covers a range of elevations of the gun: those at which the line of its bore, which may lie above or
below the trunnion, goes through it. Not solid = shaders with holes (rails, nets), ropes, crew, water (SOFT). Only what lies beyond the muzzle
counts (nearer = 'barrel': reported, no fault). An elevation is blocked when at least 2 of the 3 cuts of one muzzle are; a blocked range thinner
than THIN degrees (rail, wire, aerial) is left out. The way is straight: the drop of a shell over the length of a ship is below 0.3 degrees at 400 m/s.
"""
import argparse, json, math, os, re, shutil, struct, subprocess, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
for _v in ('OPENBLAS_NUM_THREADS', 'OMP_NUM_THREADS', 'MKL_NUM_THREADS'): os.environ.setdefault(_v, '1')     # before numpy: its 100 threads for a 3 x 3 matrix only burn the machine
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio

STEP, THIN, SIDE, HALF = 5, 1.0, 0.15, 0.5           # degrees between bearings; thinnest range that counts; m beside the muzzle line; the game's half degree outside a window
SHIP_TYPES = None                                    # every VehicleClass with Platforms whose Mesh lies in models/ships
SKIP = re.compile(r'(lod[1-9]|roncs|ded$|dead|destroyed|wreck|underwater|prop|csavar|rudder|korm|zaszlo|flag|kotel|rope|shadow|_sdc|water(flow|distortion)|wire|periscope)', re.I)
SOFT = re.compile(r'alpha|rope|foliage|soldier|water', re.I)      # shaders of what does not stop a shell: painted rails and nets, ropes, the crew, water
BULLET_FN = ('ARTILLERY', 'FLAK', 'MACHINEGUN')      # device Functions that send shells or bullets (LIGHTARTILLERY, LIGHTARTILLERYFLAK, AAMACHINEGUN ..)

LUA = r'''
local out = io.open(OUTFILE, "w")
local function num(v) return type(v) == "number" and string.format("%.6f", v) or "nil" end
local function shot(d)
  local b = type(d.Bullet) == "table" and d.Bullet[1]; b = type(b) == "table" and b.Bullet or b; local c = Bullets and Bullets[b]
  return type(c) == "table" and tostring(c.Type) or "?"
end
local function s(v) return tostring(v):gsub("[\t\r\n]", " ") end
for id, c in pairs(VehicleClass) do
  if type(c) == "table" and type(c.Platforms) == "table" then
    out:write("C\t", id, "\t", s(c.Name), "\t", s(c.Type), "\t", s(c.Mesh), "\t", s(c.Comment), "\n")
    for p, t in pairs(c.Platforms) do if type(t) == "table" then
      local dev = type(t.Gun) == "table" and (t.DefaultGun or t.Gun[1]) or t.DefaultGun
      out:write("P\t", p, "\t", s(t.Name), "\t", s(dev), "\t", s(t.MainPlatform), "\n")
      if type(t.Windows) == "table" then for w, q in ipairs(t.Windows) do
        out:write("W\t", w, "\t", num(q.MinHorzAngle), "\t", num(q.MaxHorzAngle), "\t", num(q.MinVertAngle), "\t", num(q.MaxVertAngle), "\t", s(q.Nofire), "\n")
      end end
    end end
  end
end
for id, d in pairs(DeviceClass) do if type(d) == "table" then
  out:write("D\t", id, "\t", s(d.Name), "\t", s(d.Function), "\t", s(d.Mesh), "\t", s(d.Type), "\t", shot(d), "\n")
end end
out:close()
'''
PRE = r'''
local real = loadstring or load
function DoFile(n) local k = n:lower():gsub("\\", "/"); local f = files[k]; if f then local ch, e = loadfile(f); if not ch then error(n .. ": " .. tostring(e)) end; return ch() end end
dofile = DoFile
function Platform(a) return a end
function PlatformCompatibility(a) return a end
function DEG(x) return x * math.pi / 180 end
function RAD(x) return x end
function KTS(x) return x * 0.514444 end
setmetatable(_G, {__index = function(_, k) return nil end})
'''


def vm():
    for p in (os.environ.get('BSP_LUA') or '', 'D:/BSP_work/missionkit/lua/lua_vm64.exe'):
        if p and os.path.isfile(p): return p
    return shutil.which('lua5.1') or shutil.which('luajit')


class Data:
    """the files of several game folders, the first one wins; names without regard to case"""
    def __init__(self, dirs):
        self.map = {}
        for d in dirs:
            for sub in ('scripts/global', 'scripts/datatables', 'models/ships', 'models/devices'):
                top = self.under(d, sub)
                if not top: continue
                for root, _, fs in os.walk(top):
                    rel = sub + root[len(top):].replace('\\', '/')
                    for f in fs: self.map.setdefault((rel + '/' + f).lower(), os.path.join(root, f))
    @staticmethod
    def under(d, sub):
        for part in sub.split('/'):
            hit = [x for x in os.listdir(d) if x.lower() == part] if os.path.isdir(d) else []
            if not hit: return None
            d = os.path.join(d, hit[0])
        return d
    def path(self, rel): return self.map.get(rel.replace('\\', '/').lower())


def tables(data, patch=None):
    """classes {id: dict(name, type, mesh, platforms {p: dict(name, dev, windows)})}, devices {id: dict(name, fn, mesh)} as the game's own Lua files make them"""
    if not vm(): raise SystemExit('gun_arcs: no Lua VM (BSP_LUA)')
    with tempfile.TemporaryDirectory() as d:
        d = d.replace('\\', '/'); lua = {k: v for k, v in data.map.items() if k.endswith('.lua')}
        rows = ',\n'.join('["%s"]="%s"' % (k, v.replace('\\', '/')) for k, v in lua.items())
        auto = sorted(k for k in lua if k.startswith('scripts/datatables/autoload/'))
        run = ['files={%s}' % rows, PRE, 'VehicleClass = {}; DeviceClass = {}; Bullets = {}']
        run += ['pcall(DoFile, "%s")' % n for n in ('scripts/global/luamw_init.lua', 'scripts/datatables/globals.lua', 'scripts/datatables/shipglobals.lua')]
        run += ['do local ok, e = pcall(DoFile, "%s"); if not ok then io.stderr:write("LUA %s: " .. tostring(e) .. "\\n") end end' % (n, n) for n in auto]
        run += [patch or '', 'OUTFILE = "%s/out.tsv"' % d, LUA]
        open(d + '/run.lua', 'w', encoding='latin-1').write('\n'.join(run))
        r = subprocess.run([vm(), d + '/run.lua'], capture_output=True, text=True, encoding='latin-1', timeout=300)
        if r.returncode or not os.path.isfile(d + '/out.tsv'): raise SystemExit('gun_arcs: Lua VM: ' + (r.stdout + r.stderr)[-600:])
        for l in r.stderr.splitlines(): print('gun_arcs:', l, file=sys.stderr)
        text = open(d + '/out.tsv', encoding='latin-1').read()
    classes, devices, c, p = {}, {}, None, None
    fl = lambda v: float(v) if v != 'nil' else 0.0
    for l in text.splitlines():
        f = l.split('\t')
        if f[0] == 'C': c = classes[int(float(f[1]))] = dict(name=f[2], type=f[3], mesh=f[4], comment=f[5], platforms={})
        elif f[0] == 'P': p = c['platforms'][int(float(f[1]))] = dict(name=f[2], dev=int(float(f[3])) if f[3] not in ('nil', 'false') else None, main=f[4] == 'true', windows=[])
        elif f[0] == 'W': p['windows'].append([math.degrees(fl(x)) for x in f[2:6]] + [f[6] == 'true'])
        elif f[0] == 'D': devices[int(float(f[1]))] = dict(name=f[2], fn=f[3], mesh=f[4], type=f[5], shot=f[6])
    return classes, devices


def notes(m, it): return [m.resources[r].data[4:].split(b'\0')[0].decode('latin1').lower() for r in it['res'] if m.resources[r].name == 'Note']


def ship_model(path):
    """(triangles n x 3 x 3 of the intact LOD0 in the ship's frame, their node names, slots {number: 4x4 row-vector frame})"""
    m = mmodio.Model(path); T, N, hidden = [], [], set()
    for i, it in enumerate(m.items):
        nm, ns = it['name'], notes(m, it)
        if it['parent'] in hidden: hidden.add(i); continue
        if SKIP.search(nm.split(':')[-1]) or 'damage2' in ns or ('fizika' in nm.lower() and 'ep_fizika' not in nm.lower()) or any(re.match(r'(vis|lod)p(?!100)\d', n) for n in ns):
            hidden.add(i); continue
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
            st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            use = range(lods[0][2], lods[0][3] + 1) if lods else range(len(subs))
            own = c.name.lower() == 'matrixindexedmesh'
            for j in use:
                s = subs[j]
                if not s['tc'] or SOFT.search(s['shader']): continue
                _, at, _, _ = mmodio.decode_stream(*st[s['stream']])
                P = at['p'][:, :3] if own else mmodio.xf(at['p'][:, :3], it['w'])[:, :3]
                t = P[idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)]
                T.append(t.astype('f8')); N += [nm] * len(t)
    slots = {}
    for a in m.aux():
        if a['kind'] == 'slot' and len(a['pts']) >= 3:
            o, x, z = a['pts'][:3]; x = x - o; z = z - o
            if not (np.linalg.norm(x) > 1e-3 and np.linalg.norm(z) > 1e-3): continue
            x /= np.linalg.norm(x); z /= np.linalg.norm(z); F = np.eye(4); F[0, :3], F[1, :3], F[2, :3], F[3, :3] = x, np.cross(z, x), z, o
            slots[a['num']] = F
    T = np.concatenate(T) if T else np.zeros((0, 3, 3)); N = np.array(N)
    ok = np.isfinite(T).all((1, 2)) & (np.abs(T) < 1000).all((1, 2))              # wreck pieces parked 1e5 m away
    names, ids = np.unique(N[ok], return_inverse=True); return T[ok], (names, ids.astype('i4')), slots


def gun_model(path):
    """trunnion and muzzles in the gun's frame at yaw 0, pitch 0: (pivot xyz, [muzzle xyz])"""
    m = mmodio.Model(path); piv = None
    for it in m.items:
        if 'barrel' in notes(m, it): piv = it['w'][3, :3].copy(); break
    fire = [(a['num'], a['pts'][0]) for a in m.aux() if a['kind'] == 'fire' and len(a['pts'])]
    muz = [p for _, p in sorted(fire, key=lambda t: t[0])]
    if piv is None: piv = np.array([0.0, muz[0][1], 0.0]) if muz else np.array([0.0, 1.0, 0.0])
    if not muz: muz = [piv + np.array([0, 0, 2.0])]
    return piv, muz


def merge(iv, gap=0.3):
    iv = sorted(iv); out = []
    for a, b in iv:
        if out and a <= out[-1][1] + gap: out[-1][1] = max(out[-1][1], b)
        else: out.append([a, b])
    return out


def cut(T, x0):
    """segments (z1, y1, z2, y2) where the plane x = x0 cuts the triangles T (n, 3, 3), and the index of each one's triangle"""
    d = T[:, :, 0] - x0; idx = np.where((d.min(1) < 0) & (d.max(1) >= 0))[0]
    if not len(idx): return np.zeros((0, 4)), idx
    V, d = T[idx], d[idx]; pts = np.full((len(idx), 3, 2), np.nan)
    for e, (a, b) in enumerate(((0, 1), (1, 2), (2, 0))):
        cr = (d[:, a] < 0) != (d[:, b] < 0); t = d[cr, a] / (d[cr, a] - d[cr, b])
        pts[cr, e] = V[cr, a, 1:] + (V[cr, b, 1:] - V[cr, a, 1:]) * t[:, None]          # (y, z)
    order = np.argsort(np.isnan(pts[:, :, 0]), axis=1, kind='stable')[:, :2]
    p = np.take_along_axis(pts, order[:, :, None], 1)
    return np.stack([p[:, 0, 1], p[:, 0, 0], p[:, 1, 1], p[:, 1, 0]], 1), idx


def seen(S, y0, z0, reach, bore=0.0):
    """elevation ranges of the segments beyond `reach` from the trunnion (z0, y0), and of those nearer; bore = m of the barrel's line above the trunnion:
    at elevation e it goes through the point at distance d seen under e + asin(bore / d) (a 40 mm: 16 cm = 3.8 degrees at the wall of its tub)"""
    if not len(S): return [], [], np.zeros(0, bool)
    a, b = S[:, :2] - (z0, y0), S[:, 2:] - (z0, y0)
    t = np.linspace(0, 1, 9)[None, :, None]; q = a[:, None] * (1 - t) + b[:, None] * t   # nine points of each segment (big deck triangles are long)
    dist = np.hypot(q[..., 0], q[..., 1]); el = np.degrees(np.arctan2(q[..., 1], q[..., 0]) - np.arcsin(np.clip(bore / np.maximum(dist, 1e-6), -1, 1))); front = q[..., 0] > 0.05
    far, near, used = [], [], np.zeros(len(S), bool)
    for m, out in ((front & (dist >= reach), far), (front & (dist < reach), near)):
        has = m.any(1); e = np.where(m, el, np.nan)[has]
        if len(e): out += np.stack([np.nanmin(e, 1), np.nanmax(e, 1)], 1).tolist()
        if out is far: used = m.any(1)
    return far, near, used


class Around:
    """the ship as seen from one gun: its triangles relative to the slot with their bearing and half width, so that a yaw looks only at the few in its way"""
    def __init__(self, T, names, F, piv, muz, low):
        self.text, names = names
        R = T - F[3, :3]; self.F, self.piv, self.muz = F, piv, muz
        self.wide = max([abs(float(p[0])) for p in muz] + [0.0]) + SIDE + 0.02
        up = R @ F[1, :3]; flat = np.hypot(R @ F[0, :3], R @ F[2, :3]); size = np.linalg.norm(R - R.mean(1, keepdims=True), axis=2).max(1)
        top = up.max(1) - piv[1]; far = flat.max(1) + size                          # wholly below `low` degrees: the deck under the gun, no window goes there
        keep = top > far * math.tan(math.radians(low)) - 0.5 + min([0.0] + [float(p[1] - piv[1]) for p in muz])
        self.R, self.names = R[keep].astype('f4'), names[keep]; c = self.R.mean(1); d = np.hypot(c @ F[0, :3], c @ F[2, :3]); r = size[keep]
        self.az = np.arctan2(c @ F[0, :3], c @ F[2, :3]); q = (r + self.wide) / np.maximum(d, 1e-6); self.half = np.where(q < 1, np.arcsin(np.minimum(q, 1)), math.pi) + 1e-3
    def near(self, yaw):
        g = np.abs((self.az - math.radians(yaw) + math.pi) % (2 * math.pi) - math.pi); return np.where(g <= self.half)[0]


def blocked_at(S0, yaw):
    """blocked elevation ranges of a gun (Around) for a yaw of its windows: (ranges, barrel ranges, node names).
    + is to PORT: the game turns the node by -yaw (own/weapons/turret.h turnModel, aiming.h gravityArc) and x is to starboard."""
    yaw = -yaw
    F, piv, muz = S0.F, S0.piv, S0.muz; a = math.radians(yaw); c, s = math.cos(a), math.sin(a)
    R = np.array([[c, 0, -s], [0, 1, 0], [s, 0, c]]) @ F[:3, :3]                    # rows: the gun's x, y, z in the ship's frame
    i = S0.near(yaw); L = S0.R[i].astype('f8') @ R.T; nm = S0.names[i]              # the ship in the gun's frame
    lo, hi = L[:, :, 0].min(1), L[:, :, 0].max(1); bores = {}
    for p in muz: bores.setdefault(round(float(p[1] - piv[1]), 2), set()).add(round(float(p[0]), 2))
    lines = sorted({(x, h) for h, q in bores.items() for x in (min(q), max(q))}); xs = [x for x, _ in lines]      # the outer barrels of each row
    keep = (hi >= xs[0] - SIDE - .01) & (lo <= xs[-1] + SIDE + .01) & (L[:, :, 2].max(1) > piv[2]); L = L[keep]; nm = nm[keep]
    reach = max(float(np.hypot(p[1] - piv[1], p[2] - piv[2])) for p in muz)
    got, bars, who = [], [], {}
    for x0, bore in lines:
        far3, near3 = [], []
        for dx in (-SIDE, 0.0, SIDE):
            S, tri = cut(L, x0 + dx); far, near, used = seen(S, piv[1], piv[2], reach, bore)
            far3.append(merge(far)); near3.append(merge(near))
            for n in np.unique(nm[tri[used]]).tolist() if len(tri) else (): who[str(S0.text[n])] = who.get(str(S0.text[n]), 0) + 1
        for tri3, out in ((far3, got), (near3, bars)):
            ev = sorted([(e[0], 1) for q in tri3 for e in q] + [(e[1], -1) for q in tri3 for e in q], key=lambda t: (t[0], -t[1])); n = 0; start = None
            for v, k in ev:
                n += k
                if n >= 2 and start is None: start = v
                elif n < 2 and start is not None: out.append([start, v]); start = None
    thick = lambda iv: [[round(p, 2), round(q, 2)] for p, q in merge(iv) if q - p >= THIN]
    return thick(got), thick(bars), who


def ring(windows):
    """the game's ring of sectors [yaw0, yaw1, pitch0, pitch1, may turn, may fire] in degrees (h960230_01.cpp reads the windows, guns/mounts.cpp addSector / cutSector cut them in):
    a highest pitch between 20 and 45 becomes 45.1; a later window replaces what it covers; one that overlaps two sectors is dropped"""
    S = [[-180.0, 180.0, 0.0, 0.0, False, False]]
    holds = lambda q, y: q[0] - HALF <= y <= q[1] + HALF
    def put(w):
        at = [i for i, q in enumerate(S) if holds(q, w[0]) and holds(q, w[1])]
        if not at: return
        at = at[-1]; old = S[at]
        if abs(old[0] - w[0]) < HALF: S[at] = w
        else: S[at] = [old[0], w[0], *old[2:]]; at += 1; S.insert(at, w)
        if abs(old[1] - w[1]) >= HALF: S.insert(at + 1, [w[1], old[1], *old[2:]])
    for h0, h1, v0, v1, nofire in windows:
        if h0 == h1 == v0 == v1 == 0: continue
        if 45 > v1 > 20.0001: v1 = 45.1
        if abs(h0 - h1) < 0.573: h0, h1 = h0 - 0.573, h1 + 0.573
        h0, h1 = max(-180.0, min(h0, 180.0)), max(-180.0, min(h1, 180.0)); w = [v0, v1, True, not nofire]
        if h1 < h0: put([h0, 180.0, *w]); put([-180.0, h1, *w])
        else: put([h0, h1, *w])
    return S


def fires(S, yaw):
    """pitch ranges that may fire at a yaw (on the border of two sectors both count, as in sectorsAllow)"""
    return sorted({(q[2], q[3]) for q in S if q[5] and (q[0] - .1 <= yaw <= q[1] + .1 or yaw == -180 and q[1] >= 179.9)})


def route(S, start, goal, step=2.0, game=False):
    """does the turret get from one pair of angles to the other? (own/weapons/sectors.h turnToMake, turret.h step)
    game = as the game had it: on the long way round it looked for the pitch as far as the closed sector (0..0) and drove the pitch to 0"""
    wrap = lambda a: (a + 180) % 360 - 180
    holds = lambda q, y: q[0] - HALF <= y <= q[1] + HALF
    fits = lambda q, p: q[2] - HALF <= p <= q[3] + HALF
    allow = lambda y, p: any(holds(q, y) and fits(q, p) and q[4] for q in S)
    y, p = start; n = len(S); lim = lambda t: max(-step, min(step, t))
    for _ in range(int(900 / step)):
        ty, tp = wrap(goal[0] - y), goal[1] - p
        if abs(ty) < .01 and abs(tp) < .01: return True
        i = next((k for k in range(n) if holds(S[k], y) and S[k][4]), None)
        if i is not None:
            up = ty >= 0; e = i; found = True
            while not holds(S[e], goal[0]) and S[e][4]:
                e = (e + (1 if up else -1)) % n
                if e == i: found = False; break
            if found:
                if not S[e][4]:
                    ty = -ty; up = not up
                    if not game:
                        e = i
                        while not holds(S[e], goal[0]) and S[e][4]: e = (e + (1 if up else -1)) % n
                k = i
                for _ in range(n):
                    if k == e: break
                    if not fits(S[k], goal[1]): tp = (S[k][2] if S[k][2] > goal[1] else S[k][3]) - p; break
                    k = (k + (1 if up else -1)) % n
        ny, p = wrap(y + lim(ty)), p + lim(tp)
        if allow(ny, p): y = ny
    return False


def traps(S, game=False):
    """pairs of firing sectors the turret does not get between at the lowest / highest pitch of the goal"""
    F = [q for q in S if q[5] and q[1] - q[0] > 1]; mid = lambda q: (q[0] + q[1]) / 2
    return [(round(mid(a), 1), round(mid(b), 1), round(pb, 1)) for a in F for b in F if a is not b for pa, pb in ((a[2], b[2]), (a[3], b[3])) if not route(S, (mid(a), pa), (mid(b), pb), game=game)]


def crossing(B, rng):
    """blocked parts of the pitch range that may fire (deeper than the game's half degree)"""
    return [[max(a, lo), min(b, hi)] for lo, hi in rng for a, b in B if min(b, hi) - max(a, lo) > HALF]


def sides(slots, platforms):
    """(number of guns and throwers whose windows look to the side they stand on, [platforms that look to the other one])"""
    same, other = 0, []
    for p, q in platforms.items():
        if p not in slots or abs(slots[p][3, 0]) < 2: continue
        w = sum(math.sin(math.radians(y)) for s in ring(q['windows']) if s[4] for y in np.arange(s[0], s[1], 1)) / 5   # where it turns, Nofire sectors, too
        if abs(w) > 6: over = bool(w * slots[p][3, 0] > 0); same += not over; other += [p] * over
    return same, other


PARTS = ('Torpedo door', 'Missile hatch', 'Mk 143 ABL (Tomahawk)', 'Mk 141 Harpoon', 'Cruise missiles', 'Decoys')   # guns only in form: scripts work them (weapon_groups.h kScriptParts)
def is_missile(dev): return bool(dev) and 'kamikaze' in dev['shot'].lower()                          # a missile launcher: measured, not judged (missiles/launch_style.h sends the missile off)
def is_gun(dev): return bool(dev) and any(k in dev['fn'].upper() for k in BULLET_FN) and dev['name'] not in PARTS and not is_missile(dev)


def measure_ship(job):
    cid, c, devices, files, step, turning = job
    try: T, N, slots = ship_model(files['ship'])
    except Exception as e: return cid, dict(error='%s: %s' % (type(e).__name__, e))
    rows, cache = [], {}
    for p, q in sorted(c['platforms'].items()):
        dev = devices.get(q['dev'])
        if not (is_gun(dev) or is_missile(dev)) or not q['windows']: continue
        if p not in slots: rows.append(dict(p=p, name=q['name'], dev=q['dev'], error='no slot %d in the model' % p)); continue
        gf = files['dev'].get(q['dev'])
        if not gf: rows.append(dict(p=p, name=q['name'], dev=q['dev'], error='no gun model')); continue
        try: piv, muz = cache[gf] = cache.get(gf) or gun_model(gf)
        except Exception as e: rows.append(dict(p=p, name=q['name'], dev=q['dev'], error='gun model: %s' % e)); continue
        S = ring(q['windows']); yaws = []; around = Around(T, N, slots[p], piv, muz, min(w[2] for w in q['windows']) - 2)
        for yaw in np.arange(-180, 180, step).tolist():
            r = fires(S, yaw)
            if not r: yaws.append(dict(yaw=yaw, window=None, bad=[])); continue  # it may not fire there anyway
            B, near, who = blocked_at(around, yaw)
            yaws.append(dict(yaw=yaw, blocked=B, barrel=near, window=r, bad=crossing(B, r), by=sorted(who, key=lambda n: -who[n])[:3]))
        rows.append(dict(p=p, name=q['name'], dev=q['dev'], main=q['main'], missile=is_missile(dev), fn=dev['fn'], windows=q['windows'], yaws=yaws, traps=traps(S) if turning else [], traps_game=len(traps(S, True)) if turning else 0,
                         tilt=round(float(np.degrees(np.arccos(np.clip(slots[p][2, 2], -1, 1)))), 1)))
    return cid, dict(guns=rows, tris=len(T), sides=sides(slots, c['platforms']), past=[p for p, q in sorted(c['platforms'].items()) if any(max(abs(w[0]), abs(w[1])) > 180 + HALF for w in q['windows'])])


def survey(dirs, ships=None, jobs=1, patch=None, step=STEP, made=None, turning=True):
    data = Data(dirs); classes, devices = made or tables(data, patch)
    todo = []
    for cid, c in sorted(classes.items()):
        if ships and cid not in ships: continue
        if 'models/ships' not in c['mesh'].replace('\\', '/').lower(): continue
        f = data.path(c['mesh'])
        dev = {q['dev']: data.path(devices[q['dev']]['mesh']) for q in c['platforms'].values() if q['dev'] in devices}
        if f: todo.append((cid, c, {k: devices[k] for k in dev}, dict(ship=f, dev={k: v for k, v in dev.items() if v}), step, turning))
        else: todo.append((cid, c, {}, dict(ship='', dev={}), step, turning))
    res = {}
    if jobs > 1:
        with ProcessPoolExecutor(jobs) as ex:
            for cid, r in ex.map(measure_ship, todo): res[cid] = r
    else:
        for t in todo: cid, r = measure_ship(t); res[cid] = r
    for cid, r in res.items(): r['name'] = classes[cid]['name']; r['mesh'] = classes[cid]['mesh']
    return res


def rows_of(res, missile=False):
    for cid, r in sorted(res.items()):
        for g in r.get('guns', ()):
            if 'yaws' not in g or g['missile'] != missile: continue
            open_ = [y for y in g['yaws'] if y['window']]; bad = [y for y in open_ if y['bad']]
            high = [y for y in bad if any(b[1] > 0 for b in y['bad'])]
            yield cid, r, g, open_, bad, high


def report(res, out=None):
    guns, ships, errors = [], {}, []
    for cid, r in sorted(res.items()):
        if 'error' in r: errors.append('%d %s: %s' % (cid, r['name'], r['error']))
        for g in r.get('guns', ()):
            if 'error' in g: errors.append('%d %s platform %d %s: %s' % (cid, r['name'], g['p'], g['name'], g['error']))
    for cid, r, g, open_, bad, high in rows_of(res):
        s = ships.setdefault(cid, [r['name'], 0, 0, 0]); s[1] += 1; s[2] += bool(bad); s[3] += bool(high)
        if bad:
            top = max(b[1] for y in bad for b in y['bad']); by = {}
            for y in bad:
                for n in y['by'][:1]: by[n] = by.get(n, 0) + 1
            guns.append((cid, r['name'], g['p'], g['name'], g['dev'], g['fn'], len(open_), len(bad), len(high), '%.1f' % top, ' '.join(str(y['yaw']) for y in high), ','.join(sorted(by, key=lambda n: -by[n])[:3])))
    if out:
        os.makedirs(out, exist_ok=True); json.dump(res, open(os.path.join(out, 'arcs.json'), 'w'), separators=(',', ':'), default=float)
        w = lambda n, head, rows: open(os.path.join(out, n), 'w', encoding='utf-8').write('\n'.join('\t'.join(map(str, x)) for x in [head] + rows) + '\n')
        w('guns.tsv', ('class', 'ship', 'platform', 'gun', 'device', 'function', 'bearings open', 'bearings through ship', 'of them above the horizon', 'highest blocked deg', 'bearings above horizon', 'by'), guns)
        w('ships.tsv', ('class', 'ship', 'guns', 'guns through ship', 'of them above the horizon'), [(k, *v) for k, v in ships.items()])
        w('errors.txt', ('not measured',), [(e,) for e in errors])
    return guns, ships, errors


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('mode', choices=('survey', 'check', 'plant', 'tables')); ap.add_argument('data', nargs='+')
    ap.add_argument('--out'); ap.add_argument('--ships'); ap.add_argument('--jobs', type=int, default=1); ap.add_argument('--allow')
    ap.add_argument('--tables', help='JSON of `gun_arcs.py tables` made on a machine with a Lua VM')
    ap.add_argument('--step', type=float, default=STEP)
    a = ap.parse_args(); ships = {int(x) for x in a.ships.split(',')} if a.ships else None
    if a.mode == 'plant': sys.exit(plant(a.data, ships or {985}))
    made = None
    if a.mode == 'tables': json.dump(tables(Data(a.data)), open(a.out, 'w'), separators=(',', ':')); return
    if a.tables: made = [{int(k): v for k, v in t.items()} for t in json.load(open(a.tables))]; [c.update(platforms={int(k): v for k, v in c['platforms'].items()}) for c in made[0].values()]
    res = survey(a.data, ships, a.jobs, step=a.step, made=made); guns, sh, errors = report(res, a.out)
    same = sum(r['sides'][0] for r in res.values() if 'sides' in r); across = [(cid, r['name'], p) for cid, r in sorted(res.items()) for p in r.get('sides', (0, ()))[1]]
    print('gun_arcs: %d side guns look to their own side, %d to the other one: %s' % (same, len(across), ', '.join('%d/%d' % (x[0], x[2]) for x in across)))
    past = [(cid, r['name'], p) for cid, r in sorted(res.items()) for p in r.get('past', ())]
    print('gun_arcs: %d platforms with a window past 180 degrees (the game cuts it off there, it does not go on from -180)' % len(past))
    if len(across) > same: print('FAIL: the sign of yaw is wrong in this tool'); sys.exit(1)
    allow = {tuple(l.split('\t')[:2]) for l in open(a.allow, encoding='utf-8')} if a.allow else set()
    bad = [g for g in guns if (str(g[0]), str(g[2])) not in allow]
    n = sum(v[1] for v in sh.values())
    for g in bad[:40 if a.mode == 'check' else 0]: print('FAIL %d %s platform %d %s: %d of %d bearings through the ship, %d above the horizon, up to %s deg (%s)' % (g[0], g[1], g[2], g[3], g[7], g[6], g[8], g[9], g[11]))
    print('gun_arcs: %d ships, %d guns measured, %d not measured; %d guns of %d ships can fire through their own ship (%d guns above the horizon)' % (
        len(sh), n, len(errors), len(bad), len({g[0] for g in bad}), sum(g[8] > 0 for g in bad)))
    stuck = [(cid, r['name'], g['p'], g['name'], g['traps']) for cid, r in sorted(res.items()) for g in r.get('guns', ()) if g.get('traps')]
    print('gun_arcs: %d guns do not get from one of their sectors to another (stairs of pitch limits): %s' % (len(stuck), ', '.join('%d/%d' % (x[0], x[2]) for x in stuck[:30])))
    print('gun_arcs: %d guns would be stopped by the game\'s own turnToMake (sectors.h, the long way round, corrected 25.12)' % sum(bool(g.get('traps_game')) for r in res.values() for g in r.get('guns', ())))
    if a.mode == 'check':
        for x in stuck[:20]: print('FAIL %d %s platform %d %s: the turret stops on the way, from bearing %s to %s at pitch %s' % (*x[:4], *x[4][0]))
        for x in across: print('FAIL %d %s platform %d looks over its own ship to the other side (+ is to port)' % x)
        for x in past: print('FAIL %d %s platform %d: a window past 180 degrees' % x)
        if not n: print('FAIL: nothing measured'); sys.exit(1)
        sys.exit(1 if bad or stuck or across or past else 0)


def plant(dirs, ships):
    """planted faults: the check must be clean on the data and must find each of them"""
    first = sorted(ships)[0]; ok = True
    res = survey(dirs, ships); base, _, _ = report(res); base = base + [g for x in res.values() for g in x.get('guns', ()) if g.get('traps')] + [p for x in res.values() for p in x.get('sides', (0, ()))[1]] + [p for x in res.values() for p in x.get('past', ())]
    print('%s as it is: %d guns through the ship' % ('ok  ' if not base else 'FAIL', len(base))); ok &= not base
    full = 'local v = VehicleClass[%d].Platforms[%%d]; v.Windows = {{MinHorzAngle=-3.14159,MaxHorzAngle=0,MinVertAngle=-0.0349,MaxVertAngle=1.396},{MinHorzAngle=0,MaxHorzAngle=3.14159,MinVertAngle=-0.0349,MaxVertAngle=1.396}}' % first
    plants = {'the old full circle of platform 1': full % 1,
              'every pitch limit of platform 1 taken away': 'for _, w in ipairs(VehicleClass[%d].Platforms[1].Windows) do w.MinVertAngle = -0.0349; w.Nofire = nil end' % first,
              'the sectors of platform 1 mirrored fore and aft': 'for _, w in ipairs(VehicleClass[%d].Platforms[1].Windows) do local s = w.MinHorzAngle < 0 and -math.pi or math.pi; w.MinHorzAngle, w.MaxHorzAngle = s - w.MaxHorzAngle, s - w.MinHorzAngle end' % first}
    stairs = 'VehicleClass[%d].Platforms[1].Windows = {%s}' % (first, ','.join('{MinHorzAngle=%g,MaxHorzAngle=%g,MinVertAngle=%g,MaxVertAngle=1.396}' % tuple(math.radians(x) for x in q) for q in ((-180, -40, 45), (-40, -20, 60), (-20, 20, 70), (20, 180, 45))))
    plants['pitch limits in stairs (45, 60, 70, 45)'] = stairs
    plants['a window past 180 degrees'] = wide = 'VehicleClass[%d].Platforms[1].Windows = {{MinHorzAngle=0.7,MaxHorzAngle=5.58,MinVertAngle=0.8,MaxVertAngle=1.396}}' % first
    side = 'for p, v in pairs(VehicleClass[%d].Platforms) do for _, w in ipairs(type(v.Windows) == "table" and v.Windows or {}) do w.MinHorzAngle, w.MaxHorzAngle = -w.MaxHorzAngle, -w.MinHorzAngle end end' % first
    plants['port and starboard mixed up (needs a ship with side guns, --ships 969)'] = side
    if not survey(dirs, {first})[first]['sides'][0]: del plants['port and starboard mixed up (needs a ship with side guns, --ships 969)']
    for name, lua in plants.items():
        res = survey(dirs, {first}, patch=lua); g, _, _ = report(res); hit = any(x[2] == 1 for x in g)
        if lua is wide: hit = bool(res[first]['past'])
        if lua is side: hit = bool(res[first]['sides'][1])
        if lua is stairs: hit = any(x['p'] == 1 and x['traps'] for x in res[first]['guns'])
        print('%s planted: %s -> %s' % ('ok  ' if hit else 'FAIL', name, 'found' if hit else 'NOT FOUND')); ok &= hit
    return 0 if ok else 1


if __name__ == '__main__': main()
