// cam_movie_key.h - one key of a movie track: when it starts and ends, where it is, and its modifiers (the view of a ship or plane camera,
// or an orbit the player turns with the stick).
#pragma once
#include "cam_mover.h"

namespace cam64 {

// 0..1 -> 0..1, slow at both ends
inline float EaseInOut(float x) {
    if (x < 0.0f) return 0.0f;
    if (x > 1.0f) return 1.0f;
    if (x < 0.5f) { const float q = x * x; return q + q; }
    const float d = 1.0f - x, q = d * d;
    return 1.0f - (q + q);
}
// back into (-pi, pi]
inline float WrapTurns(float a) {
    a = static_cast<float>(fmod(a, k2Pi));
    if (-kPi >= a) return a + k2Pi;
    return a > kPi ? a - k2Pi : a;
}
// keeps up, then forward
inline void OrthonormalizeUp(Mat4& m) {
    const Vec3 u = Normalized(m.RowV(1)), f = m.RowV(2);
    const float d = (f.y * u.y + f.x * u.x) + f.z * u.z;
    const Vec3 n = Normalized(f - u * d);
    m.SetRow(0, Normalized(Cross(u, n)));
    m.SetRow(1, u);
    m.SetRow(2, n);
}

// ---------------------------------------------------------------- a key that borrows the view of a ship or plane camera and turns it
constexpr uint32_t kMaxCurve = 64;                                            // a longer curve: the caller gives the window around the moment
struct CurveKey { float time = 0, value = 0; uint32_t hasTarget = 0; Vec3 target{}; };   // value >= 10000: the angle to target number (value - 10000)
struct BorrowedView {
    float last = 0;                               // modifier: the moment of the last step
    float smooth = 0;
    float yaw = 0, pitch = 0, yawB = 0, pitchB = 0;          // other
    float turnTime = 0, turnTimeB = 0, pitchE = 0;
    float yawC = 0, pitchC = 0, yawD = 0, pitchD = 0;        //  (plane cameras)
    uint32_t run = 0;                             // out: step the other camera by dt, then FollowPose
    uint32_t gunShake = 0;                        // out: before that (the cockpit shakes with the guns)
    float dt = 0, now = 0;                        // out; `now` goes to `last` when all is done
};
struct FollowIn {
    float elapsed = 0, offset = 0;                // since the start of the key; the moment of the smoothing
    uint32_t hasCamera = 0;                       // modifier
    uint32_t isPlane = 0, isGunner = 0, isShip = 0;          // kinds F, 18, 6 of the parent
    uint32_t look = 0;                            // modifier: the angles are for the view itself
    uint32_t busy = 0;                            // other (a ship's): leave it alone
    uint32_t hasTarget = 0; Vec3 target{};        // modifier: a thing to look at
    Mat4 parent = Identity();
    float pitchLinear = 0, yawLinear = 0;         // modifier: 1 = straight, 0 = eased
    uint32_t pitchCount = 0, yawCount = 0;
    CurveKey pitch[kMaxCurve], yaw[kMaxCurve];    // modifier
};
inline Vec3 InFrame(const Mat4& parent, const Vec3& p) { return MovePoint(p, AffineInverse(parent)); }
inline float YawTo(const Vec3& p) { return std::atan2(p.x, p.z); }
inline float PitchTo(const Vec3& p) {
    return -(std::atan2(p.y, std::sqrt(p.x * p.x + p.z * p.z)));
}
inline float CurveValue(const CurveKey& k, const Mat4& parent, bool yaw) {      // a large number is not an angle but names a target: the angle toward it
    if (!(k.value >= 10000.0f)) return k.value;
    if (!k.hasTarget) return 0.0f;
    const Vec3 p = InFrame(parent, k.target);
    return yaw ? YawTo(p) : PitchTo(p);
}
inline float CurveAt(const CurveKey* k, uint32_t n, float linear, float now, const Mat4& parent, bool yaw) {
    float before = 0, from = 0, to = 0, part = 0;
    for (uint32_t i = 0; i < n; ++i) {
        const float v = CurveValue(k[i], parent, yaw);
        if (now >= k[i].time) { before = k[i].time; from = v; continue; }
        part = (now - before) / (k[i].time - before);
        to = v;
        break;
    }
    const float w = EaseInOut(part) * (1.0f - linear) + part * linear;
    return (1.0f - w) * from + w * to;
}
template <class World> void FollowAnglesStep(BorrowedView& c, const FollowIn& in, World&, Published&) {
    c.run = c.gunShake = 0;
    c.now = in.elapsed + in.offset;
    c.dt = c.now - c.last;
    c.smooth = 0.0f;
    if (!(c.dt > 0.0f)) return;
    if (!in.hasCamera) { c.last = c.now; return; }
    c.run = 1;
    float pitch = CurveAt(in.pitch, in.pitchCount, in.pitchLinear, c.now, in.parent, false);
    float yaw = CurveAt(in.yaw, in.yawCount, in.yawLinear, c.now, in.parent, true);
    if (in.yawCount || in.pitchCount || in.hasTarget) {
        if (in.isPlane || in.isGunner) {
            if (in.look) {
                if (in.hasTarget) { const Vec3 p = InFrame(in.parent, in.target); yaw = YawTo(p); pitch = PitchTo(p); }
                c.yaw = c.yawB = yaw; c.pitchB = c.pitchE = pitch; c.turnTime = c.turnTimeB = 1.0f;
            } else { c.pitchC = c.pitchD = pitch; c.yawC = c.yawD = yaw; }
        } else if (in.isShip && !in.busy) { c.yaw = yaw; c.pitch = pitch; }
    }
    c.gunShake = in.look && in.isPlane;
}
struct FollowPose {                               // what the view of the other camera gives to the key, and to the key of the point looked at
    Mat4 pose = Identity();
    uint32_t poseOn = 0;
    Vec3 at{}, up{};
    float last = 0;                               // modifier
    Vec3 farAt{}, farUp{};                        // its becomes 1
};
struct FollowPoseIn { float now = 0; Mat4 view = Identity(); };               // view: what of the other camera answers
template <class World> void FollowPoseStep(FollowPose& c, const FollowPoseIn& in, World&, Published&) {
    c.pose = in.view;
    c.poseOn = 1;
    c.at = in.view.Pos();
    c.up = in.view.RowV(1);
    c.farAt = in.view.RowV(2) * 200.0f + c.at;              // 200 m ahead
    c.farUp = c.up;
    c.last = in.now;
}

// ---------------------------------------------------------------- a key the player turns with the stick, and steps through the unit's own views
constexpr uint32_t kMaxViews = 128;
struct UnitView { Vec3 at{}, up{}; };             // a view of the unit's class (0x5C bytes):
struct StickOrbit {
    float yaw = 0, yawSpeed = 0, pitch = 0, pitchSpeed = 0, radius = 0, radiusSpeed = 0;   // modifier
    float last = 0;
    int32_t view = -1, views = 0;                 //  (-1 = free orbit)
    uint32_t anchor = 0;
    Vec3 setAt{}, at{}, setUp{};
};
struct StickOrbitIn {
    uint32_t hasKey = 0;                          // modifier
    float now = 0;
    float yaw = 0, pitch = 0, zoom = 0;           // the sticks, -1..1:
    uint32_t nextChanged = 0, next = 0, prevChanged = 0, prev = 0;
    UnitView view[kMaxViews];
};
// soft end of the stick: how much of the speed, times the seconds
inline float StickRate(float s, float dt) {
    const float r = s >= 0.0f ? 1.0f - s : s + 1.0f;
    return (1.0f - r * r) * dt;
}
template <class World> void StickOrbitStep(StickOrbit& c, const StickOrbitIn& in, World&, Published&) {
    const float dt = c.last >= 0.0f ? in.now - c.last : 0.0f;
    if (!in.hasKey) return;
    const float yaw = StickRate(in.yaw, dt) * c.yawSpeed, pitch = StickRate(in.pitch, dt) * c.pitchSpeed, way = StickRate(in.zoom, dt) * c.radiusSpeed;
    c.yaw = in.yaw >= 0.0f ? yaw + c.yaw : c.yaw - yaw;
    c.pitch = in.pitch >= 0.0f ? pitch + c.pitch : c.pitch - pitch;
    if (c.pitch < 0.01f) c.pitch = 0.01f;                                     // never straight up or down
    else if (c.pitch > 3.1315928f) c.pitch = 3.1315927505493164f;
    c.radius = in.zoom >= 0.0f ? c.radius - way : way + c.radius;
    if (c.views > 0) {
        if (in.nextChanged && in.next) ++c.view;
        if (in.prevChanged && in.prev) --c.view;
        if (c.view < -1) c.view = c.views - 1;
        else if (c.view >= c.views) c.view = -1;
    }
    c.last = in.now;
    if (c.view != -1) {
        c.anchor = 3;
        const UnitView& v = in.view[static_cast<uint32_t>(c.view) % kMaxViews];
        c.setAt = v.at;
        c.setUp = v.up;
        return;
    }
    c.setAt = {0, 0, 0};
    c.anchor = 1;
    c.yaw = WrapTurns(c.yaw);
    c.pitch = WrapTurns(c.pitch);
    const float sp = std::sin(c.pitch), sy = std::sin(c.yaw), cy = std::cos(c.yaw), cp = std::cos(c.pitch);
    c.at = c.setAt + Vec3{(sy * sp) * c.radius, cp * c.radius, (cy * sp) * c.radius};
}

// ---------------------------------------------------------------- one key of a track
enum KeyPhase : uint32_t { kKeyWaits = 0, kKeyRuns = 1, kKeyHolds = 2, kKeyGone = 3 };
enum KeyDo : uint32_t {
    kKeyOpen = 0,      // is the key's time here? `go`; if it starts now: `opened`
    kKeyTakeOver = 1,  // only after `opened`
    kKeyClose = 2,     // end of
    kKeyPlace = 3,     // and the rest of: where it is, how much it counts
    kKeyPosition = 4,  // alone
    kKeySetPlace = 5,  // the editor moves the key
    kKeySetAnchor = 6  // the editor changes the anchor
};
struct MovieKey {
    uint32_t track = 0;                           // set when the key starts
    uint32_t anchored = 0, isWorld = 0;           // bytes: the place belongs to a parent; ... but is given in the world already
    uint32_t centred = 0, valid = 0, keepEye = 0; // bytes
    uint32_t anchor = 0;                          // 0 position only, 1 and 2 the parent without its roll, 3 the parent's whole pose
    uint32_t once = 0;                            // take the parent's pose once, then position only
    Vec3 setAt{}, at{}, worldAt{};
    Vec3 setUp{}, up{}, worldUp{};
    Mat4 pose = Identity();
    uint32_t poseOn = 0;
    float fov = 0, zoom = 0, zoomNow = 0;
    float smoothSet = 0, smooth = 0;              // seconds of smoothing
    float curve = 0;                              // how many times the blend is eased
    uint32_t takeOver = 0, aboveGround = 0, avoid = 0;       // bytes
    uint32_t modifier = 0;                        // opaque
    uint32_t faceLook = 0;
    float start = 0, blend = 0;
    uint32_t phase = 0;
    uint32_t callback = 0;                        // a script wants to know the end
    uint32_t go = 0, opened = 0, dropModifier = 0, call = 0;                  // out
    uint32_t quiet = 0;                           // the key was already in a stopped track before this step: no script call
    float weight = 0, elapsed = 0;                // out
};
struct MovieKeyIn {
    uint32_t act = 0;                             // KeyDo
    uint32_t sampling = 0;                        // kKeyOpen: for a sample of the mix, not for the step
    uint32_t track = 0;                           // the track's id for MovieKey::track
    uint32_t stopped = 0;                         // no script calls any more
    float time = 0, offset = 0;                   // moment of the sample
    float cameraFov = 0;
    Mat4 cameraPose = Identity();
    Vec3 look{};
    uint32_t hasParent = 0;
    Mat4 parent = Identity();
    uint32_t isSquad = 0, isShip = 0, isPlane = 0;           // kinds 8, 6, F
    float shipHeight = 0;
    Vec3 planeCentre{};
    uint32_t hasBone = 0; Mat4 bone = Identity();
    Vec3 place{};                                 // kKeySetPlace
    uint32_t anchor = 0;                          // kKeySetAnchor
};
inline void OpenKey(MovieKey& k, const MovieKeyIn& in) {
    k.opened = k.dropModifier = k.call = 0;
    k.go = 1;
    k.quiet = k.track && in.stopped;
    if (in.sampling) k.poseOn = 0;
    const float now = in.sampling ? in.offset + in.time : in.time;
    if ((in.sampling || k.phase == kKeyWaits) && k.start > now) { k.go = 0; k.weight = 0.0f; return; }
    if (k.phase == kKeyWaits) {
        k.opened = 1;
        k.phase = kKeyRuns;
        k.track = in.track;
        k.at = k.setAt;
        k.up = k.setUp;
        k.smooth = k.smoothSet;
        if (k.fov > 0.0f) k.zoom = in.cameraFov / k.fov * k.zoom;
        k.zoomNow = k.zoom;
    }
    if (!in.sampling) k.zoomNow = k.zoom;
    k.elapsed = in.time - k.start;
}
// the key starts from where the camera is now: the eye itself, or a point 300 m ahead of it
inline void TakeOver(MovieKey& k, const MovieKeyIn& in) {
    if (!k.takeOver) return;
    k.anchored = k.anchor = 0;
    if (k.modifier) { k.modifier = 0; k.dropModifier = 1; }
    const Vec3 eye = in.cameraPose.Pos();
    if (k.keepEye) { k.setAt = k.at = eye; k.setUp = k.up = in.cameraPose.RowV(1); return; }
    k.setAt = k.at = eye + in.cameraPose.RowV(2) * 300.0f;
}
inline void CloseKey(MovieKey& k, const MovieKeyIn& in) {
    k.call = 0;
    if (k.phase != kKeyRuns || !(in.time >= (k.blend + k.start))) return;
    k.call = k.callback > 0 && !k.quiet;
    k.phase = kKeyHolds;
}
// the key's place and up in the world
template <class World> void PlaceKey(MovieKey& k, const MovieKeyIn& in, World& world) {
    if (k.anchored && !k.isWorld) {
        if (!in.hasParent) return;
        Vec3 centre{0, 0, 0};                                                 // the middle of the unit instead of its origin
        bool ship = false, plane = false;
        if (k.centred) {
            if (in.isSquad) k.centred = 0;
            else if (in.isShip) { ship = true; centre.y = in.parent.Pos().y - in.shipHeight * 0.5f; }
            else if (in.isPlane) { plane = true; centre = in.planeCentre; }
        }
        Mat4 m = in.parent;
        if (k.faceLook && k.track) {                                          // the frame points to what the camera looks at
            const Vec3 d = in.look - m.Pos();
            if (LengthOrZero(d) > 0.1f) { m.SetRow(2, Normalized(d)); Orthonormalize(m); }
        }
        if (in.hasBone) m = in.bone;
        const Vec3 origin = m.Pos(), level = {0, 1, 0};                       // level:
        const bool upFirst = k.anchor == 1 || (k.anchor == 2 && ship);        // up is exactly up; else forward stays the parent's
        if (k.anchor == 0) { k.worldAt = k.at + origin; k.worldUp = k.up; }
        else if (k.anchor <= 3) {
            if (k.anchor != 3) m.SetRow(1, level);
            if (upFirst) OrthonormalizeUp(m);
            else if (k.anchor == 2) Orthonormalize(m);
            k.worldAt = MovePoint(k.at, m);
            if (k.once) { k.setAt = k.at = k.worldAt - origin; k.anchor = 0; }
            if (upFirst || k.once) k.worldUp = k.up;
            else { m.SetPos({0, 0, 0}); k.worldUp = MovePoint(k.up, m); }
            k.once = 0;
        }
        if (ship || plane) k.worldAt = k.worldAt - centre;
    } else { k.worldAt = k.at; k.worldUp = k.up; }
    if (!k.aboveGround) return;
    float h = 0;
    if (!world.Ground(k.worldAt.x, k.worldAt.z, h)) return;
    h = h + 1.0f;                                                        // a metre over the ground at least
    if (!(k.worldAt.y > h)) k.worldAt.y = h;
}
// rest of: 0 = just started .. 1 = blend done, eased `curve` times (the last time in part)
inline void WeighKey(MovieKey& k, const MovieKeyIn& in) {
    const float x = (in.offset + in.time) - k.start;
    if (x >= k.blend) { k.weight = 1.0f; return; }
    k.poseOn = 0;
    float below = x / k.blend, over = EaseInOut(below), n = k.curve;
    while (n > 1.0f) { n = n - 1.0f; below = over; over = EaseInOut(over); }
    k.weight = n * over + (1.0f - n) * below;
}
// the key stays where it is, its place is now told in another way
inline void SetAnchor(MovieKey& k, const MovieKeyIn& in) {
    if (in.anchor == k.anchor || !k.valid || !in.hasParent) return;
    if (k.anchor == 0) { k.at = k.setAt = MovePoint(k.worldAt, AffineInverse(in.parent)); k.up = k.setUp; }
    else if (k.anchor <= 3 && in.anchor == 0) { k.setAt = k.at = k.worldAt - in.parent.Pos(); k.up = k.setUp; }
    k.anchor = in.anchor;
}
template <class World> void MovieKeyStep(MovieKey& k, const MovieKeyIn& in, World& world, Published&) {
    switch (in.act) {
    case kKeyOpen: OpenKey(k, in); break;
    case kKeyTakeOver: TakeOver(k, in); break;
    case kKeyClose: CloseKey(k, in); break;
    case kKeyPlace: PlaceKey(k, in, world); WeighKey(k, in); break;
    case kKeyPosition: PlaceKey(k, in, world); break;
    case kKeySetPlace: if (!k.modifier) { k.at = k.setAt = in.place; PlaceKey(k, in, world); } break;
    case kKeySetAnchor: SetAnchor(k, in); break;
    default: break;
    }
}
}  // namespace cam64
