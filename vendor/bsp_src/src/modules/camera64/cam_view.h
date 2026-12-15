// cam_view.h - from the camera's pose to the matrices the renderer uses.
// Render camera (the scene node the movers drive): pose, lens, view, projection, view-projection, its inverse, clip planes.
// Mover: the six planes it culls with, shake settings, and the small steps when the game changes from one camera to the next (adopt, reset, angles).
#pragma once
#include "cam_mover.h"

#define CAM64_MODES_VIEW(X) \
    X(RenderPose, 80, RenderCam, RenderPoseIn, RenderPoseStep) \
    X(RenderAsk, 81, RenderCam, RenderAskIn, RenderAskStep) \
    X(RenderLens, 82, RenderCam, RenderLensIn, RenderLensStep) \
    X(Sight, 84, Sight, SightIn, SightStep) \
    X(Shake, 85, ShakeSetup, ShakeIn, ShakeStep) \
    X(OrbitMemory, 86, OrbitMemory, OrbitMemoryIn, OrbitMemoryStep) \
    X(ChaseMemory, 87, ChaseMemory, ChaseMemoryIn, ChaseMemoryStep) \
    X(LookAngles, 88, LookAngles, LookAnglesIn, LookAnglesStep) \
    X(StepTowards, 89, StepTowardsState, StepTowardsIn, StepTowardsStep)

namespace cam64 {

// ---- maths only the render camera needs
inline Mat4 Perspective(float fov, float aspect, float zNear, float zFar) {
    const float height = 1.0f / std::tan(fov * 0.5f);
    const float depth = zFar / (zFar - zNear);
    return {{height / aspect, 0, 0, 0, 0, height, 0, 0, 0, 0, depth, 1, 0, 0, -zNear * depth, 0}};
}
inline Mat4 Compose(const Mat4& a, const Mat4& b) {                // a * b for poses, last column 0 0 0 1
    Mat4 o;
    for (int r = 0; r < 3; ++r) { o.SetRow(r, TurnDir(a.RowV(r), b)); o.Row(r)[3] = 0.0f; }
    o.SetPos(MovePoint(a.Pos(), b));
    o.m[15] = 1.0f;
    return o;
}
inline Mat4 InverseOf(const Mat4& a) {                             // any matrix; Gauss-Jordan, pivot = largest of the column
    Mat4 w = a, o = Identity();
    for (int c = 0; c < 4; ++c) {
        int p = c;
        for (int r = c + 1; r < 4; ++r) if (std::abs(w.Row(r)[c]) > std::abs(w.Row(p)[c])) p = r;
        for (int k = 0; k < 4 && p != c; ++k) {
            const float x = w.Row(p)[k], y = o.Row(p)[k];
            w.Row(p)[k] = w.Row(c)[k]; w.Row(c)[k] = x;
            o.Row(p)[k] = o.Row(c)[k]; o.Row(c)[k] = y;
        }
        const float d = w.Row(c)[c];
        for (int k = 0; k < 4; ++k) { o.Row(c)[k] = o.Row(c)[k] / d; w.Row(c)[k] = w.Row(c)[k] / d; }
        for (int r = 0; r < 4; ++r) {
            const float f = w.Row(r)[c];
            if (r == c || f == 0.0f) continue;
            for (int k = 0; k < 4; ++k) {                                     // every product is stored before it is taken away
                o.Row(r)[k] = o.Row(r)[k] - (o.Row(c)[k] * f);
                w.Row(r)[k] = w.Row(r)[k] - (w.Row(c)[k] * f);
            }
        }
    }
    return o;
}

// ---- the render camera
struct ClipPlane { Vec3 n; float d; uint32_t kind; };                         // n * p = d on the plane, more = on the inner side; kind: the game always writes 7
enum PoseFlag : uint32_t { kWorldOk = 2, kViewOk = 8 };
enum RenderFlag : uint32_t { kPlanesOk = 4, kProjectionOk = 8, kViewProjectionOk = 0x10, kInverseOk = 0x20 };   // 2, 0x80, 0x100: other caches of it
struct RenderCam {
    uint32_t poseFlags = 0;
    Mat4 view = Identity();
    Mat4 local = Identity(), world = Identity();
    uint32_t boundsFlags = 0;                     // 0x30 = bounding volumes belong to the pose
    Vec3 lookAt{}, forward{};                     // lookAt: one metre ahead
    float fov = 1, aspect = 1;                    // radians, vertical; width / height
    float zNear = 1, zFar = 1000;
    Mat4 lens = Identity();                       // projection without the changes of an oblique near plane
    Mat4 viewProjection = Identity(), inverse = Identity();
    Mat4 projection = Identity();
    uint32_t flags = 0;
    ClipPlane planes[6] = {};                     // left, right, top, bottom, near, far
    uint32_t notify = 0;                          // out: how often the group the node hangs in is told; not 0: children are out of date too
};
struct RenderParent {                             // the node the camera hangs on, usually none
    uint32_t there = 0;
    Mat4 world = Identity(), view = Identity();   // its world; its view as the game keeps it
};
constexpr uint32_t kPoseDirty = 0x1B4, kLensDirty = 0xBE, kGivenDirty = 0xB4; // what a new pose / a new lens / a given projection makes invalid

inline void FreshWorld(RenderCam& c, const RenderParent& p) {
    if (c.poseFlags & kWorldOk) return;
    c.world = p.there ? Compose(c.local, p.world) : c.local;
    c.poseFlags |= kWorldOk;
}
inline void FreshForward(RenderCam& c, const RenderParent& p) {
    FreshWorld(c, p);
    c.forward = c.world.RowV(2);
    c.lookAt = c.world.Pos() + c.forward;
}

struct RenderPoseIn { uint32_t kind = 0; Mat4 pose = Identity(); RenderParent parent; };   // kind 0 = world pose, 1 = view matrix, 2 = pose in the parent
inline void SetWorld(RenderCam& c, const Mat4& world, const RenderParent& p) {
    c.flags &= ~kPoseDirty;
    c.world = world;
    c.local = p.there ? Mul(c.world, p.view) : c.world;
    c.boundsFlags &= ~0x30u;
    c.notify = 2;
    c.poseFlags = kWorldOk;
    FreshForward(c, p);
}
// the camera of the picture gets a new place: what the movers do at the end of every step
template <class World> void RenderPoseStep(RenderCam& c, const RenderPoseIn& in, World&, Published&) {
    c.notify = 0;
    if (in.kind == 0) SetWorld(c, in.pose, in.parent);
    else if (in.kind == 1) SetWorld(c, InverseKeepW(in.pose), in.parent);
    else {
        c.flags &= ~kPoseDirty;
        c.local = in.pose;
        if (c.poseFlags & (kWorldOk | kViewOk)) { c.boundsFlags &= ~0x30u; c.poseFlags = 0; c.notify = 1; }
        FreshForward(c, in.parent);
    }
}

inline const Mat4& View(RenderCam& c, const RenderParent& p) {
    if (!(c.poseFlags & kViewOk)) {
        FreshWorld(c, p);
        c.view = InverseKeepW(c.world);
        c.poseFlags |= kViewOk;
    }
    return c.view;
}
inline const Mat4& Projection(RenderCam& c) {
    if (!(c.flags & kProjectionOk)) {
        c.projection = c.lens = Perspective(c.fov, c.aspect, c.zNear, c.zFar);
        c.flags |= kProjectionOk;
    }
    return c.projection;
}
inline const Mat4& ViewProjection(RenderCam& c, const RenderParent& p) {
    if (!(c.flags & kViewProjectionOk)) {
        View(c, p);
        c.viewProjection = Mul(c.view, Projection(c));
        c.flags |= kViewProjectionOk;
    }
    return c.viewProjection;
}
inline const Mat4& InverseViewProjection(RenderCam& c, const RenderParent& p) {
    if (!(c.flags & kInverseOk)) {
        c.inverse = InverseOf(ViewProjection(c, p));
        c.flags |= kInverseOk;
    }
    return c.inverse;
}
inline void ClipPlanes(RenderCam& c, const RenderParent& p) {
    if (c.flags & kPlanesOk) return;
    c.flags |= kPlanesOk;
    const Mat4& m = ViewProjection(c, p);
    for (int k = 0; k < 6; ++k) {
        float q[4];
        for (int r = 0; r < 4; ++r) {
            const float x = m.Row(r)[0], y = m.Row(r)[1], z = m.Row(r)[2], w = m.Row(r)[3];
            switch (k) {
            case 0: q[r] = w + x; break;
            case 1: q[r] = w - x; break;
            case 2: q[r] = w - y; break;
            case 3: q[r] = w + y; break;
            case 4: q[r] = z + z; break;                                // the game's near plane: 2 * z > 0
            default: q[r] = w - z;
            }
        }
        q[3] = -q[3];
        const float len = std::sqrt(SquaredLength(q)), s = len > 0.0f ? 1.0f / len : 0.0f;
        c.planes[k] = {{q[0] * s, q[1] * s, q[2] * s}, q[3] * s, 7};
    }
}
struct RenderAskIn { uint32_t what = 0; RenderParent parent; };               // 0 view, 1 projection, 2 view-projection, 3 its inverse, 4 clip planes
// what the renderer asks before it draws; every answer is kept until the pose or the lens changes
template <class World> void RenderAskStep(RenderCam& c, const RenderAskIn& in, World&, Published&) {
    switch (in.what) {
    case 0: View(c, in.parent); break;
    case 1: Projection(c); break;
    case 2: ViewProjection(c, in.parent); break;
    case 3: InverseViewProjection(c, in.parent); break;
    default: ClipPlanes(c, in.parent);
    }
}

struct RenderLensIn { uint32_t what = 0; float value = 0; Mat4 projection = Identity(); };   // 0 fov, 1 aspect, 2 near, 3 far, 4 a given projection
// zoom, binoculars, size of the window
template <class World> void RenderLensStep(RenderCam& c, const RenderLensIn& in, World&, Published&) {
    if (in.what == 4) {
        c.lens = c.projection = in.projection;
        c.flags = (c.flags & ~kGivenDirty) | kProjectionOk;
        return;
    }
    c.flags &= ~kLensDirty;
    (in.what == 0 ? c.fov : in.what == 1 ? c.aspect : in.what == 2 ? c.zNear : c.zFar) = in.value;
}

// ---- what a mover can see
struct SidePlane { Vec3 n; float d; };                                        // outside: n * p > d
struct Sight {
    uint32_t built = 0;                           // cleared when the mover publishes a new pose
    SidePlane world[6] = {};
    SidePlane local[6] = {};                      // behind, too far, top, bottom, right, left
    uint32_t answer = 0;                          // out: 1 = in view
};
struct SightIn {
    uint32_t what = 0;                            // 0 only the planes, 1 point, 2 box
    Mat4 camera = Identity();                     // world of the render camera
    float fov = 1, aspect = 1, zNear = 1;         // its lens
    float gameFov = 1;                            // fov of the game's main camera
    Vec3 a{}, b{};                                // the point, or the box from a to b
};
inline void BuildSight(Sight& s, const SightIn& in) {
    if (s.built) return;
    const float up = in.fov * 0.5f, us = std::sin(up), uc = std::cos(up);
    const float side = (in.aspect * in.fov) * 0.5f, ss = std::sin(side), sc = std::cos(side);
    s.local[0] = {{0, 0, -1}, in.zNear};
    s.local[1] = {{0, 0, 1}, 300.0f / in.gameFov};                       // zoomed in = further away
    s.local[2] = {{0, uc, -us}, 0};
    s.local[3] = {{0, -uc, -us}, 0};
    s.local[4] = {{sc, 0, -ss}, 0};
    s.local[5] = {{-sc, 0, -ss}, 0};
    const Vec3 at = in.camera.Pos();
    for (int k = 0; k < 6; ++k) {
        const Vec3 n = TurnDir(s.local[k].n, in.camera);
        s.world[k] = {n, Dot(n, at) + s.local[k].d};
    }
    s.built = 1;
}
inline uint32_t SeesPoint(const Sight& s, const Vec3& p) {
    for (const SidePlane& k : s.world) if (Dot(p, k.n) > k.d) return 0;
    return 1;
}
inline uint32_t SeesBox(const Sight& s, const Vec3& a, const Vec3& b) {   // the corner deepest inside each plane
    const Vec3 mid = (a + b) * 0.5f, half = (b - a) * 0.5f;
    const auto corner = [](float c, float n, float h) { return c - (n < 0.0f ? -1.0f : n > 0.0f ? 1.0f : 0.0f) * h; };
    for (const SidePlane& k : s.world) {
        const Vec3 p = {corner(mid.x, k.n.x, half.x), corner(mid.y, k.n.y, half.y), corner(mid.z, k.n.z, half.z)};
        if ((Dot(k.n, p) - k.d) > 0.0f) return 0;
    }
    return 1;
}
template <class World> void SightStep(Sight& s, const SightIn& in, World&, Published&) {
    BuildSight(s, in);
    s.answer = in.what == 1 ? SeesPoint(s, in.a) : in.what == 2 ? SeesBox(s, in.a, in.b) : 1;
}

// ---- shake
struct ShakeSetup {
    float now = 0, most = 0;                      // strength and its limit
    Vec3 size{}, speed{};                         // how far and how fast, per axis
};
struct ShakeIn {
    uint32_t what = 0;                            // 0 set, 1 the weather's (size times two strengths), 2 at least `amount`
    Vec3 size{}, speed{};                         // weather
    float ofWeather = 0, ofCamera = 0;            // strengths: of this weather, of this camera
    float amount = 0;
};
template <class World> void ShakeStep(ShakeSetup& c, const ShakeIn& in, World&, Published&) {
    if (in.what == 2) {                                                       // a hit: not weaker than `amount`, not over the limit
        if (in.amount > c.now) c.now = in.amount;                             // the exe does not limit this one
        else if (c.now > c.most) c.now = c.most;
        return;
    }
    c.size = in.what == 1 ? in.size * (in.ofCamera * in.ofWeather) : in.size;
    c.speed = in.speed;
}

// ---- from one ship camera to the next: the new one goes on where the old one was
struct OrbitMemory {                              // ship, captain and submarine camera
    Mat4 local = Identity();                      // read only
    int32_t race = 0;                             // the side whose camera it is, -1 = not known yet
    uint32_t alive = 0, shown = 0;                // bytes
    Mat4 aim = Identity();
    float yaw = 0, pitch = 0, distance = 0;
    float f390 = 0, f394 = 0, f398 = 0;
    uint32_t zoomOn = 0;
    float zoomWant = 0, zoomNow = 0;
    uint32_t target = 0, focusId = 0;
    float focusTime = 0;
    uint32_t focusIsObject = 0;
    float yawAdd = 0, pitchAdd = 0;
    uint32_t countdown = 0;                       // steps during which a reset keeps what was adopted
    float pitchMin = 0, pitchMax = 0;
    uint32_t u3F4 = 0;                            // captain: view number; submarine: the periscope's node (not copied)
    float f3F8 = 0, f3FC = 0, f400 = 0;           //  (submarine)
    uint32_t b404 = 0, b405 = 0;                  // bytes (submarine)
    uint32_t u40C = 0;                            //  (submarine): 1 = under water
};
enum OrbitMemoryDo : uint32_t { kCopyOrbit = 0, kCopyCaptain = 1, kCopySubmarine = 2, kAdoptCaptain = 3, kAdoptSubmarine = 4, kResetOrbit = 5 };
struct OrbitMemoryIn {
    uint32_t what = 0;
    uint32_t hasFrom = 0;                         // the camera before, or the one the film camera stands for, is of the same kind
    OrbitMemory from;
    uint32_t hasParent = 0; int32_t parentRace = 0;
};
inline void CopyOrbit(OrbitMemory& c, const OrbitMemory& f) {
    c.countdown = 10;
    c.distance = f.distance; c.yaw = f.yaw; c.pitch = f.pitch;
    c.f390 = f.f390; c.f394 = f.f394; c.f398 = f.f398;
    c.zoomOn = f.zoomOn; c.zoomWant = f.zoomWant; c.zoomNow = f.zoomNow;
    c.pitchMin = f.pitchMin; c.pitchMax = f.pitchMax;
    c.aim = f.aim;
}
inline void CopyCaptain(OrbitMemory& c, const OrbitMemory& f) {
    if (c.target != f.target) return;
    CopyOrbit(c, f);
    c.u3F4 = f.u3F4; c.f3F8 = f.f3F8; c.f3FC = f.f3FC;
}
inline void CopySubmarine(OrbitMemory& c, const OrbitMemory& f) {
    c.b404 = 1;
    if (c.target != f.target) return;
    CopyOrbit(c, f);
    c.f3F8 = f.f3F8; c.f3FC = f.f3FC; c.f400 = f.f400; c.u40C = f.u40C;
    c.b405 = 0;
}
template <class C, class I> void Activate(C& c, const I& in) {
    if (c.race < 0 && in.hasParent) c.race = in.parentRace;
    c.alive = c.shown = 1;
}
inline void ResetOrbit(OrbitMemory& c, const OrbitMemoryIn& in) {
    Activate(c, in);
    if (!c.countdown) { c.zoomWant = 100.0f; c.zoomNow = 0.0f; c.zoomOn = 0; c.aim = c.local; }
    c.focusId = 0;                                                            // the DLL also tells the old focus
    c.focusTime = 0.0f; c.focusIsObject = 0; c.yawAdd = c.pitchAdd = 0.0f;
}
template <class World> void OrbitMemoryStep(OrbitMemory& c, const OrbitMemoryIn& in, World&, Published&) {
    switch (in.what) {
    case kCopyOrbit: CopyOrbit(c, in.from); break;
    case kCopyCaptain: CopyCaptain(c, in.from); break;
    case kCopySubmarine: CopySubmarine(c, in.from); break;
    case kAdoptCaptain: if (in.hasFrom) CopyCaptain(c, in.from); break;
    case kAdoptSubmarine: c.b404 = 1; if (in.hasFrom) CopySubmarine(c, in.from); break;
    default: ResetOrbit(c, in);
    }
}

// ---- the same for the camera behind a plane
struct ChaseMemory {
    Mat4 local = Identity();                      // read only
    int32_t race = 0;
    uint32_t alive = 0, shown = 0;                // bytes
    Mat4 aim = Identity();
    uint32_t target = 0;
    float distance = 0;
    float offsetWant[4] = {};                     // swing to the side, up, pitch, roll
    float f3AC = 0;
    float offset[4] = {};                         // the same, smoothed
    float pitchMore = 0;
    float yawWant = 0, rollWant = 0, yaw = 0, roll = 0;
    float pitchWant[2] = {}, pitch[2] = {};
    float f3E4 = 0, turnRate = 0, turnFloor = 0;
    uint32_t freeLook = 0;
    float f3F4 = 0;
    uint32_t countdown = 0;
};
enum ChaseMemoryDo : uint32_t { kCopyChase = 0, kAdoptChase = 1, kResetChase = 2 };
struct ChaseMemoryIn { uint32_t what = 0, hasFrom = 0; ChaseMemory from; uint32_t hasParent = 0; int32_t parentRace = 0; };
inline void CopyChase(ChaseMemory& c, const ChaseMemory& f) {                 // everything but pitchMore
    if (c.target != f.target) return;
    c.countdown = 10;
    c.distance = f.distance;
    memcpy(c.offsetWant, f.offsetWant, sizeof c.offsetWant);
    c.f3AC = f.f3AC;
    memcpy(c.offset, f.offset, sizeof c.offset);
    c.yawWant = f.yawWant; c.rollWant = f.rollWant; c.yaw = f.yaw; c.roll = f.roll;
    memcpy(c.pitchWant, f.pitchWant, sizeof c.pitchWant);
    memcpy(c.pitch, f.pitch, sizeof c.pitch);
    c.f3E4 = f.f3E4; c.turnRate = f.turnRate; c.turnFloor = f.turnFloor;
    c.freeLook = f.freeLook; c.f3F4 = f.f3F4;
    c.aim = f.aim;
}
inline void ResetChase(ChaseMemory& c, const ChaseMemoryIn& in) {             // straight behind the plane again
    Activate(c, in);
    if (c.countdown) return;
    for (int i = 0; i < 4; ++i) c.offsetWant[i] = c.offset[i] = 0.0f;
    c.pitchMore = c.yawWant = c.rollWant = c.yaw = c.roll = 0.0f;
    c.pitchWant[0] = c.pitchWant[1] = c.pitch[0] = c.pitch[1] = 0.0f;
    c.f3E4 = c.turnRate = c.turnFloor = 0.0f;
    c.freeLook = 0;
    c.aim = c.local;
}
template <class World> void ChaseMemoryStep(ChaseMemory& c, const ChaseMemoryIn& in, World&, Published&) {
    if (in.what == kCopyChase) CopyChase(c, in.from);
    else if (in.what == kResetChase) ResetChase(c, in);
    else if (in.hasFrom) CopyChase(c, in.from);
}

// ---- the cockpit camera is told where to look; at once, or it turns there
struct LookAngles {
    float want[2] = {};
    float now[2] = {};
    float speed[2] = {};
};
struct LookAnglesIn { float angle[2] = {}; uint32_t atOnce = 0; };
template <class World> void LookAnglesStep(LookAngles& c, const LookAnglesIn& in, World&, Published&) {
    for (int i = 0; i < 2; ++i) {
        c.want[i] = in.angle[i];
        if (in.atOnce) c.now[i] = in.angle[i];
        c.speed[i] = in.atOnce ? 1.0f : 5.0f;
    }
}

// ---- a value goes to its goal by at most one step (zoom, fades, rudders)
inline float Towards(float now, float goal, float step) {
    if (step > std::abs(now - goal)) return goal;
    return goal > now ? now + step : now - step;
}
struct StepTowardsState { float value = 0; };
struct StepTowardsIn { float goal = 0, step = 0; };
template <class World> void StepTowardsStep(StepTowardsState& c, const StepTowardsIn& in, World&, Published&) { c.value = Towards(c.value, in.goal, in.step); }

}  // namespace cam64
