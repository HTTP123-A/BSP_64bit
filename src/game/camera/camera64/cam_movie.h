// cam_movie.h - the camera of a movie: its two tracks, the camera path, the editor of the makers, the fixed-rate driver and the first step.
// One track is for the point it looks at, one for the eye. A track is a list of keys of any length, so it is not one step: a step takes one key
// (MovieKeyStep, cam_movie_key.h) or brings one key into the mix of the track (MovieBlendStep); EvaluateTrack / StepMovie at the end of this file
// say in which order. The caller owns the keys, the modifiers and the other cameras.
#pragma once
#include "cam_movie_key.h"

#define CAM64_MODES_MOVIE(X) \
    X(FixedDriver, 50, FixedDriver, FixedDriverIn, FixedDriverStep) \
    X(FollowAngles, 51, BorrowedView, FollowIn, FollowAnglesStep) \
    X(FollowPose, 52, FollowPose, FollowPoseIn, FollowPoseStep) \
    X(StickOrbit, 53, StickOrbit, StickOrbitIn, StickOrbitStep) \
    X(MovieKey, 54, MovieKey, MovieKeyIn, MovieKeyStep) \
    X(MovieBlend, 55, MovieBlend, MovieBlendIn, MovieBlendStep) \
    X(CameraPath, 56, PathPoint, PathIn, PathStep) \
    X(Movie, 57, Movie, MovieIn, MovieStep) \
    X(MovieFirst, 58, MovieFirst, MovieFirstIn, MovieFirstStep) \
    X(MovieEdit, 59, MovieEdit, MovieEditIn, MovieEditStep)

namespace cam64 {

// ---------------------------------------------------------------- while the game stands still a movie camera steps itself, 20 times a second
constexpr float kFixedStep = 0.05f;
struct FixedDriver {
    float owed = 0;                               // seconds not stepped yet
    uint32_t steps = 0;                           // out: so many steps of kFixedStep (element) ...
    uint32_t show = 0;                            // out: ... then with `owed` (the pose between two steps)
};
struct FixedDriverIn { uint32_t paused = 0; float frame = 0; };
template <class World> void FixedDriverStep(FixedDriver& c, const FixedDriverIn& in, World&, Published&) {
    c.steps = c.show = 0;
    if (!in.paused) { c.owed = 0.0f; return; }       // the running game steps the camera itself
    c.owed = in.frame + c.owed;
    for (; c.owed > kFixedStep; ++c.steps) c.owed = c.owed - kFixedStep;
    c.show = 1;
}

// ---------------------------------------------------------------- the keys of a track become one place. With smoothing the track is taken at
// five moments around now and they are averaged, so the camera does not jerk at a key.
enum BlendDo : uint32_t { kBlendStart = 0, kBlendScan = 1, kBlendSettle = 2, kBlendKey = 3, kBlendEnd = 4 };
constexpr uint32_t kSamples = 5;
struct MovieBlend {
    Vec3 at{}, up{};
    Mat4 pose = Identity();
    uint32_t poseOn = 0;                          // the pose itself is wanted, not place and up
    float zoom = 0;
    uint32_t avoid = 0;                           // go over the land
    float smooth = 0;
    uint32_t current = 0, number = 0;
    // the work of one evaluation
    float width = 0;                              // half of the smoothing, seconds
    uint32_t samples = 1, first = 1, stop = 0, seen = 0;
    float offset[kSamples] = {};
    uint32_t fresh[kSamples] = {};
    Vec3 sampleAt[kSamples] = {}, sampleUp[kSamples] = {};
    float sampleZoom[kSamples] = {}, sampleSmooth[kSamples] = {};
};
struct MovieBlendIn {
    uint32_t act = 0;                             // BlendDo
    float time = 0;
    uint32_t keyId = 0, last = 0;                 // kBlendScan: the key (its `go` from its step), it is the last of the list
    uint32_t sample = 0;                          // kBlendKey, with the key's `weight`
    MovieKey key;
};
inline bool CutsIn(const MovieKey& k) { return k.valid && k.blend <= 0.0f; }  // a key without blend: what was before it does not matter
// smoothing must not reach over a cut or over the end of the track
inline void ScanKey(MovieBlend& b, const MovieBlendIn& in) {
    const MovieKey& k = in.key;
    b.stop = 0;
    if (k.go) {
        b.current = in.keyId;
        b.number = b.seen;
        if (CutsIn(k) || b.first) {
            const float w = (in.time - k.start) * 0.99f;
            if (!(w > b.width)) b.width = w;
        }
        if (in.last) b.width = 0.0f;
        b.first = 0;
        return;
    }
    const float w = (k.start - in.time) * 0.99f;
    if (b.width > w && (CutsIn(k) || in.last)) b.width = w < 0.0f ? 0.0f : w;
    b.stop = CutsIn(k) && k.phase == kKeyWaits;
}
inline void SettleSamples(MovieBlend& b) {
    b.samples = b.width > 0.001f ? kSamples : 1;
    for (uint32_t i = 0; i < kSamples; ++i) { b.offset[i] = 0.0f; b.fresh[i] = 1; }
    if (b.samples == 1) return;
    b.offset[0] = -b.width;
    b.offset[1] = -b.width * 0.5f;
    b.offset[3] = 0.5f * b.width;
    b.offset[4] = b.width;
}
inline Vec3 Mix(const Vec3& a, float wa, const Vec3& b, float wb) { return b * wb + a * wa; }
// a key comes into one sample: alone, or over what is there by its weight
inline void BlendKey(MovieBlend& b, const MovieBlendIn& in) {
    const MovieKey& k = in.key;
    const float w = k.weight;
    const uint32_t i = in.sample < kSamples ? in.sample : 0;
    b.poseOn = 0;
    if (!(w > 0.0f)) return;
    if (w < 1.0f && !b.fresh[i]) {
        const float rest = 1.0f - w;
        Vec3& at = b.sampleAt[i];
        if (k.valid) {
            at = Mix(k.worldAt, w, at, rest);
            b.sampleUp[i] = Mix(k.worldUp, w, b.sampleUp[i], rest);
            if (k.avoid) {                                                    // the way between goes in an arc, less of it from 600 m up, none over 1200 m
                const float dx = at.x - k.worldAt.x, dz = at.z - k.worldAt.z, s = dz * dz + dx * dx;
                float way = s > 1e-10 ? std::sqrt(s) : 0.0f;
                if (way > 3500.0f) way = 3500.0f;
                const float part = Interp(600.0f, 1.0f, 1200.0f, 0.0f, at.y);
                const float up = part * ((way * 0.35f) * w);
                b.avoid = 1;
                at.y = up + at.y;
            }
        }
        b.sampleZoom[i] = k.zoomNow * w + b.sampleZoom[i] * rest;
        b.sampleSmooth[i] = k.smooth * w + b.sampleSmooth[i] * rest;
    } else {
        if (k.valid) { b.sampleAt[i] = k.worldAt; b.sampleUp[i] = k.worldUp; }
        b.poseOn = k.poseOn;
        if (k.poseOn) b.pose = k.pose;
        b.sampleZoom[i] = k.zoomNow;
        b.sampleSmooth[i] = k.smooth;
    }
    b.fresh[i] = 0;
}
inline void EndBlend(MovieBlend& b) {
    if (b.samples > 1) for (uint32_t n = kSamples - 1; n; --n) for (uint32_t i = 0; i < n; ++i) {      // 1 4 6 4 1
        b.sampleAt[i] = (b.sampleAt[i + 1] + b.sampleAt[i]) * 0.5f;
        b.sampleUp[i] = Normalized((b.sampleUp[i + 1] + b.sampleUp[i]) * 0.5f);
        b.sampleZoom[i] = (b.sampleZoom[i + 1] + b.sampleZoom[i]) * 0.5f;
        b.sampleSmooth[i] = (b.sampleSmooth[i + 1] + b.sampleSmooth[i]) * 0.5f;
    }
    b.at = b.sampleAt[0];
    b.up = b.sampleUp[0];
    b.zoom = b.sampleZoom[0];
    b.smooth = b.sampleSmooth[0];
    if (b.samples > 1) b.poseOn = 0;
}
template <class World> void MovieBlendStep(MovieBlend& b, const MovieBlendIn& in, World&, Published&) {
    switch (in.act) {
    case kBlendStart: b.width = b.smooth > in.time ? in.time : b.smooth; b.first = 1; b.seen = b.stop = 0; b.avoid = 0; break;
    case kBlendScan: ScanKey(b, in); break;
    case kBlendSettle: SettleSamples(b); break;
    case kBlendKey: BlendKey(b, in); break;
    case kBlendEnd: EndBlend(b); break;
    default: break;
    }
}

// ---------------------------------------------------------------- a camera path, time -> place and direction
struct PathNode { Vec3 at{}, speed{}; float time = 0, length = 0; };
constexpr uint32_t kPathWindow = 96;
enum PathKind : uint32_t { kPathLinear = 0, kPathCurve = 1, kPathWorld = 2 };
struct PathPoint { Vec3 at{}, along{}; };
struct PathIn {
    uint32_t kind = 0;                            // PathKind; a curve needs three nodes, else it is straight
    float time = 0;
    uint32_t wantAlong = 0, clampEnds = 0;        // clampEnds: the first and the last piece start and end straight
    uint32_t closed = 0;                          // path: the last node is the first again
    Mat4 world = Identity();                      // of the path's owner
    uint32_t count = 0, first = 0;                // nodes of the path; the number of window[0]
    PathNode head[2], tail[2];                    // nodes 0, 1 and count - 2, count - 1
    PathNode window[kPathWindow];                 // the nodes around `time`; a short path all from 0
    const PathNode& At(uint32_t i) const { return i < 2 ? head[i] : i + 2 >= count ? tail[i + 2 - count] : window[(i - first) % kPathWindow]; }
};
inline uint32_t PathPiece(const PathIn& in) {                      // the caller asks for a time on the path only
    uint32_t i = in.first;
    for (; i + 1 < in.count; ++i) { const PathNode& n = in.At(i); if (!(in.time > (n.length + n.time))) break; }
    return i;
}
inline void SampleStraight(PathPoint& p, const PathIn& in) {
    const uint32_t i = PathPiece(in);
    const PathNode& a = in.At(i); const PathNode& b = in.At(i + 1 < in.count ? i + 1 : 0);
    const float part = (in.time - a.time) / a.length;
    p.at = (b.at - a.at) * part + a.at;
    if (in.wantAlong) p.along = a.speed;
}
inline Vec3 Sum4(const Vec3& a, float wa, const Vec3& b, float wb, const Vec3& c, float wc, const Vec3& d, float wd) {
    return ((a * wa + b * wb) + c * wc) + d * wd;
}
inline void SampleCurve(PathPoint& p, const PathIn& in) {
    const uint32_t i = PathPiece(in), again = in.closed ? 1 : 0;
    const PathNode& a = in.At(i);
    const PathNode& z = in.At(i ? i - 1 : in.count - 1 - again); const PathNode& b = in.At(i + 1 < in.count ? i + 1 : again);
    const float h = a.length, half = 0.5f * h, part = (in.time - a.time) / h;
    Vec3 s0 = (z.speed + a.speed) * half, s1 = (a.speed + b.speed) * half;
    if (in.clampEnds) {
        if (i == 0) s0 = a.speed * h;
        else if (i + 2 == in.count) s1 = a.speed * h;
    }
    const float t(part), t2 = t * t, t3 = t * t2, d = t + t, d2 = d * t, d3 = d2 * t, c2 = (t * 3.0f) * t;
    const float w1 = t3 - t2, w0 = (t3 - d2) + t, wb = c2 - d3, wa = (d3 - c2) + 1.0f;
    p.at = Sum4(a.at, wa, b.at, wb, s0, w0, s1, w1);
    if (!in.wantAlong) return;
    const float e = t * 6.0f, e2 = t * e;
    const float v1 = c2 - d, v0 = (c2 - t * 4.0f) + 1.0f, vb = e - e2, va = e2 - e;
    p.along = Sum4(a.at, va, b.at, vb, s0, v0, s1, v1);
}
template <class World> void PathStep(PathPoint& p, const PathIn& in, World&, Published&) {
    if (in.kind == kPathLinear || in.count < 3) SampleStraight(p, in);
    else SampleCurve(p, in);
    if (in.kind != kPathWorld) return;
    const float* m = in.world.m;
    const Vec3 v = p.at;
    const float w = ((m[3] * v.x + m[7] * v.y) + m[11] * v.z) + m[15];
    p.at = MovePoint(v, in.world) * (1.0f / w);
    if (in.wantAlong) p.along = TurnDir(p.along, in.world);
}

// ---------------------------------------------------------------- the camera of a movie
enum MovieDo : uint32_t { kMovieBegin = 0, kMovieEnd = 1 };
struct Button { uint32_t down = 0, changed = 0; };
struct Movie : Mover {
    float time = 0;                               // of the movie
    uint32_t editing = 0;                         // the game stands still, the keys can be moved
    float editTime = 0;                           // where the movie goes on
    uint32_t field = 0;                           // the line of the editor
    float editClock = 0;
    float axis[5] = {};                           // input actions 7C..80 (their)
    Button button[4];                             // bytes: actions 82..85
    uint32_t zero3B8 = 0;                         // set to 0 every step
    Mat4 pose = Identity();
    float climb = 0, climbWant = 0, climbed = 0;  // m/s up, wanted; metres over the eye of the track
    uint32_t run = 0;                             // out of kMovieBegin: there are keys
    float lastAxis1 = 0;                          // out of kMovieBegin: the second axis before (the editor's edges)
    float fov = 0;                                // out of kMovieEnd: for the render camera
};
struct MovieIn : StepIn {
    uint32_t act = 0;                             // MovieDo
    uint32_t running = 0, hasKeys = 0;            // byte; both tracks have keys
    uint32_t hasCurrent = 0;                      // the eye track has a current key
    float axis[5] = {};
    uint32_t down[4] = {};
    float clock = 0;
    float baseFov = 0;
    uint32_t hasLand = 0;
    Vec3 look{};                                  // look track: at
    Vec3 eye{}, up{};                             // eye track
    Mat4 trackPose = Identity();
    uint32_t trackPoseOn = 0, avoid = 0;
    float zoom = 0;
};
inline void BeginMovie(Movie& c, const MovieIn& in) {
    c.run = 0;
    c.time = in.running ? in.dt + c.time : 0.0f;
    if (!in.hasKeys) { c.time = 0.0f; return; }
    c.run = 1;
    c.lastAxis1 = c.axis[1];
    memcpy(c.axis, in.axis, sizeof c.axis);
    for (int i = 0; i < 4; ++i) { c.button[i].changed = c.button[i].down != in.down[i]; c.button[i].down = in.down[i]; }
    if (c.editing) {
        if (in.dt > 0.0f) { c.editing = 0; c.time = c.editTime + in.dt; }
    } else if (in.dt == 0.0f) {
        c.editTime = c.time;
        c.field = 0;
        c.editing = in.hasCurrent != 0;
        c.editClock = in.clock;
    }
}
// how fast to climb so that the eye clears the land between here and where the track wants it
template <class World> float WantedClimb(const Movie& c, const MovieIn& in, World& world) {
    const Vec3 at = c.pose.Pos();
    const float ahead = (c.climb + c.climb) + c.climbed;                // two seconds on
    if (!in.hasLand || !in.avoid) return ahead > 0.0f ? -ahead * 0.6f : -ahead;
    const float t = in.dt * 0.33f;
    const Vec3 way = {(in.eye.x - at.x) / t, 0.0f / t, (in.eye.z - at.z) / t};
    const float length = LengthOrZero(way);
    float over = in.eye.y;
    if (!(in.eye.y < 0.0f && length < 100.0f)) {
        over = 1.0f;
        for (float s = 0.0f; length >= s; s = s + 50.0f) {               // the land every 50 m, the far end counts less
            const float part = length > 1.0f ? s / length : 0.0f;
            const float weight = 1.0f - (part * part) * part;
            const Vec3 q = way * part + at;
            float h = -999.0f;
            world.Ground(q.x, q.z, h);
            over = std::max(over, weight * h);
        }
        over = over + 100.0f;
    }
    over = std::max(in.eye.y, over);
    if (over > at.y) return (over - at.y) * 1.8f;
    const float down = over - at.y;
    const float rest = down - ahead;
    return ahead > down ? rest * 0.6f : rest;
}
// the climb goes to the wanted one, the faster the farther it is
inline void Climb(Movie& c, float dt) {
    const float d = c.climbWant - c.climb, ad = d > 0.0f ? d : -d;
    const float step = (ad * dt) * 1.4f;
    if (c.climbWant >= c.climb) { const float v = c.climb + step; c.climb = v > c.climbWant ? c.climbWant : v; }
    else { const float v = c.climb - step; c.climb = c.climbWant > v ? c.climbWant : v; }
    c.climbed = dt * c.climb + c.climbed;
}
template <class World> void EndMovie(Movie& c, const MovieIn& in, World& world, Published& out) {
    if (in.dt > 0.0f) c.climbWant = WantedClimb(c, in, world);
    Climb(c, in.dt);
    const Vec3 eye = {in.eye.x, c.climbed + in.eye.y, in.eye.z};
    if (in.trackPoseOn) {
        c.pose = in.trackPose;
        if (!(c.climbed == 0.0f)) c.pose.m[13] = c.climbed + c.pose.m[13];
    } else {
        const Vec3 d = in.look - eye;
        c.pose.SetRow(2, 1e-08 > SumSq(d) ? Vec3{0, 0, 1} : Normalized(d));
        c.pose.SetRow(1, in.up);
        Orthonormalize(c.pose);
        c.pose.SetPos(eye);
    }
    c.fov = in.baseFov / in.zoom;
    c.local = c.pose;
    c.zero3B8 = 0;
    Publish(c, in, world, out);
}
template <class World> void MovieStep(Movie& c, const MovieIn& in, World& world, Published& out) {
    if (in.act == kMovieBegin) BeginMovie(c, in);
    else EndMovie(c, in, world, out);
}

// ---------------------------------------------------------------- the first step of a movie seeds the random numbers, so a movie is always the same
struct MovieFirst {
    uint32_t seeded = 0;                          // element
    uint32_t steps = 0;
    float time = 0;
    uint32_t last = 0;
    uint32_t noise[16] = {};                      // the last random numbers
    uint32_t seed = 0;                            // out: stream 1 = 0x3039, stream 0 = 0xD431
};
struct MovieFirstIn { float dt = 0; };
template <class World> void MovieFirstStep(MovieFirst& c, const MovieFirstIn& in, World& world, Published&) {
    c.seed = 0;
    if (!c.seeded) {
        if (!(in.dt > 0.0f)) return;
        c.seeded = c.seed = 1;
        c.steps = 0;
        c.time = 0.0f;
        return;
    }
    ++c.steps;
    c.time = c.time + in.dt;
    const float r = world.Random(0.0f, 65535.0f);                             // stream 1
    c.noise[c.last & 15] = static_cast<uint32_t>(static_cast<int32_t>(r));
    if (static_cast<int32_t>(++c.last) > 15) c.last = 0;
}

// ---------------------------------------------------------------- the camera editor of (a tool of the makers; runs while a movie stands still)
enum EditDo : uint32_t { kEditBegin = 0, kEditBefore = 1, kEditAfter = 2, kEditField = 3 };
struct MovieEdit {
    float time = 0;
    uint32_t field = 0;
    float editClock = 0;
    float start = 0, blend = 0, zoom = 0, curve = 0, smoothSet = 0;           // of the key:
    float dt = 0;                                 // out of kEditBegin: real seconds since the last step
    int32_t moved = 0;                            // out of kEditBegin: one line up (-1) or down (1)
    int32_t current = 0;                          // out: the key before (-1) or after (1) is the current one now
    uint32_t place = 0; Vec3 placeAt{};           // out: kKeySetPlace with this place
    uint32_t setAnchor = 0, anchor = 0;           // out: kKeySetAnchor with this anchor
    uint32_t startMoved = 0;                      // out: mix the eye track at the old time, then the same key of the look track gets `start`
    uint32_t blendMoved = 0;                      // out: the same key of the look track gets `blend`
};
struct MovieEditIn {
    uint32_t act = 0;                             // EditDo
    float clock = 0;
    float editTime = 0;
    uint32_t up = 0, down = 0, rewind = 0;        // action 86
    uint32_t hasBefore = 0, hasAfter = 0;         // the neighbours of the key
    float beforeStart = 0, afterStart = 0, lastEnd = 0;      // their starts; the end of the track's last key
    float axis[5] = {}, lastAxis1 = 0;
    uint32_t valid = 0, anchored = 0, hasParent = 0, anchor = 0;              // of the key
    Vec3 keyAt{};
    Mat4 parent = Identity(), cameraPose = Identity();
};
inline void EditBefore(MovieEdit& c, const MovieEditIn& in) {
    if (c.field >= 2 || !in.hasBefore || !(c.time == c.start)) { c.time = c.start; return; }
    c.current = -1;
    c.time = in.beforeStart;
}
inline void EditAfter(MovieEdit& c, const MovieEditIn& in) {
    const float end = c.blend + c.start, next = in.hasAfter ? in.afterStart : 999999.0f;
    if (c.field < 2 && (end > next || (c.time >= end && next < 999998.0f))) {
        c.current = in.hasAfter;
        c.time = in.hasAfter ? next : c.start;
    } else c.time = end;
}
inline Vec3 ShiftBack(const Vec3& at, const Vec3& row, float by) { return at - row * by; }
inline void EditPlace(MovieEdit& c, const MovieEditIn& in) {       // the key moves along the camera's axes
    if (!in.valid) return;
    if (c.moved > 0) c.time = c.blend + c.start;
    Vec3 up = in.cameraPose.RowV(1), right = in.cameraPose.RowV(0), ahead = in.cameraPose.RowV(2);
    if (in.anchored && in.hasParent) {
        const Mat4 inv = AffineInverse(in.parent);
        up = TurnDir(up, inv); right = TurnDir(right, inv); ahead = TurnDir(ahead, inv);
    }
    c.placeAt = ShiftBack(in.keyAt, up, (in.axis[1] * c.dt) * 100.0f);
    c.placeAt = ShiftBack(c.placeAt, right, (c.dt * in.axis[0]) * 100.0f);
    c.placeAt = ShiftBack(c.placeAt, ahead, (c.dt * in.axis[3]) * 100.0f);
    c.place = 1;
}
inline void EditStart(MovieEdit& c, const MovieEditIn& in) {       // the start moves between the neighbours
    const float by = in.axis[1] * -0.1f;
    if ((in.hasBefore || !(c.start < 0.001f)) && !(by == 0.0f)) {
        const float low = (in.hasBefore ? in.beforeStart : 0.0f) + 0.0001f;
        const float high = (in.hasAfter ? in.afterStart : 999999.0f) - 0.0001f;
        if (by > 0.0f && high > c.start) c.start = std::min(high, c.start + by);
        if (by < 0.0f && c.start > low) c.start = std::max(low, c.start + by);
        c.startMoved = 1;
    }
    if (!(in.axis[1] == 0.0f)) c.time = c.start;
}
inline void EditField(MovieEdit& c, const MovieEditIn& in) {
    const float stick = in.axis[1];
    const auto less = [&](float v, float least) { const float r = v - stick * 0.1f; return least > r ? least : r; };
    switch (c.field) {
    case 1: { const float d = stick * c.dt; c.time = Clamp(c.time - (d + d), 0.0f, in.lastEnd); break; }
    case 2: EditPlace(c, in); break;
    case 3:                                                                   // the anchor: one on at each push of the stick
        c.setAnchor = 1;
        c.anchor = in.anchor;
        if (stick >= 0.5f && in.lastAxis1 < 0.5f) c.anchor = static_cast<int32_t>(in.anchor + 1) < 4 ? in.anchor + 1 : 0;
        else if (stick <= -0.5f && in.lastAxis1 > -0.5f) c.anchor = static_cast<int32_t>(in.anchor - 1) < 0 ? 3 : in.anchor - 1;
        break;
    case 4: EditStart(c, in); break;
    case 5: c.blend = less(c.blend, 0.0f); c.blendMoved = 1; if (!(stick == 0.0f)) c.time = c.start + c.blend; break;
    case 6: c.zoom = less(c.zoom, 0.2f); if (!(stick == 0.0f)) c.time = c.blend + c.start; break;
    case 7: c.curve = less(c.curve, 0.0f); break;
    case 8: c.smoothSet = less(c.smoothSet, 0.0f); break;
    default: break;
    }
}
template <class World> void MovieEditStep(MovieEdit& c, const MovieEditIn& in, World&, Published&) {
    c.current = 0; c.place = c.setAnchor = c.startMoved = c.blendMoved = 0;
    switch (in.act) {
    case kEditBegin:
        c.dt = in.clock - c.editClock;
        c.editClock = in.clock;
        c.moved = 0;
        if (in.up && static_cast<int32_t>(c.field) > 0) { --c.field; c.moved = -1; }
        if (in.down && static_cast<int32_t>(c.field) < 8) { ++c.field; c.moved = 1; }
        if (in.rewind) c.time = in.editTime;
        break;
    case kEditBefore: EditBefore(c, in); break;
    case kEditAfter: EditAfter(c, in); break;
    case kEditField: EditField(c, in); break;
    default: break;
    }
}

// ---------------------------------------------------------------- the order of it all. Game = the owner of the objects (the DLL: camera64_exe_movie.h):
//   Run(state, in)                           one step from the list above, by its state
//   Time()
//   Keys(track), LoadKey(track, i, key, in), KeepKey(track, i, key), LoadTrack / KeepTrack(track, blend), KeyId(track, i)
//   BeginModifier(track, i, offset), StepModifier(track, i, elapsed), PlaceModifier(track, i, elapsed, offset), DropModifier(modifier), ResetModifier
//   KeyEnded(track, i)                       the script's callback
//   LoadMovie(movie, in), KeepMovie(movie), KeepLook(), and for the editor LoadEdit(i, edit, in), KeepEdit(i, edit), CurrentKey(), SetCurrent(i),
//   Pressed(action), KeepTwin(i, start or not, value)
enum TrackId : uint32_t { kLookTrack = 0, kEyeTrack = 1 };

template <class Game> bool OpenOne(Game& g, uint32_t track, uint32_t i, MovieKey& k, MovieKeyIn& in, bool sampling, float offset) {
    g.LoadKey(track, i, k, in);
    in.act = kKeyOpen;
    in.sampling = sampling;
    in.offset = offset;
    g.Run(k, in);
    g.KeepKey(track, i, k);
    if (!k.go || !k.opened) return k.go != 0;
    if (k.modifier) g.BeginModifier(track, i, offset);
    if (k.takeOver) {
        const uint32_t modifier = k.modifier;
        in.act = kKeyTakeOver;
        g.Run(k, in);
        if (k.dropModifier) g.DropModifier(modifier);
        g.KeepKey(track, i, k);
    }
    return true;
}
template <class Game> void StepOne(Game& g, uint32_t track, uint32_t i, MovieKey& k) {
    MovieKeyIn in;
    if (!OpenOne(g, track, i, k, in, false, 0.0f)) return;
    if (k.modifier) { g.StepModifier(track, i, k.elapsed); g.LoadKey(track, i, k, in); }
    in.act = kKeyClose;
    g.Run(k, in);
    k.go = 1;
    g.KeepKey(track, i, k);
    if (k.call) g.KeyEnded(track, i);
}
template <class Game> void WeighOne(Game& g, uint32_t track, uint32_t i, MovieKey& k, float offset) {
    MovieKeyIn in;
    if (!OpenOne(g, track, i, k, in, true, offset)) return;
    if (k.modifier) { g.PlaceModifier(track, i, k.elapsed, offset); g.LoadKey(track, i, k, in); in.offset = offset; }
    in.act = kKeyPlace;
    g.Run(k, in);
    g.KeepKey(track, i, k);
}
template <class Game> void EvaluateTrack(Game& g, uint32_t track) {
    MovieBlend b;
    MovieBlendIn in;
    g.LoadTrack(track, b);
    in.time = g.Time();
    const auto run = [&](uint32_t act) { in.act = act; g.Run(b, in); };
    const uint32_t n = g.Keys(track);
    run(kBlendStart);
    for (uint32_t i = 0; i < n && !b.stop; ++i) {
        MovieKeyIn unused;
        ++b.seen;
        g.LoadKey(track, i, in.key, unused);
        if (in.key.phase == kKeyGone) continue;
        StepOne(g, track, i, in.key);
        in.keyId = g.KeyId(track, i);
        in.last = i + 1 == n;
        run(kBlendScan);
    }
    run(kBlendSettle);
    for (uint32_t i = 0; i < n; ++i) {
        MovieKeyIn unused;
        g.LoadKey(track, i, in.key, unused);
        if (CutsIn(in.key) && in.key.phase == kKeyWaits) break;
        if (in.key.phase == kKeyGone) continue;
        for (in.sample = 0; in.sample < b.samples; ++in.sample) { WeighOne(g, track, i, in.key, b.offset[in.sample]); run(kBlendKey); }
    }
    run(kBlendEnd);
    g.KeepTrack(track, b);
}
template <class Game> void RewindTrack(Game& g, uint32_t track) {                                           // keys after now wait again
    for (uint32_t i = 0; i < g.Keys(track); ++i) {
        MovieKey k; MovieKeyIn unused;
        g.LoadKey(track, i, k, unused);
        if (k.phase == kKeyWaits || !(k.start > g.Time())) continue;
        k.phase = kKeyWaits;
        g.KeepKey(track, i, k);
        if (k.modifier) g.ResetModifier(k.modifier);
    }
}
template <class Game> void EditMovie(Game& g, float lastAxis1) {
    MovieEdit e;
    MovieEditIn in;
    const uint32_t edited = g.CurrentKey();
    const auto run = [&](uint32_t act, uint32_t key) {
        const float dt = e.dt; const int32_t moved = e.moved;
        g.LoadEdit(key, e, in);
        e.dt = dt; e.moved = moved;
        in.act = act;
        in.lastAxis1 = lastAxis1;
        g.Run(e, in);
        if (e.startMoved) { g.KeepStart(key, e.start); EvaluateTrack(g, kEyeTrack); g.KeepTwin(key, true, e.start); }
        g.KeepEdit(key, e);
        if (e.blendMoved) g.KeepTwin(key, false, e.blend);
        if (e.current) g.SetCurrent(key + static_cast<uint32_t>(e.current));
    };
    run(kEditBegin, edited);
    if (g.Pressed(0x82)) run(kEditBefore, e.field < 2 ? g.CurrentKey() : edited);
    if (g.Pressed(0x83)) run(kEditAfter, e.field < 2 ? g.CurrentKey() : edited);
    run(kEditField, edited);
    if (e.place || e.setAnchor) {
        MovieKey k; MovieKeyIn kin;
        g.LoadKey(kEyeTrack, edited, k, kin);
        kin.act = e.place ? kKeySetPlace : kKeySetAnchor;
        kin.place = e.placeAt;
        kin.anchor = e.anchor;
        g.Run(k, kin);
        g.KeepKey(kEyeTrack, edited, k);
    }
    EvaluateTrack(g, kEyeTrack);
    RewindTrack(g, kLookTrack);
    RewindTrack(g, kEyeTrack);
}
template <class Game> void StepMovie(Game& g, Movie& c) {
    MovieIn in;
    g.LoadMovie(c, in);
    in.act = kMovieBegin;
    g.Run(c, in);
    g.KeepMovie(c);
    if (!c.run) return;
    if (c.editing) EditMovie(g, c.lastAxis1);
    EvaluateTrack(g, kLookTrack);
    g.KeepLook();                                 // keys of the eye may turn to the point looked at
    EvaluateTrack(g, kEyeTrack);
    g.LoadMovie(c, in);
    in.act = kMovieEnd;
    g.Run(c, in);
    g.KeepMovie(c);
}

template <class Game> void StepMovie(Game& g) {
    Movie movie;
    StepMovie(g, movie);
}
}  // namespace cam64
