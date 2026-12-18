// camera64_exe_plane.h - the exe's side of cam_plane.h: plane chase (vtable CF4238), cockpit (CF4410), plane spawn (CF4930)
// x86 only. Gather only reads: the game's lazily refreshed poses stay as they are.
#pragma once
#include "camera64_exe.h"
#include "../../modules/camera64/cam_plane.h"

namespace camx {
using cam64::ChaseCam; using cam64::ChasePlane; using cam64::ChaseTuning; using cam64::CockpitCam; using cam64::SpawnCam;

constexpr Field kChase[] = {
    CAM64_F(ChaseCam, aim, 0x2B8), CAM64_F(ChaseCam, zoom, 0x384), CAM64_F(ChaseCam, plane, 0x388), CAM64_F(ChaseCam, planePos, 0x38C),
    CAM64_F(ChaseCam, lean, 0x39C), CAM64_F(ChaseCam, slide, 0x3A0), CAM64_F(ChaseCam, lift, 0x3A4), CAM64_F(ChaseCam, back, 0x3A8),
    CAM64_F(ChaseCam, leanNow, 0x3B0), CAM64_F(ChaseCam, slideNow, 0x3B4), CAM64_F(ChaseCam, liftNow, 0x3B8), CAM64_F(ChaseCam, backNow, 0x3BC),
    CAM64_F(ChaseCam, aimLift, 0x3C0), CAM64_F(ChaseCam, orbitYaw, 0x3C4), CAM64_F(ChaseCam, orbitPitch, 0x3C8), CAM64_F(ChaseCam, orbitYawNow, 0x3CC),
    CAM64_F(ChaseCam, orbitPitchNow, 0x3D0), CAM64_F(ChaseCam, headYaw, 0x3D4), CAM64_F(ChaseCam, headPitch, 0x3D8), CAM64_F(ChaseCam, headYawNow, 0x3DC),
    CAM64_F(ChaseCam, headPitchNow, 0x3E0), CAM64_F(ChaseCam, stickYaw, 0x3E4), CAM64_F(ChaseCam, stickPitch, 0x3E8), CAM64_F(ChaseCam, lookUp, 0x3EC),
    CAM64_B(ChaseCam, aiming, 0x3F0), CAM64_F(ChaseCam, follow, 0x3F4), CAM64_F(ChaseCam, countdown, 0x3F8),
};
constexpr Field kChaseTuning[] = {                // in GameTuning
    CAM64_F(ChaseTuning, leanGain, 0x54), CAM64_F(ChaseTuning, leanRate, 0x58), CAM64_F(ChaseTuning, slideGain, 0x5C), CAM64_F(ChaseTuning, slideRate, 0x60),
    CAM64_F(ChaseTuning, liftGain, 0x64), CAM64_F(ChaseTuning, liftRate, 0x68), CAM64_F(ChaseTuning, slidePerRoll, 0x6C), CAM64_F(ChaseTuning, backGain, 0x74),
    CAM64_F(ChaseTuning, backRate, 0x78), CAM64_F(ChaseTuning, orbitRate, 0x80), CAM64_F(ChaseTuning, aimFrom, 0x13C), CAM64_F(ChaseTuning, aimMost, 0x140),
    CAM64_F(ChaseTuning, aimGain, 0x144), CAM64_F(ChaseTuning, aimLift, 0x148), CAM64_F(ChaseTuning, aimLiftBoat, 0x14C), CAM64_F(ChaseTuning, aimPitch, 0x150),
    CAM64_F(ChaseTuning, aimPitchBoat, 0x154),
};
constexpr Field kChasePlane[] = {                 // in the plane
    CAM64_B(ChasePlane, lost, 0x5D), CAM64_B(ChasePlane, hidden, 0x911), CAM64_F(ChasePlane, phase, 0x900), CAM64_F(ChasePlane, phaseTime, 0x9B4),
    CAM64_F(ChasePlane, weapon, 0x970), CAM64_F(ChasePlane, push, 0xB28), CAM64_F(ChasePlane, rollRate, 0xB50), CAM64_F(ChasePlane, pitchRate, 0xB54),
    CAM64_F(ChasePlane, yawRate, 0xB58),
};
constexpr Field kChaseClass[] = {                 // in the plane's class, plane +538
    CAM64_F(ChasePlane, behind, 0x168), CAM64_F(ChasePlane, above, 0x16C), CAM64_F(ChasePlane, lookUpGain, 0x200),
};
constexpr Field kCockpit[] = {                    // without `seat`: a counted reference
    CAM64_F(CockpitCam, aim, 0x2B8), CAM64_F(CockpitCam, yaw, 0x384), CAM64_F(CockpitCam, pitch, 0x398), CAM64_F(CockpitCam, roll, 0x3AC),
    CAM64_F(CockpitCam, eye, 0x3C4), CAM64_F(CockpitCam, look, 0x3D0), CAM64_F(CockpitCam, sway, 0x3DC), CAM64_F(CockpitCam, sight, 0x3E8),
    CAM64_F(CockpitCam, wander, 0x428),
};
constexpr Field kSpawn[] = {CAM64_F(SpawnCam, site, 0x384), CAM64_F(SpawnCam, plane, 0x388), CAM64_F(SpawnCam, eye, 0x3BC)};
static_assert(sizeof(cam64::Wander) == 0x48 && sizeof(cam64::Glance) == 0x14, "as in the game");

// ---- chase
inline void LoadChase(u32 cam, void* s) { auto& c = *static_cast<ChaseCam*>(s); Load(static_cast<Mover*>(&c), cam, kMover); Load(&c, cam, kChase); }
inline void GatherChase(u32 cam, float dt, void* s, void* i) {
    LoadChase(cam, s);
    auto& in = *static_cast<cam64::ChaseIn*>(i); in = {};
    ReadMoment(in, cam, dt);                      // vt+130 = the plane
    const u32 game = M<u32>(int(::game::exe::var::theGame));
    in.hasGround = game && M<u32>(game + 0x19CC);
    Load(&in.tune, Tuning(), kChaseTuning);
    const u32 plane = M<u32>(cam + 0x388);
    if (!plane) return;
    Load(&in.plane, plane, kChasePlane);
    Load(&in.plane, M<u32>(plane + 0x538), kChaseClass);
    in.plane.flyingBoat = IsKind(plane, 0x16);
    in.plane.speed = VCall<float>(plane, 0x38);
    VCall<u32>(plane, 0x34, A(&in.plane.velocity));
}
inline void ApplyChase(u32 cam, const void* s, const void* b, const cam64::Published& out) {
    const auto &c = *static_cast<const ChaseCam*>(s), &before = *static_cast<const ChaseCam*>(b);
    Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&before), cam, kMover); Store(&c, &before, cam, kChase);
    Deliver(out, cam);
}

// ---- cockpit. The seat is a part of a model, not an entity
inline void LoadCockpit(u32 cam, void* s) {
    auto& c = *static_cast<CockpitCam*>(s);
    Load(static_cast<Mover*>(&c), cam, kMover); Load(&c, cam, kCockpit); c.seat = M<u32>(cam + 0x3C0);
}
inline void GatherCockpit(u32 cam, float dt, void* s, void* i) {
    LoadCockpit(cam, s);
    auto& in = *static_cast<cam64::CockpitIn*>(i); in = {};
    ReadMoment(in, cam, dt);
    const u32 seat = M<u32>(cam + 0x3C0);
    if (!seat) return;
    in.seatGone = M<u8>(seat + 0x44);
    if (in.seatGone) return;
    in.seat = PartWorld(seat);
    in.swayMost = M<float>(Tuning() + 0xAC);
    const u32 turret = M<u32>(cam + 0x514);
    in.hasTurret = turret && static_cast<u8>(VCall<u32>(turret, 0x8C));
    if (in.hasTurret) { alignas(16) cam64::Mat4 m; memcpy(&in.turret, &M<u8>(VCall<u32>(turret, 0x94, A(&m))), 64); }
}
inline void ApplyCockpit(u32 cam, const void* s, const void* b, const cam64::Published& out) {
    const auto &c = *static_cast<const CockpitCam*>(s), &before = *static_cast<const CockpitCam*>(b);
    if (before.seat && !c.seat) This<u32>(int(::game::exe::fn::effects::PointEffect_ConsumeParentReference), cam + 0x3C0, 0u);         // gives the reference back
    Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&before), cam, kMover); Store(&c, &before, cam, kCockpit);
    Deliver(out, cam);
}

// ---- plane spawn
inline void LoadSpawn(u32 cam, void* s) { auto& c = *static_cast<SpawnCam*>(s); Load(static_cast<Mover*>(&c), cam, kMover); Load(&c, cam, kSpawn); }
inline void GatherSpawn(u32 cam, float dt, void* s, void* i) {                // which point: the branches of 60CB60
    LoadSpawn(cam, s);
    auto& in = *static_cast<cam64::SpawnIn*>(i); in = {};
    ReadMoment(in, cam, dt);
    const u32 site = M<u32>(cam + 0x384), plane = M<u32>(cam + 0x388);
    if (!plane) return;
    const auto point = [&](u32 from) { memcpy(&in.point, &M<u8>(from), 12); };
    if (site && IsKind(site, 9)) { point(M<u32>(site + 0x538) + 0x808); return; }                // a carrier: the point of its class
    if (!M<u8>(plane + 0x5C) && M<u32>(plane + 0x900) == 1) {                 // the plane waits: where the airfield is going to put it
        const u32 ops = reinterpret_cast<u32(__fastcall*)(u32, u32)>(0x6BCD20)(site, 0);
        if (!ops) return;                         // point 0 0 0
        alignas(16) cam64::Mat4 pose;
        point(VCall<u32>(M<u32>(ops + 0x3C), 0x40, A(&pose), plane) + 0x30);
        return;
    }
    if (!site || M<u32>(plane + 0x3C) == site) { point(plane + 0xA4); return; }                  // stands on the site: its local place
    in.relative = 1;
    const cam64::Vec3 at = WorldOf(plane).Pos();
    point(A(&at));
    in.inverseKnown = M<u8>(site + 0x10C);
    if (in.inverseKnown) memcpy(&in.siteInverse, &M<u8>(site + 0x110), 64);
    in.site = WorldOf(site);
}
inline void ApplySpawn(u32 cam, const void* s, const void* b, const cam64::Published& out) {
    const auto &c = *static_cast<const SpawnCam*>(s), &before = *static_cast<const SpawnCam*>(b);
    Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&before), cam, kMover); Store(&c, &before, cam, kSpawn);
    Deliver(out, cam);
}

}  // namespace camx
