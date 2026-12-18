// ship_law.h - the exe's side of ship_kernel.h: gather (read the game's objects) and apply (write back). stage 11 lane C, 14/12/2026. CHUA THU in game.
// x86 only, no dependency on the DLL (also used by the offline test). One call = everything between 0x826A6D (the controller's force function) and
// 0x826B59 of 0x825F20: forces, dive law, speed, steering. Between them the exe asks other objects only for values that these steps do not change.
#pragma once
#include "../../entry_x64/common/ship_kernel.h"
#include "plane_law.h"

namespace slaw {
using plaw::Cdecl; using plaw::M; using plaw::Read; using plaw::This; using plaw::u32; using plaw::u8; using plaw::VCall;
constexpr u32 kShip = ::game::exe::fn::ships::BSP_UnitController_ApplyShipForces, kDive = ::game::exe::fn::ships::BSP_SubmarineController_StepDepthPhysics, kFrozen = ::game::exe::fn::other::BSP_UnitController_ApplyFrozenForces, kWater = ::game::exe::fn::other::BSP_UnitController_ApplyHydroForces;
// The four controllers of the exe and their force functions. By the vtable, not by what its only slot holds: [subai] puts its own function there.
inline u32 ForceOf(u32 ctrl) {
    const u32 table = M<u32>(ctrl);
    return table == ::game::exe::var::rdata::rdata_D19630 ? kWater : table == ::game::exe::var::rdata::slotDive ? kDive : table == ::game::exe::var::rdata::rdata_D196F0 ? kShip : table == ::game::exe::var::rdata::rdata_D196F4 ? kFrozen : M<u32>(table);
}

struct Heel { bool on, subFade; BspsHeelState* state; u32 unitType, step; };

inline void GatherTuning(shk::Tuning& t) { Read(t.g, Cdecl<u32>(::game::exe::fn::settings::get) + 0x220); }       // patch, lagK, heel: once, GatherConstants
inline void GatherConstants(shk::Tuning& t) {                                               // our two exe patches, if they are in
    memset(&t.patch, 0, sizeof t.patch);
    const auto Jmp = [](u32 at, u32 to) { return M<u8>(at) == 0xE9 && at + 5 + M<u32>(at + 1) == to; };
    if (Jmp(0x933AA7, ::game::exe::var::rdata::rdata_CE1220)) {
        t.patch.heel = 1; Read(t.patch.heel_k, ::game::exe::var::rdata::rdata_CE1200, 20);
        if (Jmp(::game::exe::var::rdata::rdata_CE135B, ::game::exe::var::rdata::rdata_CE19C0)) {
            t.patch.waveroll = 1;
            Read(t.patch.wr_kh, ::game::exe::var::rdata::rdata_CE1980, 24); Read(t.patch.wr_roll, ::game::exe::var::rdata::rdata_CE1998, 8); Read(t.patch.wr_k1, ::game::exe::var::rdata::rdata_CE19A0, 16); Read(t.patch.wr_p1, ::game::exe::var::rdata::rdata_CE19B0, 8);
        }
    }
    t.lagK = Jmp(::game::exe::fn::ship::yawRateNow, 0x122F100) || M<u32>(0x122F000) ? M<float>(0x122F000) : 0.0f;
}
// nullptr = done; else the reason why this ship takes the old way. pool: at least kElem * kElemF + kLeak * kLeakF floats, written from [0] on
// (r.at stays 0, the caller places it). water: heights of an earlier gather of this very step (same body pose), or nullptr = ask the game.
inline const char* Gather(shk::Rec& r, float* pool, u32 ctrl, float dt, float target, bool move, u32 pcFlag, const shk::Tuning& t, const Heel& heel, const float* water) {
    using namespace shk;
    const u32 unit = M<u32>(ctrl + 0x1C), body = M<u32>(ctrl + 0x2C), mot = M<u32>(body + 4), cls = M<u32>(unit + 0x538), fn = ForceOf(ctrl), leak = unit + 0x10D4;
    if (M<u32>(unit + 0x1018) != ctrl) return "the unit has another controller";
    u32 f = pcFlag ? F_PC24 : 0u;
    if (fn == kShip) f |= K_SHIP;                                                            // torpedo boats: the turning heel on top
    else if (fn == kDive) f |= K_DIVE;                                                       // submarines
    else if (fn == kFrozen) { if (M<u8>(unit + 0x1189)) return "landing ship that the exe holds still (+1189h)"; }
    else if (fn != kWater) return "unknown force function";                                  // kWater: every other ship
    const u32 first = M<u32>(cls + 0x52C), n = first ? (M<u32>(cls + 0x530) - first) / 0x24 : 0;
    const int leaks = M<int>(leak + 0x14);
    if (!n || n > kElem || leaks < 0 || leaks > static_cast<int>(kLeak)) return "more hull points or leaks than the record holds";
    memset(&r, 0, sizeof r);
    State& s = r.s;
    Read(s.v, mot); Read(s.w, mot + 0xC); Read(s.force, mot + 0x38); Read(s.torque, mot + 0x44);
    Read(s.f0, ctrl + 0x378); Read(s.t0, ctrl + 0x384); Read(s.scratch, ctrl + 0x68);
    s.rudder = M<float>(ctrl + 0x80); s.leakTotal = M<float>(leak + 0x28); s.leakRate = M<float>(leak + 0x2C);
    r.key = unit; r.bodyKey = body; r.n = n; r.leaks = static_cast<u32>(leaks);
    r.dt = dt; r.target = target; r.toTurn = M<float>(unit + 0x984);
    Read(r.body, body + 8);
    if (M<u8>(ctrl + 0x14)) f |= U_DISABLED;
    if (M<u8>(unit + 0x5D)) f |= U_DEAD;
    if (!M<u8>(unit + 0x61)) f |= U_HUMAN;
    if (VCall<u32>(unit, 0x5C, 8u) & 0xFF) f |= U_SUB;
    if (move && !M<u8>(unit + 0x9E4)) { f |= S_STEER; if (VCall<u32>(unit, 0x5C, 0xEu) & 0xFF) f |= U_BOAT; }
    if (move) f |= S_MOVE;
    if ((f & K_DIVE || (f & K_SHIP && !(f & U_DEAD)) || (leaks && !(f & U_DISABLED))) && !M<u8>(unit + 0xC8)) This<void>(::game::exe::fn::entity::refreshWorld, unit);
    for (int k = 0; k < 3; ++k) Read(r.pose[3 * k], unit + 0xCC + 0x10 * k, 12);
    r.mass = M<float>(cls + 0xB0); r.length = M<float>(cls + 0xA0); r.width = M<float>(cls + 0xA4); r.c4f8 = M<float>(cls + 0x4F8); r.c500 = M<float>(cls + 0x500);
    r.accel = M<float>(cls + 0x504); r.retard = M<float>(cls + 0x508);
    const float expo = t.g[(0x50C - 0x220 + (f & U_SUB ? 0x70 : 0)) >> 2];
    if ((f & U_SUB || !(100.0 > static_cast<double>(r.mass))) && expo != 1.0f && expo != 2.0f && expo != 0.5f) return "unknown draught exponent";
    r.u9dc = M<float>(unit + 0x9DC); r.u1088 = M<float>(unit + 0x1088); r.u1030 = M<float>(unit + 0x1030); r.u1038 = M<float>(unit + 0x1038);
    r.speedRef = f & (K_SHIP | K_DIVE) ? This<float>(::game::exe::fn::hullBody::referenceSpeed, unit) : 0.0f;
    if (const u32 power = M<u32>(::game::exe::var::modifiers); f & S_STEER && power) {
        f |= Y_MODS;
        r.yawFactor = M<u8>(::game::exe::var::modifiersOn) && M<u32>(power + 0xC4) ? This<float>(::game::exe::fn::sea::modifierProduct, power, 5u, unit) : 1.0f;
    }
    // hull points with the water height at each
    const u32 world = M<u32>(M<u32>(::game::exe::var::theGame) + 0x19F0);
    for (u32 i = 0; i < n; ++i) {
        float* e = pool + kElemF * i; const u32 p = first + 0x24 * i;
        Read(e[0], p, 16); Read(e[4], p + 0x18, 12);
        if (water) { e[7] = water[kElemF * i + 7]; continue; }
        if (f & U_DISABLED) { e[7] = 0.0f; continue; }                                      // the exe does not ask then
        float w[3];
        if (pcFlag) Point<24>(r.body, e[4], e[5], e[6], w); else Point<53>(r.body, e[4], e[5], e[6], w);
        e[7] = This<float>(::game::exe::fn::sea::waveHeight, world, w[0], w[2]);
    }
    if (leaks) {
        float* l = pool + kElemF * n;
        const u32 rate = M<u32>(leak + 0x18), wat = M<u32>(leak + 0x1C), pt = M<u32>(leak + 0x20);
        for (int i = 0; i < leaks; ++i, l += kLeakF) { l[0] = M<float>(rate + 4 * i); l[1] = M<float>(wat + 4 * i); Read(l[2], pt + 12 * i, 12); }
        r.leakCeiling = M<float>(leak + 8); r.leakCapacity = M<float>(leak + 0xC);
        if (!(f & (U_DEAD | U_DISABLED))) {                                                 // the exe asks for the health only with water in the ship
            float copy[kLeak * kLeakF], x; memcpy(copy, pool + kElemF * n, 4 * kLeakF * r.leaks);
            const float total = pcFlag ? LeakTotal<24>(copy, r.leaks, r.leakCeiling, dt, x) : LeakTotal<53>(copy, r.leaks, r.leakCeiling, dt, x);
            if (total > 0.0f) r.health = This<float>(::game::exe::fn::entity::health, unit);
        }
    }
    if (M<u8>(leak + 0x24)) s.bits |= L_FLAG;
    if (f & K_DIVE) {
        s.pitch = M<float>(ctrl + 0x398); s.sink = M<float>(unit + 0x1270); s.sink1274 = M<float>(unit + 0x1274);
        if (M<u8>(unit + 0x1278)) s.bits |= D_1278;
        if (M<u8>(unit + 0x126C)) s.bits |= D_126C;
        Read(r.bands, unit + 0x1200); r.band = M<int>(unit + 0x1268);
        if (r.band < 0 || r.band > 3) return "unknown depth band";
        r.hullY = M<float>(unit + 0x100); r.seabed = M<float>(unit + 0x123C); r.plane1240 = M<float>(unit + 0x1240); r.plane1244 = M<float>(unit + 0x1244);
        r.c510 = M<float>(cls + 0x510); r.c514 = M<float>(cls + 0x514); r.upSpeed = M<float>(cls + 0x830); r.downSpeed = M<float>(cls + 0x834);
        r.stopTime = M<float>(cls + 0x82C); r.diveAccel = M<float>(cls + 0x824);
        if (M<u8>(unit + 0x1281)) f |= D_NEEDAIR; else if (This<u32>(::game::exe::fn::sceneFile::catapultNeedsSurface, unit) & 0xFF) f |= D_NEEDAIRFN;
        if (const u32 at = M<u32>(unit + 0x740)) { const u32 q = M<u32>(at + 0x50), k = M<u32>(q + 0x1B0); if (k == 8 || (This<u32>(::game::exe::fn::entity::isComputerPlayer, q, k) & 0xFF)) f |= D_SEABED; }
    }
    r.waveHeight = M<float>(::game::exe::var::weather::waveHeight); r.choppy = M<float>(::game::exe::var::weather::choppiness); if (M<u8>(::game::exe::var::weather::isRaining)) f |= E_RAIN;
    r.phase = (ctrl >> 6) & 255;
    const uint64_t clock = *reinterpret_cast<const volatile uint64_t*>(static_cast<uintptr_t>(0x7FFE0008)); memcpy(r.clock, &clock, 8);
    if (heel.on) {
        f |= H_HEEL2 | (heel.subFade ? H_SUBFADE : 0u);
        Read(r.invInertia, mot + 0x54); r.unitType = heel.unitType; r.step = heel.step; s.heel = *heel.state;
    }
    r.flags = f;
    return nullptr;
}

// Writes what the exe's own steps write. leak = this ship's leaks in the answer's pool
inline void Apply(const shk::Rec& r, const shk::State& s, const float* leaks, u32 ctrl, BspsHeelState* heel) {
    using namespace shk;
    const u32 unit = r.key, body = M<u32>(ctrl + 0x2C), mot = M<u32>(body + 4), leak = unit + 0x10D4;
    const auto Put = [](u32 a, const void* p, size_t n) { memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), p, n); };
    Put(mot, s.v, 12); Put(mot + 0xC, s.w, 12); Put(mot + 0x38, s.force, 24);
    M<u32>(body + 0x50) = (M<u32>(body + 0x50) & 0xFFFFFFEDu) | (r.flags & U_DISABLED ? 4u : 0u);
    Put(ctrl + 0x378, reinterpret_cast<const void*>(0xF87574), 12); Put(ctrl + 0x384, reinterpret_cast<const void*>(0xF87574), 12);
    if (r.flags & S_STEER) M<float>(ctrl + 0x80) = s.rudder;
    if (!(r.flags & U_DISABLED)) {
        Put(ctrl + 0x68, s.scratch, 24);
        M<u8>(leak + 0x24) = s.bits & L_FLAG ? 1 : 0; M<float>(leak + 0x28) = s.leakTotal; M<float>(leak + 0x2C) = s.leakRate;
        const u32 rate = M<u32>(leak + 0x18), wat = M<u32>(leak + 0x1C);
        for (u32 i = 0; i < r.leaks; ++i) { M<float>(rate + 4 * i) = leaks[kLeakF * i]; M<float>(wat + 4 * i) = leaks[kLeakF * i + 1]; }
        if (heel && r.flags & H_HEEL2) *heel = s.heel;
    }
    if (r.flags & K_DIVE) {
        const u32 ring = unit + 0x844 + 32 * M<u32>(unit + 0x97C);
        M<float>(ring) = s.ring[0]; M<float>(ring + 4) = s.ring[1];
        M<float>(unit + 0x1270) = s.sink; M<float>(unit + 0x1274) = s.sink1274; M<float>(ctrl + 0x398) = s.pitch;
        M<u8>(unit + 0x1278) = s.bits & D_1278 ? 1 : 0; M<u8>(unit + 0x126C) = s.bits & D_126C ? 1 : 0;
    }
}
// After the old way ran: the words that differ. diff(name, game word, our word)
template <class Fn> inline u32 Compare(const shk::Rec& r, const shk::State& s, const float* leaks, u32 ctrl, Fn&& diff) {
    using namespace shk;
    const u32 unit = r.key, mot = M<u32>(M<u32>(ctrl + 0x2C) + 4), leak = unit + 0x10D4;
    u32 bad = 0;
    const auto One = [&](const char* name, u32 at, const float& mine) { u32 m; memcpy(&m, &mine, 4); if (M<u32>(at) != m) { ++bad; diff(name, M<u32>(at), m); } };
    const auto Vec = [&](const char* name, u32 at, const float* p, u32 n) { for (u32 i = 0; i < n; ++i) One(name, at + 4 * i, p[i]); };
    Vec("velocity", mot, s.v, 3); Vec("turn", mot + 0xC, s.w, 3); Vec("force", mot + 0x38, s.force, 3); Vec("torque", mot + 0x44, s.torque, 3);
    if (r.flags & S_STEER) One("rudder", ctrl + 0x80, s.rudder);
    if (!(r.flags & U_DISABLED)) {
        Vec("scratch", ctrl + 0x68, s.scratch, 6); One("flood", leak + 0x28, s.leakTotal); One("flood_rate", leak + 0x2C, s.leakRate);
        if ((M<u8>(leak + 0x24) != 0) != ((s.bits & L_FLAG) != 0)) { ++bad; diff("flood_flag", M<u8>(leak + 0x24), s.bits); }
        const u32 rate = M<u32>(leak + 0x18), wat = M<u32>(leak + 0x1C);
        for (u32 i = 0; i < r.leaks; ++i) { One("leak_rate", rate + 4 * i, leaks[kLeakF * i]); One("leak_water", wat + 4 * i, leaks[kLeakF * i + 1]); }
    }
    if (r.flags & K_DIVE) {
        const u32 ring = unit + 0x844 + 32 * M<u32>(unit + 0x97C);
        Vec("dive_planes", ring, s.ring, 2); One("sink", unit + 0x1270, s.sink); One("sink2", unit + 0x1274, s.sink1274); One("pitch", ctrl + 0x398, s.pitch);
        if ((M<u8>(unit + 0x1278) != 0) != ((s.bits & D_1278) != 0) || (M<u8>(unit + 0x126C) != 0) != ((s.bits & D_126C) != 0)) { ++bad; diff("dive_flags", M<u8>(unit + 0x1278), s.bits); }
    }
    return bad;
}
}  // namespace slaw
