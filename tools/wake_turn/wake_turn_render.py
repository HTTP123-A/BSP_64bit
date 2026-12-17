# wake_turn_render.py - offline top-down test of the ship wake in a hard turn (v9, 21/12).
# A numpy port of the parts of src/x64/renderer/src/host_dx11/ocean_v5/wake_s2.hlsli that draw the wake shape (wkTrail / wkTrailA,
# wkKelvin, wkShipT, wkArmT, wkNearFoam, wkFarWashT), of prepShip + the path history of bsp_r4host_wake.inl, of the turn rate of the
# sender (clean/own/fx/ship_wake.cpp turnRate) and of the thick / breaking foam seeds of wake_foam_cs.hlsl (world-space history).
# "old" = v8c: trail coordinates on a circle through the current bow (radius V / yaw rate now); "new" = v9: along the sailed path.
# usage: python wake_turn_render.py <out dir>      (no game, no GPU; ~10 minutes)   frame-to-frame jumps: snap_metric.py <out dir>
import sys, os, math
import numpy as np
from PIL import Image, ImageDraw

G = 9.81
STYLE = 'v11'   # 'v9b' = arms before the owner's B10.50 note (19.47 deg, to 8 L, foam all along); 'v10' = thin, x0.75 angle, gone by 4 L;
                # 'v11' = angle from Fr (Rabaud-Moisy), r^-1/3 / r^-1/2 decay into the ambient sea (HS), breaking crests, flowing wash
HS = 1.0        # significant wave height of the sea (m): the ambient roughness the wake must stand above (v11)
TIME = 0.0      # real time (s) for the animated parts (v11 breaking ruffles, flow)

def arm_angle(Fr):   # host armAngle (v11)
    aK = 0.3398; aM = math.asin(min(1.0, 1.0 / (2.0 * math.sqrt(2.0 * math.pi) * max(Fr, 0.02))))
    return 1.0 / math.sqrt(1.0 / aK ** 2 + 1.0 / aM ** 2)

def ruffle(px, pz, slope, aa):   # wkRuffle (v11): (fleck foam, dh/dx, dh/dz)
    brk = sm(0.06, 0.14, slope)
    n, nx_, nz_ = noised(px / 1.6 + 0.23 * TIME, pz / 1.6 + 0.13 * TIME); att = np.exp(-(aa / 1.6) ** 2)
    return 0.6 * brk * sm(0.6, 0.85, n), brk * 0.08 * nx_ / 1.6 * att, brk * 0.08 * nz_ / 1.6 * att

def vis(a):   # wkVis
    t = 0.03 + 0.125 * HS
    return sm(t, 2 * t, a)

def whash(px, pz):   # wkHash
    px = px - 512.0 * np.round(px / 512.0); pz = pz - 512.0 * np.round(pz / 512.0)
    px = np.mod(px * 123.34, 1.0); pz = np.mod(pz * 456.21, 1.0)
    d = px * (px + 45.32) + pz * (pz + 45.32); px = px + d; pz = pz + d
    return np.mod(px * pz, 1.0)

def noised(px, pz):   # wkNoiseD: (n, dn/dx, dn/dz)
    ix, iz = np.floor(px), np.floor(pz); fx, fz = px - ix, pz - iz
    wx, wz = fx * fx * (3 - 2 * fx), fz * fz * (3 - 2 * fz); dwx, dwz = 6 * fx * (1 - fx), 6 * fz * (1 - fz)
    a = whash(ix, iz); b = whash(ix + 1, iz); c = whash(ix, iz + 1); e = whash(ix + 1, iz + 1)
    k1, k2, k4 = b - a, c - a, a - b - c + e
    return a + k1 * wx + k2 * wz + k4 * wx * wz, dwx * (k1 + k4 * wz), dwz * (k2 + k4 * wx)
OUT = sys.argv[1] if len(sys.argv) > 1 else 'wake_turn_out'
os.makedirs(OUT, exist_ok=True)

def sm(a, b, x):
    t = np.clip((x - a) / (b - a), 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)

# ---------------- ship manoeuvre: Iowa class, 30 kn, straight, 90 deg left turn (R 600 m, speed falls to 80 %), straight
L, B, MASS = 270.0, 33.0, 45000.0
V0, R_TURN, T_TURN0 = 15.4, 600.0, 60.0
DT = 1.0 / 30.0

def manoeuvre(t_end):
    """midship x, z, heading psi, speed V at every DT (left turn = psi grows; z up in the pictures)."""
    n = int(round(t_end / DT)) + 1
    x = np.zeros(n); z = np.zeros(n); psi = np.zeros(n); V = np.zeros(n)
    cx = cz = ps = 0.0
    turned = 0.0
    for i in range(n):
        t = i * DT
        turning = t >= T_TURN0 and turned < math.pi / 2
        # rudder: yaw rate ramps in / out over ~6 s (a real ship does not start turning in one frame)
        v = V0 * (1.0 - 0.2 * float(sm(T_TURN0, T_TURN0 + 25.0, t)) + 0.2 * float(sm(T_TURN0 + 70.0, T_TURN0 + 110.0, t)))
        if turning:
            om = v / R_TURN * float(sm(T_TURN0, T_TURN0 + 6.0, t)) * float(min(1.0, (math.pi / 2 - turned) / 0.12 + 0.15))
        else:
            om = 0.0
        x[i], z[i], psi[i], V[i] = cx, cz, ps, v
        ps += om * DT; turned += om * DT
        cx += math.cos(ps) * v * DT; cz += math.sin(ps) * v * DT
    return x, z, psi, V

# ---------------- sender turn rate (ship_wake.cpp turnRate): curvature per metre x speed, toward n = (fz, -fx), smoothed 0.3
class Sender:
    def __init__(self): self.c = None
    def yaw(self, x, z, fx, fz, V):
        if self.c is None: self.c = [x, z, fx, fz, 0.0]; return 0.0
        c = self.c; dx, dz = x - c[0], z - c[1]; ds = math.hypot(dx, dz)
        if ds > 1.0:
            turn = math.atan2(fx * c[3] - fz * c[2], fx * c[2] + fz * c[3])
            k = max(-0.05, min(0.05, turn / ds)); c[4] += (k - c[4]) * 0.3
            c[0], c[1], c[2], c[3] = x, z, fx, fz
        return c[4] * abs(V)

# ---------------- host path history (bsp_r4host_wake.inl stepPaths / seedPath), kPts 32
KPTS = 32
class Path:
    def __init__(self, x, z, mx, mz, V, clock):
        self.ds = min(max(0.25 * L, 6.0), 80.0); self.lx, self.lz, self.odo, self.t = x, z, 0.0, clock
        self.a = [[x - mx * (k + 1) * self.ds, z - mz * (k + 1) * self.ds, mx, mz, -(k + 1) * self.ds, clock - (k + 1) * self.ds / max(V, 1.0)] for k in range(KPTS - 2)]
    def step(self, x, z, mx, mz, clock):
        dx, dz = x - self.lx, z - self.lz; st = math.hypot(dx, dz)
        if st > 1e-4:
            o0, o1, t0, t1 = self.odo, self.odo + st, self.t, clock
            m = (math.floor(o0 / self.ds) + 1.0) * self.ds
            while m <= o1:
                f = (m - o0) / st
                A = [self.lx + dx * f, self.lz + dz * f, mx, mz, m, t0 + (t1 - t0) * f]
                if len(self.a) >= 2:
                    tx, tz = A[0] - self.a[1][0], A[1] - self.a[1][1]; tl = math.hypot(tx, tz)
                    if tl > 1e-3: self.a[0][2], self.a[0][3] = tx / tl, tz / tl
                self.a.insert(0, A)
                del self.a[KPTS - 2:]
                m += self.ds
            self.odo, self.lx, self.lz, self.t = o1, x, z, clock
        if len(self.a) >= 2:
            tx, tz = x - self.a[1][0], z - self.a[1][1]; tl = math.hypot(tx, tz)
            if tl > 1e-3: self.a[0][2], self.a[0][3] = tx / tl, tz / tl

# ---------------- prepShip (both versions)
def prep(x, z, fx, fz, V, om, path, clock, old):
    T = min(max(MASS / (1.025 * L * B * 0.55), 0.2 * B), 0.45 * B)
    Fr = V / math.sqrt(G * L); k0 = G / (V * V); lam = 2 * math.pi / k0
    e = min(max((B / L) / 0.1, 0.6), 1.6); plane = float(sm(0.45, 0.9, Fr))
    hBow = min(0.18 * e * V * V / (2 * G), 0.5 * T + 0.05 * B) * (1 - 0.5 * plane)
    hMid = min(0.25 * V * V * B / (G * L), 0.4 * T, 1.5)
    phi = min(max(math.log2(max(MASS / (L / 100.0) ** 3, 1.0) / 1000.0) / 2.0, 0.0), 1.0)
    Rs = 0.0; turn = 0.0
    if old:
        if abs(om) > V / (30 * L):
            Rs = V / om
            if abs(Rs) < 1.2 * L: Rs = -1.2 * L if Rs < 0 else 1.2 * L
            turn = min(max(2 * L / abs(Rs), 0.0), 1.0)
    elif om != 0.0:
        Rs = V / om; turn = min(max(2 * L * abs(om) / V, 0.0), 1.0)
    reach = min(max(max(5 * L, 2.5 * lam), 60.0), 1500.0)
    gate = float(sm(0.06, 0.18, Fr)); tanArm = math.tan(arm_angle(Fr)) if STYLE == 'v11' else math.tan(min(0.3398, 0.2 / max(Fr, 0.05))) * (0.75 if STYLE == 'v10' else 1.0)
    p = dict(bx=x + fx * 0.5 * L, bz=z + fz * 0.5 * L, fx=fx, fz=fz, V=V, k0=k0, CK=0.4 * hBow, sigh=0.25 * B, hb=hBow, hm=hMid,
             wr=0.7 * min(0.25 * B + 0.03 * lam, 0.7 * B) * (0.8 + 0.5 * phi), Rs=Rs, turn=turn, sb=float(sm(0.08, 0.6, hBow)),
             sw=float(sm(1.0, 6.0, V)) * gate, plane=plane, phi=phi, reach=reach, tanArm=tanArm, Fr=Fr, gate=gate)
    if not old:
        P = [[p['bx'], p['bz'], fx, fz], [x, z, fx, fz]]; Q = [[0.0, -0.5 * L / V], [0.5 * L, 0.0]]
        for A in path.a:
            if len(P) >= KPTS: break
            P.append(A[:4]); Q.append([0.5 * L + path.odo - A[4], clock - A[5]])
            if Q[-1][0] > reach + L: break
        p['reach'] = reach = min(reach, Q[-1][0]); p['P'] = np.array(P); p['Q'] = np.array(Q)
        # v9b trail map (host prepShip): square over the footprint box, 128 x 128 texels
        x0 = x1 = p['bx']; z0 = z1 = p['bz']
        for k in range(len(P)):
            e = 0.36 * min(Q[k][0], min(reach, 4 * L) if STYLE in ('v10', 'v11') else reach) + 2 * B + 0.3 * L
            x0 = min(x0, P[k][0] - e); x1 = max(x1, P[k][0] + e); z0 = min(z0, P[k][1] - e); z1 = max(z1, P[k][1] + e)
            if Q[k][0] >= reach: break
        side = max(x1 - x0, z1 - z0) + 1.0; tex = 2.0 ** (math.ceil(4.0 * math.log2(side / (TRAIL_N - 2))) / 4.0)   # world-fixed grid
        p['m'] = (math.floor(x0 / tex) * tex, math.floor(z0 / tex) * tex, tex)
        p['map'] = trail_cs(p)
    return p

# ---------------- shader port (vectorised over pixels: px, pz arrays)
def trail_old(p, px, pz):
    F = np.array([p['fx'], p['fz']]); n = np.array([F[1], -F[0]]); dx, dz = px - p['bx'], pz - p['bz']
    Rs = p['Rs']
    if abs(Rs) < 1.0:
        x = -(dx * F[0] + dz * F[1]); y = dx * n[0] + dz * n[1]
        one = np.ones_like(px)
        return x, y, (-F[0] * one, -F[1] * one), (n[0] * one, n[1] * one), x / p['V'] - 0.5 * L / p['V'], (F[0] * one, F[1] * one)
    sg = 1.0 if Rs > 0 else -1.0; R = abs(Rs)
    qx, qz = dx - n[0] * Rs, dz - n[1] * Rs; r = np.maximum(np.hypot(qx, qz), 1e-3); ux, uz = qx / r, qz / r
    b0 = -n * sg
    ang = np.arctan2(b0[0] * uz - b0[1] * ux, b0[0] * ux + b0[1] * uz)
    x = R * sg * ang; y = sg * (R - r)
    gx = (R * sg * -uz / r, R * sg * ux / r); gy = (-sg * ux, -sg * uz)
    return x, y, gx, gy, x / p['V'] - 0.5 * L / p['V'], (-gx[0] * r / R, -gx[1] * r / R)

def trail_new_walk(p, px, pz):   # wkTrailPath (v9: the exact walk; v9b runs it only on the trail map)
    P, Q = p['P'], p['Q']
    x = -np.ones_like(px); y = np.zeros_like(px); age = np.zeros_like(px); best = np.full_like(px, 1e30)
    gxx = np.zeros_like(px); gxz = np.zeros_like(px); gyx = np.zeros_like(px); gyz = np.zeros_like(px); tgx = np.full_like(px, p['fx']); tgz = np.full_like(px, p['fz'])
    for k in range(len(P) - 1):
        A, C = P[k], P[k + 1]
        d0x, d0z = px - A[0], pz - A[1]; Dx, Dz = C[0] - A[0], C[1] - A[1]
        if Dx * Dx + Dz * Dz < 0.25: continue
        c = d0x * A[2] + d0z * A[3]; f1 = (px - C[0]) * C[2] + (pz - C[1]) * C[3]
        ok = (c <= 0) & (f1 >= 0)
        if not ok.any(): continue
        dTx, dTz = C[2] - A[2], C[3] - A[3]
        qa = -(Dx * dTx + Dz * dTz); qb = d0x * dTx + d0z * dTz - (Dx * A[2] + Dz * A[3])
        s = np.clip(-2 * c / np.maximum(qb + np.sqrt(np.maximum(qb * qb - 4 * qa * c, 0)), 1e-4), 0, 1)
        Tux, Tuz = A[2] + s * dTx, A[3] + s * dTz; rx, rz = d0x - s * Dx, d0z - s * Dz
        tl = 1.0 / np.sqrt(np.maximum(Tux * Tux + Tuz * Tuz, 1e-8)); Thx, Thz = Tux * tl, Tuz * tl; Nx, Nz = Thz, -Thx
        yy = rx * Nx + rz * Nz
        u = ok & (np.abs(yy) < best)
        fs = np.maximum(-(Dx * Tux + Dz * Tuz) + rx * dTx + rz * dTz, 0.2 * math.hypot(Dx, Dz))
        best = np.where(u, np.abs(yy), best)
        x = np.where(u, Q[k][0] + s * (Q[k + 1][0] - Q[k][0]), x); y = np.where(u, yy, y)
        age = np.where(u, Q[k][1] + s * (Q[k + 1][1] - Q[k][1]), age)
        dq = Q[k + 1][0] - Q[k][0]
        gxx = np.where(u, -dq / fs * Tux, gxx); gxz = np.where(u, -dq / fs * Tuz, gxz); gyx = np.where(u, Nx, gyx); gyz = np.where(u, Nz, gyz)
        tgx = np.where(u, Thx, tgx); tgz = np.where(u, Thz, tgz)
    return x, y, (gxx, gxz), (gyx, gyz), age, (tgx, tgz)

TRAIL_N = 128
def trail_cs(p):   # CS_WakeTrail: the exact walk on the map texels + the straight continuations
    ox, oz, tex = p['m']
    gx, gz = np.meshgrid(ox + np.arange(TRAIL_N) * tex, oz + np.arange(TRAIL_N) * tex)   # [row = z index, col = x index]
    x, y, _, _, age, _ = trail_new_walk(p, gx, gz)
    P, Q, V = p['P'], p['Q'], max(p['V'], 1.0); A, E, QE = P[0], P[-1], Q[-1]
    dAx, dAz = gx - A[0], gz - A[1]; dEx, dEz = gx - E[0], gz - E[1]
    ahead = (x < 0) & (dAx * A[2] + dAz * A[3] > 0)
    past = (x < 0) & ~ahead & (dEx * E[2] + dEz * E[3] < 0)
    gap = (x < 0) & ~ahead & ~past
    xa = -(dAx * A[2] + dAz * A[3]); xe = QE[0] - (dEx * E[2] + dEz * E[3])
    x = np.where(ahead, xa, np.where(past, xe, np.where(gap, -1e4, x)))
    y = np.where(ahead, dAx * A[3] - dAz * A[2], np.where(past, dEx * E[3] - dEz * E[2], np.where(gap, 0.0, y)))
    age = np.where(ahead, Q[0][1] + xa / V, np.where(past, QE[1] + (xe - QE[0]) / V, np.where(gap, 0.0, age)))
    return np.stack([x, y, age])

def trail_new(p, px, pz):   # v9b wkTrailA: bilinear in the trail map, gradients of that bilinear patch
    ox, oz, tex = p['m']; M = p['map']
    fx = (px - ox) / tex; fz = (pz - oz) / tex
    out = (fx < 0) | (fz < 0) | (fx > TRAIL_N - 1) | (fz > TRAIL_N - 1)
    cx = np.clip(np.floor(fx), 0, TRAIL_N - 2).astype(int); cz = np.clip(np.floor(fz), 0, TRAIL_N - 2).astype(int)
    wx = np.clip(fx - cx, 0, 1); wz = np.clip(fz - cz, 0, 1)
    a = M[:, cz, cx]; b = M[:, cz, cx + 1]; d = M[:, cz + 1, cx]; e = M[:, cz + 1, cx + 1]
    ab = a + (b - a) * wx; de = d + (e - d) * wx; v = ab + (de - ab) * wz
    dX = ((b - a) + ((e - d) - (b - a)) * wz) / tex; dZ = (de - ab) / tex
    x = np.where(out, -1.0, v[0]); y = np.where(out, 0.0, v[1]); age = np.where(out, 0.0, v[2])
    gx = (dX[0], dZ[0]); gy = (dX[1], dZ[1])
    nl = 1.0 / np.sqrt(np.maximum(gy[0] ** 2 + gy[1] ** 2, 1e-8))
    return x, y, gx, gy, age, (-gy[1] * nl, gy[0] * nl)

def kelvin(x, y, k0, C, sigh, aa, rn):
    m = x > 0; xs = np.where(m, x, 1.0)
    ay = np.abs(y); r = np.sqrt(xs * xs + ay * ay); T = np.maximum(ay / xs, 1e-4)
    disc = 1 - 8 * T * T; sq = np.sqrt(np.maximum(disc, 0)); kr = k0 * r; kr23 = np.maximum(kr, 1e-6) ** (2.0 / 3.0)
    fade = np.exp(-3 * kr23 * np.maximum(-disc, 0)) * (1 - np.exp(-(r * r) / (rn * rn)))
    h = np.zeros_like(x); hx = np.zeros_like(x); hy = np.zeros_like(x)
    for b in (0, 1):
        t = 2 * T / (1 + sq) if b == 0 else (1 + sq) / (4 * T); sgn = 1.0 if b == 0 else -1.0
        t2 = t * t; sec = np.sqrt(1 + t2); psi = k0 * sec * (xs - ay * t)
        den = np.maximum(k0 * xs * sec ** 3 * np.abs(1 - 2 * t2) / (1 + 2 * t2), 0.5 * kr23); kk = k0 * sec * sec
        A = np.exp(-(kk * sigh) ** 2 - (kk * aa) ** 2) / np.sqrt(den)
        s, c = np.sin(psi + sgn * math.pi / 4), np.cos(psi + sgn * math.pi / 4)
        h += A * c; hx += A * -s * k0 * sec; hy += A * s * k0 * sec * t * np.where(y >= 0, 1, -1)
    f = C * fade * m
    return h * f, hx * f, hy * f

def halfbeam(u):
    uc = np.clip(u, 0, L)
    return 0.5 * B * np.maximum(np.clip(uc / (0.3 * L), 0, 1), 1e-6) ** 0.6 * (1 - 0.25 * sm(0.75 * L, L, uc))

def ridgeS(p): return 0.22 + 0.14 * p['phi']
def ridgeL(p): return L * (0.26 - 0.08 * p['phi'])
def ka(p): return min(max(math.sqrt(max(p['hb'], 0) / 0.6), 0.5), 1.5)

def hull_uv(p, px, pz):
    dx, dz = px - p['bx'], pz - p['bz']; F = (p['fx'], p['fz']); n = (F[1], -F[0])
    return -(dx * F[0] + dz * F[1]), dx * n[0] + dz * n[1], F, n

def shipT(p, px, pz, aa, tr):   # wkShipT: (h, dh/dx, dh/dz)
    x, y, gx, gy = tr[0], tr[1], tr[2], tr[3]
    k0, CK, sigh, hb, hm, wr = p['k0'], p['CK'], p['sigh'], p['hb'], p['hm'], p['wr']
    rn = 0.15 * L + 0.5 * B
    sq = 0.3536 / p['tanArm'] if STYLE in ('v10', 'v11') else 1.0
    k1 = kelvin(x, y * sq, k0, CK, sigh, aa, rn); k2 = kelvin(x - L, y * sq, k0, CK, sigh, aa, rn)
    kh, kx, ky = k1[0] - 0.6 * k2[0], k1[1] - 0.6 * k2[1], sq * (k1[2] - 0.6 * k2[2])
    if STYLE == 'v11':
        f = sm(0.0, 0.02 * L + 1.0, x) * vis(CK / np.sqrt(np.maximum(k0 * x, 1.0))) * (1 - sm(3 * L, 4 * L, x)) * (1 - sm(0.75 * p['reach'], p['reach'], x)) * ((x > 0) & (x < min(p['reach'], 4 * L)))
    elif STYLE == 'v10':
        f = sm(0.0, 0.02 * L + 1.0, x) * np.exp(-x / (2 * L)) * (1 - sm(2.5 * L, 4 * L, x)) * (1 - sm(0.75 * p['reach'], p['reach'], x)) * ((x > 0) & (x < min(p['reach'], 4 * L)))
    else:
        f = sm(0.0, 0.02 * L + 1.0, x) * np.exp(-x / (5 * L)) * (1 - sm(0.75 * p['reach'], p['reach'], x)) * ((x > 0) & (x < p['reach']))
    if STYLE in ('v10', 'v11'): f = f * (np.abs(y * sq) < 0.45 * x + 0.5 * L)   # the shader's cost cut (outside the V)
    H = f * kh; Hx = f * (kx * gx[0] + ky * gy[0]); Hz = f * (kx * gx[1] + ky * gy[1])
    u, v, F, n = hull_uv(p, px, pz); sv = np.where(v >= 0, 1.0, -1.0); av = np.abs(v)
    m = (u > -0.3 * L) & (u < 1.4 * L) & (av < 2 * B + 0.3 * L)
    hbw = halfbeam(u); out = np.maximum(av - hbw, 0)
    su = 0.05 * L + 0.3 * B; du = u + 0.02 * L; b7 = 0.7 * B
    h1 = hb * np.exp(-(du * du) / (su * su) - (v * v) / (b7 * b7)); hu = h1 * (-2 * du / (su * su)); hv = h1 * (-2 * v / (b7 * b7)); h = h1.copy()
    sR, lR = ridgeS(p), 1.2 * ridgeL(p)
    dr = av - (0.15 * B + sR * u); er = np.exp(-np.maximum(u, 0) / lR); ss = sm(-0.03 * L, 0.02 * L, u)
    h2 = 0.85 * hb * np.exp(-(dr * dr) / (wr * wr)) * er * ss; dd = -2 * dr / (wr * wr)
    h += h2; hv += h2 * dd * sv; hu += h2 * (dd * -sR - np.where(u > 0, 1 / lR, 0))
    w3 = sm(0.03 * L, 0.15 * L, u) * (1 - sm(0.75 * L, 0.98 * L, u)); h3 = -hm * w3 * np.exp(-out / (0.6 * B))
    h += h3; hv += h3 * np.where(out > 0, -1 / (0.6 * B), 0) * sv
    s2 = 0.08 * L + 0.3 * B; ds = u - 1.08 * L; b8 = 0.8 * B
    h4 = 0.35 * hb * np.exp(-(ds * ds) / (s2 * s2) - (v * v) / (b8 * b8)); h += h4; hu += h4 * (-2 * ds / (s2 * s2)); hv += h4 * (-2 * v / (b8 * b8))
    H += m * h; Hx += m * (-hu * F[0] + hv * n[0]); Hz += m * (-hu * F[1] + hv * n[1])
    return H, Hx, Hz

def armT(p, aa, tr, px=None, pz=None):   # wkArmT: foam, dh/dx, dh/dz, h (px, pz: world points, for the v11 breaking noise)
    x, y, gx, gy = tr[0], tr[1], tr[2], tr[3]
    k0, Fr, tA = p['k0'], p['Fr'], p['tanArm']; K = ka(p)
    v10 = STYLE in ('v10', 'v11'); v11 = STYLE == 'v11'
    m = (x > 0) & (x <= min(p['reach'], (4 if v10 else 8) * L))
    ay = np.abs(y); dm = ay - tA * x
    wl0 = (0.025 * B + 0.4 + 0.002 * x) if v10 else (0.04 * B + 0.5 + 0.004 * x); wl = np.clip(2.5 * aa, wl0, 2 * wl0); wb = 0.5 * B + 0.03 * x
    wq = dm / np.where(dm < 0, 3 * wb, wb); lq = dm / wl
    win = np.exp(-wq * wq); lineW = np.exp(-lq * lq) * np.sqrt(wl0 / wl)
    if v10: m = m & (dm <= 4 * wb) & (dm >= -12 * wb)   # the shader's cost cut (off the arm)
    if v11:
        x0 = 0.5 * L; Ad = 0.25 * p['hb'] * (np.maximum(x, x0) / x0) ** (-1.0 / 3.0); vv = vis(Ad) * (1 - sm(3 * L, 4 * L, x))
        fx = sm(0.05 * L, 0.2 * L, x) * (Ad / max(0.25 * p['hb'], 1e-3)) * vv
    else: fx = sm(0.05 * L, 0.2 * L, x) * (np.exp(-x / (1.5 * L)) * (1 - sm(2 * L, 4 * L, x)) if v10 else np.exp(-x / (2.5 * L)) * (1 - sm(5 * L, 8 * L, x)))
    sp, spf = float(sm(0.10, 0.25, Fr)), float(sm(0.14, 0.32, Fr))
    kc = 1.2247 * k0; pc = kc * (x - ay * 0.7071); dsh = 0.5 + 0.5 * np.cos(2 * pc + 0.7854)
    foam = (0.8 * K * spf * fx * lineW * (0.4 + 0.6 * dsh * dsh) * (1 - sm(0.4 * L, 1.3 * L, x))) if v10 else 1.1 * K * spf * fx * lineW * (0.4 + 0.6 * dsh * dsh)
    e1 = np.exp(-(kc * aa) ** 2)
    hA = 0.25 * p['hb'] * sp * fx * win * e1
    if v11: c = -hA * kc * np.sin(pc) + 0.03 * K * sp * fx * win * np.exp(-9 * (kc * aa) ** 2) * np.cos(3 * pc + 1.3)
    else: c = -(hA * kc + 0.13 * K * sp * fx * win * e1) * np.sin(pc) + 0.06 * K * sp * fx * win * np.exp(-9 * (kc * aa) ** 2) * np.cos(3 * pc + 1.3)
    sy = np.where(y >= 0, 1.0, -1.0)
    gx_ = c * gx[0] - c * 0.7071 * sy * gy[0]; gz_ = c * gx[1] - c * 0.7071 * sy * gy[1]
    return foam * m, gx_ * m, gz_ * m, hA * np.cos(pc) * m

def near_foam(p, px, pz):
    sb, sw, wr = p['sb'], p['sw'], p['wr']
    u, v, F, n = hull_uv(p, px, pz); av = np.abs(v)
    m = ~((u < -0.1 * L) | (u > 1.1 * L) | (av > 2 * B + 0.35 * L))
    out = np.maximum(av - halfbeam(u), 0); dr = av - (0.15 * B + ridgeS(p) * u)
    rc = (dr - 0.1 * wr) / (0.45 * wr); rs = (dr - 0.7 * wr) / (0.7 * wr)
    roll = ka(p) * sb * (1.4 * np.exp(-rc * rc) + 0.55 * np.exp(-rs * rs)) * np.exp(-np.maximum(u, 0) / (0.8 * ridgeL(p))) * sm(-0.01 * L, 0.005 * L, u)
    su = (u + 0.01 * L) / (0.025 * L + 0.1 * B); svv = v / (0.45 * B)
    stem = sb * np.exp(-su * su - svv * svv) * (1 + 0.6 * float(sm(0.25, 0.4, p['Fr'])))
    hull = sb * (1 - 0.55 * sm(0.3 * L, 0.8 * L, u) if STYLE == 'v11' else 1.0) * np.exp(-out / (0.5 + 0.06 * B)) * sm(0.03 * L, 0.12 * L, u) * (1 - sm(0.9 * L, 1.02 * L, u)) * (av > 0.3 * B)
    qo = out / (0.15 * B + 0.3); qu = (u - 0.92 * L) / (0.08 * L); quarter = 0.6 * sw * np.exp(-qo * qo - qu * qu)
    return np.clip(np.maximum(np.maximum(roll, stem), np.maximum(hull, quarter)), 0, 1) * m

def far_wash(p, tr):   # wkFarWashT (Hs 0)
    x, y, age = tr[0], tr[1], tr[4]; V, sw, pl = p['V'], p['sw'], p['plane']
    m = (x >= 0.9 * L) & (x <= p['reach'])
    t = np.maximum(age - 0.55 * L / max(V, 1.0), 0); ramp = sm(0.9 * L, L, x)
    w0 = 0.6 * B * (1 + pl); wT = np.sqrt(w0 * w0 + 4 * (0.008 * B * V + 0.2) * t)
    th = min(sw * (1 + 0.8 * pl), 1.0) * ramp * np.exp(-t / 30.0) * (w0 / wT) * np.exp(-(y * y) / (wT * wT))
    return th * (1 - sm(0.8 * p['reach'], p['reach'], x)) * m

def seed(p, px, pz):   # wkSeed of wake_foam_cs.hlsl: (thick, breaking) - the hull-side seeds of the world-space history
    sb, sw, pl, tf, wr = p['sb'], p['sw'], p['plane'], p['turn'], p['wr']
    u, v, F, n = hull_uv(p, px, pz); av = np.abs(v)
    m = (u > -0.2 * L) & (u < 1.2 * L) & (av < 2.5 * B + 0.4 * L)
    out = np.maximum(av - halfbeam(u), 0)
    bu = (u + 0.01 * L) / (0.04 * L + 0.25 * B); bv = v / (0.6 * B); thick = sb * np.exp(-bu * bu - bv * bv)
    dr = av - (0.15 * B + ridgeS(p) * u); wq = 0.35 * wr
    thick = np.maximum(thick, sb * 0.9 * np.exp(-(dr * dr) / (wq * wq)) * np.exp(-np.maximum(u, 0) / (0.9 * ridgeL(p))) * sm(-0.02 * L, 0.02 * L, u))
    so = 0.12 * B + 0.3; side = sb * 0.7 * np.exp(-(out * out) / (so * so)) * sm(-0.02 * L, 0.05 * L, u) * (1 - sm(0.45 * L, 0.75 * L, u))
    sq = 0.15 * B + 0.3; uq = (u - 0.88 * L) / (0.1 * L); quarter = 0.5 * sw * np.exp(-(out * out) / (sq * sq) - uq * uq)
    outer = (p['Rs'] != 0) & (np.where(v >= 0, 1, -1) != (1 if p['Rs'] > 0 else -1))
    side = side * np.where(outer, 1 + 1.5 * tf, 1 - 0.6 * tf)
    sk = 0.25 * B + 0.5 + (min(0.15 * tf, 0.25) * np.maximum(u - 0.3 * L, 0) if STYLE == 'v11' else 0.0); skid = tf * sw * np.exp(-(out * out) / (sk * sk)) * sm(0.25 * L, 0.5 * L, u) * (1 - sm(0.95 * L, 1.1 * L, u)) * outer
    vw = v / (0.6 * B * (1 + pl)); wash = sw * (1 + 0.8 * pl) * sm(0.9 * L, L, u) * (1 - sm(1.06 * L, 1.15 * L, u)) * np.exp(-vw ** 4)
    brk = np.clip(np.maximum(thick, side), 0, 1) * np.exp(-(np.maximum(out - 0.75 * B, 0) / (0.3 * B)) ** 2)
    th = np.clip(np.maximum(0.5 * quarter, np.maximum(skid, wash)), 0, 1)
    return th * m, 0.8 * brk * m, np.maximum(th, np.clip(wash * 1.2, 0, 1)) * m

# ---------------- foam history (CS_WakeFoam): world grid 2 m, decay 30 s / 3 s, spreading, seeds blended over 0.08 s
class Hist:
    def __init__(self, x0, z0, n, tex=2.0):
        self.x0, self.z0, self.n, self.tex = x0, z0, n, tex
        self.r = np.zeros((n, n), np.float32); self.g = np.zeros((n, n), np.float32); self.b = np.zeros((n, n), np.float32)
    def step(self, p, dt, decay=True):   # decay=False: one more ship seeding in the same step
        if decay:
            self.r *= math.exp(-dt / 30.0); self.g *= math.exp(-dt / 3.0)
            D = 0.008 * B * p['V'] + 0.2; k = min(D * dt / (self.tex ** 2), 0.2)
            r = self.r; nb = np.zeros_like(r); nb[1:, :] += r[:-1, :]; nb[:-1, :] += r[1:, :]; nb[:, 1:] += r[:, :-1]; nb[:, :-1] += r[:, 1:]
            self.r = r + k * (nb - 4 * r)
            self.b *= math.exp(-dt / 150.0); Ds = 0.02 * B * p['V'] + 0.5; ks_ = min(Ds * dt / (self.tex ** 2), 0.2)
            q = self.b; nb = np.zeros_like(q); nb[1:, :] += q[:-1, :]; nb[:-1, :] += q[1:, :]; nb[:, 1:] += q[:, :-1]; nb[:, :-1] += q[:, 1:]
            self.b = q + ks_ * (nb - 4 * q)
        cx, cz = p['bx'] - p['fx'] * 1.25 * L, p['bz'] - p['fz'] * 1.25 * L; rr = 1.7 * L + B
        i0 = max(int((cx - rr - self.x0) / self.tex), 0); i1 = min(int((cx + rr - self.x0) / self.tex) + 1, self.n)
        j0 = max(int((cz - rr - self.z0) / self.tex), 0); j1 = min(int((cz + rr - self.z0) / self.tex) + 1, self.n)
        if i1 <= i0 or j1 <= j0: return
        gx, gz = np.meshgrid(self.x0 + (np.arange(i0, i1) + 0.5) * self.tex, self.z0 + (np.arange(j0, j1) + 0.5) * self.tex)
        th, br, sl = seed(p, gx, gz); ks = 1 - math.exp(-dt / 0.08)
        S = self.b[j0:j1, i0:i1]; self.b[j0:j1, i0:i1] = np.maximum(S, S + (sl - S) * ks)
        R = self.r[j0:j1, i0:i1]; Gg = self.g[j0:j1, i0:i1]
        self.r[j0:j1, i0:i1] = np.maximum(R, R + (th - R) * ks); self.g[j0:j1, i0:i1] = np.maximum(Gg, Gg + (br - Gg) * ks)
    def sample(self, px, pz):
        fi = (px - self.x0) / self.tex - 0.5; fj = (pz - self.z0) / self.tex - 0.5
        i = np.clip(np.floor(fi).astype(int), 0, self.n - 2); j = np.clip(np.floor(fj).astype(int), 0, self.n - 2)
        a = np.clip(fi - i, 0, 1); b = np.clip(fj - j, 0, 1)
        def bil(t): return (t[j, i] * (1 - a) + t[j, i + 1] * a) * (1 - b) + (t[j + 1, i] * (1 - a) + t[j + 1, i + 1] * a) * b
        return bil(self.r), bil(self.g)
    def sample3(self, px, pz):
        a, b = self.sample(px, pz)
        fi = (px - self.x0) / self.tex - 0.5; fj = (pz - self.z0) / self.tex - 0.5
        i = np.clip(np.floor(fi).astype(int), 0, self.n - 2); j = np.clip(np.floor(fj).astype(int), 0, self.n - 2)
        u = np.clip(fi - i, 0, 1); v = np.clip(fj - j, 0, 1); t = self.b
        return a, b, (t[j, i] * (1 - u) + t[j, i + 1] * u) * (1 - v) + (t[j + 1, i] * (1 - u) + t[j + 1, i + 1] * u) * v

# ---------------- one picture: top-down, z up, sun from the north-west, foam white
def fields(p, px, pz, aa, old, far=False):
    tr = trail_old(p, px, pz) if old else trail_new(p, px, pz)
    H, Hx, Hz = shipT(p, px, pz, aa, tr)
    fa, ax, az, ah = armT(p, aa, tr)
    return H, Hx + ax, Hz + az, ah, fa, near_foam(p, px, pz), (far_wash(p, tr) if far else None)

def render(p, hist, win, res, old, far=False):
    x0, z0, size = win
    px, pz = np.meshgrid(x0 + (np.arange(res) + 0.5) * size / res, z0 + size - (np.arange(res) + 0.5) * size / res)
    aa = 0.6 * size / res
    H, gx, gz, ah, fa, nf, fw = fields(p, px, pz, aa, old, far)
    gx = np.clip(gx, -0.3, 0.3); gz = np.clip(gz, -0.3, 0.3)
    nx, ny, nz = -gx, np.ones_like(gx), -gz; nl = 1 / np.sqrt(nx * nx + ny * ny + nz * nz)
    Ld = np.array([-0.45, 0.55, 0.70]); Ld /= np.linalg.norm(Ld)
    lit = (nx * Ld[0] + ny * Ld[1] + nz * Ld[2]) * nl
    shade = np.clip(0.35 + 2.6 * (lit - Ld[1]) + 0.65, 0.2, 2.0)   # flat water = 1.0; relief exaggerated x2.6 for a top-down print
    sea = np.array([0.06, 0.20, 0.27])
    col = sea[None, None, :] * shade[..., None] * (1 - 0.3 * np.clip(-H / 1.0, 0, 1))[..., None]
    if far: thick, brk = fw, np.zeros_like(fw)
    else: thick, brk = hist.sample(px, pz)
    foam = np.clip(np.maximum.reduce([thick * 0.9, brk * 0.85, nf * 0.95, fa * 0.8]), 0, 0.95)
    col = col * (1 - foam[..., None]) + np.array([0.86, 0.88, 0.86])[None, None, :] * foam[..., None]
    img = Image.fromarray((np.clip(col, 0, 1) ** (1 / 1.4) * 255).astype(np.uint8))
    d = ImageDraw.Draw(img)
    # hull outline (dark), bow -> stern
    F = np.array([p['fx'], p['fz']]); n = np.array([F[1], -F[0]]); pts = []
    for s_ in (1, -1):
        for u in (np.linspace(0, L, 12) if s_ == 1 else np.linspace(L, 0, 12)):
            w = float(halfbeam(np.array(u))) * s_
            wx, wz = p['bx'] - F[0] * u + n[0] * w, p['bz'] - F[1] * u + n[1] * w
            pts.append(((wx - x0) / size * res, (z0 + size - wz) / size * res))
    d.polygon(pts, fill=(70, 70, 72))
    return img, fa, H

def main():
    t_end = 160.0
    xs, zs, psis, Vs = manoeuvre(t_end)
    snd = Sender(); path = None; hist = Hist(-400.0, -900.0, 1300)
    shots = [40.0, 62.0, 70.0, 78.0, 86.0, 94.0, 102.0, 110.0, 118.0, 126.0, 134.0, 145.0, 155.0]
    win = (300.0, -500.0, 1900.0); res = 760
    zoom = 520.0
    frames = {'old': [], 'new': []}
    for i in range(len(xs)):
        t = i * DT; x, z, psi, V = xs[i], zs[i], psis[i], Vs[i]
        fx, fz = math.cos(psi), math.sin(psi)
        om = snd.yaw(x, z, fx, fz, V)
        if path is None: path = Path(x, z, fx, fz, V, t)
        else: path.step(x, z, fx, fz, t)
        pn = prep(x, z, fx, fz, V, om, path, t, old=False)
        if i % 3 == 0: hist.step(pn, 3 * DT)
        for s in shots:
            if abs(t - s) < DT / 2:
                po = prep(x, z, fx, fz, V, om, None, t, old=True)
                for tag, pp in (('old', po), ('new', pn)):
                    img, _, _ = render(pp, hist, win, res, tag == 'old')
                    zw = (pp['bx'] - 0.55 * zoom - pp['fx'] * 0.25 * zoom, pp['bz'] - 0.45 * zoom - pp['fz'] * 0.25 * zoom, zoom)
                    zimg, _, _ = render(pp, hist, zw, 520, tag == 'old')
                    lab = f"{'v8c (old)' if tag == 'old' else 'v9 (path)'}  t={t:.0f}s  V={V / 0.5144:.0f} kn  heading {math.degrees(psi):.0f} deg"
                    for im in (img, zimg): ImageDraw.Draw(im).text((8, 6), lab, fill=(255, 255, 255))
                    img.save(os.path.join(OUT, f'{tag}_t{int(s):03d}.png')); zimg.save(os.path.join(OUT, f'{tag}_t{int(s):03d}_near.png'))
                    frames[tag].append(img)
                if abs(s - 118.0) < 0.1:   # far camera: the stern wash from wkFarWash (no history) old vs new
                    for tag, pp in (('old', po), ('new', pn)):
                        img, _, _ = render(pp, hist, win, res, tag == 'old', far=True)
                        ImageDraw.Draw(img).text((8, 6), f"{'v8c' if tag == 'old' else 'v9'} far-camera wash (wkFarWash) t={t:.0f}s", fill=(255, 255, 255))
                        img.save(os.path.join(OUT, f'{tag}_farwash_t118.png'))
                print('shot', s, flush=True)
    # side-by-side strip + gifs
    for tag in ('old', 'new'):
        frames[tag][0].save(os.path.join(OUT, f'{tag}_turn.gif'), save_all=True, append_images=frames[tag][1:], duration=600, loop=0)
    sel = [1, 3, 5, 7, 9, 11]
    W = res // 2; strip = Image.new('RGB', (W * len(sel), W * 2))
    for c, k in enumerate(sel):
        strip.paste(frames['old'][k].resize((W, W)), (c * W, 0)); strip.paste(frames['new'][k].resize((W, W)), (c * W, W))
    strip.save(os.path.join(OUT, 'compare_old_top_new_bottom.png'))

def straight_check():
    """straight course: the path trail must give the very same field as v8c (no change of the straight look)."""
    x, z, V = 500.0, 0.0, V0
    pth = Path(x, z, 1.0, 0.0, V, 0.0)
    pn = prep(x, z, 1.0, 0.0, V, 0.0, pth, 0.0, old=False); po = prep(x, z, 1.0, 0.0, V, 0.0, None, 0.0, old=True)
    gx_, gz_ = np.meshgrid(np.arange(-900.0, 700.0, 2.0), np.arange(-600.0, 600.0, 2.0))
    tn, to = trail_new(pn, gx_, gz_), trail_old(po, gx_, gz_)
    an, ao = armT(pn, 1.2, tn), armT(po, 1.2, to)
    hn, ho = shipT(pn, gx_, gz_, 1.2, tn), shipT(po, gx_, gz_, 1.2, to)
    r = f"straight course, v9b (trail map) vs v8c: max |d foam| {np.abs(an[0] - ao[0]).max():.2e}, max |d h| {np.abs(hn[0] - ho[0]).max():.2e} m, max |d slope| {np.abs(hn[1] - ho[1]).max():.2e}"
    print(r)
    with open(os.path.join(OUT, 'straight_check.txt'), 'w') as f: f.write(r + '\n')

if __name__ == '__main__':
    straight_check()
    main()
