// plane_law.h - the exe's side of plane_kernel.h: gather (read the game's objects) and apply (write back). claude_sub world_motion, 14/12/2026.
// CHUA THU in game. x86 only, no dependency on the DLL (also used by the offline test).
// Why the law can be split: between its first and last instruction 0x7DB680 writes only the controller, its PlaneDynamics, plane +BC4 and the
// plane's cached world matrix / inverse (414DB0 / 414E10, values that do not depend on the law). So every question to another object (carrier
// velocity, bomb load, power-up factor, ground owner, class tests) has the same answer before the law as at the place where the exe asks.
#pragma once
#include <string.h>
#include "../../entry_x64/common/plane_kernel.h"

namespace plaw {
using u8 = uint8_t;
using u32 = uint32_t;
template <class T> __forceinline T& M(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
template <class R, class... A> __forceinline R This(u32 va, u32 self, A... a) { return reinterpret_cast<R(__fastcall*)(u32, u32, A...)>(static_cast<uintptr_t>(va))(self, 0, a...); }
template <class R, class... A> __forceinline R VCall(u32 obj, u32 slot, A... a) { return This<R>(M<u32>(M<u32>(obj) + slot), obj, a...); }
template <class R> __forceinline R Cdecl(u32 va) { return reinterpret_cast<R(__cdecl*)()>(static_cast<uintptr_t>(va))(); }
template <class T> __forceinline void Read(T& d, u32 a, u32 n = sizeof(T)) { memcpy(&d, reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), n); }

inline void GatherTuning(plk::Tuning& t) { Read(t, ::game::exe::var::data::data_F872E0); }

inline u32 PcFlag() {                             // F_PC24, 0 (53 bits) or ~0 (64 bits: not supported)
    unsigned short cw = 0;
    __asm { fnstcw cw }
    const u32 pc = (cw >> 8) & 3u;
    return (cw & 0xC00) ? ~0u : pc == 0 ? plk::F_PC24 : pc == 2 ? 0u : ~0u;
}

// ceiljet: the exe patch CEILJET is in (last3.cpp knows)
inline void Gather(plk::Rec& r, u32 ctl, float dt, float a1, float a2, u32 a3, bool ceiljet, u32 pcFlag) {
    const u32 unit = M<u32>(ctl + 8), cls = M<u32>(ctl + 0xC), dyn = M<u32>(ctl + 0x10), mode = M<u32>(ctl + 0xFC), parent = M<u32>(unit + 0x3C);
    const float c3c = M<float>(unit + 0xC3C);
    Read(r.ctl, ctl); Read(r.dyn, dyn);
    r.bc4 = M<float>(unit + 0xBC4);
    r.dt = dt; r.a1 = a1; r.a2 = a2;
    if (a3) Read(r.a3, a3); else r.a3[0] = r.a3[1] = r.a3[2] = 0.0f;
    Read(r.m, unit + 0x74);
    Read(r.cls, cls + 0x160);
    r.cls508 = M<float>(cls + 0x508); r.cls50c = M<float>(cls + 0x50C); r.cls604 = M<float>(cls + 0x604);
    u32 f = pcFlag | (static_cast<u32>(M<u8>(unit + 0x904)) << 24);
    if (M<u8>(unit + 0x5D)) f |= plk::U_5D;
    if (M<u8>(unit + 0xC36)) f |= plk::U_C36;
    if (M<u8>(unit + 0xC37)) f |= plk::U_C37;
    if (M<u8>(unit + 0x904)) f |= plk::U_904;
    if (M<u32>(unit + 0x900) == 6) f |= plk::U_900IS6;
    if (M<u32>(M<u32>(::game::exe::var::theGame) + 0x1FE4) == 2) f |= plk::G_PHASE2;
    if (VCall<u32>(unit + 0x72C, 0x38) & 0xFF) f |= plk::G_GATE;
    r.parentZ = 0.0f;
    if (parent) {                                 // 7D99C0: the carrier's velocity in the plane's frame
        f |= plk::G_PARENT;
        const u32 inv = This<u32>(::game::exe::fn::entity::inverseOf, unit);
        float tmp[3], o[3];
        const u32 v = VCall<u32>(parent, 0x34, static_cast<void*>(tmp));
        if (pcFlag) plk::Rot<24>(&M<float>(v), &M<float>(inv), o); else plk::Rot<53>(&M<float>(v), &M<float>(inv), o);
        r.parentZ = o[2];
    }
    const bool law = !(mode == 1 && a1 == 0.0f);  // false: the plane stands, only the integration runs
    if (!M<u8>(unit + 0xC8)) {                    // the exe refreshes the world matrix only where it reads it
        bool need = mode == 0 || mode == 2;
        if (!need && law && M<u8>(ctl + 0x94) && c3c > 1.0f) {   // 7DBC77, reached when the plane moves
            const float s = pcFlag ? plk::Len2<24>(&M<float>(ctl + 0x18)) : plk::Len2<53>(&M<float>(ctl + 0x18));
            need = static_cast<double>(s) > 1e-10 && plk::Sqrt(s) > 0.001f;
        }
        if (need) This<void>(::game::exe::fn::entity::refreshWorld, unit);
    }
    r.w100 = M<float>(unit + 0x100); r.wDC = M<float>(unit + 0xDC); r.wE0 = M<float>(unit + 0xE0); r.wE4 = M<float>(unit + 0xE4);
    r.u838 = M<float>(unit + 0x838); r.u908 = M<float>(unit + 0x908); r.u9f0 = M<float>(unit + 0x9F0); r.uacc = M<float>(unit + 0xACC);
    r.ubb0 = M<float>(unit + 0xBB0); r.ubb4 = M<float>(unit + 0xBB4); r.ubb8 = M<float>(unit + 0xBB8); r.ubbc = M<float>(unit + 0xBBC);
    r.ubc0 = M<float>(unit + 0xBC0); r.ubfc = M<float>(unit + 0xBFC); r.uc3c = c3c; r.uc64 = M<float>(unit + 0xC64);
    r.uc68 = M<float>(unit + 0xC68); r.ucc8 = M<float>(unit + 0xCC8);
    r.bomb = This<float>(::game::exe::fn::planes::bombLoad, unit);
    r.mod = 1.0f;
    if (law) {
        if (r.ubbc > 0.01f && M<u8>(::game::exe::var::modifiersOn) && M<u32>(M<u32>(::game::exe::var::modifiers) + 0xD0)) r.mod = This<float>(::game::exe::fn::sea::modifierProduct, M<u32>(::game::exe::var::modifiers), 6u, unit);
        if (This<u32>(::game::exe::fn::planes::BSP_Plane_IsGroundedOnOwnedSite, unit) & 0xFF) f |= plk::G_ONSITE;
    }
    r.ceiling = M<float>(::game::exe::var::data::data_F872F0);
    if (ceiljet) {                                // exe patch CEILJET, see last3_flight.h
        const u32 jet = M<u32>(unit + 0x538);
        if (M<u32>(unit) == M<u32>(0x1255004) && jet >= 0x10000 && M<u8>(jet + 0x144)) r.ceiling = M<float>(0x125193C);
    }
    r.heading = r.ownerHeading = r.ownerB4 = r.tun518 = r.tun51c = 0.0f;
    if (mode == 1) {
        if (This<u32>(::game::exe::fn::planes::isParkBomber, unit) & 0xFF) f |= plk::G_PARKBOMBER;
        if (law && M<u8>(unit + 0x904) && M<float>(ctl + 0xAC) > 0.1f) {
            r.heading = VCall<float>(unit, 0x50);
            const u32 tun = Cdecl<u32>(::game::exe::fn::settings::tuning);
            r.tun518 = M<float>(tun + 0x518); r.tun51c = M<float>(tun + 0x51C);
            if (const u32 own = M<u8>(unit + 0xBF8) ? M<u32>(unit + 0xBF4) : 0) {
                f |= plk::G_OWNER;
                r.ownerHeading = M<float>(own + 0x88); r.ownerB4 = M<float>(own + 0xB4);
            }
        }
    }
    r.flags = f;
}

// Writes the words that changed and nothing else. before = the record as gathered.
inline void Apply(const plk::Rec& r, const plk::Rec& before, u32 ctl) {
    const u32 dyn = M<u32>(ctl + 0x10);
    for (u32 i = 0; i < 64; ++i) if (memcmp(&r.ctl[i], &before.ctl[i], 4)) M<float>(ctl + 4 * i) = r.ctl[i];
    for (u32 i = 0; i < 52; ++i) if (memcmp(&r.dyn[i], &before.dyn[i], 4)) M<float>(dyn + 4 * i) = r.dyn[i];
    if (memcmp(&r.bc4, &before.bc4, 4)) M<float>(M<u32>(ctl + 8) + 0xBC4) = r.bc4;
}
// After the old way ran: the words of r that differ from the game's. diff(what 'c' ctl | 'd' dyn | 'b' plane, offset, game word, our word)
template <class Fn> inline u32 Compare(const plk::Rec& r, u32 ctl, Fn&& diff) {
    u32 bad = 0;
    const auto One = [&](char w, u32 at, u32 off, const float& mine) { u32 m; memcpy(&m, &mine, 4); if (M<u32>(at + off) != m) { ++bad; diff(w, off, M<u32>(at + off), m); } };
    for (u32 i = 0; i < 64; ++i) One('c', ctl, 4 * i, r.ctl[i]);
    for (u32 i = 0; i < 52; ++i) One('d', M<u32>(ctl + 0x10), 4 * i, r.dyn[i]);
    One('b', M<u32>(ctl + 8), 0xBC4, r.bc4);
    return bad;
}
}  // namespace plaw
