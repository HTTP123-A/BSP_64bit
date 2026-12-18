// cam_weapon.h - the views that follow a dropped weapon: torpedo, bomb (every frame) and bomb (every tick: how fast the camera follows).
// The fall of the weapon itself is not here: the cameras only read its pose and its speed. Both views stand in the world by themselves:
// no shake, no KeepClear, no speed for the render camera.
#pragma once
#include "cam_mover.h"

#define CAM64_MODES_WEAPON(X) \
    X(TorpedoView, 40, TorpedoView, TorpedoViewIn, TorpedoViewStep) \
    X(BombView, 41, BombView, BombViewIn, BombViewStep) \
    X(BombViewTick, 42, BombView, BombTickIn, BombViewTick)

namespace cam64 {

// ---- shared by both views
inline float Toward(float a, float b, float k) {                   // a goes the part k of the way to b, all in registers
    return a + (b - a) * k;
}
inline Vec3 TowardStored(const Vec3& a, const Vec3& b, float k) {  // the same, stored after every operation
    return a + (b - a) * k;
}
inline Vec3 OverLength(const Vec3& v, float len) { return {v.x / len, v.y / len, v.z / len}; }   // len 0 is not caught
inline void PublishPose(Mover& c, const StepIn& in, Published& out) {   // only the pose
    Moved(c);
    RefreshWorld(c, in);
    out.pose = 1;
    out.world = c.world;
}

// ---- behind and above the torpedo, slow to follow; without a torpedo it goes on looking at the last place
struct TorpedoView : Mover {
    uint32_t target = 0;                          // opaque
    Vec3 lastTarget{};
    Vec3 goal{};                                  // smoothed place to be
    Vec3 look{}, up{};                            // smoothed directions
};
struct TorpedoOptions {                           // written by nobody in the exe
    float step = 0.03f;                           // the view moves in slices of this time
    float follow = 0.08f, followY = 0.04f;        // part of the way per slice, sideways and in height
    float back = 30.0f, above = 3.0f;             // metres behind the torpedo, least height over the sea
};
struct TorpedoViewIn : StepIn {                   // of StepIn: dt, hasParent, parent
    Object target;
    TorpedoOptions opt;
};
inline Vec3 FlatDir(const Mat4& m) { return NormalizedFloor({m.m[8], 0.0f, m.m[10]}); }   // its heading
inline float AboveSea(float y, float above) { return y < 0.0f ? above : y + above; }

inline Vec3 TorpedoPlace(TorpedoView& c, const TorpedoViewIn& in) {     // where the camera wants to be
    if (in.target.id) {
        c.lastTarget = in.target.world.Pos();
        const Vec3 p = c.lastTarget - FlatDir(in.target.world) * in.opt.back;
        return {p.x, AboveSea(p.y, in.opt.above), p.z};
    }
    const Vec3 back = FlatDir(c.local) * 100.0f;                // the torpedo is gone: draw back from the place
    return {c.lastTarget.x - back.x, 30.0f, c.lastTarget.z - back.z};
}
template <class World> void TorpedoSlice(TorpedoView& c, const TorpedoOptions& o, float step, Vec3& place, World& world) {
    const float k = o.follow * step / o.step, ky = o.followY;
    Vec3 eye = c.local.Pos();
    const Obstacle ob = world.Segment({eye.x, o.above, eye.z}, c.lastTarget);  // a ship in between: look over it
    if (ob.hit) {
        const float top = (ob.boxTop + ob.height) + 4.0f;
        if (top > place.y) place.y = top;
    }
    c.goal = {Toward(c.goal.x, place.x, k), Toward(c.goal.y, place.y, ky), Toward(c.goal.z, place.z, k)};
    eye = {Toward(eye.x, c.goal.x, k), Toward(eye.y, c.goal.y, ky), Toward(eye.z, c.goal.z, k)};
    const Vec3 at = {c.lastTarget.x, AboveSea(c.lastTarget.y, o.above), c.lastTarget.z};
    c.look = TowardStored(c.look, NormalizedFloor(at - eye), k);
    c.up = TowardStored(c.up, {0, 1, 0}, k);
    c.local.SetPos(eye);
    c.local.SetRow(2, TowardStored(c.local.RowV(2), c.look, k));
    c.local.SetRow(1, TowardStored(c.local.RowV(1), c.up, k));
    Orthonormalize(c.local);
}
template <class World> void TorpedoViewStep(TorpedoView& c, const TorpedoViewIn& in, World& world, Published& out) {
    Vec3 place = TorpedoPlace(c, in);
    for (float left = in.dt; left > 0.0f; left = left - in.opt.step)
        TorpedoSlice(c, in.opt, left > in.opt.step ? in.opt.step : left, place, world);
    PublishPose(c, in, out);
}

// ---- falls behind the bomb (torpedo in the air, rocket) and the player can turn around it
struct BombView : Mover {
    uint32_t target = 0;                          // opaque
    Vec3 look{}, up{};                            // smoothed directions
    Vec3 lastTarget{};
    Vec3 eye{};                                   // the camera before the player's turn
    Vec3 speed{};                                 // of the eye, m/s
    float keep = 0;                               // part of the old speed kept at a tick
    Vec3 offset{};                                // look at this much beside the weapon
    float turn = 0, tilt = 0;                     // the player's, about the weapon
};
struct BombViewIn : StepIn {                      // of StepIn: dt, hasParent, parent
    Object target;
    uint32_t deepTorpedo = 0;                     // a torpedo that runs deep: the view may go under water with it
    float smooth = 0;                             // BombCamera / CameraPosSmooth
};
struct BombTickIn : StepIn {                      // nothing of StepIn is used
    uint32_t hasTarget = 0;
    Vec3 targetSpeed{};                           // of the weapon
    float nearAlt = 0, distNear = 0, distFar = 0; // tuning of its kind: torpedo; rocket..; bomb and other..
    float finalDist = 0;                          // the weapon is gone
    float keepMax = 0, keepStep = 0;              // CamVelBlenderAcceleration
};

inline Vec3 RotateAbout(const Vec3& v, const Vec3& axis, float angle) {  // axis of length 1
    const Vec3 along = axis * Dot(axis, v), side = v - along;
    if (0.0001f > SumSq(side)) return v;
    const Vec3 s = Cross(axis, side) * std::sin(angle), c = side * std::cos(angle);
    return (c + along) + s;
}
inline void TurnAbout(Mat4& m, const Vec3& point, const Vec3& axis, float angle) {
    const float len = Length(axis), a = len * angle;
    const Vec3 n = OverLength(axis, -len);
    m.SetRow(2, RotateAbout(m.RowV(2), n, a));
    m.SetRow(1, RotateAbout(m.RowV(1), n, a));
    Orthonormalize(m);
    m.SetPos(point + RotateAbout(m.Pos() - point, n, a));
}
template <class World> void BombViewStep(BombView& c, const BombViewIn& in, World&, Published& out) {
    const bool deep = in.target.id && in.deepTorpedo;
    if (in.target.id) {
        c.lastTarget = in.target.world.Pos();
        const float y = c.lastTarget.y;
        if (y < 3.0f && (y > -15.0f || !deep)) c.lastTarget.y = 3.0f;         // stay over the sea until the torpedo is 15 m down
    }
    const Vec3 at = c.lastTarget + c.offset;
    c.eye = c.eye + c.speed * in.dt;
    if (deep && at.y < 0.0f && c.eye.y > -3.0f) c.eye.y = -3.0f;
    const float k = in.smooth * in.dt, k1 = 1.0f - k;
    const Vec3 to = at - c.eye;
    c.look = OverLength(to, LengthOrZero(to)) * k + c.look * k1;
    const float u = k / 3.0f, u1 = 1.0f - u, zero = 0.0f * u;   // the up direction goes to (0, 1, 0)
    c.up = Vec3{zero, u, zero} + c.up * u1;
    c.local.SetRow(2, c.look);
    c.local.SetRow(1, c.up);
    Orthonormalize(c.local);
    c.local.SetPos(c.eye);
    TurnAbout(c.local, at, {0, 1, 0}, c.turn);
    TurnAbout(c.local, at, c.local.RowV(0), c.tilt);
    PublishPose(c, in, out);
}
// the speed that brings the eye to the follow distance behind where the weapon is in 1.6 s; near the ground the distance changes
template <class World> void BombViewTick(BombView& c, const BombTickIn& in, World& world, Published&) {
    constexpr float kAhead = 1.6f, kSlow = 0.8f;
    float ground;
    world.Ground(c.lastTarget.x, c.lastTarget.z, ground);
    if (ground < 8.0f) ground = 8.0f;
    const float alt = c.lastTarget.y - ground;
    const float dist = in.hasTarget ? Interp(0.0f, in.distFar, in.nearAlt, in.distNear, alt) : in.finalDist;
    Vec3 at = c.lastTarget;
    if (in.hasTarget) {
        const Vec3& s = in.targetSpeed;
        at = Vec3{s.x * kAhead, s.y * kAhead, s.z * kAhead} + at;
    }
    const Vec3 to = at - c.eye;
    const float len = LengthOrZero(to);
    Vec3 want = OverLength(to, len) * ((len - dist) / kAhead);
    if (!in.hasTarget) {                                                      // draws back, always rising
        want = {want.x * kSlow, want.y * kSlow, want.z * kSlow};
        const float rise = (std::sqrt(want.z * want.z + want.x * want.x)) * 0.5f;
        if (rise > want.y) want.y = rise;
    }
    c.speed = c.speed * c.keep + want * (1.0f - c.keep);
    if (c.keep > in.keepMax) c.keep = c.keep - in.keepStep;
}

}  // namespace cam64
