// camera64_exe_weapon.h - the exe's side of cam_weapon.h: torpedo view (vtable CE3E60), bomb view (CE3FD0).
// x86 only. Gather = read, Store = write back.
#pragma once
#include "camera64_exe.h"
#include "../../modules/camera64/cam_weapon.h"

namespace camx {
using cam64::BombView;
using cam64::TorpedoView;
constexpr Field kTorpedoView[] = {
    CAM64_F(TorpedoView, target, 0x398), CAM64_F(TorpedoView, lastTarget, 0x39C), CAM64_F(TorpedoView, goal, 0x3A8),
    CAM64_F(TorpedoView, look, 0x3B4), CAM64_F(TorpedoView, up, 0x3C0),
};
constexpr Field kBombView[] = {
    CAM64_F(BombView, target, 0x398), CAM64_F(BombView, look, 0x39C), CAM64_F(BombView, up, 0x3A8), CAM64_F(BombView, lastTarget, 0x3B4),
    CAM64_F(BombView, eye, 0x3C0), CAM64_F(BombView, speed, 0x3CC), CAM64_F(BombView, keep, 0x3D8), CAM64_F(BombView, offset, 0x3DC),
    CAM64_F(BombView, turn, 0x3F0), CAM64_F(BombView, tilt, 0x3F4),
};
// the numbers of the weapon's object kinds (vt+5C)
enum WeaponKind : u32 { kKindTorpedo = 0x2B, kKindRocket = 0x33 };

inline void ReadWeaponMoment(cam64::StepIn& in, u32 cam, float dt) {          // all these views use of it
    in.dt = dt;
    const u32 parent = M<u32>(cam + 0x3C);
    in.hasParent = parent != 0;
    cam64::Object p; ReadObject(p, parent);
    in.parent = p.world;
}
inline void ReadTorpedoIn(cam64::TorpedoViewIn& in, u32 cam, float dt) {
    ReadWeaponMoment(in, cam, dt);
    ReadObject(in.target, M<u32>(cam + 0x398));
    in.opt = {M<float>(int(::game::exe::var::data::data_E08074)), M<float>(int(::game::exe::var::data::data_E08078)), M<float>(int(::game::exe::var::data::data_E0807C)), M<float>(int(::game::exe::var::data::data_E08080)), M<float>(int(::game::exe::var::data::data_E08084))};
}
inline void ReadBombIn(cam64::BombViewIn& in, u32 cam, float dt) {
    ReadWeaponMoment(in, cam, dt);
    const u32 t = M<u32>(cam + 0x398);
    ReadObject(in.target, t);
    in.deepTorpedo = t && IsKind(t, kKindTorpedo) && M<float>(M<u32>(t + 0x314) + 0xF4) > 0.0f;
    in.smooth = M<float>(Tuning() + 0xE8);
}
inline void ReadBombTickIn(cam64::BombTickIn& in, u32 cam, float dt) {        // cam = the camera; the exe's 430970 gets cam + 170
    in.dt = dt;
    const u32 t = M<u32>(cam + 0x398), g = Tuning();
    in.hasTarget = t != 0;
    in.finalDist = M<float>(g + 0x138); in.keepMax = M<float>(g + 0xF4); in.keepStep = M<float>(g + 0xF0);
    if (!t) return;
    const u32 k = g + (IsKind(t, kKindTorpedo) ? 0xFC : IsKind(t, kKindRocket) ? 0x10C : 0x11C);
    in.nearAlt = M<float>(k); in.distNear = M<float>(k + 4); in.distFar = M<float>(k + 8);
    float v[4];
    memcpy(&in.targetSpeed, &M<u8>(VCall<u32>(t, 0x34, A(v))), 12);
}
}  // namespace camx
