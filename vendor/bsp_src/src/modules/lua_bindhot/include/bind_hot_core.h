// B4 lua_bindings_hot (claude2, 08/12/2026): 19 more exe Lua bindings rewritten in C++, 1:1 with the machine code of
// BattlestationsPacific.exe (bytes identical to bsp_vanilla.exe for every binding listed here, checked 08/12).
// Chosen = the most-called getter bindings in smartweapons.lua + commandhelpers.lua (no per-binding profile existed:
// the LOGIC64 M4 runs have "0 C functions wrapped"; counts in ..\binding_counts.txt). GameTime / GetPosition /
// GetRotation are already in MOD\migrate\lua\include\lua_bind_core.h.
//
// Every binding is a template over H, the host:
//   * in the 32-bit DLL H reads the real game memory, calls the real engine functions by address and pushes with the
//     exe's own Lua API (adapter32\lua_bind_hot_feature.cpp);
//   * in the offline harness H forwards everything to the Unicorn model (harness\bind_hot_ref.cpp), which runs the
//     exe's own bytes of the same binding with the same world, so both sides are compared value for value and call
//     for call (engine call order and arguments included).
// The LuaObject plumbing of the exe (OpenCallFrame 0xB679B0, ArgumentAt 0xB677E0 = stack index base+k, Destruct
// 0xB67700, the static "luakod" guard, NativeString temporaries) has no visible effect and is not copied. What IS
// copied exactly are the value conversions done by the exe helpers:
//   PushBoolean 0xB66450  : pushboolean(byte arg != 0)  (only the LOW BYTE of the pushed dword counts)
//   PushInteger 0xB664B0  : fild dword -> pushnumber (int32 -> double, exact)
//   PushFloat   0xB66480  : fld dword  -> pushnumber (float -> double, exact; callers fstp the ST0 result to a float)
//   GetInteger  0xB66290  : tonumber -> fstp dword (round to float) -> _ftol2_sse 0xBF7420 (cvttsd2si: truncation,
//                           out of range / NaN -> 0x80000000; the x87 branch of _ftol2 is only used on CPUs without
//                           SSE2, i.e. never)
//   pushstring  0xB66710  : lua_pushstring(char*) (NULL -> nil, Lua 5.1)
//   thisTable[id]         : 0x4260B0 "%d" of the 16-bit unit id at +174h, then globals.thisTable[that string]
//                           (GetByLiteral 0xB67910 -> GetByNativeString 0xB678E0 -> PushValue 0xB663D0)
//   SetLStringAtIndex 0xB672F0 : t[i] = "%d" string (number key i)
//   SetVector3Fields  0x88BA30 : t.x, t.y, t.z = float -> double
//   SetNumberField    0xB67400 : t[name] = float -> double
// x87 arithmetic (GetCameraState only): two variants, chosen by H::Pc53() = the precision control of the calling
// thread (fnstcw), because the exe's code follows whatever the thread has: PC24 (007F, device thread; helpers of
// lua_bind_core.h) or PC53 (027F, worker threads, and the device thread while loading). PC64 is treated as PC53.
// Review 09/12: PC53 variant and IsFormationFollower (20th binding) added.
#pragma once
#include <cstdint>
#include <cmath>
#include <cstring>
#include "lua_bind_core.h"   // MOD\migrate\lua\include: RotPost, Div24 ...

namespace bindhot {
using u32 = uint32_t;
using i32 = int32_t;

// game globals / exe constants
constexpr u32 kSelectedUnit = 0xE188D8;   // GetSelectedUnit: unit pointer or 0
constexpr u32 kGame = 0xE188A8;           // game/mission object
constexpr u32 kZoomBase = 0xF889B4;       // GetCameraState: zoom = [F889B4] / [cam+1C4h]
constexpr u32 kInvLimit = 0xD7A218;       // IsInvincible: [e+150h] > this float (comiss/jbe)
constexpr u32 kListenerMgr = 0xF8A0C4;    // IsListenerActive: listener manager pointer
// engine functions (all thiscall unless noted)
constexpr u32 F_IsLocalRoleSlot = 0x779B60;   // IsPlayerControlled
constexpr u32 F_CrewLevelOf = 0x6E6270;       // GetCrewLevel (ecx = [vt+12Ch] result)
constexpr u32 F_RefSpeed = 0x80FC30;          // GetShipMaxSpeed, ST0
constexpr u32 F_MaxMember908 = 0x7EE150;      // GetSquadFlyTime, ST0, ecx may be 0
constexpr u32 F_AirOpsBlock = 0x6BCD20;       // IsReadyToSendPlanes, fastcall ecx = e, dl = 0
constexpr u32 F_ReadyToSend = 0x6BF620;       // IsReadyToSendPlanes, ecx = block, al
constexpr u32 F_FormationLeader = 0x7788D0;   // GetFormationLeader
constexpr u32 F_ResolveTarget = 0x521EA0;     // GetPrimaryTarget, ecx = &CommandTarget
constexpr u32 F_IsListener = 0x980E00;        // IsListenerActive (ecx = mgr, &NativeString arg0, &NativeString arg1), ret 8
constexpr u32 F_RefreshCam = 0xB6DB70;        // GetCameraState, void, when !([cam+5Ch] & 2)
constexpr u32 F_MatrixToEuler = 0x42D2E0;     // GetCameraState, fastcall (ecx = &M, edx = &r0, &r1, &r2), ret 8
constexpr u32 F_IsFollower = 0x7788B0;        // IsFormationFollower, al
// vtable slots (byte offsets)
constexpr u32 V_IsKind = 0x5C;      // bool IsKind(int), thiscall, ret 4, only AL is tested
constexpr u32 V_GuiName = 0x14;     // const char* ()
constexpr u32 V_Crew = 0x12C;       // object* ()
constexpr u32 V_Target = 0x178;     // void (CommandTarget* out)
constexpr u32 kTargetBuf = 0x40;    // CommandTarget buffer the C++ side gives to [vt+178h] (exe: 18h bytes of stack)

// _ftol2_sse (0xBF7420) of GetInteger's float
inline i32 FtolSse(float f) {
    if (!(f >= -2147483648.0f && f < 2147483648.0f)) return INT32_MIN;   // cvttsd2si indefinite (NaN too)
    return static_cast<i32>(f);                                          // truncation
}
inline i32 LuaGetInteger(double d) { return FtolSse(static_cast<float>(d)); }   // 0xB66290
inline bool Lo(u32 v) { return (v & 0xFF) != 0; }                              // test al,al / byte != 0

// x87 fdiv of two floats (PC24) then fstp dword, NaN operands included: the x87 returns the NaN operand (quieted);
// with two NaN operands the QNaN beats an SNaN, else the larger significand wins (SSE would return the first one).
inline float FloatBits(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 BitsOf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
inline float X87DivF(float a, float b, bool pc53 = false) {
    const bool na = a != a, nb = b != b;
    if (na || nb) {
        const u32 ua = BitsOf(a), ub = BitsOf(b);
        u32 r;
        if (na && nb) {
            const bool qa = (ua & 0x400000) != 0, qb = (ub & 0x400000) != 0;
            if (qa != qb) r = qa ? ua : ub;
            else r = (ub & 0x7FFFFF) > (ua & 0x7FFFFF) ? ub : ua;
        } else {
            r = na ? ua : ub;
        }
        return FloatBits(r | 0x400000);
    }
    // PC53: fdiv rounds to 53 bits, fstp dword to float (plain double arithmetic; differs from PC24 for denormals)
    if (pc53) return static_cast<float>(static_cast<double>(a) / static_cast<double>(b));
    return static_cast<float>(::luabind::Div24(a, b));   // one PC24 rounding, then the fstp dword rounding
}
// luabind::RotPost under PC53: same stores to float, fadd / fdiv / fmul rounded to 53 bits
inline float RotPost53(float r) {
    const float t = static_cast<float>(static_cast<double>(r) + ::luabind::kRotAdd);
    const float m = static_cast<float>(std::fmod(static_cast<double>(t), ::luabind::kTwoPi));
    return static_cast<float>(static_cast<double>(m) / ::luabind::kPi * ::luabind::kDeg);
}

// ---------------------------------------------------------------- the bindings (exe address = binding entry)
// 0x8A5EF0 IsPlayerControlled(unit): pushboolean(low byte of 0x779B60(unit.Ptr))
template <class H> void IsPlayerControlled(H& h) {
    const u32 e = h.ArgPtr(0);                        // 0x888D20 (same code as 0x888AA0)
    h.PushBool(Lo(h.CallThis(F_IsLocalRoleSlot, e)));
}
// 0x8AB070 GetSelectedUnit(): thisTable[id of [E188D8]] or nil
template <class H> void GetSelectedUnit(H& h) {
    const u32 p = h.U32(kSelectedUnit);
    if (!p) { h.PushNil(); return; }
    h.PushUnit(h.U16(p + 0x174));
}
// 0x8BF6A0 GetCameraState(): {Position = {x,y,z}, Rotation = {x,y,z} (degrees), Zoom = n}
template <class H> void GetCameraState(H& h) {
    h.NewTable();
    u32 cam = h.U32(h.U32(kGame) + 0x19FC);
    if (!(h.U8(cam + 0x5C) & 2)) h.CallVoid(F_RefreshCam, cam);
    const u32 m = cam + 0xF0;
    h.SetNewSub("Position");
    float pos[3] = {h.F32(m + 0x30), h.F32(m + 0x34), h.F32(m + 0x38)};
    h.SetVec("Position", pos);
    float r[3];
    h.MatrixToEuler(m, r);
    const bool pc53 = h.Pc53();
    for (float& c : r) c = pc53 ? RotPost53(c) : ::luabind::RotPost(c);   // fadd 42pi / fstp / fprem 2pi / fdiv pi / fmul 180
    h.SetNewSub("Rotation");
    h.SetVec("Rotation", r);
    cam = h.U32(h.U32(kGame) + 0x19FC);                          // re-read, as the exe does
    const float div = h.F32(cam + 0x1C4);                        // fld / fstp dword (copy)
    // fld [F889B4] / fdiv dword: one PC24 rounding (extended exponent), then fstp dword (second rounding only for
    // results outside the float normal range, exactly like the x87); NaN operands as the x87 picks them
    const float zoom = X87DivF(h.F32(kZoomBase), div, pc53);
    h.SetNum("Zoom", zoom);
}
// 0x895D20 IsReadyToSendPlanes(unit)
template <class H> void IsReadyToSendPlanes(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 block = h.CallFastDl0(F_AirOpsBlock, e);
    if (Lo(h.VCall1(e, V_IsKind, 0x45)) && h.U8(e + 0x720) != 0) { h.PushBool(false); return; }
    h.PushBool(Lo(h.CallThis(F_ReadyToSend, block)));
}
// 0x89CC50 GetSquadronPlanes(squad): { [1..n] = "id" } (strings; slots past the 5th read entity 0 -> crash, as exe)
template <class H> void GetSquadronPlanes(H& h) {
    const u32 e = h.ArgPtr(0);
    h.NewTable();
    if (static_cast<i32>(h.U32(e + 0x3CC)) <= 0) return;
    for (u32 j = 0;; ++j) {
        const u32 p = j > 4 ? 0 : h.U32(e + 0x3D0 + 4 * j);
        h.SetIndexUnit(static_cast<i32>(j + 1), h.U16(p + 0x174));
        if (!(static_cast<i32>(j + 1) < static_cast<i32>(h.U32(e + 0x3CC)))) break;
    }
}
// 0x899500 TrulyDead(unit): unit.Ptr == nil/0
template <class H> void TrulyDead(H& h) { h.PushBool(h.ArgPtr(0) == 0); }
// 0x8950D0 GetCrewLevel(unit)
template <class H> void GetCrewLevel(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 o = h.VCall0(e, V_Crew);
    h.PushInt(static_cast<i32>(h.CallThis(F_CrewLevelOf, o)));
}
// 0x899AF0 GetFormationLeader(unit)
template <class H> void GetFormationLeader(H& h) {
    const u32 l = h.CallThis(F_FormationLeader, h.ArgPtr(0));
    if (!l) { h.PushNil(); return; }
    h.PushUnit(h.U16(l + 0x174));
}
// 0x890BB0 GetShipMaxSpeed(unit)
template <class H> void GetShipMaxSpeed(H& h) {
    h.PushFloat(static_cast<float>(h.CallThisF(F_RefSpeed, h.ArgPtr(0))));   // fstp dword [esp]
}
// 0x897CB0 IsInvincible(unit)
template <class H> void IsInvincible(H& h) {
    const u32 e = h.ArgPtr(0);
    h.PushBool(h.F32(e + 0x150) > h.F32(kInvLimit));    // comiss + jbe: NaN -> false
}
// 0x8BEA50 GetPlaneEquipment(unit): plane (kind 0Fh) or its squadron's first plane; no result when that is 0
template <class H> void GetPlaneEquipment(H& h) {
    u32 e = h.ArgPtr(0);
    if (!Lo(h.VCall1(e, V_IsKind, 0x0F))) {
        e = h.U32(e + 0x3D0);
        if (!e) return;
    }
    h.PushInt(static_cast<i32>(h.U32(e + 0xC54)));
}
// 0x89CFE0 GetSquadronPlane(squad, i): i < 0 or i >= count -> no result; i >= 5 or empty slot -> nil
template <class H> void GetSquadronPlane(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 i = LuaGetInteger(h.ArgNum(1));
    if (i < 0 || i >= static_cast<i32>(h.U32(e + 0x3CC))) return;
    if (i >= 5) { h.PushNil(); return; }
    const u32 p = h.U32(e + 0x3D0 + 4 * static_cast<u32>(i));
    if (!p) { h.PushNil(); return; }
    h.PushUnit(h.U16(p + 0x174));
}
// 0x8A9460 GetPrimaryTarget(unit): unit -> thisTable entry, position -> {x,y,z}, else nil
template <class H> void GetPrimaryTarget(H& h) {
    u32 e = h.ArgPtr(0);
    if (!e || !Lo(h.VCall1(e, V_IsKind, 2))) e = 0;
    uint8_t buf[kTargetBuf] = {};
    h.VCallBuf(e, V_Target, buf);                        // e = 0 -> crash, as the exe
    if (buf[0]) {
        if (!h.CallThisBuf(F_ResolveTarget, buf)) { h.PushNil(); return; }
        const u32 o = h.CallThisBuf(F_ResolveTarget, buf);   // called twice by the exe
        h.PushUnit(h.U16(o + 0x174));
    } else if (buf[1]) {
        h.NewTable();
        float v[3];
        for (int k = 0; k < 3; ++k) { uint32_t b = buf[8 + 4 * k] | buf[9 + 4 * k] << 8 | buf[10 + 4 * k] << 16 | uint32_t(buf[11 + 4 * k]) << 24; std::memcpy(&v[k], &b, 4); }
        h.SetVec(nullptr, v);
    } else {
        h.PushNil();
    }
}
// 0x89CE60 GetSquadronLanded(squad)
template <class H> void GetSquadronLanded(H& h) { h.PushBool(h.U8(h.ArgPtr(0) + 0x3B0) != 0); }
// 0x8A5D60 GetSquadFlyTime(squad)
template <class H> void GetSquadFlyTime(H& h) {
    u32 s = h.ArgPtr(0);
    if (!s || !Lo(h.VCall1(s, V_IsKind, 0x18))) s = 0;
    h.PushFloat(static_cast<float>(h.CallThisF(F_MaxMember908, s)));
}
// 0x892DE0 GetCatapultStock(ship): max(0, [e+638h]) for kind 5, else 0
template <class H> void GetCatapultStock(H& h) {
    const u32 e = h.ArgPtr(0);
    if (e && Lo(h.VCall1(e, V_IsKind, 5))) {
        const i32 n = static_cast<i32>(h.U32(e + 0x638));
        h.PushInt(n < 0 ? 0 : n);
    } else {
        h.PushInt(0);
    }
}
// 0x8B8FF0 Scoring_GetTotalMissionScore([player])
template <class H> void Scoring_GetTotalMissionScore(H& h) {
    u32 g = h.U32(kGame);
    const u32 multi = h.U32(g + 0x1FE4);
    u32 idx = h.U32(g + 0x18EC);
    if (multi) {
        idx = static_cast<u32>(LuaGetInteger(h.ArgNum(0)));
        g = h.U32(kGame);
    }
    h.PushInt(static_cast<i32>(h.U32(h.U32(g + 0x21A0) + idx * 0x284 + 0x1E4)));
}
// 0x88DAA0 GetGuiName(unit): pushstring([vt+14h]())
template <class H> void GetGuiName(H& h) {
    const u32 e = h.ArgPtr(0);
    h.PushStr(h.VCall0(e, V_GuiName));
}
// 0x8C6BB0 IsListenerActive(a, b): 0x980E00(mgr, NativeString(a), NativeString(b))
template <class H> void IsListenerActive(H& h) {
    h.PushBool(Lo(h.Listener(F_IsListener, h.U32(kListenerMgr), 0, 1)));
}

// 0x899980 IsFormationFollower(unit): pushboolean(low byte of 0x7788B0(unit.Ptr))
template <class H> void IsFormationFollower(H& h) {
    h.PushBool(Lo(h.CallThis(F_IsFollower, h.ArgPtr(0))));
}

// table for the adapter / harness (same order as the harness ids)
enum Id {
    kIsPlayerControlled, kGetSelectedUnit, kGetCameraState, kIsReadyToSendPlanes, kGetSquadronPlanes, kTrulyDead,
    kGetCrewLevel, kGetFormationLeader, kGetShipMaxSpeed, kIsInvincible, kGetPlaneEquipment, kGetSquadronPlane,
    kGetPrimaryTarget, kGetSquadronLanded, kGetSquadFlyTime, kGetCatapultStock, kScoring_GetTotalMissionScore,
    kGetGuiName, kIsListenerActive, kIsFormationFollower, kCount
};
template <class H> void Run(int id, H& h) {
    switch (id) {
    case kIsPlayerControlled: IsPlayerControlled(h); break;
    case kGetSelectedUnit: GetSelectedUnit(h); break;
    case kGetCameraState: GetCameraState(h); break;
    case kIsReadyToSendPlanes: IsReadyToSendPlanes(h); break;
    case kGetSquadronPlanes: GetSquadronPlanes(h); break;
    case kTrulyDead: TrulyDead(h); break;
    case kGetCrewLevel: GetCrewLevel(h); break;
    case kGetFormationLeader: GetFormationLeader(h); break;
    case kGetShipMaxSpeed: GetShipMaxSpeed(h); break;
    case kIsInvincible: IsInvincible(h); break;
    case kGetPlaneEquipment: GetPlaneEquipment(h); break;
    case kGetSquadronPlane: GetSquadronPlane(h); break;
    case kGetPrimaryTarget: GetPrimaryTarget(h); break;
    case kGetSquadronLanded: GetSquadronLanded(h); break;
    case kGetSquadFlyTime: GetSquadFlyTime(h); break;
    case kGetCatapultStock: GetCatapultStock(h); break;
    case kScoring_GetTotalMissionScore: Scoring_GetTotalMissionScore(h); break;
    case kGetGuiName: GetGuiName(h); break;
    case kIsListenerActive: IsListenerActive(h); break;
    case kIsFormationFollower: IsFormationFollower(h); break;
    default: break;
    }
}
}  // namespace bindhot
