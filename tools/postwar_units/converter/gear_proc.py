r"""Procedural landing gear for plane GLBs without usable gear nodes (pw_polish 23.12 MiG-17F; pw_gear 24.12 MiG-15bis, F-86F, Sea Fury).
Why: the pack's gear is baked into 'body' (MiG-17F) or its gear nodes hold other parts (drop tanks, flaps, nose ring, guns: MiG-15bis, F-86F)
or only half of the leg (Sea Fury), so the retract animation swung airframe parts through the air or left legs hanging under the wing.
cfg items:  "GearL": ["gearproc:main"], "FrontGear": ["gearproc:nose"], "RearGear": ["gearproc:tail"]
            "GearL": ["anim:gear_l", "gearproc:main"]   the GLB node gear_l when it exists, else a procedural gear
cfg "gear_proc" (GLB frame, after pitch_deg, before the conv_plane z offset):
  "merge": [node, ...]   GLB nodes put back into 'body' first (their airframe parts stay, static); the cut then takes the gear out
  "cut":  [{"box": [x0,y0,z0,x1,y1,z1], "below": y, "mirror": true, "node": only triangles of this merged node}, ...]  baked gear (wheels/struts/doors modelled into the 'body' node):
          a body triangle is removed when all 3 vertices lie in the box (|x| with mirror) and its lowest vertex is below `below`; all LODs.
          Applied after dz / box map are fixed, so every other item, Aux point, GeomMesh and ConvexObject maps exactly as before.
  "main" | "nose" | "tail": {"pivot": [x, y, z] strut top (main: the right side, x > 0; mirrored for the left), "axle": [y, z], "wheel": [diameter, width],
          "leg": strut radius, "fork": [gap tyre - fork leg, half thickness of a fork leg], "plate": [half length, half chord, x offset, y centre] leg door (optional),
          "stow": {"roll": deg, "yaw": deg, "twist": deg, "shift": [x, y, z]}}
  "ground_y": the wheel bottoms are at axle y - radius; the groundpoint Aux points move there (conv_plane).
The gear is built once in its own frame (pivot = origin, leg along -Y, axle along X):
  down   = leaned in z by the leg slant (pivot -> axle), at the pivot
  stowed = twist about the leg, then roll (main: about Z, 90 = wheel flat, leg inward; nose / tail: about X, 90 = leg aft, -90 = leg forward), then yaw about Y,
           pivot moved by shift. gear_stow.py searches these numbers so that no vertex is outside the skin.
As in the stock templates the stowed pose is the item's zero rotation; the AnimationChannels keep their channels, key count and times, their Position /
Rotation values are written from the two poses (linear between them).
Geometry: oleo strut, chrome piston, fork yoke, 2 fork legs, axle, torque link (LOD0/1), tyre with tread + side discs. Texture: the F-86 gear texture
(stock f_86_tex2_c.dds, DXT1): side discs show its wheel picture, tread its tyre strip, metal parts a flat grey panel.
LODs: wheel 24/12/8 segments, struts 10/6/4 sides, LOD2 without axle/torque link."""
import struct
import numpy as np

# UV atlas of template gear textures: hub = wheel picture (centre u, v, radius u, v), rects = (u0, v0, u1, v1)
ATLAS = {'f_86_tex2_c.dds': dict(hub=(0.17798, 0.33252, 0.0540, 0.1080), tread=(0.0990, 0.120, 0.1150, 0.370), metal=(0.552, 0.704, 0.596, 0.762))}
LODS = [dict(wheel=24, cyl=10, detail=True), dict(wheel=12, cyl=6, detail=True), dict(wheel=8, cyl=4, detail=False)]


# ------------------------------------------------------------------ baked gear in the body
def cut_baked(L, cuts, off):
    """remove baked gear triangles from L[l]['body'] (cut boxes in the GLB frame, `off` already added to L). returns removed tris per LOD."""
    out = []
    for Ld in L:
        d = Ld['body']; V = d['P'][d['T']] - off; rm = np.zeros(len(d['T']), bool)
        for c in cuts:
            b = np.array(c['box'], float); X = np.abs(V[..., 0]) if c.get('mirror') else V[..., 0]
            inb = (X >= b[0]) & (X <= b[3]) & (V[..., 1] >= b[1]) & (V[..., 1] <= b[4]) & (V[..., 2] >= b[2]) & (V[..., 2] <= b[5])
            hit = inb.all(1) & (V[..., 1].min(1) < c['below'])
            if 'node' in c: hit &= d['src'] == d['names'].index(c['node']) if c['node'] in d.get('names', []) else False
            rm |= hit
        keep = ~rm; T = d['T'][keep]; u, inv = np.unique(T, return_inverse=True)
        Ld['body'] = dict(P=d['P'][u], N=d['N'][u], UV=d['UV'][u], T=inv.reshape(-1, 3), origin=d['origin']); out.append(int(rm.sum()))
    return out


def merge_nodes(L, names):
    """put GLB nodes back into 'body' (all LODs): their airframe parts stay as static skin, their gear parts go with the cut"""
    for Ld in L:
        o = Ld['body']['origin']; have = set(Ld); ds = [Ld['body']] + [Ld.pop(n) for n in names if n in Ld]
        n = np.cumsum([0] + [len(d['P']) for d in ds]); src = np.concatenate([np.full(len(d['T']), k) for k, d in enumerate(ds)]); Ld['body'] = dict(P=np.vstack([d['P'] for d in ds]), N=np.vstack([d['N'] for d in ds]),
                                                                          UV=np.vstack([d['UV'] for d in ds]), T=np.vstack([d['T'] + k for d, k in zip(ds, n)]), origin=o,
                                                                          src=src, names=['body'] + [n for n in names if n in have])


# ------------------------------------------------------------------ mesh builder
class MB:
    def __init__(self, atlas):
        self.P, self.N, self.UV, self.T, self.n, self.a = [], [], [], [], 0, atlas

    def add(self, P, N, UV, T):
        P = np.asarray(P, float); self.P.append(P); self.N.append(np.asarray(N, float)); self.UV.append(np.asarray(UV, float))
        self.T.append(np.asarray(T, int).reshape(-1, 3) + self.n); self.n += len(P)

    def metal_uv(self, s, t):
        u0, v0, u1, v1 = self.a['metal']; return np.c_[u0 + (u1 - u0) * (np.asarray(s) % 1.0), v0 + (v1 - v0) * np.clip(t, 0, 1)]

    def cyl(self, p0, p1, r, n, caps=True):
        p0, p1 = np.asarray(p0, float), np.asarray(p1, float); ax = p1 - p0; ln = np.linalg.norm(ax); ax /= ln
        e = np.array([1.0, 0, 0]) if abs(ax[0]) < 0.9 else np.array([0, 0, 1.0]); e1 = np.cross(ax, e); e1 /= np.linalg.norm(e1); e2 = np.cross(ax, e1)
        a = np.linspace(0, 2 * np.pi, n + 1); R = np.cos(a)[:, None] * e1 + np.sin(a)[:, None] * e2
        P = np.vstack([p0 + r * R, p1 + r * R]); N = np.vstack([R, R]); UV = self.metal_uv(np.r_[a, a] / (2 * np.pi), np.r_[np.zeros(n + 1), np.ones(n + 1)])
        T = [(k, k + 1, n + 1 + k) for k in range(n)] + [(k + 1, n + 2 + k, n + 1 + k) for k in range(n)]
        self.add(P, N, UV, T)
        if caps:
            for p, s in ((p0, -1), (p1, 1)):
                Q = np.vstack([p, p + r * R[:-1]]); self.add(Q, np.tile(ax * s, (n + 1, 1)), self.metal_uv(np.r_[0.5, a[:-1] / (2 * np.pi)], np.r_[0.5, np.ones(n)]),
                                                         [(0, 1 + k, 1 + (k + 1) % n) for k in range(n)])

    def box(self, c, axes, h):
        """box centre c, orthonormal axes (3x3 rows), half sizes h."""
        c = np.asarray(c, float); axes = np.asarray(axes, float)
        for k in range(3):
            for s in (-1, 1):
                nrm = axes[k] * s; i, j = [q for q in range(3) if q != k]
                Q = [c + nrm * h[k] + axes[i] * h[i] * a + axes[j] * h[j] * b for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
                self.add(Q, np.tile(nrm, (4, 1)), self.metal_uv([0, 1, 1, 0], [0, 0, 1, 1]), [(0, 1, 2), (0, 2, 3)])

    def wheel(self, c, ax, up, fwd, R, W, n):
        """tyre + side discs: c centre, ax axle unit vector, (up, fwd) wheel plane."""
        hu, hv, hr_u, hr_v = self.a['hub']; t0u, t0v, t1u, t1v = self.a['tread']; sh = min(0.035, 0.18 * W)
        a = np.linspace(0, 2 * np.pi, n + 1); Rd = np.cos(a)[:, None] * up + np.sin(a)[:, None] * fwd
        prof = [(R - sh, -W / 2), (R, -W / 2 + sh), (R, W / 2 - sh), (R - sh, W / 2)]   # tyre: shoulder, tread, shoulder
        P = np.vstack([c + r * Rd + ax * o for r, o in prof])
        Nr = [Rd * 0.6 - ax * 0.8, Rd, Rd, Rd * 0.6 + ax * 0.8]; N = np.vstack(Nr)
        tv = t0v + (t1v - t0v) * (a / (2 * np.pi))
        UV = np.vstack([np.c_[np.full(n + 1, uu), tv] for uu in (t0u, t0u + 0.2 * (t1u - t0u), t1u - 0.2 * (t1u - t0u), t1u)])
        T = []
        for b in range(3):
            o0, o1 = b * (n + 1), (b + 1) * (n + 1)
            T += [(o0 + k, o1 + k, o0 + k + 1) for k in range(n)] + [(o0 + k + 1, o1 + k, o1 + k + 1) for k in range(n)]
        self.add(P, N, UV, T)
        for s in (-1, 1):   # side discs (slightly dished hub), wheel picture of the atlas
            ring = c + (R - sh) * Rd[:-1] + ax * s * W / 2; hub = c + ax * s * (W / 2 - 0.03)
            Q = np.vstack([hub, ring]); nr = np.tile(ax * s, (n + 1, 1))
            k = (R - sh) / R * 0.97; uv = np.vstack([[hu, hv], np.c_[hu + hr_u * k * np.cos(a[:-1]) * s, hv + hr_v * k * np.sin(a[:-1])]])
            self.add(Q, nr, uv, [(0, 1 + q, 1 + (q + 1) % n) for q in range(n)])

    def out(self):
        P = np.vstack(self.P); N = np.vstack(self.N); N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9); T = np.vstack(self.T)
        fn = np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]); flip = (fn * N[T].sum(1)).sum(1) < 0   # game winding: cross(b-a, c-a) . n > 0
        T[flip] = T[flip][:, [0, 2, 1]]
        return dict(P=P, N=N, UV=np.vstack(self.UV), T=T)


# ------------------------------------------------------------------ gear layout + poses
def rot(ax, deg):
    """row-vector rotation about axis 0 X, 1 Y, 2 Z (same matrices as gear_check._r)"""
    a = np.radians(deg); c, s = np.cos(a), np.sin(a)
    return np.array([[[1, 0, 0], [0, c, s], [0, -s, c]], [[c, 0, -s], [0, 1, 0], [s, 0, c]], [[c, s, 0], [-s, c, 0], [0, 0, 1]]][ax])


def layout(kind, side, g, off=np.zeros(3)):
    """kind main|nose|tail, side -1 (L) / +1 (R) / 0; g = cfg gear_proc -> dict(pivot, axle, L, R, W, D down rotation, C stowed rotation, pivot_up, mirror, ...)"""
    p = g[kind]; D, W = p['wheel']; pv = np.array(p['pivot'], float); ay, az = p['axle']; dy, dz = pv[1] - ay, az - pv[2]
    st = p.get('stow', {}); sh = np.array(st.get('shift', [0, 0, 0]), float)
    down = rot(0, -np.degrees(np.arctan2(dz, dy)))                      # leg -Y -> (0, -dy, +dz)
    roll = st.get('roll', 90.0); up = rot(1, st.get('twist', 0.0)) @ (rot(2, -roll) if kind == 'main' else rot(0, roll)) @ rot(1, st.get('yaw', 0.0))
    if kind == 'main' and side < 0:
        M = np.diag([-1.0, 1, 1]); down, up = M @ down @ M, M @ up @ M; pv = pv @ M; sh = sh @ M
    pv = pv + off; a = pv + np.array([0, -np.hypot(dy, dz), 0]) @ down
    return dict(kind=kind, side=side, pivot=pv, pivot_up=pv + sh, axle=a, L=float(np.hypot(dy, dz)), R=D / 2, W=W, D=down, C=up, leg=p.get('leg', 0.055 if D > 0.56 else 0.045),
                fork=p.get('fork', [0.03, 0.016]), plate=p.get('plate'), mirror=kind == 'main' and side < 0)


def build(lay, lod, atlas):
    """gear mesh in its own frame (pivot = origin, leg -Y, axle X) for one LOD."""
    q = LODS[lod]; mb = MB(atlas); R, W, r_ol = lay['R'], lay['W'], lay['leg']; gap, th = lay['fork']; A = np.array([0, -lay['L'], 0.0])
    X, Y, Z = np.eye(3); yk = A[1] + R + 0.05 if lay['L'] > R + 0.12 else A[1] + R + 0.02   # fork yoke just above the tyre
    r_pi = r_ol * 0.72; y_ol = yk + 0.30 * max(-yk, 0.05)    # oleo cylinder / chrome piston split
    mb.cyl([0, 0.03, 0], [0, y_ol, 0], r_ol, q['cyl'])
    mb.cyl([0, y_ol + 0.02, 0], [0, yk, 0], r_pi, q['cyl'], caps=False)
    leg = W / 2 + gap; hz = min(0.045, 0.14 * R)
    mb.box([0, yk, 0], np.eye(3), [leg + th, min(0.03, 0.1 * R), hz])
    for s in (-1, 1): mb.box([s * leg, (yk + A[1]) / 2, 0], np.eye(3), [th, (yk - A[1]) / 2 + 0.02, hz * 0.8])
    if q['detail']:
        mb.cyl(A - X * (leg + th), A + X * (leg + th), min(0.028, 0.1 * R), max(q['cyl'] - 2, 4))   # axle ends flush with the fork legs
        a0 = np.array([0, y_ol - 0.01, r_ol]); a2 = np.array([0, yk + 0.02, 0.04]); a1 = (a0 + a2) / 2 + Z * 0.10
        if np.linalg.norm(a2 - a0) > 0.08:
            for p0, p1 in ((a0, a1), (a1, a2)):   # torque link (two arms in front of the piston)
                d = p1 - p0; ln = np.linalg.norm(d); d /= ln; e = np.cross(X, d)
                mb.box((p0 + p1) / 2, [X, d, e], [0.012, ln / 2, 0.012])
    if lay['plate']:
        hl, hc, x, y = lay['plate']; mb.box([x, y, 0], np.eye(3), [0.008, hl, hc])   # leg door
    mb.wheel(A, X, Y, Z, R, W, q['wheel'])
    m = mb.out()
    if lay['mirror']: S = np.array([-1.0, 1, 1]); m = dict(P=m['P'] * S, N=m['N'] * S, UV=m['UV'], T=m['T'][:, [0, 2, 1]])
    return m


def posed(m, lay, up):
    """(P, N) in model space: gear down or stowed"""
    R, p = (lay['C'], lay['pivot_up']) if up else (lay['D'], lay['pivot']); return m['P'] @ R + p, m['N'] @ R


# ------------------------------------------------------------------ animation
def euler_bph(R):
    """(H, P, B) in rad with R = Rb(B) @ Rp(P) @ Rh(H) (order the stock item matrices follow, gear_check.fit_convention); the solution with the smaller H + B turn"""
    p = np.arcsin(np.clip(-R[2, 1], -1, 1)); out = []
    for q in (p, np.pi - p if p >= 0 else -np.pi - p):
        c = np.sign(np.cos(q)) or 1.0; out.append((np.arctan2(c * R[2, 0], c * R[2, 2]), q, np.arctan2(c * R[0, 1], c * R[1, 1])))
    return min(out, key=lambda v: abs(v[0]) + abs(v[2]))


def write_channels(c, start, end):
    """AnimationChannels chunk: Position.X/Y/Z and Rotation.H/P/B values linear from start (t = first key) to end (last key); times, shapes and Scale stay.
    key = u32 shape, f32 value, time, tension, continuity, bias, curve[4] (curve[3] = slope into the key, only a copy for shape 0)."""
    b = bytearray(c.data); seen = set()

    def chunks(o, e):
        while o + 4 <= e:
            n = struct.unpack_from('<I', b, o)[0]; nm = bytes(b[o + 4:o + 4 + n]).decode('latin1'); sz = struct.unpack_from('<I', b, o + 4 + n)[0]
            yield nm, o + 8 + n, o + 8 + n + sz; o = o + 8 + n + sz
    for nm, p, e in chunks(0, len(b)):
        if nm != 'ChannelAnimation': continue
        n = struct.unpack_from('<I', b, p)[0]; ch = bytes(b[p + 4:p + 4 + n]).decode('latin1')
        if ch not in start: continue
        ks = [kp for kn, kp, ke in chunks(p + 4 + n + 8, e) if kn == 'AnimationKey']; ts = [struct.unpack_from('<f', b, k + 8)[0] for k in ks]; prev = None
        if ts != sorted(ts) or len(ts) < 2: raise ValueError('gear_proc: channel %s has keys at %s' % (ch, ts))
        for k, t in zip(ks, ts):
            v = start[ch] + (end[ch] - start[ch]) * (t - ts[0]) / (ts[-1] - ts[0]); struct.pack_into('<f', b, k + 4, v); struct.pack_into('<4f', b, k + 24, 0, 0, 0, 0 if prev is None else v - prev); prev = v
        seen.add(ch)
    if seen != set(start): raise ValueError('gear_proc: template has no channel %s' % sorted(set(start) - seen))
    c.data = bytes(b)


def hold(c):
    """AnimationChannels chunk: every key gets the value of its channel's first key (the modelled pose), slopes 0: the part stays where it is"""
    b = bytearray(c.data); n_ch = 0

    def chunks(o, e):
        while o + 4 <= e:
            n = struct.unpack_from('<I', b, o)[0]; nm = bytes(b[o + 4:o + 4 + n]).decode('latin1'); sz = struct.unpack_from('<I', b, o + 4 + n)[0]
            yield nm, o + 8 + n, o + 8 + n + sz; o = o + 8 + n + sz
    for nm, p, e in chunks(0, len(b)):
        if nm != 'ChannelAnimation': continue
        n = struct.unpack_from('<I', b, p)[0]; ks = [kp for kn, kp, ke in chunks(p + 4 + n + 8, e) if kn == 'AnimationKey']
        if not ks: continue
        ks.sort(key=lambda k: struct.unpack_from('<f', b, k + 8)[0]); v = struct.unpack_from('<f', b, ks[0] + 4)[0]; n_ch += 1
        for k in ks: struct.pack_into('<f', b, k + 4, v); struct.pack_into('<4f', b, k + 24, 0, 0, 0, 0)
    if not n_ch: raise ValueError('hold: no channel with keys')
    c.data = bytes(b)


def channel_values(pos, hpb):
    return dict(zip(('Position.X', 'Position.Y', 'Position.Z', 'Rotation.H', 'Rotation.P', 'Rotation.B'), [float(v) for v in (*pos, *hpb)]))


def gear_item(kind, side, g, off, atlas):
    """-> (item matrix gear down (4x4), [mesh LOD0, LOD1, LOD2] in the item frame (= stowed pose about the pivot), wheel contact point, start / end channel values, layout)."""
    lay = layout(kind, side, g, off); local = [build(lay, l, atlas) for l in range(3)]
    for m in local: m['P'] = m['P'] @ lay['C']; m['N'] = m['N'] @ lay['C']
    M = np.eye(4); M[:3, :3] = lay['C'].T @ lay['D']; M[3, :3] = lay['pivot']; h, p, b = euler_bph(M[:3, :3])
    if abs(rot(2, np.degrees(b)) @ rot(0, np.degrees(p)) @ rot(1, np.degrees(h)) - M[:3, :3]).max() > 1e-6: raise ValueError('gear_proc: euler angles')
    low = lay['axle'] - [0, lay['R'], 0]   # centre of the tyre contact patch
    return M, local, low, channel_values(lay['pivot'], (h, p, b)), channel_values(lay['pivot_up'], (0, 0, 0)), lay
