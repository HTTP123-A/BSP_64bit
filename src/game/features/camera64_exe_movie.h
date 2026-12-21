// camera64_exe_movie.h - the exe's side of modules\camera64\cam_movie.h. x86 only.
// MovieGame owns nothing: it reads and writes the game's keys, tracks, modifiers and the cameras they borrow, in the order of cam64::StepMovie.
// Runner = who does a step: void operator()(mode, State&, const In&, Published&).
#pragma once
#include "camera64_exe.h"
#ifdef X64_PORT
#include "own/camera_input/lens.h"
#include "own/camera_input/view_bridge.h"
#endif
#include "../../modules/camera64/cam_movie.h"

namespace camx {
using cam64::Movie;
using cam64::MovieKey;
using cam64::MovieBlend;
using cam64::MovieEdit;
using cam64::StickOrbit;
#define X(name, number, State, In, Step) inline u32 ModeOf(const cam64::State*) { return number; }
CAM64_MODES_MOVIE(X)
#undef X

constexpr Field kMovieKey[] = {
    CAM64_F(MovieKey, track, 0x04), CAM64_B(MovieKey, anchored, 0x24), CAM64_B(MovieKey, isWorld, 0x25), CAM64_B(MovieKey, centred, 0x26),
    CAM64_B(MovieKey, valid, 0x27), CAM64_B(MovieKey, keepEye, 0x28), CAM64_F(MovieKey, anchor, 0x2C), CAM64_B(MovieKey, once, 0x30),
    CAM64_F(MovieKey, setAt, 0x34), CAM64_F(MovieKey, at, 0x40), CAM64_F(MovieKey, worldAt, 0x4C), CAM64_F(MovieKey, setUp, 0x58),
    CAM64_F(MovieKey, up, 0x64), CAM64_F(MovieKey, worldUp, 0x70), CAM64_F(MovieKey, pose, 0x7C), CAM64_B(MovieKey, poseOn, 0xBC),
    CAM64_F(MovieKey, fov, 0xC0), CAM64_F(MovieKey, zoom, 0xC4), CAM64_F(MovieKey, zoomNow, 0xC8), CAM64_F(MovieKey, smoothSet, 0xCC),
    CAM64_F(MovieKey, smooth, 0xD0), CAM64_F(MovieKey, curve, 0xD4), CAM64_B(MovieKey, takeOver, 0xD8), CAM64_B(MovieKey, aboveGround, 0xD9),
    CAM64_B(MovieKey, avoid, 0xDC), CAM64_F(MovieKey, modifier, 0xE4), CAM64_B(MovieKey, faceLook, 0xE8), CAM64_F(MovieKey, start, 0xF0),
    CAM64_F(MovieKey, blend, 0xF4), CAM64_F(MovieKey, phase, 0xF8), CAM64_F(MovieKey, callback, 0xFC),
};
constexpr Field kMovieTrack[] = {
    CAM64_F(MovieBlend, at, 0x04), CAM64_F(MovieBlend, up, 0x10), CAM64_F(MovieBlend, pose, 0x1C), CAM64_B(MovieBlend, poseOn, 0x5C),
    CAM64_F(MovieBlend, zoom, 0x60), CAM64_B(MovieBlend, avoid, 0x64), CAM64_F(MovieBlend, smooth, 0x78), CAM64_F(MovieBlend, current, 0x7C),
    CAM64_F(MovieBlend, number, 0x80),
};
constexpr Field kMovie[] = {
    CAM64_F(Movie, time, 0x3B0), CAM64_B(Movie, editing, 0x568), CAM64_F(Movie, editTime, 0x3B4), CAM64_F(Movie, field, 0x3BC),
    CAM64_F(Movie, editClock, 0x56C), CAM64_F(Movie, axis, 0x39C),
    CAM64_B(Movie, button[0].down, 0x394), CAM64_B(Movie, button[0].changed, 0x395), CAM64_B(Movie, button[1].down, 0x396), CAM64_B(Movie, button[1].changed, 0x397),
    CAM64_B(Movie, button[2].down, 0x398), CAM64_B(Movie, button[2].changed, 0x399), CAM64_B(Movie, button[3].down, 0x39A), CAM64_B(Movie, button[3].changed, 0x39B),
    CAM64_F(Movie, zero3B8, 0x3B8), CAM64_F(Movie, pose, 0x528), CAM64_F(Movie, climb, 0x51C), CAM64_F(Movie, climbWant, 0x520), CAM64_F(Movie, climbed, 0x524),
};
constexpr Field kFollow[] = {                     // the other camera
    CAM64_F(cam64::BorrowedView, yaw, 0x384), CAM64_F(cam64::BorrowedView, pitch, 0x388), CAM64_F(cam64::BorrowedView, yawB, 0x38C), CAM64_F(cam64::BorrowedView, pitchB, 0x398),
    CAM64_F(cam64::BorrowedView, turnTime, 0x394), CAM64_F(cam64::BorrowedView, turnTimeB, 0x3A8), CAM64_F(cam64::BorrowedView, pitchE, 0x3A0),
    CAM64_F(cam64::BorrowedView, yawC, 0x3E4), CAM64_F(cam64::BorrowedView, pitchC, 0x3E8), CAM64_F(cam64::BorrowedView, yawD, 0x3C4), CAM64_F(cam64::BorrowedView, pitchD, 0x3C8),
};
constexpr Field kStick[] = {                      // the modifier
    CAM64_F(StickOrbit, yaw, 0x08), CAM64_F(StickOrbit, yawSpeed, 0x0C), CAM64_F(StickOrbit, pitch, 0x10), CAM64_F(StickOrbit, pitchSpeed, 0x14),
    CAM64_F(StickOrbit, radius, 0x18), CAM64_F(StickOrbit, radiusSpeed, 0x1C), CAM64_F(StickOrbit, last, 0x20), CAM64_F(StickOrbit, view, 0x24), CAM64_F(StickOrbit, views, 0x28),
};
constexpr Field kStickKey[] = {
    CAM64_F(StickOrbit, anchor, 0x2C), CAM64_F(StickOrbit, setAt, 0x34), CAM64_F(StickOrbit, at, 0x40), CAM64_F(StickOrbit, setUp, 0x58),
};
constexpr Field kEditKey[] = {
    CAM64_F(MovieEdit, start, 0xF0), CAM64_F(MovieEdit, blend, 0xF4), CAM64_F(MovieEdit, zoom, 0xC4), CAM64_F(MovieEdit, curve, 0xD4), CAM64_F(MovieEdit, smoothSet, 0xCC),
};
constexpr Field kEditCam[] = { CAM64_F(MovieEdit, time, 0x3B0), CAM64_F(MovieEdit, field, 0x3BC), CAM64_F(MovieEdit, editClock, 0x56C) };

inline cam64::Vec3 PosOf(u32 obj) { return WorldOf(obj).Pos(); }

// the world of a movie: random numbers come from stream 1
class MovieWorld : public GameWorld {
public:
    MovieWorld() : GameWorld(0) {}
    float Random(float lo, float hi) { return GameWorld::Random(1, lo, hi); }
};

// ---- the modifiers
inline void ReadCurve(cam64::CurveKey* out, u32& n, u32 keys, u32 targets, float now) {                // keys: begin, end of (time, value)
    const u32 from = M<u32>(keys), all = from ? (M<u32>(keys + 4) - from) / 8 : 0;
    u32 first = 0;
    if (all > cam64::kMaxCurve) {                 // only the last key before now and the first after it count
        while (first < all && now >= M<float>(from + 8 * first)) ++first;
        first = first ? first - 1 : 0;
    }
    n = all - first < cam64::kMaxCurve ? all - first : cam64::kMaxCurve;
    const u32 at = M<u32>(targets + 4), count = at ? (M<u32>(targets + 8) - at) / 0x18 : 0;
    for (u32 i = 0; i < n; ++i) {
        cam64::CurveKey& k = out[i];
        k.time = M<float>(from + 8 * (first + i));
        k.value = M<float>(from + 8 * (first + i) + 4);
        if (!(k.value >= 10000.0f)) continue;
        const double number = static_cast<double>(k.value) - 9999.900390625;                             // BF7420
        const u32 t = static_cast<u32>(static_cast<int>(number));
        const u32 target = t < count ? M<u32>(at + 0x18 * t + 0x14) : 0;
        if (target) { k.hasTarget = 1; k.target = PosOf(target); }
    }
}
template <class Runner> void PlaceFollow(Runner& run, u32 mod, float elapsed, float offset) {          // 795EE0
    cam64::BorrowedView c, before;
    static cam64::FollowIn in;
    in = {};
    cam64::Published none;
    const u32 key = M<u32>(mod + 4), other = M<u32>(mod + 8), parent = M<u32>(key + 0x1C), target = M<u32>(mod + 0x4C);
    c.last = M<float>(mod + 0xC); c.smooth = M<float>(key + 0xCC);
    if (other) {
        Load(&c, other, kFollow);
#ifdef X64_PORT
        const auto& pose = camera_input::mode(x32::gp(other));
        c.pitchE = pose.slide;
        c.turnTimeB = pose.offset;
#endif
    }
    in.elapsed = elapsed; in.offset = offset;
    in.hasCamera = other != 0;
    in.isPlane = IsKind(parent, 0xF); in.isGunner = IsKind(parent, 0x18); in.isShip = IsKind(parent, 6);
    in.look = M<u8>(mod + 0x78);
    in.busy = other ? M<u32>(other + 0x3E8) : 0;
    if (target) { in.hasTarget = 1; in.target = PosOf(target); }
    if (parent) in.parent = WorldOf(parent);
    in.pitchLinear = M<float>(mod + 0x10); in.yawLinear = M<float>(mod + 0x14);
    const float now = static_cast<float>(static_cast<double>(elapsed) + offset);
    ReadCurve(in.pitch, in.pitchCount, mod + 0x1C, mod + 0x58, now);
    ReadCurve(in.yaw, in.yawCount, mod + 0x2C, mod + 0x68, now);
    before = c;
    run(ModeOf(&c), c, in, none);
    M<float>(mod + 0xC) = c.last; M<float>(key + 0xCC) = c.smooth;
    if (!c.run) return;
#ifdef X64_PORT
    auto& pose = camera_input::mode(x32::gp(other));
    pose.slide = c.pitchE;
    pose.offset = c.turnTimeB;
    camera_input::publish(x32::gp(other));
#endif
    Store(&c, &before, other, kFollow);
    if (c.gunShake) This<void>(int(::game::exe::fn::weapons::BSP_Plane_SyncCockpitCameraGunShake), parent, other);
    VCall<void>(other, 0xDC, c.dt);
    cam64::FollowPose p;
    cam64::FollowPoseIn pin;
    pin.now = c.now;
    VCall<void>(other, 0x114, A(&pin.view));
    run(ModeOf(&p), p, pin, none);
    memcpy(&M<u8>(key + 0x7C), &p.pose, 64);
    M<u8>(key + 0xBC) = static_cast<u8>(p.poseOn);
    M<cam64::Vec3>(key + 0x40) = p.at; M<cam64::Vec3>(key + 0x64) = p.up;
    if (const u32 far_ = M<u32>(key + 0x20)) {
        M<u8>(far_ + 0x25) = 1;
        M<cam64::Vec3>(far_ + 0x34) = M<cam64::Vec3>(far_ + 0x40) = p.farAt;
        M<cam64::Vec3>(far_ + 0x58) = M<cam64::Vec3>(far_ + 0x64) = p.farUp;
    }
    M<float>(mod + 0xC) = p.last;
}
// sticks: 0x1C bytes as at camera +394
template <class Runner> void StepStick(Runner& run, u32 mod, float now, u32 sticks) {                  // 7A0340
    StickOrbit c, before;
    static cam64::StickOrbitIn in;
    in = {};
    cam64::Published none;
    const u32 key = M<u32>(mod + 4);
    Load(&c, mod, kStick);
    if (key) Load(&c, key, kStickKey);
    in.hasKey = key != 0;
    in.now = now;
    in.yaw = M<float>(sticks + 8); in.pitch = M<float>(sticks + 0xC); in.zoom = M<float>(sticks + 0x18);
    in.next = M<u8>(sticks + 4); in.nextChanged = M<u8>(sticks + 5); in.prev = M<u8>(sticks + 6); in.prevChanged = M<u8>(sticks + 7);
    if (key && (c.views > 0 || c.view != -1)) if (const u32 parent = M<u32>(key + 0x1C)) if (const u32 views = M<u32>(M<u32>(parent + 0x538) + 0xBC)) {
        const u32 n = M<u32>(views + 4), v = M<u32>(views);
        for (u32 i = 0; i < n && i < cam64::kMaxViews; ++i) in.view[i] = {M<cam64::Vec3>(v + 0x5C * i + 0x38), M<cam64::Vec3>(v + 0x5C * i + 0x18)};
    }
    before = c;
    run(ModeOf(&c), c, in, none);
    Store(&c, &before, mod, kStick);
    if (key) Store(&c, &before, key, kStickKey);
}

// ---- a camera path (7AFE80, 7AFAC0, 7B04C0). path +8, +C: begin, end of pointers to nodes
inline void ReadPath(cam64::PathIn& in, u32 path, u32 kind, float time, bool wantAlong, bool clampEnds) {
    const u32 nodes = M<u32>(path + 8), n = (M<u32>(path + 0xC) - nodes) / 4;
    const auto node = [&](u32 i) { return M<cam64::PathNode>(M<u32>(nodes + 4 * i)); };
    in.kind = kind; in.time = time; in.wantAlong = wantAlong; in.clampEnds = clampEnds;
    in.closed = M<u8>(path + 0x24);
    in.count = n;
    if (kind == cam64::kPathWorld) in.world = WorldOf(M<u32>(path + 0x14));
    in.first = 0;
    if (n > cam64::kPathWindow) {                 // a long path: start a few nodes before the moment
        u32 lo = 0, hi = n;
        while (lo < hi) { const u32 m = (lo + hi) / 2; if (M<float>(M<u32>(nodes + 4 * m) + 0x18) < time) lo = m + 1; else hi = m; }
        in.first = lo > 4 ? lo - 4 : 0;
        if (in.first + 8 > n) in.first = n - 8;
    }
    for (u32 i = 0; i < 2 && i < n; ++i) in.head[i] = node(i);
    for (u32 i = 0; i < 2; ++i) if (n + i >= 2) in.tail[i] = node(n + i - 2);
    for (u32 i = 0; i < cam64::kPathWindow && in.first + i < n; ++i) in.window[i] = node(in.first + i);
}
template <class Runner> void SamplePath(Runner& run, u32 path, u32 kind, float time, u32 at, u32 along, bool clampEnds) {
    static cam64::PathIn in;
    in = {};
    cam64::PathPoint p;
    cam64::Published none;
    ReadPath(in, path, kind, time, along != 0, clampEnds);
    run(ModeOf(&p), p, in, none);
    M<cam64::Vec3>(at) = p.at;
    if (along) M<cam64::Vec3>(along) = p.along;
}

// ---- 790390
template <class Runner> void StepFixedDriver(Runner& run, u32 cam) {
    const u32 game = M<u32>(int(::game::exe::var::theGame)), element = cam + 0x170;
    cam64::FixedDriver c;
    cam64::Published none;
    c.owed = M<float>(cam + 0x53C);
    const cam64::FixedDriverIn in = {M<u8>(game + 0x634), M<float>(game + 0x21EC)};
    run(ModeOf(&c), c, in, none);
    for (u32 i = 0; i < c.steps; ++i) { VCall<void>(element, 4, cam64::kFixedStep); VCall<void>(element, 0xC); VCall<void>(element, 8, cam64::kFixedStep); }
    M<float>(cam + 0x53C) = c.owed;
    if (c.show) VCall<void>(element, 4, c.owed);
}

// ---- 79A3B0
template <class Runner> class MovieGame {
public:
    MovieGame(u32 cam, float dt, Runner& run) : cam_(cam), dt_(dt), run_(run) {}
    template <class State, class In> void Run(State& s, const In& in) { run_(ModeOf(&s), s, in, out_); }
    float Time() const { return M<float>(cam_ + 0x3B0); }
    static u32 Offset(u32 track) { return track == cam64::kLookTrack ? 0x414 : 0x498; }
    u32 Keys(u32 track) const { u32 n = 0; const u32 end = M<u32>(cam_ + Offset(track) + 0x6C); for (u32 p = M<u32>(end); p != end; p = M<u32>(p)) ++n; return n; }
    u32 KeyId(u32 track, u32 i) const { u32 p = M<u32>(M<u32>(cam_ + Offset(track) + 0x6C)); while (i--) p = M<u32>(p); return M<u32>(p + 8); }

    void LoadKey(u32 track, u32 i, MovieKey& k, cam64::MovieKeyIn& in) const {
        const u32 key = KeyId(track, i);
        Load(&k, key, kMovieKey);
        in.track = cam_ + Offset(track);
        in.stopped = M<u8>(cam_ + 0x390);
        in.time = Time();
        in.cameraFov = M<float>(cam_ + 0x410);
        in.cameraPose = M<cam64::Mat4>(cam_ + 0x528);
        in.look = M<cam64::Vec3>(cam_ + 0x384);
        const u32 parent = M<u32>(key + 0x1C);
        in.hasParent = parent != 0;
        if (!parent) return;
        in.parent = WorldOf(parent);
        in.isSquad = IsKind(parent, 8); in.isShip = IsKind(parent, 6); in.isPlane = IsKind(parent, 0xF);
        if (in.isShip) in.shipHeight = M<float>(M<u32>(parent + 0x538) + 0xA8);
        if (in.isPlane) in.planeCentre = M<cam64::Vec3>(parent + 0x810);
        u32 bone = 0;
        if (IsKind(parent, 0x20)) { bone = M<u32>(parent + 0x3CC); if (!bone) bone = M<u32>(parent + 0x3C8); }
        in.hasBone = bone != 0;
        if (!bone) return;
        if (!(M<u8>(bone + 0x5C) & 2)) This<void>(int(::game::exe::fn::node::refreshWorld), bone);            // the bone's own lazy pose
        in.bone = M<cam64::Mat4>(bone + 0xF0);
    }
    void KeepKey(u32 track, u32 i, const MovieKey& k) const { MovieKey was; const u32 key = KeyId(track, i); Load(&was, key, kMovieKey); Store(&k, &was, key, kMovieKey); }
    void LoadTrack(u32 track, MovieBlend& b) const { Load(&b, cam_ + Offset(track), kMovieTrack); }
    void KeepTrack(u32 track, const MovieBlend& b) const { MovieBlend was; const u32 t = cam_ + Offset(track); Load(&was, t, kMovieTrack); Store(&b, &was, t, kMovieTrack); }

    void BeginModifier(u32 track, u32 i, float offset) const { VCall<void>(Modifier(track, i), 0x18, cam_, offset); }
    void StepModifier(u32 track, u32 i, float elapsed) {
        const u32 m = Modifier(track, i);
        if (M<u32>(M<u32>(m) + 8) == ::game::exe::fn::camera_and_input::OrbitInputModifier_Step) StepStick(run_, m, elapsed, cam_ + 0x394);
        else VCall<void>(m, 8, elapsed, cam_ + 0x394);
    }
    void PlaceModifier(u32 track, u32 i, float elapsed, float offset) {
        const u32 m = Modifier(track, i);
        if (M<u32>(M<u32>(m) + 0xC) == ::game::exe::fn::camera_and_input::GameCameraModifier_Evaluate) PlaceFollow(run_, m, elapsed, offset);
        else VCall<void>(m, 0xC, elapsed, cam_ + 0x394, offset);
    }
    void DropModifier(u32 m) const { VCall<void>(m, 0, 1u); }
    void ResetModifier(u32 m) const { VCall<void>(m, 0x2C); }
    void KeyEnded(u32 track, u32 i) { This<void>(int(::game::exe::fn::menu::callLua), M<u32>(M<u32>(int(::game::exe::var::theGame)) + 0x1A08), 0u, KeyId(track, i) + 0xFC, 0u, 0u, 0xFFFFFFFFu); }

    void LoadMovie(Movie& c, cam64::MovieIn& in) {
        Load(static_cast<Mover*>(&c), cam_, kMover); Load(&c, cam_, kMovie);
#ifdef X64_PORT
        const auto& pose = camera_input::mode(x32::gp(cam_));
        c.shake = pose.shake;
        c.shakeBase = pose.minimum;
        c.axis[1] = pose.slide;
        c.axis[2] = pose.distance;
        c.axis[3] = pose.offset;
#endif
        was_ = c;
        ReadMoment(in, cam_, dt_);
        const u32 game = M<u32>(int(::game::exe::var::theGame)), inputs = M<u32>(reinterpret_cast<u32(__cdecl*)()>(0x4BEC00)() + 4);
        in.running = M<u8>(cam_ + 0x391);
        in.hasKeys = M<u32>(cam_ + 0x508) && M<u32>(cam_ + 0x484);
        in.hasCurrent = M<u32>(cam_ + 0x514) != 0;
        for (u32 i = 0; i < 5; ++i) in.axis[i] = M<float>(inputs + 0x30 * (0x7C + i) + 0x24);
        for (u32 i = 0; i < 4; ++i) in.down[i] = Pressed(0x82 + i);
        in.clock = M<float>(game + 0x64C);
        in.baseFov = M<float>(cam_ + 0x410);
        in.hasLand = M<u32>(game + 0x19CC) != 0;
        in.look = M<cam64::Vec3>(cam_ + 0x418);
        in.eye = M<cam64::Vec3>(cam_ + 0x49C);
        in.up = M<cam64::Vec3>(cam_ + 0x4A8);
        in.trackPose = M<cam64::Mat4>(cam_ + 0x4B4);
        in.trackPoseOn = M<u8>(cam_ + 0x4F4);
        in.zoom = M<float>(cam_ + 0x4F8);
        in.avoid = M<u8>(cam_ + 0x4FC);
        ++part_;                                  // 1: before kMovieBegin, 2: before kMovieEnd
    }
    void KeepMovie(const Movie& c) {
#ifdef X64_PORT
        auto& pose = camera_input::mode(x32::gp(cam_));
        pose.shake = c.shake;
        pose.slide = c.axis[1];
        pose.distance = c.axis[2];
        pose.offset = c.axis[3];
        camera_input::publish(x32::gp(cam_));
#endif
        Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&was_), cam_, kMover); Store(&c, &was_, cam_, kMovie);
        if (part_ < 2) return;
        const u32 node = M<u32>(cam_ + 0x1BC);
#ifdef X64_PORT
        optics::camera(x32::gp(node)).angle = c.fov;
#endif
        M<float>(node + 0x1C4) = c.fov;                                       // B6FBB0
        M<u32>(node + 0x2F0) &= 0xFFFFFF41;
        Deliver(out_, cam_);
    }
    void KeepLook() const { M<cam64::Vec3>(cam_ + 0x384) = M<cam64::Vec3>(cam_ + 0x418); }

    bool Pressed(u32 action) const { return This<u8>(int(::game::exe::fn::input::actionPressed), M<u32>(int(::game::exe::var::theGame)), action) != 0; }
    u32 CurrentKey() const { const u32 k = M<u32>(cam_ + 0x514); u32 i = 0; while (KeyId(cam64::kEyeTrack, i) != k) ++i; return i; }
    void SetCurrent(u32 i) const { M<u32>(cam_ + 0x514) = KeyId(cam64::kEyeTrack, i); }
    void LoadEdit(u32 i, MovieEdit& e, cam64::MovieEditIn& in) {
        const u32 key = KeyId(cam64::kEyeTrack, i), n = Keys(cam64::kEyeTrack), parent = M<u32>(key + 0x1C);
        Load(&e, key, kEditKey); Load(&e, cam_, kEditCam);
        wasEdit_ = e;
        in.clock = M<float>(M<u32>(int(::game::exe::var::theGame)) + 0x64C);
        in.editTime = M<float>(cam_ + 0x3B4);
        in.up = M<u8>(cam_ + 0x398); in.down = M<u8>(cam_ + 0x39A); in.rewind = Pressed(0x86);
        in.hasBefore = i > 0; in.hasAfter = i + 1 < n;
        in.beforeStart = i > 0 ? M<float>(KeyId(cam64::kEyeTrack, i - 1) + 0xF0) : 0.0f;
        in.afterStart = i + 1 < n ? M<float>(KeyId(cam64::kEyeTrack, i + 1) + 0xF0) : 0.0f;
        const u32 last = KeyId(cam64::kEyeTrack, n - 1);
        in.lastEnd = static_cast<float>(static_cast<double>(M<float>(last + 0xF4)) + M<float>(last + 0xF0));
        for (u32 k = 0; k < 5; ++k) in.axis[k] = M<float>(cam_ + 0x39C + 4 * k);
        in.valid = M<u8>(key + 0x27); in.anchored = M<u8>(key + 0x24); in.hasParent = parent != 0; in.anchor = M<u32>(key + 0x2C);
        in.keyAt = M<cam64::Vec3>(key + 0x40);
        if (parent) in.parent = WorldOf(parent);
        in.cameraPose = M<cam64::Mat4>(cam_ + 0x528);
    }
    void KeepStart(u32 i, float start) const { M<float>(KeyId(cam64::kEyeTrack, i) + 0xF0) = start; }
    void KeepEdit(u32 i, const MovieEdit& e) const { Store(&e, &wasEdit_, KeyId(cam64::kEyeTrack, i), kEditKey); Store(&e, &wasEdit_, cam_, kEditCam); }
    void KeepTwin(u32 i, bool start, float v) const {                         // the key of the look track with the same number (797C60)
        const int16_t id = M<int16_t>(KeyId(cam64::kEyeTrack, i) + 0xDA);
        if (id < 0) return;
        for (u32 k = 0, n = Keys(cam64::kLookTrack); k < n; ++k) {
            const u32 twin = KeyId(cam64::kLookTrack, k);
            if (M<int16_t>(twin + 0xDA) == id) { M<float>(twin + (start ? 0xF0 : 0xF4)) = v; return; }
        }
    }
private:
    u32 Modifier(u32 track, u32 i) const { return M<u32>(KeyId(track, i) + 0xE4); }
    u32 cam_;
    float dt_;
    Runner& run_;
    Movie was_;
    MovieEdit wasEdit_;
    cam64::Published out_;
    u32 part_ = 0;
};
// 79A3B0 without its debug text
template <class Runner> void StepMovieCamera(Runner& run, u32 cam, float dt) {
    MovieGame<Runner> g(cam, dt, run);
#ifdef X64_PORT
    cam64::StepMovie(g, camera_input::mode(x32::gp(cam)).state<Movie>());
#else
    cam64::StepMovie(g);
#endif
}

// ---- 798C80: element = camera +170
template <class Runner> void StepMovieFirst(Runner& run, u32 element, float dt) {
    static constexpr Field kFirst[] = {
        CAM64_B(cam64::MovieFirst, seeded, 0x221), CAM64_F(cam64::MovieFirst, steps, 0x298), CAM64_F(cam64::MovieFirst, time, 0x29C),
        CAM64_F(cam64::MovieFirst, last, 0x294), CAM64_F(cam64::MovieFirst, noise, 0x254),
    };
    cam64::MovieFirst c, before;
    cam64::Published none;
    Load(&c, element, kFirst);
    before = c;
    run(ModeOf(&c), c, cam64::MovieFirstIn{dt}, none);
    Store(&c, &before, element, kFirst);
    if (c.seed) {
        const auto seed = reinterpret_cast<void(__fastcall*)(u32, u32)>(0xBD2FD0);
        seed(1, 0x3039); seed(0, 0xD431);
    }
    for (const u32 track : {0x2A4u, 0x328u}) {                                // the running keys tick their modifiers and events (78E630)
        const u32 end = M<u32>(element + track + 0x6C);
        for (u32 p = M<u32>(end); p != end; p = M<u32>(p)) { const u32 key = M<u32>(p + 8), phase = M<u32>(key + 0xF8); if (phase != cam64::kKeyWaits && phase != cam64::kKeyGone) This<void>(int(::game::exe::fn::app::BSP_MovieKeyframe_Tick), key, dt); }
    }
}

}  // namespace camx
