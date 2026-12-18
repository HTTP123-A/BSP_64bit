// camera64_exe_free.h - the exe's side of modules\camera64\cam_free.h: free, idle, weapon group and movie camera.
// x86 only. Gather reads and never writes; it returns false when the exe's step must run (a list too long or empty, no target).
#pragma once
#include "camera64_exe.h"
#include "../../modules/camera64/cam_free.h"

namespace camx {

// ---- input actions: the manager's table, 0x30 bytes each
inline u32 Action(u32 id) { return M<u32>(M<u32>(0xF8BBF8) + 4) + id * 0x30; }
inline float ActionValue(u32 id) { return M<float>(Action(id) + 0x24); }
inline bool Held(u32 id) { return M<u8>(Action(id) + 0x28) && ActionValue(id) > 0.0f; }
inline bool Pressed(u32 id) { const u32 a = Action(id); return Held(id) && !(M<u8>(a + 0x20) && M<float>(a + 0x1C) > 0.0f); }   // 4C43C0
inline void ChildrenMoved(u32 node) { for (u32 c = M<u32>(node + 0x48); c; c = M<u32>(c + 0x44)) This<void>(0x42ED50, c); }
inline cam64::Vec3 PlaceOf(u32 obj) { return WorldOf(obj).Pos(); }

// ---- 540390, screen = its this
constexpr Field kFreeScreen[] = {CAM64_F(cam64::Free, speed, 0x38)};
inline void GatherFree(cam64::Free& c, cam64::FreeIn& in, u32 screen, float dt) {
    const u32 cam = M<u32>(screen + 0x24);
    in.on = M<u8>(screen + 4) && cam;
    if (!in.on) return;
    Load(static_cast<Mover*>(&c), cam, kMover);
    Load(&c, screen, kFreeScreen);
    ReadMoment(in, cam, dt);
    in.ease = M<float>(screen + 0x34);
    static const u32 id[cam64::kFreeActions] = {0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x66};
    for (int i = 0; i < cam64::kFreeActions; ++i) in.action[i] = ActionValue(id[i]);
    in.level = Held(0x62); in.levelAll = Held(0x63); in.send = Pressed(0x61);
}
// the caller goes on with screen +64 = screen +20 and 53F2D0(screen + 64, dt, camera world)
inline void ApplyFree(const cam64::Free& c, const cam64::Free& before, const cam64::FreeIn& in, const cam64::Published& out, u32 screen) {
    if (!in.on) return;
    const u32 cam = M<u32>(screen + 0x24);
    if (c.sent) This<void>(0x53D230, screen, c.sentTo.x, c.sentTo.y, c.sentTo.z);
    Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&before), cam, kMover);
    Store(&c, &before, screen, kFreeScreen);
    ChildrenMoved(cam);
    Deliver(out, cam);
}

// ---- 550410
constexpr Field kIdleCamera[] = {CAM64_F(cam64::Idle, local, 0x74), CAM64_B(cam64::Idle, worldOk, 0xC8), CAM64_B(cam64::Idle, inverseOk, 0x10C)};
constexpr Field kIdleScreen[] = {CAM64_F(cam64::Idle, time, 0x20), CAM64_F(cam64::Idle, index, 0x24)};
inline bool GatherIdle(cam64::Idle& c, cam64::IdleIn& in, u32 screen, float dt) {
    const u32 cam = M<u32>(screen + 0x1C), game = M<u32>(0xE188A8);
    in.dt = dt;
    in.on = cam != 0;
    if (!cam) return true;
    Load(&c, cam, kIdleCamera); Load(&c, screen, kIdleScreen);
    const u32 mode = This<u32>(0x4BCA50, game), player = M<u32>(game + M<u32>(game + 0x18EC) * 4 + 0x18CC);
    const u32 list = (M<u32>(player + 0x28) ? 0xE193A8u : 0xE19328u) + mode * 16, first = M<u32>(list + 4);
    in.count = first ? static_cast<int32_t>(M<u32>(list + 8) - first) / 28 : 0;
    if (in.count > static_cast<int32_t>(cam64::kMaxIdleViews)) return false;
    bool any = in.count <= 0;
    for (int32_t i = 0; i < in.count; ++i) {
        const u32 e = first + 28 * i;
        cam64::IdleView& v = in.view[i];
        v = {};
        v.usable = M<u8>(e + 0x18);
        if (!v.usable) continue;
        any = true;
        v.eye = PlaceOf(M<u32>(e)); v.target = PlaceOf(M<u32>(e + 4));
    }
    if (in.count > 0) {
        const bool taken = M<u8>(M<u32>(M<u32>(0xE198C4) + 0xBC) + 4) != 0;
        in.next = Pressed(0x11A) && !taken; in.previous = Pressed(0x11B) && !taken;
    }
    return any;
}
inline void ApplyIdle(const cam64::Idle& c, const cam64::Idle& before, const cam64::IdleIn& in, u32 screen) {
    if (!in.on) return;
    const u32 cam = M<u32>(screen + 0x1C);
    Store(&c, &before, cam, kIdleCamera); Store(&c, &before, screen, kIdleScreen);
    if (in.count > 0) ChildrenMoved(cam);
}

// ---- 42C940
constexpr Field kGroupOrbit[] = {CAM64_B(cam64::GroupOrbit, placed, 0x400)};
inline void GatherGroupOrbit(cam64::GroupOrbit& c, cam64::GroupOrbitIn& in, u32 cam, float turn) {
    Load(static_cast<Mover*>(&c), cam, kMover); Load(static_cast<Orbit*>(&c), cam, kOrbit); Load(&c, cam, kGroupOrbit);
    ReadObject(in.target, M<u32>(cam + 0x3AC));
    in.zoomMoves = M<u8>(0x42C61D) == 0x74;
    in.turn = turn; in.pitchA = M<float>(cam + 0x3EC); in.pitchB = M<float>(cam + 0x3F0);
}
inline void ApplyGroupOrbit(const cam64::GroupOrbit& c, const cam64::GroupOrbit& before, u32 cam) {
    Store(static_cast<const Orbit*>(&c), static_cast<const Orbit*>(&before), cam, kOrbit); Store(&c, &before, cam, kGroupOrbit);
}

// ---- 459020, track = its this. The exe's lists: {?, head, count}; a node: next, previous, item
constexpr Field kTrack[] = {
    CAM64_F(cam64::MovieTrack, heading, 0x04), CAM64_F(cam64::MovieTrack, roll, 0x148), CAM64_F(cam64::MovieTrack, mode, 0x14C),
    CAM64_F(cam64::MovieTrack, follow, 0x154), CAM64_F(cam64::MovieTrack, entity, 0x11C),
};
inline u32 IndexOf(u32 list, u32 node) { const u32 head = M<u32>(list + 4); u32 i = 0; for (u32 n = M<u32>(head); n != head && n != node; n = M<u32>(n)) ++i; return i; }
inline u32 NodeAt(u32 list, u32 index) { u32 n = M<u32>(M<u32>(list + 4)); while (index--) n = M<u32>(n); return n; }
inline void ReadSample(cam64::Sample& s, u32 p) {                           // an exe sample record (0x38 bytes)
    s.time = M<float>(p); s.roll = M<float>(p + 0x18);
    memcpy(&s.pos, &M<u8>(p + 0xC), 12); memcpy(&s.in, &M<u8>(p + 0x1C), 12); memcpy(&s.out, &M<u8>(p + 0x28), 12);
}
inline bool GatherTrack(cam64::MovieTrack& c, cam64::MovieTrackIn& in, u32 track, float time) {
    Load(&c, track, kTrack);
    const u32 list = track + 0xF4, todo = track + 0x108;
    in.time = time;
    in.samples = M<u32>(list + 8);
    if (in.samples > cam64::kMaxSamples) return false;
    c.sampleAt = IndexOf(list, M<u32>(track + 0x104));
    c.dueAt = IndexOf(todo, M<u32>(track + 0x144));
    u32 i = 0;
    for (u32 head = M<u32>(list + 4), n = M<u32>(head); n != head; n = M<u32>(n)) ReadSample(in.sample[i++], n + 8);
    i = 0;
    for (u32 head = M<u32>(todo + 4), n = M<u32>(head); n != head; n = M<u32>(n)) {
        if (i == cam64::kMaxDue) return false;
        in.due[i++] = M<float>(M<u32>(n + 8) + 4);
    }
    in.dues = i;
    ReadSample(in.join, track + 0x158); ReadSample(in.leave, track + 0x190);
    memcpy(&in.offset, &M<u8>(track + 0x1C8), 12);
    if (c.mode && c.follow) {
        const u32 other = M<u32>(c.follow + 0x11C);
        if (other) in.followPos = PlaceOf(other);
    }
    if (const u32 e = c.entity) {
        in.dead = M<u8>(e + 0x5E);
        in.still = M<u8>(e + 0x62); in.slope = M<float>(e + 0x64); in.noPower = M<u8>(e + 0x68);
        in.wantsPower = (VCall<u32>(e, 0x5C, 5u) & 0xFF) != 0;
        in.toNextPoint = (VCall<u32>(e, 0x5C, 6u) & 0xFF) && M<u8>(e + 0x748);
    }
    return true;
}
inline void ApplyTrack(const cam64::MovieTrack& c, const cam64::MovieTrack& before, u32 track) {
    Store(&c, &before, track, kTrack);
    const u32 list = track + 0xF4;
    if (c.sampleAt != before.sampleAt) { M<u32>(track + 0x100) = list; M<u32>(track + 0x104) = NodeAt(list, c.sampleAt); }
    const u32 e = c.entity;
    if (c.placed) {
        VCall<u32>(e, 0x4C, c.pos.x, c.pos.y, c.pos.z, c.dir.x, c.dir.y, c.dir.z, c.up.x, c.up.y, c.up.z, c.time);
        M<u8>(e + 0xC8) = M<u8>(e + 0x10C) = 0;
        ChildrenMoved(e);
    }
    if (c.powerSet) M<float>(e + 0x2F4) = c.power;
    // 4560E0: an action may delete or stop the entity, so the flags are read again before each
    for (u32 i = before.dueAt; i < c.dueAt; ++i) {
        const u32 node = M<u32>(track + 0x144), now = M<u32>(track + 0x11C);
        if (now && !M<u8>(now + 0x5E) && !M<u8>(now + 0x5D)) VCall<u32>(M<u32>(node + 8), 0, now);
        M<u32>(track + 0x144) = M<u32>(node);
    }
}

// ---- 45ACC0. eye / target = the entities "CameraPosition 01" and "CameraLookat 01" (925180)
inline bool GatherMovieCamera(cam64::MovieCamera& c, cam64::MovieCameraIn& in, u32 track, u32 eye, u32 target) {
    in.on = M<u32>(track + 0x1D4) != 0;
    if (!in.on) return true;
    if (!eye || !target) return false;                                      // the exe crashes
    const u32 movie = M<u32>(M<u32>(0xE188A8) + 0x38), zoom = M<u32>(movie + 0x60);
    in.time = M<float>(movie + 4); in.length = M<float>(movie);
    in.zoomOn = zoom == 1 || zoom == 2;
    in.roll = M<float>(track + 0x148);
    in.eye = PlaceOf(eye); in.target = PlaceOf(target);
    const u32 samples = M<u32>(track + 0xF8), last = M<u32>(samples + 4);
    in.lastSample = last == samples ? 0.0f : M<float>(last + 8);
    u32 n = 0;
    for (u32 list : {track + 0x1DCu, track + 0x1E8u}) {
        const u32 head = M<u32>(list + 4);
        for (u32 p = M<u32>(head); p != head; p = M<u32>(p), ++n) {
            if (n == cam64::kMaxShakes) return false;
            cam64::Shake& s = in.shake[n];
            s.start = M<float>(p + 8); s.end = M<float>(p + 0xC); s.interval = M<float>(p + 0x10); s.off = M<u8>(p + 0x14);
            memcpy(&s.size, &M<u8>(p + 0x18), 12); memcpy(&c.keys[n], &M<u8>(p + 0x24), sizeof c.keys[n]);
        }
        if (list == track + 0x1DC) in.eyeShakes = n;
    }
    in.shakes = n;
    n = 0;
    const u32 todo = M<u32>(track + 0x10C);
    for (u32 p = M<u32>(todo); p != todo; p = M<u32>(p)) {
        const u32 a = M<u32>(p + 8), type = M<u32>(a + 0x10);
        if (type != 0x12 && type != 0x16) continue;
        if (n == cam64::kMaxZooms) return false;
        in.zoom[n++] = {M<float>(a + 4), type, M<float>(a + 0x20)};
    }
    in.zooms = n;
    return true;
}
inline void ApplyMovieCamera(const cam64::MovieCamera& c, const cam64::MovieCamera& before, u32 track) {
    if (!c.done) return;
    u32 n = 0;
    for (u32 list : {track + 0x1DCu, track + 0x1E8u}) {
        const u32 head = M<u32>(list + 4);
        for (u32 p = M<u32>(head); p != head; p = M<u32>(p), ++n)
            if (memcmp(&c.keys[n], &before.keys[n], sizeof c.keys[n])) memcpy(&M<u8>(p + 0x24), &c.keys[n], sizeof c.keys[n]);
    }
    const u32 cam = M<u32>(track + 0x1D4);
    M<u32>(cam + 0x2F0) &= 0xFFFFFE4B;                                      // B71490 without the inverse
    VCall<u32>(cam, 0x34, A(&c.pose));
    This<void>(0xB70660, cam);
    if (c.zoomUsed) { M<u32>(track + 0x114) = track + 0x108; M<u32>(track + 0x118) = M<u32>(track + 0x10C); }
    M<u32>(cam + 0x2F0) &= 0xFFFFFF41;                                      // B6FBB0
    M<float>(cam + 0x1C4) = c.fov;
}

}  // namespace camx
