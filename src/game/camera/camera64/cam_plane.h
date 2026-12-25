// cam_plane.h - plane chase, cockpit (with the random head movement) and plane spawn.
// "(guess)" = the meaning is read from the arithmetic, nothing else confirms it.
#pragma once
#include "cam_mover.h"
#include "bomb_sight_view.h"

#define CAM64_MODES_PLANE(X) \
    X(PlaneChase, 30, ChaseCam, ChaseIn, ChaseStep)          \
    X(Cockpit, 31, CockpitCam, CockpitIn, CockpitStep)       \
    X(PlaneSpawn, 32, SpawnCam, SpawnIn, SpawnStep)

namespace cam64 {

// from `now` toward `want` by the part `rate` of the way; nothing is stored before the end
inline float Ease(float now, float want, float rate) { return now + (want - now) * rate; }
// once by 2 pi into -pi .. pi
inline float WrapOnce(float a) {
    if (-kPi > a) return a + k2Pi;
    if (a > kPi) return a - k2Pi;
    return a;
}
inline float WholeTurns(float a) { return static_cast<float>(fmod(a, k2Pi)); }   // the rest of a / 2 pi is exact
inline void MoveBy(Mat4& m, const Vec3& d) { m.SetPos(m.Pos() + d); }
// turns a pose about its own axes: yaw first, then pitch
inline void YawPitch(Mat4& m, float yaw, float pitch) { m = Mul(RotY(-yaw), m); m = Mul(RotX(-pitch), m); }

// ---- chase: behind the plane, leaning and sliding with its turns
struct ChaseCam : Mover {
    Mat4 aim = Identity();                        // the pose without shake and sea
    float zoom = 1;                               // divides the distance behind the plane
    uint32_t plane = 0;                           // opaque
    Vec3 planePos{};                              // where the plane was last seen
    float lean = 0, slide = 0, lift = 0, back = 0;                      // first delay of the answer to the plane's turns and speed
    float leanNow = 0, slideNow = 0, liftNow = 0, backNow = 0;          // second delay, used for the pose
    float aimLift = 0;                            // extra height while aiming down
    float orbitYaw = 0, orbitPitch = 0;           // player turns the view around the plane
    float orbitYawNow = 0, orbitPitchNow = 0;     // delayed
    float headYaw = 0, headPitch = 0;             // player turns the view on the spot
    float headYawNow = 0, headPitchNow = 0;       // delayed
    float stickYaw = 0, stickPitch = 0;           // what the player asks for
    float lookUp = 0;                             // pitch given by a low plane, dies away
    uint32_t aiming = 0;                          // the view turns on the spot, not around the plane
    float follow = 1;                             // part of a falling plane's speed the camera keeps, goes to 0.25
    uint32_t countdown = 0;
};
struct ChaseTuning {
    float leanGain = 0, leanRate = 0;
    float slideGain = 0, slideRate = 0;
    float liftGain = 0, liftRate = 0;
    float slidePerRoll = 0;
    float backGain = 0, backRate = 0;
    float orbitRate = 0;
    float aimFrom = 0, aimMost = 0, aimGain = 0;  // degrees
    float aimLift = 0, aimLiftBoat = 0;
    float aimPitch = 0, aimPitchBoat = 0;
};
struct ChasePlane {                               // the plane is StepIn::focus
    uint32_t lost = 0;                            // shot down (guess)
    uint32_t hidden = 0;                          // its place is not followed any more
    uint32_t phase = 0;
    float phaseTime = 0;
    uint32_t weapon = 0;
    uint32_t flyingBoat = 0;                      // large recon plane: the second pair of aiming values
    float push = 0;                               // along the flight (guess)
    float rollRate = 0, pitchRate = 0, yawRate = 0;                     //  (guess)
    float speed = 0;
    Vec3 velocity{};
    float behind = 0, above = 0, lookUpGain = 0;  // its class:
};
struct ChaseIn : StepIn {
    ChaseTuning tune;
    ChasePlane plane;
    uint32_t hasGround = 0;
};

// the camera's answers to the plane and to the player, one small step
inline void ChaseOffsets(ChaseCam& c, const ChaseTuning& t, const ChasePlane& p, float step) {
    const float dt(step);
    const float rollBack = -p.rollRate, pitchBack = -p.pitchRate;
    if ((p.phase == 4 || p.phase == 5) && p.phaseTime < 3.0f) {
        const float up = Interp(1.0f, 0.6f, 4.0f, 0.0f, p.phaseTime) * p.lookUpGain;
        c.lookUp = std::max(c.lookUp, up);
    }
    float pitchAsked = c.stickPitch;
    const float much = std::abs(c.stickPitch);
    if (c.lookUp > 0.0f && much < 1.0f) pitchAsked = (1.0f - much) * c.lookUp + c.stickPitch;

    const float leanRate = t.leanRate * dt, slideRate = t.slideRate * dt, liftRate = t.liftRate * dt, backRate = t.backRate * dt;
    c.lean = Ease(c.lean, t.leanGain * rollBack, leanRate);
    c.slide = Ease(c.slide, t.slideGain * p.yawRate - rollBack * t.slidePerRoll, slideRate);
    c.lift = Ease(c.lift, -t.liftGain * pitchBack + c.aimLift, liftRate);
    c.back = Ease(c.back, p.push * t.backGain, backRate);
    c.leanNow = Ease(c.leanNow, c.lean, leanRate);
    c.slideNow = Ease(c.slideNow, c.slide, slideRate);
    c.liftNow = Ease(c.liftNow, c.lift, liftRate);
    c.backNow = Ease(c.backNow, c.back, backRate);

    const float quick = dt * 3.0f, orbitRate = dt * t.orbitRate;
    if (c.aiming) {                               // the head turns, the orbit swings back behind the plane
        bool pitchGiven = false;
        if (p.weapon != 0x12) {
            const float degrees = c.stickPitch / kPi * 180.0f;
            if (t.aimFrom >= degrees) {
                if (p.weapon == 0xA) {
                    c.aimLift = p.flyingBoat ? t.aimLiftBoat : t.aimLift;
                    c.headPitch = Ease(c.headPitch, p.flyingBoat ? t.aimPitchBoat : t.aimPitch, quick);
                    pitchGiven = true;
                } else c.aimLift = -(std::min(t.aimMost, (t.aimFrom - degrees) * t.aimGain));
            }
        }
        c.headYaw = Ease(c.headYaw, -c.stickYaw, quick);
        if (!pitchGiven) c.headPitch = Ease(c.headPitch, -pitchAsked, quick);
        c.orbitYaw = Ease(c.orbitYaw, 0.0f, quick);
        c.orbitPitch = Ease(c.orbitPitch, 0.0f, quick);
    } else {                                      // the orbit follows the stick the short way round, the head looks ahead again
        c.aimLift = 0.0f;
        c.headYaw = Ease(c.headYaw, 0.0f, quick);
        c.headPitch = Ease(c.headPitch, 0.0f, quick);
        float want = -c.stickYaw;
        if ((want - c.orbitYaw) > kPi) want = want - k2Pi;
        else if ((c.orbitYaw - want) > kPi) want = want + k2Pi;
        const float yaw = Ease(c.orbitYaw, want, orbitRate);
        c.orbitPitch = Ease(c.orbitPitch, -pitchAsked, orbitRate);
        c.orbitYaw = WrapOnce(WholeTurns(yaw));
    }
    c.headYawNow = Ease(c.headYawNow, c.headYaw, quick);
    c.headPitchNow = Ease(c.headPitchNow, c.headPitch, quick);
    const float off = WrapOnce(c.orbitYaw - c.orbitYawNow);
    const float left = off + (0.0f - off) * orbitRate;    // the exe eases what is left of the way and adds that: kept as it is
    c.orbitYawNow = WrapOnce(WholeTurns(left + c.orbitYawNow));
    c.orbitPitchNow = Ease(c.orbitPitchNow, c.orbitPitch, orbitRate);
}

// a flying plane: the camera sits on it
inline void ChaseAttached(ChaseCam& c, const ChaseIn& in) {
    const Mat4& plane = in.focus.world;
    const ChasePlane& p = in.plane;
    c.aim = plane;
    const float behind = p.behind / c.zoom;
    YawPitch(c.aim, c.orbitYawNow, c.orbitPitchNow);
    c.aim = Mul(RotZ(-c.leanNow), c.aim);
    const Vec3 back = c.aim.RowV(2) * (c.backNow + behind);
    const Vec3 up = plane.RowV(1) * (c.liftNow + p.above);
    const Vec3 side = plane.RowV(0) * c.slideNow;
    MoveBy(c.aim, side + up - back);
    YawPitch(c.aim, c.headYawNow, c.headPitchNow);
}

// no plane, or one that falls: the camera stays behind, looks at it and rights itself
inline void ChaseLoose(ChaseCam& c, const ChaseIn& in, float step) {
    Mat4& m = c.aim;
    c.stickPitch = c.stickYaw = 0.0f;
    const Vec3 away = c.planePos - m.Pos(), dir = NormalizedFloor(away);
    const float far2 = SumSq(away);
    if (far2 < 400.0f) MoveBy(m, dir * (std::sqrt(far2) - 20.0f));          // not nearer than 20 m
    const Vec3 forward = m.RowV(2), up = m.RowV(1);
    const Vec3 newForward = (dir - forward) * (4.25f * step) + forward;
    const Vec3 newUp = (Vec3{0, 1, 0} - up) * (step * 1.5f) + up;
    const auto keepNear = [&](float most) {                                            // level distance to the plane
        const Vec3 d = c.planePos - m.Pos(), level = {d.x, 0.0f, d.z};
        const float s = SumSq(level);
        if (most * most > s) MoveBy(m, (NormalizedFloor(level) * step) * (std::sqrt(s) - most));
    };
    if (c.plane && !in.plane.hidden) {                                                 // goes on with the plane, slower and slower
        MoveBy(m, ((dir * step) * in.plane.speed) * c.follow);
        const float change = step * 0.1f;
        if (change > std::abs(c.follow - 0.25f)) c.follow = 0.25f;
        else c.follow = c.follow < 0.25f ? c.follow + change : c.follow - change;
        keepNear(60.0f);
    } else {                                                                           // drifts to the side
        MoveBy(m, (m.RowV(0) * 5.0f) * step);
        keepNear(100.0f);
    }
    if (m.m[13] < 45.0f) m.m[13] = ((45.0f - m.m[13]) * step) + m.m[13];      // up to 45 m over the sea
    m.SetRow(2, newForward);
    m.SetRow(1, newUp);
}

// the time is cut into pieces of 0.01 s; a whole number of pieces may be followed by one of 0 s
inline void ChaseUpdate(ChaseCam& c, const ChaseIn& in) {
    for (float left = in.dt; left >= 0.0f; left = left - 0.01f) {
        const float step = left >= 0.01f ? 0.01f : left;
        if (c.plane) ChaseOffsets(c, in.tune, in.plane, step);
        if (c.plane && !in.plane.lost && !in.plane.hidden) ChaseAttached(c, in);
        else ChaseLoose(c, in, step);
        Orthonormalize(c.aim);
    }
}

template <class World> void ChaseStep(ChaseCam& c, const ChaseIn& in, World& world, Published& out) {
    if (c.plane) {
        if (c.lookUp > 0.0f) { const float l = c.lookUp - in.dt * 0.08f; c.lookUp = l < 0.0f ? 0.0f : l; }
        if (in.plane.phase == 6) c.aiming = 0;
        if (!in.plane.hidden) c.planePos = in.focus.world.Pos();
    }
    ChaseUpdate(c, in);
    if (in.hasGround) {                                                                // 5 m over the ground
        float h;
        world.Ground(c.aim.m[12], c.aim.m[14], h);
        const float low = h + 5.0f;
        if (!(c.aim.m[13] > low)) c.aim.m[13] = low;
    }
    c.local = c.aim;
    if (c.active) {
        if (c.local.m[13] < 10.0f) {                                                   // 2 m over the waves
            float low = 2.0f;
            if (in.hasSea) { low = world.Water(c.local.m[12], c.local.m[14]) + 2.0f; if (low < 2.0f) low = 2.0f; }
            if (low > c.local.m[13]) c.local.m[13] = low;
        }
        BombSightPose(g_bombSightView, c.plane, in.focus.world.Pos(), c.local);        // ours: the bomb sight
        Publish(c, in, world, out);
        if (c.plane && c.node) { out.speed = 1; out.velocity = in.plane.velocity; }    // the sound hears the plane's speed, not the camera's
    }
    if (c.countdown) --c.countdown;
}

// ---- the pilot's head moves at random: a soft way from one random point to the next
struct Wander {                                   // 48h bytes of the game
    Vec3 from{}, to{}, now{};
    float time = 0, period = 1;                   // on the way for `time` of `period` seconds
    float left = 0, life = 0;                     // seconds until the movement ends; the whole movement dies away over `life`
    float reachLow = 0, reachHigh = 0;            // distance of the points
    float heading = 0;                            // of the last point
    float periodLow = 1, periodHigh = 1;
};
inline void WanderPlace(Wander& w) {
    const float part = w.time / w.period, way = part < 1.0f ? part : 1.0f;
    const float rest = 1.0f - (way * way);
    w.now = w.to + (w.from - w.to) * rest;
    const float age = w.time / w.life, old = age < 1.0f ? age : 1.0f;
    w.now = w.now * (1.0f - (old * old));
}
template <class World> void WanderTarget(Wander& w, World& world) {   // the next random point
    w.period = w.periodLow == w.periodHigh ? w.periodLow : world.Random(w.periodLow, w.periodHigh);
    const float reach = w.reachLow == w.reachHigh ? w.reachLow : world.Random(w.reachLow, w.reachHigh);
    w.time = 0.0f;
    w.heading = AddAngle(w.heading, world.Random(0.5f, 5.7831854820251465f));
    const float tilt = world.Random(0.0f, 3.1415927410125732f);
    const float ct = std::cos(tilt), st = std::sin(tilt), ch = std::cos(w.heading), sh = std::sin(w.heading);
    w.to = {sh * st * reach, ch * st * reach, reach * ct};
    w.from = w.now;
}
template <class World> void WanderStep(Wander& w, float dt, World& world) {
    if (w.time > w.life) return;
    w.time = w.time + dt;
    while (w.time >= w.period && w.left >= w.period) {
        const float over = w.time - w.period;
        w.time = w.period;
        w.left = w.left - w.period;
        WanderPlace(w);
        WanderTarget(w, world);
        w.time = over;
    }
    WanderPlace(w);
}

// ---- cockpit: in the pilot's seat of the cockpit model
struct Glance {                                   // one angle that follows the player's input
    float want = 0, unused = 0, now = 0;          // `unused` is not read by the step
    float slow = 1, quick = 1;                    // now goes to want by dt * quick / slow
};
struct CockpitCam : Mover {
    Mat4 aim = Identity();
    Glance yaw, pitch, roll;
    uint32_t seat = 0;                            // the cockpit's model node
    Vec3 eye{}, look{};                           // the eye and the point of the sight, from the seat
    Vec3 sway{};                                  // random movement of this step
    Mat4 sight = Identity();                      // the seat's pose at the point of the sight
    Wander wander[3];
};
struct CockpitIn : StepIn {
    uint32_t seatGone = 0;                        // the model was thrown away
    Mat4 seat = Identity();                       // its world
    float swayMost = 0;
    uint32_t hasTurret = 0;                       // an object with its own turn of the view
    Mat4 turret = Identity();
};
inline void Settle(Glance& g, float dt) {
    if (dt != 0.0f) g.now = Ease(g.now, g.want, g.quick * dt / g.slow);
}
template <class World> void CockpitStep(CockpitCam& c, const CockpitIn& in, World& world, Published& out) {
    if (c.seat && in.seatGone) c.seat = 0;
    if (c.seat) {
        for (Wander& w : c.wander) WanderStep(w, in.dt, world);
        c.sway = (c.wander[0].now + c.wander[1].now) + c.wander[2].now;
        const float much = LengthOrZero(c.sway) / in.swayMost;
        const float soft = much / Interp(0.7f, 0.7f, 2.0f, 1.2f, much);
        c.sway = c.sway * soft;
        Settle(c.yaw, in.dt); Settle(c.pitch, in.dt); Settle(c.roll, in.dt);

        c.local = in.seat;
        const Vec3 at = c.local.Pos() + TurnDir(c.eye + c.sway, in.seat);
        c.local.SetPos({0, 0, 0});
        if (std::abs(c.yaw.now) > 0.0001f) c.local = Mul(RotY(c.yaw.now), c.local);
        if (std::abs(c.pitch.now) > 0.0001f) c.local = Mul(RotX(c.pitch.now), c.local);
        if (std::abs(c.roll.now) > 0.0001f) c.local = Mul(RotZ(-c.roll.now), c.local);
        if (in.hasTurret) c.local = Mul(in.turret, c.local);
        c.local.SetPos(at);
        c.sight = in.seat;
        MoveBy(c.sight, TurnDir(c.look + c.sway, in.seat));
    }
    c.aim = c.local;
    Publish(c, in, world, out);
}

// ---- plane spawn: stands at a fixed point and looks at the plane that gets ready
struct SpawnCam : Mover {
    uint32_t site = 0, plane = 0;                 // opaque
    Vec3 eye{};
};
struct SpawnIn : StepIn {
    uint32_t relative = 0;                        // 1: look at `point` (world) as the site sees it, 0: look at `point`
    Vec3 point{};
    uint32_t inverseKnown = 0;                    // site: the game has the inverse already
    Mat4 siteInverse = Identity();                // site
    Mat4 site = Identity();                       // the site's world
};
inline Vec3 SpawnTarget(const SpawnIn& in) {
    if (!in.relative) return in.point;
    return MovePoint(in.point, in.inverseKnown ? in.siteInverse : AffineInverse(in.site));
}
template <class World> void SpawnStep(SpawnCam& c, const SpawnIn& in, World& world, Published& out) {
    if (!c.plane) return;
    c.local.SetPos(c.eye);
    c.local.SetRow(2, SpawnTarget(in) - c.eye);
    c.local.SetRow(1, {0, 1, 0});
    Orthonormalize(c.local);
    Publish(c, in, world, out);
}

}  // namespace cam64
