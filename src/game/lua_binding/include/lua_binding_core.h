// lua_binding (claude3, port_lua_binding_1211, 11/12/2026): more exe Lua bindings (luaL_Reg table 0xE0B7B8) rewritten in
// C++ 64-bit, 1:1 from the machine code of BattlestationsPacific.exe (python capstone, addresses below). CHUA THU in game.
//
// Same scheme as lua_bindhot (bind_hot_core.h, claude2 08/12): every binding is a template over a host H, so the same
// code runs
//   * in the 32-bit DLL (H reads real game memory, calls the engine by address, pushes with the exe's Lua API),
//   * in native64 (H = the 64-bit host's own entity / Lua side, see HOOK_NOTES.md),
//   * in the offline harness (test\lb_ref.cpp: H forwards to the Unicorn model that runs the exe's own bytes).
// Value conversions reused from bind_hot_core.h (LuaGetInteger = GetInteger 0xB66290 + _ftol2_sse, RotPost53) and
// lua_bind_core.h (RotPost = x87 PC24 rounding). The LuaObject plumbing of the exe (LuaStateOwner 0xB66C00,
// OpenCallFrame 0xB679B0, ArgumentAt 0xB677E0, Destruct 0xB67700, the static "luaMW_<name> failed:"/"luakod" strings)
// has no visible effect and is not copied.
//
// H interface used here (all reads may fault exactly where the exe faults; the harness checks that):
//   u32 ArgPtr(k)      unit.Ptr of argument k: 0x888AA0 = GetByName("Ptr") + lua_touserdata (nil Ptr -> 0)
//   double ArgNum(k)   lua_tonumber of argument k (none/nil/non-number -> 0)
//   bool ArgBool(k)    lua_toboolean 0xA677E0 (GetBoolean 0xB66250)
//   int ArgType(k)     lua_type 0xA675A0 (-1 = none)
//   int ArgCount()     lua_gettop at OpenCallFrame = [frame+0Ch] (0xB663F0)
//   U8/U16/U32/F32     memory reads
//   VCallB(o,off,a)    thiscall [vt+off](a) -> AL (bool, only the low byte counts)
//   VCallF(o,off)      thiscall [vt+off]() -> ST0
//   VCallVF(o,off,f)   thiscall [vt+off](float) -> void
//   VCall0(o,off)      thiscall [vt+off]() -> EAX
//   Call(fn,ecx,a..)   thiscall engine function, stack args a.. (callee pops them: ret 4*n)
//   Call0(fn)          no-arg function -> EAX (singleton getters)
//   CallVoid(fn,ecx)   thiscall, no args, void
//   MatrixToEuler(m,r) 0x42D2E0 fastcall(ecx=&M, edx=&r0, &r1, &r2) ret 8
//   TreeInsertInt(fn,ecx,key)  std::set<int>::insert (0x69FA40, ecx=tree, &out, &key) ret 8
//   bool Pc53()        precision control of the calling thread (fnstcw & 0x300 != 0)
//   PushFloat(f), PushUnit(id16) = thisTable["%d"], NewTable(), SetVec(float[3]) (on the new table),
//   SetIndexSelf(i, e) = t[i] = thisTable[name at e+178h] (0x927B40 + SetObjectAtIndex 0xB666C0),
//   int Results()      lua_gettop - [frame+0Ch] (ResultCount 0xB66400) = the binding's return value
//
// Every binding returns int (number of Lua results) like the exe's `mov eax, esi; ret` (plain ret: fastcall
// lua_CFunction(L), no stack argument, ret 0 -- checked by the harness: ESP after return == ESP before call + 4).
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
#include "bind_hot_core.h"   // MOD\hybrid\modules\lua_bindhot\include (+ ..\lua\include for lua_bind_core.h)

namespace luabinding {
using u32 = uint32_t;
using i32 = int32_t;
using bindhot::LuaGetInteger;

// exe globals / constants
constexpr u32 kGameTime = 0xF876A4;      // float, GameTime
constexpr u32 kGame = 0xE188A8;          // game/mission object
constexpr u32 kOne = 0xD7A24C;           // float 1.0 (SetInvincible true)
// engine functions
constexpr u32 F_RefreshWorld = 0x414DB0;     // EntityPose_RefreshWorld, thiscall e, void (when byte [e+C8h] == 0)
constexpr u32 F_MatrixToEuler = 0x42D2E0;
constexpr u32 F_KillSquadron = 0x7ED380;     // EntityGroup_KillMembersArray(e, n) ret 4
constexpr u32 F_KillGroupVec = 0x742210;     // EntityGroup_KillMembersVector(e, bool) ret 4 (reads the low byte only)
constexpr u32 F_KillEntity = 0x926D90;       // MissionEntity_Kill(e, n) ret 4
constexpr u32 F_SetFireStance = 0x71BE80;    // WeaponDirector_SetFireStance(director, n) ret 4
constexpr u32 F_SetTorpStock = 0x81F8B0;     // UnitInstance_SetTorpedoStock(e, n) ret 4
constexpr u32 F_InputMgr = 0x4BEC00;         // InputManager_GetSingleton()
constexpr u32 F_SetCtxLevel = 0xA933F0;      // InputManager_SetContextLevel(mgr, ctx, level) ret 8
constexpr u32 F_ForceInputOn = 0x8CA7B0;     // thiscall game, (n) ret 4
constexpr u32 F_IntSetInsert = 0x69FA40;     // STL_Tree_InsertUnique_IntKey (game+5B0h)
// vtable slots
constexpr u32 V_IsKind = 0x5C;      // bool (int kind) ret 4
constexpr u32 V_Speed = 0x38;       // ST0 ()
constexpr u32 V_AddDamage = 0x1AC;  // void (float) ret 4
constexpr u32 V_SetInvuln = 0xF4;   // void (float) ret 4
constexpr u32 V_Director = 0x114;   // WeaponDirector* ()
// IsKind ids seen here
constexpr i32 K_Squadron = 0x18, K_Group = 0x1A, K_Gun = 0x20, K_Torpedo = 0x2B;

// Lua type ids (lua_type)
constexpr int T_None = -1, T_Bool = 1;

// ---------------------------------------------------------------- bindings
// 0x8A9320 GameTime(): pushnumber(float [F876A4])
template <class H> int GameTime(H& h) {
    h.PushFloat(h.F32(kGameTime));
    return h.Results();
}

// 0x8A7B00 GetPosition(unit): t = {}; if byte [e+C8h] == 0: RefreshWorld(e); t.x,y,z = floats e+FCh..104h
// EXE CRASH: unit.Ptr nil/0 (unit killed: Kill clears Ptr) -> `cmp byte [esi+0C8h], 0` at 0x8A7C24 reads [0C8h].
// The table is created BEFORE that read (0x8A7C1F), as here.
template <class H> int GetPosition(H& h) {
    const u32 e = h.ArgPtr(0);
    h.NewTable();
    if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
    const float v[3] = {h.F32(e + 0xFC), h.F32(e + 0x100), h.F32(e + 0x104)};
    h.SetVec(v);
    return h.Results();
}

// 0x8A7E60 GetRotation(unit): RefreshWorld as above, 0x42D2E0(&M e+CCh) -> 3 radians, per component
// t = float(r + 42pi); t = float(fprem(t, 2pi)); out = float(t / pi * 180) (x87, PC of the thread); table AFTER.
template <class H> int GetRotation(H& h) {
    const u32 e = h.ArgPtr(0);
    if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
    float r[3];
    h.MatrixToEuler(e + 0xCC, r);
    const bool pc53 = h.Pc53();
    for (float& x : r) x = pc53 ? bindhot::RotPost53(x) : ::luabind::RotPost(x);
    h.NewTable();
    h.SetVec(r);
    return h.Results();
}

// 0x8C0820 GetEntitySpeed(unit): pushnumber(float([vt+38h](e)))
// EXE CRASH: Ptr 0 -> `mov edx, [esi]` 0x8C0936. Squadron that is landing: the crash at 0x7ED476 is INSIDE the
// squadron's [vt+38h] (engine), not in the binding; the port calls the same slot, so it keeps that behaviour.
template <class H> int GetEntitySpeed(H& h) {
    const u32 e = h.ArgPtr(0);
    h.PushFloat(static_cast<float>(h.VCallF(e, V_Speed)));   // fstp dword (round to float), fld, fstp dword
    return h.Results();
}

// 0x8AC5C0 Kill(unit [, b]): n = 1 + (top >= 2 && toboolean(arg2));
//   squadron (IsKind 18h): 0x7ED380(e, n); group (IsKind 1Ah): 0x742210(e, true); else 0x926D90(e, n)
// EXE CRASH: Ptr 0 -> `mov eax, [edi]` 0x8AC720.
template <class H> int Kill(H& h) {
    const u32 e = h.ArgPtr(0);
    i32 n = 1;
    if (h.ArgCount() >= 2) n += h.ArgBool(1) ? 1 : 0;
    if (bindhot::Lo(h.VCallB(e, V_IsKind, K_Squadron))) h.Call(F_KillSquadron, e, u32(n));
    else if (bindhot::Lo(h.VCallB(e, V_IsKind, K_Group))) h.Call(F_KillGroupVec, e, 1u);   // n != 0 is always true
    else h.Call(F_KillEntity, e, u32(n));
    return h.Results();
}

// 0x88E000 AddDamage(unit, x): [vt+1ACh](e, float(x))   EXE CRASH: Ptr 0 -> 0x88E14D.
template <class H> int AddDamage(H& h) {
    const u32 e = h.ArgPtr(0);
    const float x = static_cast<float>(h.ArgNum(1));     // GetNumber 0xB66270: tonumber -> fstp dword
    h.VCallVF(e, V_AddDamage, x);
    return h.Results();
}

// shared walk of GetGun / GetGuns: roots = squadron members (slot i < 5 -> [e+3D0h+4i], else 0) or the entity itself;
// the vector grows with the children of every visited node ([n+48h] first child, [c+44h] next sibling), breadth-first.
// EXE CRASH: member slot >= 5 or empty -> node 0 -> `mov edi, [ebp+48h]` faults (count [e+3CCh] > 5).
template <class H> void GunRoots(H& h, u32 e, std::vector<u32>& v) {
    if (bindhot::Lo(h.VCallB(e, V_IsKind, K_Squadron))) {
        for (i32 i = 0; i < static_cast<i32>(h.U32(e + 0x3CC)); ++i)
            v.push_back(i <= 4 ? h.U32(e + 0x3D0 + 4 * i) : 0);
    } else {
        v.push_back(e);
    }
}
template <class H> void PushChildren(H& h, u32 node, std::vector<u32>& v) {
    for (u32 c = h.U32(node + 0x48); c; c = h.U32(c + 0x44)) v.push_back(c);
}

// 0x8CF350 GetGun(unit, k [, byIndex]): walk; for every gun node (IsKind 20h): left = k - (#guns so far);
//   byIndex (top >= 3 && toboolean(arg3)): first gun with [g+38Ch] == k; else the k-th gun (left <= 0).
//   Pushes thisTable[id16 [g+174h]] or nothing. EXE CRASH: Ptr 0 -> 0x8CF488.
template <class H> int GetGun(H& h) {
    const u32 e = h.ArgPtr(0);
    std::vector<u32> v;
    GunRoots(h, e, v);
    const i32 k = LuaGetInteger(h.ArgNum(1));
    bool byIndex = false;
    if (h.ArgCount() >= 3) byIndex = h.ArgBool(2);
    i32 left = k;
    for (size_t i = 0; i < v.size(); ++i) {
        const u32 node = v[i];
        PushChildren(h, node, v);
        if (!bindhot::Lo(h.VCallB(node, V_IsKind, K_Gun))) continue;
        left -= 1;
        if (byIndex) {
            if (static_cast<i32>(h.U32(node + 0x38C)) != k) continue;
        } else if (left > 0) {
            continue;
        }
        h.PushUnit(h.U16(node + 0x174));
        break;
    }
    return h.Results();
}

// 0x8CF7E0 GetGuns(unit): t = {}; same walk; t[1..] = thisTable[name of gun] for every gun node, in walk order.
template <class H> int GetGuns(H& h) {
    const u32 e = h.ArgPtr(0);
    h.NewTable();
    std::vector<u32> v;
    GunRoots(h, e, v);
    i32 idx = 1;
    for (size_t i = 0; i < v.size(); ++i) {
        const u32 node = v[i];
        PushChildren(h, node, v);
        if (bindhot::Lo(h.VCallB(node, V_IsKind, K_Gun))) h.SetIndexSelf(idx++, node);
    }
    return h.Results();
}

// 0x89BB70 KillTorpedoesFromUnit(unit): for t in list [[game+19CCh]+8] (next = [t+44h], read before the kill):
//   if IsKind(t, 2Bh) && [t+3BCh] == e: 0x926D90(t, 2). A nil unit (Ptr 0) does not crash here.
template <class H> int KillTorpedoesFromUnit(H& h) {
    const u32 e = h.ArgPtr(0);
    u32 t = h.U32(h.U32(h.U32(h.U32(kGame) + 0x19CC) + 8));
    while (t) {
        const u32 next = h.U32(t + 0x44);
        if (bindhot::Lo(h.VCallB(t, V_IsKind, K_Torpedo)) && h.U32(t + 0x3BC) == e) h.Call(F_KillEntity, t, 2u);
        t = next;
    }
    return h.Results();
}

// 0x897A50 SetInvincible(unit, v): f = isboolean(arg2) ? (toboolean ? [D7A24C] (1.0) : 0.0) : float(tonumber(arg2));
//   [vt+0F4h](e, f). EXE CRASH: Ptr 0 -> 0x897C55.
template <class H> int SetInvincible(H& h) {
    const u32 e = h.ArgPtr(0);
    float f;
    if (h.ArgType(1) == T_Bool) f = h.ArgBool(1) ? h.F32(kOne) : 0.0f;
    else f = static_cast<float>(h.ArgNum(1));
    h.VCallVF(e, V_SetInvuln, f);
    return h.Results();
}

// 0x8A6490 UnitSetFireStance(unit, n): 0x71BE80([vt+114h](e), GetInteger(arg2)). EXE CRASH: Ptr 0 -> 0x8A65A9.
template <class H> int UnitSetFireStance(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 d = h.VCall0(e, V_Director);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    h.Call(F_SetFireStance, d, u32(n));
    return h.Results();
}

// 0x89EEE0 ShipSetTorpedoStock(unit, n): 0x81F8B0(e, GetInteger(arg2))
template <class H> int ShipSetTorpedoStock(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    h.Call(F_SetTorpStock, e, u32(n));
    return h.Results();
}

// 0x8AFBD0 EnableInput(b): InputManager::SetContextLevel(mgr, 1Eh, b ? 0 : 5)
template <class H> int EnableInput(H& h) {
    const u32 level = h.ArgBool(0) ? 0u : 5u;
    const u32 mgr = h.Call0(F_InputMgr);
    h.Call(F_SetCtxLevel, mgr, 0x1Eu, level);
    return h.Results();
}

// 0x8CBAD0 ForceEnableInput(n, b): b ? 0x8CA7B0(game, GetInteger(n)) : set<int>(game+5B0h).insert(GetInteger(n))
template <class H> int ForceEnableInput(H& h) {
    const bool b = h.ArgBool(1);
    const i32 n = LuaGetInteger(h.ArgNum(0));
    const u32 g = h.U32(kGame);
    if (b) h.Call(F_ForceInputOn, g, u32(n));
    else h.TreeInsertInt(F_IntSetInsert, g + 0x5B0, n);
    return h.Results();
}

}  // namespace luabinding

#include "lua_binding_more.h"   // turn 2: batch of short bindings (same namespace / H)
#include "lua_spawn.h"          // turn 3: Spawn 0x944680 + RingPoints/LineSearch/ClearMaskInSphere/RaySphere/Length
#include "lua_binding_t3.h"     // turn 3: batch D
#include "lua_binding_t4.h"     // turn 4: groups sess/movcam/cam/stl/ent/misc/wpn (defines LUABINDING_LIST_MORE)

namespace luabinding {
// ---------------------------------------------------------------- table
// id order = harness order (BINDS in test\lb_harness.py); name, exe entry (luaL_Reg table 0xE0B7B8, slot = entry + 4)
#define LUABINDING_LIST(X)                                                                                            \
    X(GameTime, 0x8A9320) X(GetPosition, 0x8A7B00) X(GetRotation, 0x8A7E60) X(GetEntitySpeed, 0x8C0820)               \
    X(Kill, 0x8AC5C0) X(AddDamage, 0x88E000) X(GetGun, 0x8CF350) X(GetGuns, 0x8CF7E0)                                 \
    X(KillTorpedoesFromUnit, 0x89BB70) X(SetInvincible, 0x897A50) X(UnitSetFireStance, 0x8A6490)                      \
    X(ShipSetTorpedoStock, 0x89EEE0) X(EnableInput, 0x8AFBD0) X(ForceEnableInput, 0x8CBAD0)                           \
    /* turn 2 */                                                                                                      \
    X(Dump, 0x88BF20) X(UnlockAllMission, 0x88D000) X(Region, 0x8C7D20) X(ShowHideSupportManager, 0x88CA70)           \
    X(MovCam_ResetSpeedLimits, 0x8B6ED0) X(GetPlayerActWeapon, 0x8BE2F0) X(Objectives_ClientRefresh, 0x8BDEC0)       \
    X(Loading_Finish, 0x8C77F0) X(RemoveWrecks, 0x8970B0) X(IsLimboGuiActive, 0x8AB6F0) X(KillBullets, 0x8AE2F0)     \
    X(GetMapCursorPos, 0x8BFEE0) X(SetDeviceReloadTimeMul, 0x8C14B0) X(HideUnitHP, 0x8C1F50)                          \
    X(AISetDefendResourcePercent, 0xA37D50) X(SetRainDropNumPercent, 0x8C7F50) X(Camera_SetShakeDecay, 0x8B84C0)      \
    X(Music_Control_Suspend, 0x8C4ED0) X(TempAddFloatsam, 0x8C5B80) X(SquadronEnablePlayerTakeoff, 0x8A0360)          \
    X(DisbandFormation, 0x89A020) X(LandConvoyStop, 0x8956E0) X(LeaveFormation, 0x899EB0)                             \
    X(ExplodeToParts, 0x88E1B0) X(GetShipSpeed, 0x890EF0) X(IsLandingTrafficActive, 0x89AF40)                         \
    X(SetPlanePowerControl, 0x89DEB0) X(SquadronSetOldStyleBombing, 0x89EA00) X(DeleteScript, 0x898AC0)               \
    X(GetAirbaseOrders, 0x8AE760) X(NavigatorSetTorpedoEvasion, 0x8A3CD0) X(SetRepairEffectivity, 0x8AD8D0)           \
    X(SquadronSetDropAllBombPercent, 0x8A1F40) X(HackSensitiveUnit, 0x8CBEB0)                                         \
    X(SquadronEnableVehicleAvoidance, 0x8A0000) X(SquadronEnableGunfireAvoidance, 0x8A01B0)                           \
    X(SetThinkDelay, 0x898150) X(SetSubmarineDepthLevel, 0x893F40) X(PilotStop, 0x8A7780)                             \
    X(PilotClearOrders, 0x8A7940) X(AAEnable, 0x89C740) X(PlaneSetGunfire, 0x89E050) X(SetCrewLevel, 0x894F20)        \
    X(HideScoreDisplay, 0x8C24B0) X(SetAirBaseSlotCount, 0x8963E0) X(RemoveShipyardStock, 0x896EE0)                  \
    X(SquadronSetTravelSpeed, 0x8A0630) X(SquadronSetAttackAlt, 0x8A22B0) X(SquadronSetReleaseAlt, 0x8A24E0)          \
    X(SetCheatTurbo, 0x8A62A0) X(GetControlFactor, 0x88EDC0) X(SetControlFactor, 0x88EB50) X(SetThink, 0x897FB0)      \
    X(RemoveWatch, 0x88D560) X(SetSky, 0x8C49A0) X(RemoveTempAddedStuff, 0x8C5E20)                                    \
    X(ForceMapCursorPos, 0x8C0070) X(FakePing, 0x8C0F90) X(UnitGetAttackTarget, 0x8A6DE0) X(FindEntityByID, 0x8990B0)   \
    X(GetSquadTorpedoes, 0x8BEF80) X(MovCam_HandMode_Deck, 0x8B2FE0) X(Scoring_AddPartyLoss, 0x8C3FE0)                \
    /* turn 3 */                                                                                                      \
    X(Spawn, 0x944680) X(dprintf, 0x8C7E10) X(ScoringClearAllMissionsScore, 0x8D2D60) X(CountdownCancel, 0x8B19A0)     \
    X(NavigatorMoveToPos, 0x8A2BC0) X(NavigatorMoveToRange, 0x8A2F20) X(PilotLand, 0x8A47B0)                          \
    X(NavigatorAttackMove, 0x8A30D0) X(PilotBomb, 0x8A4F00) X(Order, 0x89A660) X(GetRoleOwner, 0x8ABF90)              \
    X(DoFileOutsideMPAK, 0x88BD20) X(MissionNarrativePlayer, 0x8B13E0) X(SetRepairLevel, 0x8AD150)                    \
    X(GetBounding, 0x89B4E0) X(RemoveTrigger, 0x8C5FD0) X(Scoring_GetShipScore, 0x8BA350) X(GetLeaks, 0x8918D0)       \
    X(SetGuiName, 0x8A8F90) X(EnableMessages, 0x8CFE40) X(Scoring_AddActionScore, 0x8B9E90)                           \
    X(Scoring_SetCommandScore, 0x8BAE70) X(Random, 0x88C160) X(FindEntity, 0x898E30) X(SetAchievements, 0x8BC740)    \
    X(StartVehicleAnim, 0x8C2E00) X(MovCam_TompiMode, 0x8B5DF0) X(HitTarget, 0x892F70)                               \
    X(AISetSpawnSceneUnitsWeightMul, 0xA37EB0) X(GetRawText, 0x8CA450) X(SetGUIHighlight, 0x8CA1F0)                  \
    LUABINDING_LIST_MORE(X)
#ifndef LUABINDING_LIST_MORE
#define LUABINDING_LIST_MORE(X)
#endif

struct Entry { const char* name; u32 addr; };
#define LUABINDING_ENTRY(n, a) {#n, a},
constexpr Entry kTable[] = {LUABINDING_LIST(LUABINDING_ENTRY)};
#undef LUABINDING_ENTRY
constexpr int kCount = static_cast<int>(sizeof kTable / sizeof kTable[0]);

template <class H> using BindFn = int (*)(H&);
#define LUABINDING_FN(n, a) &n<H>,
template <class H> constexpr BindFn<H> kFns[] = {LUABINDING_LIST(LUABINDING_FN)};
#undef LUABINDING_FN

template <class H> int Run(int id, H& h) { return (id >= 0 && id < kCount) ? kFns<H>[id](h) : 0; }
}  // namespace luabinding