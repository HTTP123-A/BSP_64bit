// cam_free.h - free camera, idle camera, orbit of the weapon group screen, and the engine's movie camera (along a track or fixed to an entity).
// Lists of the game are arrays here, its iterators are indices (count = the end).
#pragma once
#include "cam_mover.h"

#define CAM64_MODES_FREE(X) \
    X(Free, 70, Free, FreeIn, FreeStep) \
    X(Idle, 71, Idle, IdleIn, IdleStep) \
    X(GroupOrbit, 72, GroupOrbit, GroupOrbitIn, GroupOrbitStep) \
    X(MovieTrack, 73, MovieTrack, MovieTrackIn, MovieTrackStep) \
    X(MovieCamera, 74, MovieCamera, MovieCameraIn, MovieCameraStep) \
    X(LookAt, 75, LookAtPair, LookAtIn, LookAtStep)

namespace cam64 {

// ---- shared arithmetic of this group
inline bool IsZero(const Vec3& v) { return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f; }

// v goes toward goal by at most step
inline float StepToward(float v, float goal, float step) {
    if (step > std::abs(v - goal)) return goal;
    return goal > v ? v + step : v - step;
}
// rotation part of m from pitch, yaw, roll; the fourth column and the position stay
inline void SetAngles(Mat4& m, float pitch, float yaw, float roll) {
    const float sp = std::sin(pitch), cp = std::cos(pitch), sy = std::sin(yaw), cy = std::cos(yaw), sr = std::sin(roll), cr = std::cos(roll);
    const float a = sr * sp, d = cr * sp;
    m.m[0] = cr * cy + a * sy; m.m[1] = sr * cp; m.m[2] = a * cy - cr * sy;
    m.m[4] = d * sy - sr * cy; m.m[5] = cr * cp; m.m[6] = sr * sy + d * cy;
    m.m[8] = sy * cp;          m.m[9] = -sp;       m.m[10] = cy * cp;
}
// view matrix of an eye that looks at a point. `up` along the line of sight is bent aside a little
inline Mat4 LookAt(const Vec3& eye, const Vec3& target, const Vec3& upWanted) {
    Vec3 up = Normalized(upWanted);
    const Vec3 f = Normalized(target - eye);
    if ((std::abs(Dot(up, f))) > 0.999f) {
        const float ax = std::abs(f.x), ay = std::abs(f.y), az = std::abs(f.z);
        constexpr float kBend = 0.1f;
        if (ax > ay && ax > az) up.z = f.x * kBend + up.z;
        else if (ay > ax && ay > az) up.x = f.y * kBend + up.x;
        else if (az > ax && az > ay) up.x = f.z * kBend + up.x;
    }
    const Vec3 r = Normalized(Cross(up, f)), u = Normalized(Cross(f, r));
    return {{r.x, u.x, f.x, 0, r.y, u.y, f.y, 0, r.z, u.z, f.z, 0, -Dot(r, eye), -Dot(u, eye), -Dot(f, eye), 1}};
}
// Catmull-Rom through four values, u = 0 at p1, 1 at p2
inline float Spline(float p0, float p1, float p2, float p3, float u) {
    const float sq = (((p0 * 2.0f - p1 * 5.0f) + p2 * 4.0f) - p3) * u * u;
    const float low = sq + ((p2 - p0) * u + p1 * 2.0f);
    const float cube = ((p1 * 3.0f - p0) - p2 * 3.0f) + p3;
    return (cube * u * u * u + low) * 0.5f;
}
// where t lies between two times; both differences are divided by 100 first
inline float Between(float t, float t0, float t1) {
    const float whole = (t1 - t0) / 100.0f;
    return (t - t0) / 100.0f / whole;
}

// ==== 70: the free camera of the developers / photo mode: flies with the sticks, turns with the mouse
enum FreeAction { kFlyForward, kFlyRight, kFlyUp, kTurnYaw, kTurnPitch, kTurnRoll, kFreeActions };
struct Free : Mover {
    float speed[5] = {};                          // forward, right, up (m/s), yaw, pitch (rad/s)
    uint32_t sent = 0;                            // out: a selected unit is ordered to the place of the camera
    Vec3 sentTo{};                                // out
};
struct FreeIn : StepIn {
    uint32_t on = 1;                              // and a camera at
    float ease = 1;                               // part of the full acceleration
    float action[kFreeActions] = {};              // input actions 5C, 5D, 5E, 5F, 60, 66
    uint32_t level = 0, levelAll = 0;             // actions 62, 63 held: pitch / all angles go back to 0
    uint32_t send = 0;                            // action 61 pressed
};
// speeding up takes time, slowing down, stopping and turning back do not
inline float FollowStick(float speed, float stick, float step) {
    if (!((speed * stick) >= 0.0f)) return 0.0f;
    return std::abs(stick) > std::abs(speed) ? StepToward(speed, stick, step) : stick;
}
template <class World> void FreeStep(Free& c, const FreeIn& in, World& world, Published& out) {
    if (!in.on) return;
    static const float kFull[5] = {200.0f, 100.0f, 100.0f, 1.7453293f, 1.7453293f};
    for (int i = 0; i < 5; ++i) c.speed[i] = FollowStick(c.speed[i], in.action[i] * kFull[i], in.dt * kFull[i] * in.ease);
    const float roll = in.action[kTurnRoll] * 0.7853982f;
    RefreshWorld(c, in);
    const Vec3 up = c.world.RowV(1) * c.speed[kFlyUp], right = c.world.RowV(0) * c.speed[kFlyRight], ahead = c.world.RowV(2) * c.speed[kFlyForward];
    c.local.SetPos(c.local.Pos() + ((ahead + right) + up) * in.dt);
    Angles a = AnglesOf(c.local);
    const float back = in.dt * 1.5707964f;
    if (in.level) a.pitch = StepToward(a.pitch, 0.0f, back);
    if (in.levelAll) {
        a.pitch = StepToward(a.pitch, 0.0f, back);
        a.yaw = StepToward(a.yaw, 0.0f, back);
        a.roll = StepToward(a.roll, 0.0f, back);
    } else if (!in.level) {
        constexpr float kSteep = 1.5533430576324463f;                         // 89 degrees
        a.pitch = AddAngle(a.pitch, c.speed[kTurnPitch] * in.dt);
        if (a.pitch > kSteep) a.pitch = kSteep;
        else if (-kSteep > a.pitch) a.pitch = -kSteep;
        a.yaw = AddAngle(a.yaw, c.speed[kTurnYaw] * in.dt);
        a.roll = AddAngle(a.roll, roll * in.dt);
    }
    SetAngles(c.local, a.pitch, a.yaw, a.roll);
    if (in.send) { c.sent = 1; c.sentTo = c.world.Pos(); }                    // the place before this step
    Moved(c);
    Publish(c, in, world, out);
    RefreshWorld(c, in);                                                  //  (effects placed with the camera) reads it
}

// ==== 71: the idle camera: shows the marked places of the map one after another, 6 s each
constexpr uint32_t kMaxIdleViews = 128;
struct IdleView { Vec3 eye, target; uint32_t usable; };   // +4 (objects: their world positions)
struct Idle {
    Mat4 local = Identity();
    uint32_t worldOk = 0, inverseOk = 0;
    float time = 0;                               // this view is shown since
    int32_t index = 0;
};
struct IdleIn {
    float dt = 0;
    uint32_t on = 1;                              // a camera at
    uint32_t next = 0, previous = 0;              // action 11A / 11B pressed, and no other screen has the input
    int32_t count = 0;                            // of the list for this game mode and side
    IdleView view[kMaxIdleViews];
};
template <class World> void IdleStep(Idle& c, const IdleIn& in, World&, Published&) {
    if (!in.on) return;
    c.time = in.dt + c.time;
    const int n = in.count;
    if (n <= 0) return;
    const bool here = c.index >= 0 && c.index < n && in.view[c.index].usable;
    const bool forward = c.time > 6.0f || !here || in.next;
    if (forward || in.previous) {
        for (int i = 0; i < n; ++i) {                                         // the exe searches for ever when no view is usable
            c.index = (c.index + (forward ? 1 : n - 1)) % n;
            if (c.index < 0) c.index = 0;
            if (in.view[c.index].usable) break;
        }
        c.time = 0.0f;
    }
    const IdleView& v = in.view[c.index];
    c.local = InverseKeepW(LookAt(v.eye, v.target, {0.0f, 1.0f, 0.0f}));
    c.worldOk = c.inverseOk = 0;
}

// ==== 72: the view of the weapon group screen turns around the ship, twice as far away as the ship's camera
struct GroupOrbit : Orbit {
    uint32_t placed = 0;                          // the pose was made here
};
struct GroupOrbitIn : OrbitIn {
    float turn = 0;                               // added to the yaw
    float pitchA = 0, pitchB = 0;                 // the pitch stays above a quarter of the way from A to B
};
template <class World> void GroupOrbitStep(GroupOrbit& c, const GroupOrbitIn& in, World&, Published&) {
    if (!in.target.id) return;                    // the exe needs a target
    const float quarter = (in.pitchB - in.pitchA) * 0.25f, low = in.pitchA + quarter;
    if (low > c.pitch) c.pitch = low;
    else if (c.pitch > 0.0f) c.pitch = 0.0f;
    c.aim = Mul(RotX(-0.075f), RotY(-(c.yaw + in.turn)));
    const float far2 = c.distance + c.distance;
    c.aim.SetPos(in.target.world.Pos() - c.aim.RowV(2) * far2);
    c.aim = Mul(RotX(-c.pitch), c.aim);
    ApplyZoom(c, in);
    c.placed = 1;
}

// ==== 73: one entity (or the camera's target) that a movie moves along its track
constexpr uint32_t kMaxSamples = 64, kMaxDue = 96, kSmooth = 20;
enum TrackMode : uint32_t { kTrackOwn = 0, kTrackJoin = 1, kTrackFollow = 2, kTrackLeave = 3 };
struct Sample {                                   // list
    float time = 0;
    Vec3 pos{};
    float roll = 0;                               // degrees
    Vec3 in{}, out{};                             // the point minus these is the tangent
};
struct MovieTrack {
    Vec3 heading[kSmooth] = {};                   // directions of the last steps, oldest first
    float roll = 0;                               // radians
    uint32_t mode = 0;
    uint32_t follow = 0;                          // the track it is tied to (opaque)
    uint32_t entity = 0;                          // opaque
    uint32_t sampleAt = 0;                        // iterator, count = the end
    uint32_t dueAt = 0;                           // next action to run
    uint32_t placed = 0;                          // out: move the entity there (pos, dir, up, time)
    Vec3 pos{}, dir{}, up{};                      // out
    float time = 0;                               // out: the time used, also for the actions
    uint32_t powerSet = 0; float power = 0; // out
};
struct MovieTrackIn {
    float time = 0;
    uint32_t dead = 0;
    uint32_t still = 0;                           // it is not moved
    float slope = 0;                              // degrees up or down instead of the track's own, 0 = none
    uint32_t wantsPower = 0, noPower = 0;
    uint32_t toNextPoint = 0;                     // looks to the next point of the track, not 0.1 s ahead
    Vec3 followPos{}, offset{};                   // place of the followed track's entity
    Sample join, leave;                           // the way on / off the followed entity
    uint32_t samples = 0;
    Sample sample[kMaxSamples];
    uint32_t dues = 0;                            // actions at
    float due[kMaxDue] = {};                      // their times
};
inline uint32_t SampleBefore(const MovieTrackIn& in, float t) {
    uint32_t i = 0;
    while (i < in.samples && !(in.sample[i].time > t)) ++i;
    return i ? i - 1 : 0;                                                     // before the first one: the exe stops with an error
}
inline Vec3 AlongCurve(MovieTrack& c, const Sample& before, const Sample& a, const Sample& b, const Sample& after, float t) {
    const float u = Between(t, a.time, b.time);
    const auto rad = [](float deg) { return deg / 180.0f * kPi; };
    c.roll = Spline(rad(before.roll), rad(a.roll), rad(b.roll), rad(after.roll), u);
    const float sq = u * u, cu = sq * u, sq2 = u * 2.0f * u, cu2 = sq2 * u, sq3 = u * 3.0f * u;   // Hermite weights
    const float h11 = cu - sq, h10 = cu - sq2 + u, h01 = sq3 - cu2, h00 = cu2 - sq3 + 1.0f;
    const Vec3 m1 = (b.pos - b.in) * h11, m0 = (a.pos - a.out) * h10;
    return ((a.pos * h00 + b.pos * h01) + m0) + m1;
}
// place (and roll) at t. ahead = only to see where it goes, the ties to another track stay out of it
inline Vec3 TrackPos(MovieTrack& c, const MovieTrackIn& in, float t, bool ahead) {
    if (!ahead && (t + 0.04f) >= in.leave.time) {
        if (c.mode == kTrackJoin) c.mode = kTrackFollow;
        if (c.mode == kTrackLeave) { c.follow = 0; c.mode = kTrackOwn; }
    }
    if (c.mode != kTrackOwn && !ahead) {
        if (c.mode != kTrackJoin && c.mode != kTrackLeave) return in.offset;
        Sample none;
        return AlongCurve(c, none, in.join, in.leave, none, t);
    }
    const uint32_t n = in.samples;
    if (n == 1) return in.sample[0].pos;
    if (t > in.sample[n - 1].time) { c.sampleAt = n - 1; return in.sample[n - 1].pos; }
    const uint32_t i = c.sampleAt = SampleBefore(in, t);
    const Sample& a = in.sample[i];
    if (i + 1 == n) return a.pos;
    return AlongCurve(c, in.sample[i ? i - 1 : 0], a, in.sample[i + 1], in.sample[i + 2 < n ? i + 2 : i + 1], t);
}
inline Vec3 SmoothHeading(MovieTrack& c, const Vec3& n) {          // mean of the last 20 and this one
    if (IsZero(c.heading[0])) for (auto& h : c.heading) h = n;
    Vec3 sum{};
    for (const auto& h : c.heading) sum = h + sum;
    sum = sum + n;
    for (uint32_t i = 0; i + 1 < kSmooth; ++i) c.heading[i] = c.heading[i + 1];
    c.heading[kSmooth - 1] = n;
    return {sum.x / 21.0f, sum.y / 21.0f, sum.z / 21.0f};
}
inline void MoveAlongTrack(MovieTrack& c, const MovieTrackIn& in) {
    const Vec3 tied = in.offset + in.followPos;
    Vec3 pos = tied, dir = {1.0f, 0.0f, 1.0f};
    if (c.mode != kTrackFollow) {
        const float last = in.sample[in.samples - 1].time;
        c.sampleAt = in.samples - 1;
        if ((c.time + 0.1f) > last) c.time = last - 0.1f;
        pos = TrackPos(c, in, c.time, false);
        if (c.mode == kTrackFollow) pos = tied;                               // it has just arrived at the other one
        else {
            Vec3 to;
            if (in.toNextPoint) {
                c.sampleAt = SampleBefore(in, c.time);
                to = in.sample[c.sampleAt + 1 < in.samples ? c.sampleAt + 1 : c.sampleAt].pos;
            } else to = TrackPos(c, in, c.time + 0.099f, true);
            Vec3 d = to - pos;
            if (IsZero(d)) d = pos;
            dir = SmoothHeading(c, Normalized(d));
            if (dir.x == 0.0f && dir.z == 0.0f && (dir.y == -1.0f || dir.y == 1.0f)) dir = {1.0f, 0.0f, 1.0f};
        }
    }
    if (!in.still) {
        if (in.slope != 0.0f) {
            const float flat = std::sqrt(dir.z * dir.z + dir.x * dir.x);
            dir.y = (std::tan((in.slope / 180.0f * kPi) + 0.0f)) / flat;
        }
        c.placed = 1;
        c.pos = pos; c.dir = dir;
        c.up = {std::sin(c.roll), std::cos(c.roll), 0.0f};
    }
    if (in.wantsPower) { c.powerSet = 1; c.power = in.noPower ? 0.0f : 1.0f; }
}
template <class World> void MovieTrackStep(MovieTrack& c, const MovieTrackIn& in, World&, Published&) {
    if (in.dead) c.entity = 0;
    c.time = in.time;
    if (c.entity && in.samples) MoveAlongTrack(c, in);
    while (c.dueAt < in.dues && c.time > in.due[c.dueAt]) ++c.dueAt;          // the caller runs the actions passed over
}

// ==== 74: the render camera of a movie: from one marked place to another, with shakes and a zoom track
constexpr uint32_t kMaxShakes = 20, kMaxZooms = 128;
struct ShakeKey { Vec3 push{}; float time = 0; };
struct ShakeKeys { ShakeKey k[5]; };              // five random pushes around the present
struct Shake {                                    // list
    float start = 0, end = 0;
    float interval = 0;                           // longest time between two keys
    uint32_t off = 0;
    Vec3 size{};                                  // largest push
};
struct ZoomAction { float time = 0; uint32_t type = 0; float fov = 0; };   // 12 = angle of view, 16 = jump to it
struct MovieCamera {
    uint32_t done = 0;                            // out: view and fov are valid
    Mat4 view = Identity();                       // out: what the render camera gets
    Mat4 pose = Identity();                       // out: its inverse
    float fov = 0;                                // out: radians
    uint32_t zoomUsed = 0;                        // out: the exe's iterator stands at the end
    ShakeKeys keys[kMaxShakes];                   // eye shakes first, then target shakes
};
struct MovieCameraIn {
    uint32_t on = 0;                              // a render camera; both places exist
    float time = 0, length = 0;
    uint32_t zoomOn = 0;                          // 1 or 2
    float roll = 0;
    Vec3 eye{}, target{};                         // entities "CameraPosition 01", "CameraLookat 01"
    float lastSample = 0;                         // time of the last sample of the track, 0 = none
    uint32_t eyeShakes = 0, shakes = 0;           // all = eye + target
    Shake shake[kMaxShakes];
    uint32_t zooms = 0;
    ZoomAction zoom[kMaxZooms];
};
template <class World> Vec3 RandomPush(const Shake& s, World& world) {
    Vec3 v;
    v.x = world.Random(-s.size.x, s.size.x);
    v.y = world.Random(-s.size.y, s.size.y);
    v.z = world.Random(-s.size.z, s.size.z);
    return v;
}
// new keys after / before key `from`, at a random distance in time; no push before the start
template <class World> void KeysAfter(ShakeKeys& c, const Shake& s, int from, World& world) {
    for (int i = from + 1; i < 5; ++i) {
        c.k[i].time = world.Random(0.25f, 1.0f) * s.interval + c.k[i - 1].time;
        c.k[i].push = RandomPush(s, world);
    }
}
template <class World> void KeysBefore(ShakeKeys& c, const Shake& s, int from, World& world) {
    for (int i = from - 1; i >= 0; --i) {
        c.k[i].time = c.k[i + 1].time - world.Random(0.25f, 1.0f) * s.interval;
        c.k[i].push = 0.0f >= c.k[i].time ? Vec3{} : RandomPush(s, world);
    }
}
template <class World> Vec3 ShakePush(ShakeKeys& c, const Shake& s, float time, World& world) {
    const float t = time - s.start;
    if (s.off || t < 0.0f) return {};
    const float reach = s.interval * 4.0f;
    for (;;) {
        if ((c.k[0].time - reach) > t || t > (c.k[4].time + reach)) {   // far from the keys: start again from here
            c.k[2].time = t;
            c.k[2].push = RandomPush(s, world);
            KeysAfter(c, s, 2, world);
            KeysBefore(c, s, 2, world);
            return c.k[2].push;
        }
        if (c.k[0].time > t) {
            c.k[4] = c.k[1]; c.k[3] = c.k[0];
            KeysBefore(c, s, 3, world);
        } else if (t > c.k[4].time) {
            c.k[0] = c.k[3]; c.k[1] = c.k[4];
            KeysAfter(c, s, 1, world);
        } else break;
    }
    int i = 1;
    while (i < 5 && !(c.k[i].time > t)) ++i;
    const ShakeKey a = c.k[i - 1], b = i < 5 ? c.k[i] : ShakeKey{};           // exactly on the last key: the exe reads behind it, with weight 0
    const float w = Clamp((t - a.time) / (b.time - a.time), 0.0f, 1.0f);
    return a.push * (1.0f - w) + b.push * w;
}
// sum of the shakes that run now; each fades in and out within half a second
template <class World> Vec3 ShakeSum(ShakeKeys* keys, const Shake* s, uint32_t n, float time, World& world) {
    Vec3 sum{};
    for (uint32_t i = 0; i < n && !(s[i].start > time); ++i) {
        const float left = (s[i].end + 0.5f) - time, since = time - s[i].start, m = left > since ? since : left;
        float part = m + m;
        if (!(part > 0.0f)) continue;
        if (part > 1.0f) part = 1.0f;
        sum = ShakePush(keys[i], s[i], time, world) * part + sum;
    }
    return sum;
}
// angle of view in degrees
inline float ZoomAt(const MovieCameraIn& in, float t) {
    constexpr float kNormal = 35.0f;
    struct Key { float time, fov; } k[4 + 2 * kMaxZooms];
    uint32_t n = 0;
    k[n++] = {0.0f, kNormal};
    k[n++] = {0.01f, kNormal};
    for (uint32_t i = 0; i < in.zooms; ++i) {
        const ZoomAction& z = in.zoom[i];
        if (z.type == 0x12) k[n++] = {z.time, z.fov};
        if (z.type == 0x16 && t > z.time) { k[n++] = {z.time, z.fov}; k[n++] = {z.time, z.fov}; }
    }
    k[n++] = {in.length - 0.01f, kNormal};
    k[n++] = {in.length, kNormal};
    if (n < 5 || t < 0.02f) return kNormal;
    if ((0.02f + t) > in.lastSample) return kNormal;
    uint32_t i = 0;
    while (i < n && !(k[i].time > t)) ++i;
    if (i < 2 || i == n) return k[i ? i - 1 : 0].fov;
    const Key a = k[i - 1], b = k[i];
    return Spline(a.fov, a.fov, b.fov, b.fov, Between(t, a.time, b.time));
}
template <class World> void MovieCameraStep(MovieCamera& c, const MovieCameraIn& in, World& world, Published&) {
    if (!in.on) return;
    const Vec3 eye = ShakeSum(c.keys, in.shake, in.eyeShakes, in.time, world) + in.eye;
    const Vec3 target = ShakeSum(c.keys + in.eyeShakes, in.shake + in.eyeShakes, in.shakes - in.eyeShakes, in.time, world) + in.target;
    c.view = LookAt(eye, target, {std::sin(in.roll), std::cos(in.roll), 0.0f});
    c.pose = InverseKeepW(c.view);
    const float deg = in.zoomOn ? ZoomAt(in, in.time) : 35.0f;
    c.fov = deg * kPi / 180.0f;
    c.zoomUsed = in.zoomOn;
    c.done = 1;
}

// ==== 75: look at a point, alone (idle and movie camera use it)
struct LookAtPair { Mat4 view = Identity(), pose = Identity(); };
struct LookAtIn { Vec3 eye{}, target{}, up{}; };
template <class World> void LookAtStep(LookAtPair& c, const LookAtIn& in, World&, Published&) {
    c.view = LookAt(in.eye, in.target, in.up);
    c.pose = InverseKeepW(c.view);
}

}  // namespace cam64
