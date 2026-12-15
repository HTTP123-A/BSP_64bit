// cam_mover.h - what every camera of the game has in common: shake, focus, staying above the water, turning toward an angle, zoom, the end of a step.
#pragma once
#include "cam_world.h"

namespace cam64 {

struct Object {                                   // a thing a camera looks at: its world pose of this moment
    uint32_t id = 0;                              // 0 = none
    Mat4 world = Identity();
};

// ---- every camera
struct Mover {
    Mat4 local = Identity();
    Mat4 world = Identity();
    uint32_t worldOk = 0;                         // world belongs to local
    uint32_t inverseOk = 0;                       // only ever cleared here
    Vec3 lastPos{}, velocity{};
    uint32_t node = 0;                            // the render camera it drives (opaque)
    float shake = 0, shakeBase = 0, shakeDecay = 0;
    Vec3 shakeSpeed{}, shakePhase{};
    uint32_t shakeNew = 0;
    uint32_t skipOnce = 0;
    uint32_t active = 1;
};
struct StepIn {                                   // the moment
    float dt = 0;
    uint32_t paused = 0;
    uint32_t shakeOn = 0;                         // the option
    uint32_t hasSea = 0;
    uint32_t hasParent = 0;
    Mat4 parent = Identity();                     // its world
    uint32_t viewKind = 2;                        // 0 = under water allowed, 1 = surfaced submarine / chase, 2 = other
    Object focus;                                 // the target the camera must not be cut off from
};
struct Published { uint32_t pose = 0, speed = 0; Mat4 world = Identity(); Vec3 velocity{}; };   // what the render camera gets:

inline void RefreshWorld(Mover& c, const StepIn& in) {
    if (c.worldOk) return;
    c.world = in.hasParent ? Mul(c.local, in.parent) : c.local;
    c.worldOk = 1;
    c.inverseOk = 0;
}
inline void Moved(Mover& c) { c.worldOk = c.inverseOk = 0; }                  // its children are the DLL's business

// the eye and the four corners of the near plane stay above the sea and do not go through anything between them and the target
template <class World> void KeepClear(Mover& c, const StepIn& in, World& world) {
    if (!in.focus.id) return;
    static const float kPoint[5][3] = {{0, 0, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, {-1, 1, 0}};
    Vec3 eye = c.local.Pos();
    const Vec3 at = in.focus.world.Pos(), up = in.focus.world.RowV(1);
    const float h0 = Dot(up, eye - at), h = h0 < 1.0f ? 1.0f : h0;
    const Vec3 from = at + up * h;                          // above the target, as high over it as the camera
    for (const auto& k : kPoint) {
        const Vec3 f = c.local.RowV(2) * k[2], u = c.local.RowV(1) * k[1], r = c.local.RowV(0) * k[0];
        const Vec3 p = ((r + eye) + u) + f;
        Vec3 to = p;
        if (in.hasSea && in.viewKind) {
            float s0 = world.Water(from.x, from.z), s1 = world.Water(p.x, p.z);
            if (in.viewKind == 1) {
                if (from.y > s0) s0 = from.y;
                if (s1 < 1.5f) s1 = 1.5f;
            }
            if (s1 > p.y && from.y >= s0) {
                to.y = s1;
                if (in.viewKind == 2) { to.x = (p.x + from.x) * 0.5f; to.z = (p.z + from.z) * 0.5f; }
            }
        }
        const Hit hit = world.Sweep(from, to);
        if (hit.hit) to = hit.at;
        eye = (to - p) + eye;
    }
    c.local.SetPos(eye);
}

// the end of every step. Shake dies down, the eye is kept clear, the pose and the speed go to the render camera.
template <class World> void Publish(Mover& c, const StepIn& in, World& world, Published& out) {
    if (!c.active) return;
    if (c.skipOnce) { c.skipOnce = 0; return; }
    if (c.node) {
        if (!in.paused && c.shake > 0.0f && in.shakeOn) {
            const float s = (1.0f - (std::min(in.dt, 0.03f) * c.shakeDecay) * 8.0f) * c.shake;
            c.shake = (c.shakeBase + 0.0001f) > s ? c.shakeBase : s;
        }
        c.shakePhase = c.shakeSpeed * in.dt + c.shakePhase;
        KeepClear(c, in, world);
        Moved(c);
        RefreshWorld(c, in);
        out.pose = 1;
        out.world = c.world;
        c.shakeNew = 0;
    }
    if (in.dt > 0.0f) {
        RefreshWorld(c, in);
        const Vec3 d = c.world.Pos() - c.lastPos;
        c.velocity = {d.x / in.dt, d.y / in.dt, d.z / in.dt};
        const float s = SumSq(c.velocity);
        if (s > 6250000.0f) c.velocity = c.velocity * (2500.0f / std::sqrt(s));
        out.speed = 1;                            // the exe writes even without a node: the DLL must not
        out.velocity = c.velocity;
    }
    RefreshWorld(c, in);
    c.lastPos = c.world.Pos();
}

// ---- cameras that turn around a target (ships, submarines, bomber view)
struct Orbit : Mover {
    Mat4 aim = Identity();                        // the pose without sea, ground and shake
    float yaw = 0, pitch = 0;
    float distance = 0;
    float height = 0;
    uint32_t zoomOn = 0;
    float zoomWant = 0, zoomNow = 0;              // metres along the line of sight
    uint32_t target = 0;                          // opaque
    uint32_t focusId = 0;                         // opaque
    Vec3 focusPoint{};
    float focusTime = 0;
    uint32_t focusIsObject = 0;
    float turnSpeed = 0;
    float yawAdd = 0, pitchAdd = 0;
    uint32_t countdown = 0;
};
struct OrbitIn : StepIn {
    uint32_t zoomMoves = 1;                       // 0 = [scale] binoc_offset=0: the binoculars do not move the camera forward (our patch of)
    Object target;
    Object look;
};
inline Vec3 TargetPos(const OrbitIn& in) { return in.target.id ? in.target.world.Pos() : Vec3{0, 0, 0}; }   // the zero vector

// yaw and pitch go toward the wanted ones by at most `step` each, the shorter way slower. true = arrived
inline bool TurnToward(Orbit& c, float wantYaw, float stepYaw, float wantPitch, float stepPitch) {
    const float dy = SubAngle(wantYaw, c.yaw), dp = SubAngle(wantPitch, c.pitch);
    if (stepYaw < 0.001f && stepPitch < 0.001f) return false;
    const float ay = std::abs(dy), ap = std::abs(dp);
    if (stepYaw > ay && stepPitch > ap) { c.yaw = wantYaw; c.pitch = wantPitch; return true; }
    if (ay > ap) stepPitch = ap * stepPitch / ay;
    else stepYaw = stepYaw * ay / ap;
    if (stepYaw > ay) c.yaw = wantYaw;
    else c.yaw = dy > 0.0f ? AddAngle(c.yaw, stepYaw) : SubAngle(c.yaw, stepYaw);
    if (stepPitch > ap) c.pitch = wantPitch;
    else c.pitch = dp > 0.0f ? AddAngle(c.pitch, stepPitch) : SubAngle(c.pitch, stepPitch);
    return false;
}

// while a focus is set (by the game or a script) the camera turns to it; inTargetFrame: yaw is measured from the target's heading
inline void UpdateFocus(Orbit& c, const OrbitIn& in, bool inTargetFrame) {
    if (!in.target.id || c.focusTime <= 0.0f) { c.yawAdd = c.pitchAdd = 0.0f; return; }
    if (c.focusIsObject && !in.look.id) { c.focusTime = -1.0f; c.focusIsObject = 0; c.yawAdd = c.pitchAdd = 0.0f; return; }
    const Vec3 at = c.focusIsObject ? in.look.world.Pos() : c.focusPoint;
    RefreshWorld(c, in);
    const Vec3 d = at - c.world.Pos();
    float yaw = SubAngle(std::atan2(d.z, d.x), kHalfPi);
    if (inTargetFrame) yaw = AddAngle(yaw, AnglesOf(in.target.world).yaw);
    const float y = Normalized(d).y;
    yaw = AddAngle(yaw, c.yawAdd);
    const float pitch = AddAngle(AsinClamped(y), c.pitchAdd);
    const float step = c.turnSpeed * in.dt;
    TurnToward(c, yaw, step, pitch, step);
}

// the pose moves along the line of sight (never steeper down than -0.1) by the zoom, which follows its goal by 20000 m a step
inline void ApplyZoom(Orbit& c, const OrbitIn& in) {
    const float want = c.zoomOn && in.zoomMoves ? c.zoomWant : 0.0f, now = c.zoomNow;
    if (20000.0f > std::abs(now - want)) c.zoomNow = want;
    else c.zoomNow = want > now ? now + 20000.0f : now - 20000.0f;
    Vec3 f = c.aim.RowV(2);
    if (f.y < -0.1f) f.y = -0.1f;
    f = NormalizedFloor(f);
    c.aim.SetPos(c.aim.Pos() + f * c.zoomNow);
}

// the plain orbit: behind the target at `distance`, `height` times it above, looking along yaw / pitch
template <class World> void OrbitStep(Orbit& c, const OrbitIn& in, World& world, Published& out) {
    if (c.countdown) --c.countdown;
    UpdateFocus(c, in, false);
    c.aim = RotY(-c.yaw);
    const Vec3 f = c.aim.RowV(2);
    const Vec3 back = {-f.x * c.distance, c.height * c.distance, -f.z * c.distance};
    c.aim = Mul(RotX(-c.pitch), c.aim);
    c.aim.SetPos(TargetPos(in) + back);
    ApplyZoom(c, in);
    if (!c.active) return;
    c.local = c.aim;
    Publish(c, in, world, out);
}
// shipyard and airfield cameras stand where they were put
template <class World> void FixedStep(Orbit& c, const StepIn& in, World& world, Published& out) {
    if (!c.active) return;
    c.local = c.aim;
    Publish(c, in, world, out);
}

}  // namespace cam64
