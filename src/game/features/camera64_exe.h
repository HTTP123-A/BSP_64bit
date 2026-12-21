// camera64_exe.h - the exe's side of modules\camera64: where the members live in the game's camera objects.
// x86 only, no dependency on the DLL (also used by the offline test). Gather = read, Apply = write back what a step may change.
#pragma once
#include <stddef.h>
#include "../../modules/camera64/cam_mover.h"

namespace camx {
using u8 = uint8_t;
using u32 = uint32_t;
template <class T> __forceinline T& M(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
template <class R, class... A> __forceinline R This(u32 va, u32 self, A... a) { return reinterpret_cast<R(__fastcall*)(u32, u32, A...)>(static_cast<uintptr_t>(va))(self, 0, a...); }
template <class R, class... A> __forceinline R VCall(u32 obj, u32 slot, A... a) { return This<R>(M<u32>(M<u32>(obj) + slot), obj, a...); }
inline u32 A(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }

// one member: exe offset, offset in our struct, bytes (1 = the exe keeps a byte, we a uint32_t)
struct Field { uint16_t exe, own, bytes; };
#define CAM64_F(S, member, exe) {exe, static_cast<uint16_t>(offsetof(S, member)), sizeof(S::member)}
#define CAM64_B(S, member, exe) {exe, static_cast<uint16_t>(offsetof(S, member)), 1}

inline void Load(void* own, u32 obj, const Field* f, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        u8* d = static_cast<u8*>(own) + f[i].own;
        if (f[i].bytes == 1) { const u32 v = M<u8>(obj + f[i].exe); memcpy(d, &v, 4); }
        else memcpy(d, &M<u8>(obj + f[i].exe), f[i].bytes);
    }
}
// writes only what differs from `before`: the exe's other threads and the members we only read stay untouched
inline void Store(const void* own, const void* before, u32 obj, const Field* f, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        const u8* s = static_cast<const u8*>(own) + f[i].own; const u8* b = static_cast<const u8*>(before) + f[i].own;
        const size_t k = f[i].bytes == 1 ? 4 : f[i].bytes;
        if (!memcmp(s, b, k)) continue;
        if (f[i].bytes == 1) M<u8>(obj + f[i].exe) = s[0];
        else memcpy(&M<u8>(obj + f[i].exe), s, k);
    }
}
template <size_t N> void Load(void* own, u32 obj, const Field (&f)[N]) { Load(own, obj, f, N); }
template <size_t N> void Store(const void* own, const void* before, u32 obj, const Field (&f)[N]) { Store(own, before, obj, f, N); }

using cam64::Mover;
using cam64::Orbit;
constexpr Field kMover[] = {
    CAM64_F(Mover, local, 0x74), CAM64_F(Mover, world, 0xCC), CAM64_B(Mover, worldOk, 0xC8), CAM64_B(Mover, inverseOk, 0x10C),
    CAM64_F(Mover, lastPos, 0x1A4), CAM64_F(Mover, velocity, 0x1B0), CAM64_F(Mover, node, 0x1BC), CAM64_F(Mover, shake, 0x1C0),
    CAM64_F(Mover, shakeBase, 0x1C8), CAM64_F(Mover, shakeDecay, 0x1CC), CAM64_F(Mover, shakeSpeed, 0x1DC), CAM64_F(Mover, shakePhase, 0x1E8),
    CAM64_B(Mover, shakeNew, 0x1F4), CAM64_B(Mover, skipOnce, 0x33C), CAM64_B(Mover, active, 0x380),
};
constexpr Field kOrbit[] = {
    CAM64_F(Orbit, aim, 0x2B8), CAM64_F(Orbit, yaw, 0x384), CAM64_F(Orbit, pitch, 0x388), CAM64_F(Orbit, distance, 0x38C),
    CAM64_F(Orbit, height, 0x39C), CAM64_B(Orbit, zoomOn, 0x3A0), CAM64_F(Orbit, zoomWant, 0x3A4), CAM64_F(Orbit, zoomNow, 0x3A8),
    CAM64_F(Orbit, target, 0x3AC), CAM64_F(Orbit, focusId, 0x3C4), CAM64_F(Orbit, focusPoint, 0x3C8), CAM64_F(Orbit, focusTime, 0x3D4),
    CAM64_B(Orbit, focusIsObject, 0x3D8), CAM64_F(Orbit, turnSpeed, 0x3DC), CAM64_F(Orbit, yawAdd, 0x3E0), CAM64_F(Orbit, pitchAdd, 0x3E4),
    CAM64_F(Orbit, countdown, 0x3E8),
};

// 414DB0 without writing the object's cache: gathering leaves no trace in the game
inline cam64::Mat4 WorldOf(u32 obj) {
    cam64::Mat4 m;
    if (M<u8>(obj + 0xC8)) { memcpy(&m, &M<u8>(obj + 0xCC), 64); return m; }
    memcpy(&m, &M<u8>(obj + 0x74), 64);
    const u32 parent = M<u32>(obj + 0x3C);
    if (!parent) return m;
    const cam64::Mat4 p = WorldOf(parent);
    return cam64::Mul(m, p);
}
inline void ReadObject(cam64::Object& o, u32 obj) {
    if (obj && !M<u8>(obj + 0xC8)) This<void>(int(::game::exe::fn::entity::refreshWorld), obj);   // as the exe: the pose stays known for the next one who asks
    o.id = obj; o.world = obj ? WorldOf(obj) : cam64::Identity();
}
// game = [E188A8]; focus = what vt+130 of the camera answers
inline void ReadMoment(cam64::StepIn& in, u32 cam, float dt) {
    const u32 game = M<u32>(int(::game::exe::var::theGame));
    in.dt = dt;
    in.paused = game ? M<u8>(game + 0x634) : 0;
    in.shakeOn = M<u8>(int(::game::exe::var::data::data_F88990));
    in.hasSea = game && M<u32>(game + 0x19F0);
    const u32 parent = M<u32>(cam + 0x3C);
    in.hasParent = parent != 0;
    cam64::Object p; ReadObject(p, parent);
    in.parent = p.world;
    in.viewKind = VCall<u32>(cam, 0x128);
    ReadObject(in.focus, VCall<u32>(cam, 0x130));
}
inline void ReadOrbitIn(cam64::OrbitIn& in, u32 cam, float dt) {
    ReadMoment(in, cam, dt);
    ReadObject(in.target, M<u32>(cam + 0x3AC));
    ReadObject(in.look, M<u32>(cam + 0x3C4));
    in.zoomMoves = M<u8>(0x42C61D) == 0x74;
}
// B6DB70 of a model part, without refreshing its cache: own pose +B0, world +F0, parent +30, flag 2 of +5C = world is up to date
inline cam64::Mat4 PartWorld(u32 part) {
    cam64::Mat4 m;
    if (M<u8>(part + 0x5C) & 2) { memcpy(&m, &M<u8>(part + 0xF0), 64); return m; }
    memcpy(&m, &M<u8>(part + 0xB0), 64);
    const u32 parent = M<u32>(part + 0x30);
    if (!parent) return m;
    const cam64::Mat4 p = PartWorld(parent);
    cam64::Mat4 o = cam64::Identity();
    for (int r = 0; r < 3; ++r) o.SetRow(r, cam64::TurnDir(m.RowV(r), p));   // B6D4D0
    o.SetPos(cam64::MovePoint(m.Pos(), p));
    return o;
}
// is the object of this kind (the numbers of the game's own "is kind" question, vt+5C)
inline bool IsKind(u32 obj, u32 kind) { return obj && static_cast<u8>(VCall<u32>(obj, 0x5C, kind)) != 0; }
inline u32 Tuning() { return reinterpret_cast<u32(__cdecl*)()>(0x42E740)(); }         // GameTuning

// what the render camera gets, as the exe does it (0x432B04..0x432C6A)
inline void Deliver(const cam64::Published& p, u32 cam) {
    if (p.pose) for (u32 c = M<u32>(cam + 0x48); c; c = M<u32>(c + 0x44)) This<void>(int(::game::exe::fn::entity::forgetWorld), c);
    const u32 node = M<u32>(cam + 0x1BC);
    if (p.pose) VCall<u32>(node, 0x34, A(&p.world));
    if (p.speed && node) memcpy(&M<u8>(node + 0x1B8), &p.velocity, 12);
}

// the game answers a camera's questions
class GameWorld {
public:
    explicit GameWorld(u32 focus) : focus_(focus) {}
    float Water(float x, float z) { return This<float>(int(::game::exe::fn::sea::waveHeight), M<u32>(M<u32>(int(::game::exe::var::theGame)) + 0x19F0), x, z); }
    bool Ground(float x, float z, float& h) {
        const float p[3] = {x, 0, z};
        h = 0;
        return This<u8>(int(::game::exe::fn::planes::groundHeight), M<u32>(M<u32>(int(::game::exe::var::theGame)) + 0x19CC), A(p), A(&h)) != 0;
    }
    cam64::Hit Sweep(const cam64::Vec3& f, const cam64::Vec3& t) {
        struct { float p[6]; u8 other[0xC0 - 24]; u32 n; } seg = {{f.x, f.y, f.z, t.x, t.y, t.z}, {}, 1};
        Record rec;
        cam64::Hit h;
        h.hit = This<u8>(int(::game::exe::fn::hit::meetsObject), Index(), A(&seg), VCall<u32>(focus_, 0xB0), A(rec.w)) != 0;
        if (h.hit) memcpy(&h.at, &rec.w[2], 12);
        return h;
    }
    cam64::Obstacle Segment(const cam64::Vec3& f, const cam64::Vec3& t) {
        Record rec;
        if (!This<u8>(int(::game::exe::fn::hit::lineThroughTree), Index(), A(&f), A(&t), 0u, A(rec.w), 0u) || !rec.w[0x38 / 4]) return {};
        if (!M<u8>(rec.w[0] + 0xC8)) This<void>(int(::game::exe::fn::entity::refreshWorld), rec.w[0]);
        return {1, M<float>(M<u32>(rec.w[0x38 / 4] + 0x24) + 4), M<float>(rec.w[0] + 0x100)};
    }
    float Random(float lo, float hi) { return Random(0, lo, hi); }
protected:
    static float Random(u32 stream, float lo, float hi) { return reinterpret_cast<float(__fastcall*)(u32, u32, float, float)>(0xBD2F10)(stream, 0, lo, hi); }
private:
    static u32 Index() { return reinterpret_cast<u32(__cdecl*)()>(0x42E630)(); }
    struct Record { alignas(16) u32 w[0x58 / 4]; Record() { This<void>(int(::game::exe::fn::hit::reset), A(w)); } ~Record() { This<void>(int(::game::exe::fn::hit::letGo), A(w)); } };
    u32 focus_;
};

}  // namespace camx
