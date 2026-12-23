"""sim.py - offline attack simulator for BSP planes (point mass, vectorised over scenarios with numpy).

Plane: flight-path pitch with a rate limit of the class PitchSpd and acceleration PitchAccel (vehicleclasses.lua; flight ATK_REF2 pitches
at 0.9-1.0 x PitchSpd, validate.py), pitch floor -1.02 rad (the steepest recorded dive), turn rate v / TurnCircleRadius, speed from
throttle, gravity, drag and air brakes (constants fitted to ATK_REF2 and, the brakes, to ATK_B20: SBD reaches 110 m/s at -1.0 rad with 0.7 power and keeps 97 m/s
under 0.5 brake; Emily brakes from 101 to 56 m/s in 6 s at -1.0 rad: brake x (1 + 28 DragPitchRatio)).
Bombs: the exe's fall time (7BCC80): u = vy - 3, t = (u + sqrt(u^2 + 2 g h)) / g, no drag, so the throw is v_h * t; aim errors of
robots.lua SPNormal (DiveBombTargetHError 10 across the ship, VError 5 along; LevelBomb 20 / 50) and an assumed dispersion of 1 % of the
slant range. Torpedo: the game's aircraft torpedo (bulletclasses arcade 27 / 29): runs 51.444 m/s for FlyTime 60 s; breaks when dropped
above MaxFall (50 m JP, 60 m US); an assumed 1 degree heading scatter. A hit = the weapon inside the hull rectangle (length x beam).
Ship: steady course, or (evade, 70 %) a hard turn of 1.5-4 deg/s once the plane is within 1500 m, toward a torpedo seen TorpedoPredict 3.5-5 s before impact
(robots.lua ShipBot SPNormal). Flak proxy: hazard lam0 * exp(-slant / 800 m) per second, lam0 = 0.02 (relative only).

Controllers: OriginalDive / OriginalTorpedo replay the exe's behaviour as recorded in ATK_REF2 (surrogates, see validate.py);
NewDive / NewTorpedo are the proposed per-class rule controller, parameters from params.tsv."""
import math
from dataclasses import dataclass, field

import numpy as np

G = 9.8100004196167
DT = 0.1
PITCH_FLOOR = -1.02
TORP_SPEED, TORP_TIME = 51.444, 60.0
LAM0, FLAK_SCALE = 0.02, 800.0
EVADE_RANGE = 1500.0
# DRAG_K, BRAKE_PITCHDRAG fitted to ATK_REF2 (see module text); BRAKE_K fitted to flight ATK_B20 (our glide, full brakes, power 0.3: the
# game held 64-67 m/s at pitch -0.86..-0.98, least squares over 1983 ticks of 11 dives, extract_ctl.py; validate.py check 5d). The
# ATK_REF2 value 13 held 72 m/s there; 19.4 also brings the ATK_REF2 flying boats' and Val's braked speeds closer (Val 93 vs 89 m/s at 350 m)
DRAG_K, BRAKE_K, BRAKE_PITCHDRAG = 0.83, 19.4, 28.0
# the push-over (nose down from level) as the game flies it: fitted to the 18 push-overs of flight ATK_B23 (D3A and Kate, our glide's
# pitch command recorded): the nose-down rate grows with speed up to PitchSpd x NegativePitchRatio at PUSH_V_FULL (0.24 rad/s at 60 m/s),
# its onset PitchAccel x PUSH_ACC_K (0.40 rad/s^2); pitch RMS 0.02 rad against 0.07-0.10 with the class numbers as they are (the plane then
# reached the dive line ~35 m too close). ATK_REF2's fast dives keep their 0.74-0.90 x PitchSpd (validate.py check 2)
PUSH_V_FULL, PUSH_ACC_K = 75.0, 0.29
# the game's pilot ground avoidance (flight ATK_B22, 13 D3A dives): in a steep dive the plane leaves its pitch command and slows when the
# time to reach the sea at its vertical speed falls under ~5 s (pitch off the command at 4.6-5.2 s, braking from 4.8 s; validate.py 5f).
# AVOID_T: the pilot takes over (pull-out, brakes); AVOID_PITCH: only dives steeper than this (data from dives only). RELEASE_T: the
# release test's floor in time to impact (AVOID_T + margin; the game's sink is measured, ctlTick kAvoidSeconds)
AVOID_T, AVOID_PITCH, RELEASE_T = 4.8, -0.35, 5.3


def time_to_sea(v, p, h):
    """seconds to the sea at the present vertical speed (inf when not sinking)"""
    sink = -v * np.sin(p)
    return np.where(sink > 1.0, np.maximum(h, 0.0) / np.maximum(sink, 1.0), np.inf)


class Plane:
    def __init__(self, c, cid):
        self.cid, self.name = cid, c['name']
        self.vmax, self.vtrav, self.vstall = c['MaxSpd'], c['TravelSpeed'], c['StallSpd']
        self.accel, self.qmax, self.qacc = c['Accel'], c['PitchSpd'], c.get('PitchAccel', 1.0)
        self.pitch_limit = c.get('PitchLimitAngle', 0.5)
        self.qdown = self.qmax * c.get('NegativePitchRatio', 0.7)      # nose-down rate at speed (ATK_REF2: SBD 0.25-0.33, Emily 0.11-0.16)
        self.qacc_down = self.qacc * PUSH_ACC_K                         # nose-down onset (push-over)
        self.turn_r = c['TurnCircleRadius']
        # brakes: AirBrakeDrag, stronger with DragPitchRatio (ATK_REF2: SBD 110 -> 97 m/s, Emily 101 -> 56 m/s under the same 0.5 brake)
        self.brake = c.get('AirBrakeDrag', 0.3) * (1.0 + BRAKE_PITCHDRAG * c.get('DragPitchRatio', 0.0))
        self.japanese = c.get('Race', 2.0) == 1.0
        self.max_fall = 50.0 if self.japanese else 60.0


@dataclass
class State:                      # one flight (validate.py); fly() broadcasts it
    x: float
    z: float
    h: float
    v: float
    pitch: float
    heading: float


@dataclass
class Ship:
    speed: float = 0.0
    heading: float = 0.0
    length: float = 130.0
    beam: float = 18.0
    evade: bool = False


SHIPS = [(130.0, 18.0), (110.0, 11.0), (200.0, 20.0), (250.0, 30.0)]   # AK, DD, CA, CV (m)


@dataclass
class Batch:
    n: int
    x: np.ndarray
    z: np.ndarray
    h: np.ndarray
    v: np.ndarray
    p: np.ndarray
    q: np.ndarray
    hd: np.ndarray
    sx: np.ndarray
    sz: np.ndarray
    sv: np.ndarray
    shd: np.ndarray
    sL: np.ndarray
    sB: np.ndarray
    evade: np.ndarray
    turn: np.ndarray               # ship turn rate when evading, rad/s (signed)
    predict: np.ndarray            # s
    rng: np.random.Generator
    t: float = 0.0
    released: np.ndarray = None
    rel_h: np.ndarray = None
    rel_r: np.ndarray = None
    hit: np.ndarray = None
    logS: np.ndarray = None        # log survival (flak proxy)
    surv_rel: np.ndarray = None
    crashed: np.ndarray = None
    done: np.ndarray = None
    evading: np.ndarray = None
    torp: dict = field(default_factory=dict)
    bombs: list = field(default_factory=list)
    exposure: np.ndarray = None
    est: tuple = None

    def __post_init__(self):
        z = np.zeros(self.n)
        self.released, self.crashed, self.done, self.evading = (z > 1, z > 1, z > 1, z > 1)
        self.hit, self.logS, self.exposure = z.copy(), z.copy(), z.copy()
        self.rel_h, self.rel_r, self.surv_rel = z + np.nan, z + np.nan, z.copy()


def scenarios(n, kind, seed, h0=None):
    """n random attacks: plane 3000 m out at a random aspect, ship 0-12 m/s, 70 % evade"""
    rng = np.random.default_rng(seed)
    aspect = rng.uniform(-math.pi, math.pi, n)
    sv = rng.uniform(0.0, 12.0, n)
    shd = np.zeros(n)
    r0 = 3000.0
    x, z = r0 * np.cos(aspect + math.pi), r0 * np.sin(aspect + math.pi)
    typ = rng.integers(0, len(SHIPS), n)
    L = np.array([SHIPS[i][0] for i in typ])
    B = np.array([SHIPS[i][1] for i in typ])
    h = np.full(n, h0 if h0 else (250.0 if kind == 'torpedo' else 1300.0))
    b = Batch(n, x, z, h, np.full(n, 60.0), np.zeros(n), np.zeros(n), np.arctan2(-z, -x),
              np.zeros(n), np.zeros(n), sv, shd, L, B, rng.random(n) < 0.7,
              np.radians(rng.uniform(1.5, 4.0, n)) * rng.choice([-1.0, 1.0], n), rng.uniform(3.5, 5.0, n), rng)
    return b


def from_state(s, ship, seed=1):
    b = Batch(1, np.array([s.x]), np.array([s.z]), np.array([s.h]), np.array([s.v]), np.array([s.pitch]), np.zeros(1),
              np.array([s.heading]), np.zeros(1), np.zeros(1), np.array([ship.speed]), np.array([ship.heading]),
              np.array([ship.length]), np.array([ship.beam]), np.array([ship.evade]), np.array([math.radians(3.0)]),
              np.array([4.0]), np.random.default_rng(seed))
    return b


def wrap(a):
    return (a + math.pi) % (2 * math.pi) - math.pi


def fall_time(vy, h):
    u = vy - 3.0
    return (u + np.sqrt(np.maximum(u * u + 2 * G * np.maximum(h, 0.0), 0.0))) / G


def ship_vel(b):
    return b.sv * np.cos(b.shd), b.sv * np.sin(b.shd)


THROW_K = 0.75      # bomb drag, assumed: the recorded SBD release (h 241, R 151) is 0.64 x the drag-free throw, the window openings 0.77-1.08


def bomb_impact(b):
    """predicted impact point (no errors) of a bomb released now: the exe's fall time, the throw shortened by THROW_K"""
    vh = b.v * np.cos(b.p)
    vy = b.v * np.sin(b.p)               # vertical speed, up positive
    tf = fall_time(vy, b.h)
    return b.x + THROW_K * vh * np.cos(b.hd) * tf, b.z + THROW_K * vh * np.sin(b.hd) * tf, tf


def lead_point(b, tf):
    """where the plane thinks the ship will be after tf seconds (straight course; the pilot's estimate of speed and course is off by
    sigma 1.5 m/s and 5 degrees, drawn once per attack; assumed for every logic alike)"""
    if b.est is None:
        b.est = (b.rng.normal(0.0, 1.5, b.n), np.radians(b.rng.normal(0.0, 5.0, b.n)))
    v, hd = np.maximum(b.sv + b.est[0], 0.0), b.shd + b.est[1]
    return b.sx + v * np.cos(hd) * tf, b.sz + v * np.sin(hd) * tf


def in_hull(px, pz, sx, sz, shd, L, B):
    dx, dz = px - sx, pz - sz
    c, s = np.cos(shd), np.sin(shd)
    along, across = dx * c + dz * s, -dx * s + dz * c
    return (np.abs(along) <= L / 2) & (np.abs(across) <= B / 2), along, across


def speed_rate(plane, v, p, thr, brake):
    """dv/dt (m/s^2): power, drag, gravity along the flight path, air brakes"""
    x2 = (v / plane.vmax) ** 2
    return plane.accel * (thr - DRAG_K * x2) - G * np.sin(p) - BRAKE_K * plane.brake * brake * x2


PILOT_SHIP_AVOID = 0.0    # m: see step
PILOT_GROUND, PILOT_MARGIN = 0.0, 10.0    # m: the pilot's ground under a torpedo run (the world's: the sea) and its margin: the run clears
# the pilot's ground avoidance over the sea on the final above 10 m (C++ kSeaGuard); kept on, a flying boat's margin is 35-58 m (ATK_B29b)


def step(b, plane, pitch_cmd, hd_cmd, thr, brake, release, weapon):
    live = ~(b.done | b.crashed)
    # the game's ground avoidance overrides a steep dive near the sea (AVOID_T): nose up, brakes
    avoid = (b.p < AVOID_PITCH) & (time_to_sea(b.v, b.p, b.h) < AVOID_T)
    pitch_cmd = np.where(avoid, np.maximum(pitch_cmd, 0.3), pitch_cmd)
    brake = np.where(avoid, np.maximum(brake, 1.0), brake)
    # the pilot's own ground avoidance (99F1C0) on a torpedo run: no lower than PILOT_MARGIN over the pilot's ground. The run sets the
    # pilot's ground to the world's (sea: PILOT_GROUND 0); on its avoid-zone map the REF scene's water off Midway reads 60-80 m
    # (ATK_B26b / B27b: Kate held at 86 m, PBY at 90 m against a full nose-down command)
    if weapon == 'torpedo':
        pitch_cmd = np.where(b.h < PILOT_GROUND + PILOT_MARGIN, np.maximum(pitch_cmd, 0.05), pitch_cmd)
        # the pilot's vehicle avoidance climbing over the target ship from PILOT_SHIP_AVOID m (0: off on the final run, as the run sets it;
        # ATK_B28b: an H8K lifted from 49 to 60 m from 600 m out)
        near_ship = np.hypot(b.x - b.sx, b.z - b.sz) < PILOT_SHIP_AVOID
        pitch_cmd = np.where(near_ship & ~b.released, np.maximum(pitch_cmd, 0.05), pitch_cmd)
    # pitch: rate toward the command, limited by PitchSpd and PitchAccel
    pitch_cmd = np.clip(pitch_cmd, PITCH_FLOOR, 0.6)
    q_des = np.clip(2.0 * (pitch_cmd - b.p), -plane.qdown * np.minimum(b.v / PUSH_V_FULL, 1.0), plane.qmax)
    b.q = b.q + np.clip(q_des - b.q, -plane.qacc_down * DT, plane.qacc * DT)
    b.p = np.clip(b.p + b.q * DT, PITCH_FLOOR, 0.6)
    # heading
    wmax = b.v / plane.turn_r
    b.hd = wrap(b.hd + np.clip(wrap(hd_cmd - b.hd), -wmax * DT, wmax * DT))
    # speed
    b.v = np.maximum(b.v + speed_rate(plane, b.v, b.p, thr, brake) * DT, plane.vstall)
    vh = b.v * np.cos(b.p)
    b.x = np.where(live, b.x + vh * np.cos(b.hd) * DT, b.x)
    b.z = np.where(live, b.z + vh * np.sin(b.hd) * DT, b.z)
    b.h = np.where(live, b.h + b.v * np.sin(b.p) * DT, b.h)
    b.crashed |= live & (b.h < 2.0)
    # ship
    rng_now = np.hypot(b.x - b.sx, b.z - b.sz)
    b.evading |= b.evade & (rng_now < EVADE_RANGE)
    b.shd = wrap(b.shd + np.where(b.evading, b.turn, 0.0) * DT)
    vx, vz = ship_vel(b)
    b.sx, b.sz = b.sx + vx * DT, b.sz + vz * DT
    # flak proxy
    slant = np.hypot(rng_now, b.h)
    lam = LAM0 * np.exp(-slant / FLAK_SCALE)
    b.logS -= np.where(live, lam * DT, 0.0)
    b.exposure += np.where(live & (slant < 2000), DT, 0.0)
    # weapon release
    new = live & release & ~b.released
    if new.any():
        b.released |= new
        b.rel_h = np.where(new, b.h, b.rel_h)
        b.rel_r = np.where(new, rng_now, b.rel_r)
        b.surv_rel = np.where(new, np.exp(b.logS), b.surv_rel)
        if weapon == 'torpedo':
            drop_t = np.sqrt(2 * np.maximum(b.h, 0) / G)
            ok = new & (b.h <= plane.max_fall)
            tx = b.x + vh * np.cos(b.hd) * drop_t
            tz = b.z + vh * np.sin(b.hd) * drop_t
            thd = b.hd + np.radians(b.rng.normal(0.0, 1.0, b.n))
            off = b.rng.uniform(-10.0, 10.0, b.n)        # TorpTargetHError 10 m across the run
            tx, tz = tx - off * np.sin(thd), tz + off * np.cos(thd)
            T = b.torp
            if not T:
                T.update(x=np.zeros(b.n), z=np.zeros(b.n), hd=np.zeros(b.n), t0=np.zeros(b.n), run=np.zeros(b.n), on=np.zeros(b.n, bool))
            T['x'], T['z'], T['hd'] = np.where(ok, tx, T['x']), np.where(ok, tz, T['z']), np.where(ok, thd, T['hd'])
            T['t0'], T['on'] = np.where(ok, b.t + drop_t, T['t0']), T['on'] | ok
            b.done |= new & ~ok                           # a broken torpedo (dropped above MaxFall)
        else:
            ix, iz, tf = bomb_impact(b)
            slant_i = np.hypot(ix - b.x, b.h)
            # aim error relative to the ship's axis + dispersion
            c, s = np.cos(b.shd), np.sin(b.shd)
            ea = b.rng.uniform(-1, 1, b.n) * (5.0 if weapon == 'dive' else 50.0) + b.rng.normal(0, 0.01, b.n) * slant_i
            ec = b.rng.uniform(-1, 1, b.n) * (10.0 if weapon == 'dive' else 20.0) + b.rng.normal(0, 0.01, b.n) * slant_i
            ix, iz = ix + ea * c - ec * s, iz + ea * s + ec * c
            for i in np.nonzero(new)[0]:
                b.bombs.append([i, ix[i], iz[i], b.t + tf[i]])
    # bombs land
    keep = []
    for i, ix, iz, ti in b.bombs:
        if b.t >= ti:
            inside, *_ = in_hull(np.array([ix]), np.array([iz]), b.sx[i:i + 1], b.sz[i:i + 1], b.shd[i:i + 1], b.sL[i:i + 1], b.sB[i:i + 1])
            b.hit[i] = max(b.hit[i], float(inside[0]))
            b.done[i] = True
        else:
            keep.append([i, ix, iz, ti])
    b.bombs = keep
    # torpedoes run
    T = b.torp
    if T and T['on'].any():
        run = T['on'] & (b.t >= T['t0'])
        nx, nz = T['x'] + TORP_SPEED * np.cos(T['hd']) * DT, T['z'] + TORP_SPEED * np.sin(T['hd']) * DT
        # the ship sees it coming: turns toward the torpedo track (combs it) once impact is TorpedoPredict away
        tti = np.hypot(b.sx - T['x'], b.sz - T['z']) / TORP_SPEED
        seen = run & b.evade & (tti < b.predict)
        want = wrap(T['hd'] + math.pi - b.shd)
        b.shd = np.where(seen, wrap(b.shd + np.clip(want, -np.abs(b.turn) * DT, np.abs(b.turn) * DT)), b.shd)
        inside = np.zeros(b.n, bool)
        for f in (0.25, 0.5, 0.75, 1.0):
            ins, *_ = in_hull(T['x'] + (nx - T['x']) * f, T['z'] + (nz - T['z']) * f, b.sx, b.sz, b.shd, b.sL, b.sB)
            inside |= ins
        hit = run & inside
        b.hit = np.where(hit, 1.0, b.hit)
        T['run'] = T['run'] + np.where(run, DT, 0.0)
        end = hit | (run & (T['run'] > TORP_TIME))
        b.done |= end
        T['on'] &= ~end
        T['x'], T['z'] = np.where(run, nx, T['x']), np.where(run, nz, T['z'])
    b.t += DT


def fly(plane, state, ship, ctl, rng=None, record=False, tmax=150.0):
    b = from_state(state, ship) if isinstance(state, State) else state
    track = []
    shipxz = None
    while b.t < tmax and not (b.done | b.crashed).all():
        pc, hc, thr, brk, rel = ctl(b)
        step(b, plane, pc, hc, thr, brk, rel, ctl.weapon)
        # a plane that kept its weapon and is far past the ship ends the run
        past = ~b.released & (ctl.phase_end(b))
        b.done |= past
        if record:
            track.append((b.t, b.x[0], b.z[0], b.h[0], b.v[0], b.p[0]))
            shipxz = (b.sx[0], b.sz[0])
    res = dict(hit=b.hit, released=b.released, crashed=b.crashed, surv=np.exp(b.logS), surv_rel=b.surv_rel, rel_h=b.rel_h, rel_r=b.rel_r,
               exposure=b.exposure)
    if record:
        res.update(track=track, shipxz=shipxz, release=(b.rel_h[0], b.rel_r[0]) if b.released[0] else None)
    return res


# ----------------------------------------------------------------------------------------------------------------------------------
class Controller:
    weapon = 'dive'

    def __init__(self, plane, prm=None):
        self.plane, self.prm = plane, prm or {}
        self.passed = None

    def geometry(self, b, tf):
        ax, az = lead_point(b, tf)
        dx, dz = ax - b.x, az - b.z
        return ax, az, np.hypot(dx, dz), np.arctan2(dz, dx)

    def phase_end(self, b):
        """past the ship by 600 m, heading away"""
        dx, dz = b.sx - b.x, b.sz - b.z
        away = np.cos(np.arctan2(dz, dx) - b.hd) < 0
        return away & (np.hypot(dx, dz) > 600)


class OriginalDive(Controller):
    """the exe as recorded (ATK_REF2): level at cruise height to about 1000 m, then the glide state (9C5180) points the flight path at
    the ship (pitch = -1.15 x line of sight, floor -1.02), power 0.7 (DiveBombMaxPowerCtrl), brakes 0.5 under 600 m height (DiveBombMaxBrakeCtrl);
    release (2 bombs) when the height is below the ceiling (reach + 50 = 300 m; B20: 450 m for PitchSpd < 0.2) and above half of it,
    and the bomb's along-track miss is -20 % .. +25 % of the throw (the spacing/upper/lower window of the glide gate, fitted to the
    recorded SBD release and the Emily / Mavis window openings of ATK_REF2); else it keeps its bombs."""
    weapon = 'dive'

    def __init__(self, plane, prm=None, b20=True, aim25=False):
        super().__init__(plane, prm)
        self.ceiling = 450.0 if (b20 and plane.qmax < 0.2) else 300.0
        self.aim25 = aim25          # sensitivity: the aim test of dive_gate.py (|along miss| < 25 m) instead of the fitted window

    def __call__(self, b):
        ix, iz, tf = bomb_impact(b)
        ax, az, dist, brg = self.geometry(b, tf)
        los = np.arctan2(b.h, np.hypot(b.sx - b.x, b.sz - b.z))
        gliding = dist < 1000.0
        if not hasattr(self, 'glide'):
            self.glide = np.zeros(b.n, bool)
        self.glide |= gliding
        # ATK_REF2: the glide pitch runs about 15 % steeper than the line of sight; low down the exe's second pitch ramp (pitchB, by
        # height) shallows it: SBD -1.0 at 490 m, -0.89 at 355 m, -0.67 at 241 m
        pitch_b = -0.67 - 0.33 * np.clip((b.h - 240.0) / 250.0, -0.8, 1.0)
        pc = np.where(self.glide, np.maximum(-1.15 * los, pitch_b), 0.0)
        thr = np.where(self.glide, 0.7, (self.plane.vtrav / self.plane.vmax) ** 2 * DRAG_K)
        brk = np.where(self.glide & (b.h < 600.0), 0.5, 0.0)
        miss_x, miss_z = ix - ax, iz - az
        along = miss_x * np.cos(b.hd) + miss_z * np.sin(b.hd)
        throw = np.hypot(ix - b.x, iz - b.z)
        window = (np.abs(along) < 25.0) if self.aim25 else (along > -0.2 * throw) & (along < 0.25 * throw)
        rel = self.glide & (b.h < self.ceiling) & (b.h > self.ceiling * 0.5) & window
        hc = np.where(b.released, b.hd, brg)
        pc = np.where(b.released, 0.4, pc)
        thr = np.where(b.released, 1.0, thr)
        brk = np.where(b.released, 0.0, brk)
        return pc, hc, thr, brk, rel


# torpedo hold heights recorded in ATK_REF2 (the cause of the 77-95 m hold of TBF / Kate / Catalina is open)
HOLD = {113: 77.0, 162: 86.0, 125: 95.0, 174: 17.0, 175: 20.0}
LOW = {162: 40.0}            # the height the run flattens at under 650 m (Kate 40 m; TBF went on to 31 m and released); default 28 m


class OriginalTorpedo(Controller):
    """the exe as recorded (ATK_REF2): climb about 50 m (pitch +0.17) out to 2050 m, dive (to -0.4 rad) and flare to a hold height (class,
    HOLD), hold it, under 760 m sink (at most 0.6 x PitchLimitAngle, <= 0.14 rad) to the
    LOW height; release when the height is <= 32 m (released 23-31 m, kept at 40-44 m) and the range is
    300-650 m (TorpReleaseDistNear/Far; recorded 310-463 m)."""
    weapon = 'torpedo'

    def __call__(self, b):
        hold = HOLD.get(self.plane.cid, 85.0)
        dist = np.hypot(b.sx - b.x, b.sz - b.z)
        tf = dist / TORP_SPEED
        ax, az, d, brg = self.geometry(b, tf)
        climb = dist > 2050.0
        target = np.where(dist > 760.0, hold, LOW.get(self.plane.cid, 28.0))
        if not hasattr(self, 'h0'):
            self.h0 = b.h.copy()
        pc = np.where(climb, np.where(b.h < self.h0 + 50.0, 0.17, 0.0), np.clip((target - b.h) / 250.0, -0.4, 0.05))
        sink = min(0.14, 0.6 * self.plane.pitch_limit)        # PBY (PitchLimitAngle 0.087) sank at -0.03..-0.09, TBF / Kate at -0.08..-0.14
        pc = np.where(~climb & (dist <= 760.0), np.maximum(np.clip((target - b.h) / 80.0, -1, 0.05), -sink), pc)
        thr = np.full(b.n, 0.9)
        ahead = np.abs(wrap(brg - b.hd)) < math.radians(10.0)
        rel = (b.h <= 32.0) & (dist >= 300.0) & (dist <= 650.0) & ahead
        pc = np.where(b.released, 0.3, pc)
        hc = np.where(b.released, b.hd + 0.3, brg)
        return pc, hc, thr, np.zeros(b.n), rel


EXTEND_STEEP, EXTEND_TURNS, PUSH_HEADING = 0.02, 2.2, 0.35   # rad, turn radii, rad (NewDive step 2: late entry, see there)
LAST_CHANCE = 1.5           # the release test's last tick in the window (the next leaves it) takes a miss up to LAST_CHANCE x tol
PUSH_STEPS, PUSH_DT = 100, 0.1


def pushover(plane, h, v, p, gamma, v_dive):
    """(dx, dh): how far the plane flies on and down while it pitches from p to -gamma (the game's push-over: step's pitch model with
    the plane's push numbers, speed from gravity, held at most max(v, v_dive) by the brakes); attack_ctl_glide.cpp pushOver is the same"""
    p, v = np.array(p, float) + 0.0, np.array(v, float) + 0.0
    vcap = np.maximum(v, v_dive)
    q, dx, dh = np.zeros_like(p), np.zeros_like(p), np.zeros_like(p)
    for _ in range(PUSH_STEPS):
        on = p > -gamma + 0.02
        if not on.any():
            break
        q_des = np.clip(2.0 * (-gamma - p), -plane.qdown * np.minimum(v / PUSH_V_FULL, 1.0), plane.qmax)
        q = q + np.clip(q_des - q, -plane.qacc_down * PUSH_DT, plane.qacc * PUSH_DT)
        p = np.where(on, p + q * PUSH_DT, p)
        v = np.where(on, np.minimum(v - G * np.sin(p) * PUSH_DT, vcap), v)
        dx = dx + np.where(on, v * np.cos(p) * PUSH_DT, 0.0)
        dh = dh + np.where(on, -v * np.sin(p) * PUSH_DT, 0.0)
    return dx, dh


def window_cap(h_rel, v, v_dive):
    """the steepest dive whose sink still leaves the release window open at h_rel (RELEASE_T of sink under h_rel)"""
    return np.arcsin(np.minimum(1.0, h_rel / (RELEASE_T * np.maximum(v, v_dive))))


class NewDive(Controller):
    glide_entry = False
    q_consistent = True             # Q from the throw the release test uses (False: the B20.0 build, validate.py check 5)

    """proposed dive / glide bomber: cruise at h_cruise toward the lead point; push over when the dive line from the end of the predicted
    pitch-over (pushover) reaches the dive point Q at gamma; in the dive pure pursuit of Q (pitch = -LOS, no steeper than the larger of
    gamma and window_cap), brakes to v_dive; release when the predicted impact (exe ballistics, ship lead) is within tol of the lead point
    (on the window's last tick LAST_CHANCE x tol) and h_min <= h <= h_rel; never below the pull-out floor
    (v / PitchSpd * (1 - cos pitch) + 60 m) or the ground-avoidance floor (RELEASE_T x the sink rate); below either without a release it keeps the bombs and pulls out at full power.
    prm: gamma (rad), h_rel (m), v_dive (m/s), tol (m), h_cruise (m), h_min (m: the historical lower edge of the release height)"""
    weapon = 'dive'

    def __call__(self, b):
        P, pl = self.prm, self.plane
        gamma, h_rel, v_dive, tol = P['gamma'], P['h_rel'], P['v_dive'], P['tol']
        ix, iz, tf = bomb_impact(b)
        ax, az, dist, brg = self.geometry(b, tf)
        if not hasattr(self, 'diving'):
            self.diving = np.zeros(b.n, bool)
            self.extend = np.zeros(b.n, bool)
            self.back = np.zeros(b.n, bool)
        # the bombs' throw at the planned release (h_rel, flight path gamma), as the release test sees it: x THROW_K, at the plane's own
        # speed once diving (the brakes cannot always hold v_dive: ATK_B20 held 64 m/s at v_dive 60), v_dive before; with q_consistent
        # False the B20.0 rule (drag-free throw at v_dive: the release then falls ~100 m under h_rel)
        if self.q_consistent:
            vq = np.where(self.diving, np.maximum(b.v, v_dive), v_dive)
            share = THROW_K
        else:
            vq, share = np.full(b.n, v_dive), 1.0
        tfr = fall_time(-vq * math.sin(gamma), np.full(b.n, h_rel))
        throw = share * vq * math.cos(gamma) * tfr
        q_off = h_rel / math.tan(gamma) - throw              # Q lies this far beyond the aim point
        dq = dist + q_off
        los_q = np.arctan2(b.h, np.maximum(dq, 1.0))
        herr = wrap(brg - b.hd)
        if self.glide_entry:
            # step 1 in the game: the exe's dive state hands over at about 1000 m (ATK_REF2); a line of sight to Q steeper than gamma
            # then is followed (the plane cannot shallow without overflying), so the cap is the steeper of gamma and that entry angle
            new = ~self.diving & (dist < 1000.0)
            if not hasattr(self, 'cap'):
                self.cap = np.full(b.n, gamma)
            self.cap = np.where(new, np.minimum(np.maximum(gamma, los_q), -PITCH_FLOOR), self.cap)
            self.diving |= new
            gamma = self.cap
        else:
            # step 2 (own push-over): too close for the class's dive (the line of sight to Q already steeper than gamma + EXTEND_STEEP: flying
            # at gamma it would pass over Q; e.g. a flying boat whose dive task begins 2.3 km out, ATK_REF2): fly away from the target until
            # Q is EXTEND_TURNS turn radii farther than the push-over distance (room to turn back in), then turn in; push over only when
            # facing the target (heading error < PUSH_HEADING)
            start = ~self.diving & ~self.extend & (los_q > gamma + EXTEND_STEEP)
            room = b.h / math.tan(P['gamma']) + EXTEND_TURNS * pl.turn_r
            was = self.extend
            self.extend = (self.extend | start) & ~self.diving & ~(dq > room)
            self.back = (self.back | (was & ~self.extend)) & ~self.diving & ~(np.abs(herr) < PUSH_HEADING)   # turning back in
            # push over when the dive line from where the pitch-over ends (pushover: the game's push-over, ATK_B23) reaches Q at gamma
            near = ~self.diving & ~self.extend & (los_q > gamma - 0.35)          # the predictor runs only near the push-over
            new = np.zeros(b.n, bool)
            if near.any():
                dx, dh = pushover(pl, b.h[near], b.v[near], b.p[near], gamma, v_dive)
                los_end = np.arctan2(b.h[near] - dh, np.maximum(dq[near] - dx, 1.0))
                new[near] = (los_end >= gamma) & (np.abs(herr[near]) < PUSH_HEADING)
            if not hasattr(self, 'cap'):
                self.cap = np.full(b.n, gamma)
            self.cap = np.where(new, np.minimum(np.maximum(gamma, los_q), -PITCH_FLOOR), self.cap)
            self.diving |= new
            brg = np.where(self.extend, brg + math.pi, brg)
            # in the dive the line may steepen past gamma (back onto Q) while the release window stays open (window_cap)
            gamma = np.minimum(np.maximum(self.cap, window_cap(h_rel, b.v, v_dive)), -PITCH_FLOOR)
        pc_cruise = np.clip(0.004 * (P['h_cruise'] - b.h), -0.15, 0.15)
        pc = np.where(self.diving, -np.minimum(los_q, gamma), pc_cruise)
        fast = b.v > v_dive                                   # the game's ctlTick: power 0.3 and full brakes when fast, else power 0.7
        thr = np.where(self.diving, np.where(fast, 0.3, 0.7), (pl.vtrav / pl.vmax) ** 2 * DRAG_K)
        brk = np.where(self.diving & fast, 1.0, 0.0)
        miss_x, miss_z = ix - ax, iz - az
        miss = np.hypot(miss_x, miss_z)
        floor = b.v / pl.qmax * (1 - np.cos(b.p)) + 60.0
        # the ground avoidance (AVOID_T) takes the plane before the window: no release under RELEASE_T to the sea
        floor = np.maximum(floor, RELEASE_T * np.maximum(-b.v * np.sin(b.p), 0.0))
        low = np.maximum(floor, P.get('h_min', 0.0))
        last = b.h + b.v * np.sin(b.p) * DT * 1.5 < low        # the next tick leaves the window
        rel = self.diving & (b.h <= h_rel) & (b.h >= low) & ((miss < tol) | (last & (miss < LAST_CHANCE * tol)))
        # below the floor without a release: abort (keep the bombs, pull out)
        abort = self.diving & (b.h < np.maximum(floor, P.get('h_min', 0.0))) & ~b.released
        out = b.released | abort
        pc = np.where(out, 0.4, pc)
        thr = np.where(out, 1.0, thr)
        brk = np.where(out, 0.0, brk)
        hc = np.where(out, b.hd, brg)
        return pc, hc, thr, brk, rel & ~abort

    def phase_end(self, b):
        """a plane flying its extension (step 2) or turning back in is not past the ship"""
        if not hasattr(self, 'extend'):
            return super().phase_end(b)
        return super().phase_end(b) & ~self.extend & ~self.back


TORP_DAMP = 0.8
TORP_ABOVE, TORP_CATCH_UP = 20.0, 0.2


class NewTorpedo(Controller):
    """proposed torpedo attack: no pop-up; descend on a fixed slope gamma_d toward h_drop, reaching it d_settle = 300 m before the far
    edge of the release window; hold v_drop (power / brakes); aim the run at the torpedo intercept point (ship lead for the torpedo run);
    release when level (|pitch| < 0.08), h <= h_drop + 5, the run to the intercept is within [r_lo, r_hi] and the heading error < 3 deg.
    prm: h_drop, v_drop, r_lo, r_hi, gamma_d"""
    weapon = 'torpedo'

    def __call__(self, b):
        P, pl = self.prm, self.plane
        if not hasattr(self, 'h0'):
            self.h0 = b.h.copy()
        dist = np.hypot(b.sx - b.x, b.sz - b.z)
        tf = dist / TORP_SPEED + 1.0
        ax, az, d, brg = self.geometry(b, tf)
        start = P['r_hi'] + 300.0
        slope = math.tan(P['gamma_d'])
        h_des = np.minimum(P['h_drop'] + np.maximum(d - start, 0.0) * slope, self.h0)
        on_slope = (d > start) & (h_des < self.h0)
        coming = b.v * np.sin(b.p) * TORP_DAMP      # the climb / sink now over TORP_DAMP s (C++ kDampSeconds; ATK_B24c flying boats swung)
        pc = np.where(on_slope, -P['gamma_d'], 0.0) + (h_des - b.h - coming) / np.maximum(b.v * 3.0, 1.0)
        # high above the slope (the game hands over at ~260 m, 2.7 km out: ATK_B27b) the descent may steepen to TORP_CATCH_UP (C++ kCatchUp)
        steepest = np.where(b.h - h_des > TORP_ABOVE, max(P['gamma_d'] + 0.05, TORP_CATCH_UP), P['gamma_d'] + 0.05)
        pc = np.clip(pc, -steepest, 0.1)
        thr = np.where(b.v < P['v_drop'], 1.0, 0.2)
        brk = np.where(b.v > P['v_drop'] + 3.0, 0.6, 0.0)
        herr = np.abs(wrap(brg - b.hd))
        rel = (np.abs(b.p) < 0.08) & (b.h <= P['h_drop'] + 5.0) & (d >= P['r_lo']) & (d <= P['r_hi']) & (herr < math.radians(3.0))
        pc = np.where(b.released, 0.3, pc)
        hc = np.where(b.released, b.hd + 0.4, brg)
        thr = np.where(b.released, 1.0, thr)
        brk = np.where(b.released, 0.0, brk)
        return pc, hc, thr, brk, rel


class NewDiveGlide(NewDive):
    """step 1 of the plan (own 9C5180 only): NewDive entered where the exe's glide state starts (about 1000 m from the lead point)"""
    glide_entry = True


def evaluate(plane, ctl_factory, kind, n=300, seed=7, h0=None):
    b = scenarios(n, kind, seed, h0)
    ctl = ctl_factory()
    r = fly(plane, b, None, ctl)
    hit = r['hit']
    score = float(np.mean(hit * np.where(r['released'], r['surv_rel'], 0.0)) - 0.5 * np.mean(r['crashed']))
    return dict(hit=float(hit.mean()), released=float(r['released'].mean()), crashed=float(r['crashed'].mean()),
                surv=float(r['surv'].mean()), exposure=float(r['exposure'].mean()),
                rel_h=float(np.nanmedian(r['rel_h'])) if r['released'].any() else float('nan'),
                rel_r=float(np.nanmedian(r['rel_r'])) if r['released'].any() else float('nan'), score=score)
