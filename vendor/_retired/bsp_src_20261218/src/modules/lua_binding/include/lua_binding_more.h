// lua_binding, turn 2 (claude3, port_lua_binding_1211, 11/12/2026): batch of short exe Lua bindings, translated 1:1
// from the machine code (python capstone, MOD\agents\claude3\port_lua_binding_1211\asm\<addr>.txt). CHUA THU in game.
// Included by lua_binding_core.h (same namespace, same H). All bindings: `int __fastcall f(lua_State*)`, plain `ret`.
//
// Extra H interface used here (on top of lua_binding_core.h):
//   u32 ArgStr(k)          GetString 0xB662B0 = lua_tolstring(k) (non-string -> 0)
//   void StrOrCrash(p)     the exe builds a NativeString from p (0x41E870 strlen) -> p == 0 faults there; the host must
//                          stop the same way (harness: fault; DLL: let it fault / luaL_error; native: luaL_error + log)
//   void W8/W32(a, v), WF(a, f)   memory writes (field stores of the binding)
//   u32 E(fn, ecx, {a..})  engine call; per-function convention in kEng[] below (ecx unused when !thiscall). Logical
//                          arguments: 'i' dword, 'b' low byte, 'f' float bits, 's' char* (may be 0), 'n' NativeString*
//                          built from a char*, 'N' NativeString passed BY VALUE (callee frees it), 'o' LuaObject of Lua
//                          argument k passed by value (0x14 bytes), 'T' 0x18-byte CommandTarget given as 6 dwords
//                          (exe passes its address), 'po' out pointer (ignored), 'pk' pointer to a dword key (the key).
//                          A register argument (dl) is given first.
//   u32 EOut(fn, ecx, u32* a, n)   same, out arguments ('pf' float*, 'pi' int*) come back in a[]
//   u32 V(o, slot, {a..}) / VOut(o, slot, a, n)   thiscall through the vtable, same argument kinds (kVSlot[])
//   PushBool(b) (exe PushBoolean 0xB66450 tests the low byte), PushInt(i) (0xB664B0 fild), PushStr(p) (0xB66710:
//   lua_pushstring, NULL -> nil), PushNil()
#pragma once

namespace luabinding {
using bindhot::BitsOf;
using bindhot::FloatBits;
using bindhot::Lo;

// ---- globals
constexpr u32 kGui = 0xE198C4;            // InGameInterface*
constexpr u32 kPleaseWait = 0xE19698;     // PleaseWaitScreen*
constexpr u32 kDialogMgr = 0xF8BBCC;      // StreamedDialogManager*
constexpr u32 kRain = 0xF8BBD8;           // weather: [[F8BBD8]+78h]+70h = rain drop percent
constexpr u32 kListenerMgr2 = 0xF8A0C4;   // HackSensitiveUnit: set at +1A4h
constexpr u32 kReloadMul = 0xE08178;      // SetDeviceReloadTimeMul: float
constexpr u32 kDefendPct = 0xF8A8BC;      // AISetDefendResourcePercent: float[mode]
constexpr u32 kWeaponNames = 0xE0CFC4;    // GetPlayerActWeapon: const char*[]
constexpr u32 kZeroVec = 0xF87574;        // PilotStop/PilotClearOrders: target position (3 floats)
constexpr u32 kCmdStop = 0xE08F88, kCmdClearOrders = 0xE08F08;   // command descriptors

// ---- engine functions (convention, see kEng)
constexpr u32 F_UserRegion = 0x439100, F_ToggleTactical = 0x68C0B0, F_MovCamResetSpeed = 0x5CB970,
              F_RebuildObjectives = 0x627960, F_DefaultStrings = 0x626C50, F_PleaseWaitHide = 0x60D3E0,
              F_SetCinematic = 0x4CD0F0, F_HideUnitHP = 0x52B570, F_AiModeIndex = 0x9FFC80, F_RainSetDrop = 0x8003B0,
              F_ShakeDecay = 0x42A9A0, F_DialogChannel = 0xA77840, F_GroupSnapshot = 0x77CA60, F_ConvoyStop = 0x741130,
              F_GroupRelease = 0x77C980, F_PartsObject = 0x80E490, F_DetachParts = 0x935C70, F_AirOpsBlock2 = 0x6BCD20,
              F_TorpAvoid = 0x835940, F_TempFloatsam = 0x4A5F30, F_PtrSetInsert = 0x8CAEE0, F_SubDepth = 0x8528B0,
              F_IssueCommand = 0x77D600, F_SubKind4 = 0x71E050, F_SkillOfLevel = 0x6E6210, F_HideScore = 0x52B900,
              F_ResizeSlots = 0x6C7E20, F_ConsumeStock = 0x8457E0, F_SetThinkName = 0x88A330, F_WatchRemove = 0x9222E0,
              F_ReplaceSky = 0xBBDF60, F_TrafficRemoveTemp = 0x49DE90;
// ---- vtable slots
constexpr u32 V_LandingTraffic = 0x210, V_SetSkill = 0x128, V_GetCtrlFactor = 0x1A4, V_SetCtrlFactor = 0x1A0;

struct EngSpec { u32 fn; bool thiscall; const char* args; int pop; const char* ret; };
// convention table (checked by the harness: callee `ret N`, ESP after the binding returns)
constexpr EngSpec kEng[] = {
    {F_UserRegion, false, "", 0, "char*"},          {F_ToggleTactical, true, "i", 4, "void"},
    {F_MovCamResetSpeed, true, "", 0, "void"},      {F_RebuildObjectives, false, "", 0, "void"},
    {F_DefaultStrings, false, "", 0, "void"},       {F_PleaseWaitHide, true, "", 0, "void"},
    {F_SetCinematic, true, "iii", 12, "void"},      {F_HideUnitHP, true, "i", 4, "void"},
    {F_AiModeIndex, false, "", 0, "int"},           {F_RainSetDrop, false, "f", 4, "void"},
    {F_ShakeDecay, true, "f", 4, "void"},           {F_DialogChannel, true, "ii", 8, "void"},
    {F_GroupSnapshot, true, "", 0, "void"},         {F_ConvoyStop, true, "", 0, "void"},
    {F_GroupRelease, true, "i", 4, "void"},         {F_PartsObject, true, "", 0, "ptr"},
    {F_DetachParts, true, "", 0, "void"},           {F_AirOpsBlock2, true, "dl", 0, "ptr"},
    {F_TorpAvoid, true, "i", 4, "void"},            {F_TempFloatsam, true, "o", 0x14, "void"},
    {F_PtrSetInsert, true, "po pk", 8, "pair*"},    {F_SubDepth, true, "i", 4, "void"},
    {F_IssueCommand, true, "i T i", 12, "void"},    {F_SubKind4, true, "b", 4, "void"},
    {F_SkillOfLevel, true, "", 0, "int"},           {F_HideScore, true, "ii", 8, "void"},
    {F_ResizeSlots, true, "i", 4, "void"},          {F_ConsumeStock, true, "ii", 8, "void"},
    {F_SetThinkName, true, "s", 4, "void"},         {F_WatchRemove, true, "N", 8, "void"},
    {F_ReplaceSky, true, "n", 4, "void"},           {F_TrafficRemoveTemp, true, "n", 4, "void"},
};
struct VSlotSpec { u32 slot; const char* args; int pop; const char* ret; };
constexpr VSlotSpec kVSlot[] = {
    {V_LandingTraffic, "", 0, "bool"}, {V_SetSkill, "i", 4, "void"},
    {V_GetCtrlFactor, "n i pf", 12, "void"}, {V_SetCtrlFactor, "n i f", 12, "void"},
};

// ================================================================ batch A: no argument / globals only
// 0x88BF20 Dump(): no call frame at all; builds and frees "luaMW_Dump failed:", returns 0.
template <class H> int Dump(H&) { return 0; }

// 0x88D000 UnlockAllMission(): empty body (call frame only).
template <class H> int UnlockAllMission(H& h) { return h.Results(); }

// 0x8C7D20 Region(): pushstring(Win32_GetUserGeographyRegion 0x439100())
template <class H> int Region(H& h) {
    h.PushStr(h.E(F_UserRegion, 0));
    return h.Results();
}

// 0x88CA70 ShowHideSupportManager(): 0x68C0B0([E198C4], 0)
template <class H> int ShowHideSupportManager(H& h) {
    h.E(F_ToggleTactical, h.U32(kGui), {0u});
    return h.Results();
}

// 0x8B6ED0 MovCam_ResetSpeedLimits(): 0x5CB970([[E198C4]+98h])
template <class H> int MovCam_ResetSpeedLimits(H& h) {
    h.E(F_MovCamResetSpeed, h.U32(h.U32(kGui) + 0x98));
    return h.Results();
}

// 0x8BE2F0 GetPlayerActWeapon(): pushstring([E0CFC4 + 4 * [[[E198C4]+50h]+44h]])  (index not checked)
template <class H> int GetPlayerActWeapon(H& h) {
    const u32 i = h.U32(h.U32(h.U32(kGui) + 0x50) + 0x44);
    h.PushStr(h.U32(kWeaponNames + i * 4));
    return h.Results();
}

// 0x8BDEC0 Objectives_ClientRefresh(): if byte [g+218Ch] == 0 && [g+1FE4h] == 1: 0x627960(); 0x626C50()
template <class H> int Objectives_ClientRefresh(H& h) {
    const u32 g = h.U32(kGame);
    if (h.U8(g + 0x218C) == 0 && h.U32(g + 0x1FE4) == 1) {
        h.E(F_RebuildObjectives, 0);
        h.E(F_DefaultStrings, 0);
    }
    return h.Results();
}

// 0x8C77F0 Loading_Finish(): if int [g+644h] <= 0: PleaseWaitScreen_Hide([E19698]); Game_SetCinematicMode(g, 0, 0, 1)
template <class H> int Loading_Finish(H& h) {
    if (static_cast<i32>(h.U32(h.U32(kGame) + 0x644)) <= 0) {
        h.E(F_PleaseWaitHide, h.U32(kPleaseWait));
        h.E(F_SetCinematic, h.U32(kGame), {0u, 0u, 1u});
    }
    return h.Results();
}

// 0x8970B0 RemoveWrecks(): for n = [[g+19CCh]+43Ch]; n; n = [n+4]: MissionEntity_Kill([n+8], 1)
template <class H> int RemoveWrecks(H& h) {
    for (u32 n = h.U32(h.U32(h.U32(kGame) + 0x19CC) + 0x43C); n;) {
        h.E(F_KillEntity, h.U32(n + 8), {1u});
        n = h.U32(n + 4);
    }
    return h.Results();
}

// 0x8AB6F0 IsLimboGuiActive(): p = [E198C4]; pushboolean(p && [p+E8h] && byte [[p+E8h]+4] != 0)
template <class H> int IsLimboGuiActive(H& h) {
    bool b = false;
    const u32 p = h.U32(kGui);
    if (p) {
        const u32 q = h.U32(p + 0xE8);
        if (q) b = h.U8(q + 4) != 0;
    }
    h.PushBool(b);
    return h.Results();
}

// 0x8AE2F0 KillBullets(): for s = [[[g+19CCh]+4]]; s; s = [s+38h]: IsKind 29h/2Ah/2Bh -> MissionEntity_Kill(s, 0)
template <class H> int KillBullets(H& h) {
    for (u32 s = h.U32(h.U32(h.U32(h.U32(kGame) + 0x19CC) + 4)); s; s = h.U32(s + 0x38)) {
        if (Lo(h.VCallB(s, V_IsKind, 0x29)) || Lo(h.VCallB(s, V_IsKind, 0x2A)) || Lo(h.VCallB(s, V_IsKind, 0x2B)))
            h.E(F_KillEntity, s, {0u});
    }
    return h.Results();
}

// 0x8BFEE0 GetMapCursorPos(): t = {}; a = [[E198C4]+54h]; t.x,y,z = [a+554h], 0.0, [a+558h]
template <class H> int GetMapCursorPos(H& h) {
    h.NewTable();
    const u32 a = h.U32(h.U32(kGui) + 0x54);
    const float v[3] = {h.F32(a + 0x554), 0.0f, h.F32(a + 0x558)};
    h.SetVec(v);
    return h.Results();
}

// 0x8C14B0 SetDeviceReloadTimeMul(x): float [E08178] = x
template <class H> int SetDeviceReloadTimeMul(H& h) {
    h.WF(kReloadMul, static_cast<float>(h.ArgNum(0)));
    return h.Results();
}

// 0x8C1F50 HideUnitHP([n]): n = top > 0 ? GetInteger(arg1) : 0; HudCounters_SendHideUnitHP([[E198C4]+C8h], n)
template <class H> int HideUnitHP(H& h) {
    i32 n = 0;
    if (h.ArgCount() > 0) n = LuaGetInteger(h.ArgNum(0));
    h.E(F_HideUnitHP, h.U32(h.U32(kGui) + 0xC8), {u32(n)});
    return h.Results();
}

// 0xA37D50 AISetDefendResourcePercent(x): i = Ai_EffectiveGameModeIndex(); f = float(x) clamped to [0, 1]
//   (x87: 0 <= f or NaN -> SSE: f > 1 -> 1.0 [D7A24C]); float [F8A8BC + 4i] = f   (i not range checked)
template <class H> int AISetDefendResourcePercent(H& h) {
    const u32 i = h.E(F_AiModeIndex, 0);
    const float x = static_cast<float>(h.ArgNum(0));
    float r = x;
    if (x < 0.0f) r = 0.0f;
    else if (x > 1.0f) r = h.F32(kOne);
    h.W32(kDefendPct + 4 * i, BitsOf(r));
    return h.Results();
}

// 0x8C7F50 SetRainDropNumPercent(x): q = float(float(x) / 100.0) (x87 fdiv, PC of the thread);
//   Rain_SetDropNumPercent(q); float [[[F8BBD8]+78h]+70h] = q.
//   NB the exe stores q, not x: after `push ecx` the `fstp dword [esp+14h]` overwrites the local that held x
//   ([esp+10h] before the push), and the final `fld dword [esp+10h]` (after the callee's ret 4) reloads q.
template <class H> int SetRainDropNumPercent(H& h) {
    const float f = static_cast<float>(h.ArgNum(0));
    const float q = bindhot::X87DivF(f, 100.0f, h.Pc53());
    h.E(F_RainSetDrop, 0, {BitsOf(q)});
    h.WF(h.U32(h.U32(kRain) + 0x78) + 0x70, q);
    return h.Results();
}

// 0x8B84C0 Camera_SetShakeDecay(x): 0x42A9A0([g+1ED4h], float(x))
template <class H> int Camera_SetShakeDecay(H& h) {
    const u32 c = h.U32(h.U32(kGame) + 0x1ED4);
    h.E(F_ShakeDecay, c, {BitsOf(static_cast<float>(h.ArgNum(0)))});
    return h.Results();
}

// 0x8C4ED0 Music_Control_Suspend(b): StreamedDialogManager_SetChannelByte4E([F8BBCC], 0, toboolean(arg1))
template <class H> int Music_Control_Suspend(H& h) {
    const u32 m = h.U32(kDialogMgr);
    h.E(F_DialogChannel, m, {0u, h.ArgBool(0) ? 1u : 0u});
    return h.Results();
}

// 0x8C5B80 TempAddFloatsam(t): BuoyField_TempAddFloatsam([g+21D0h], <LuaObject arg1 by value>)
template <class H> int TempAddFloatsam(H& h) {
    h.E(F_TempFloatsam, h.U32(h.U32(kGame) + 0x21D0), {0u});
    return h.Results();
}

// ================================================================ batch B: unit argument
// 0x8A0360 SquadronEnablePlayerTakeoff(unit): byte [e+360h] = 1          EXE CRASH: Ptr 0 -> write [360h]
template <class H> int SquadronEnablePlayerTakeoff(H& h) {
    h.W8(h.ArgPtr(0) + 0x360, 1);
    return h.Results();
}
// 0x89A020 DisbandFormation(unit): UnitGroup_SnapshotMembers(e)
template <class H> int DisbandFormation(H& h) {
    h.E(F_GroupSnapshot, h.ArgPtr(0));
    return h.Results();
}
// 0x8956E0 LandConvoyStop(unit): 0x741130(e)
template <class H> int LandConvoyStop(H& h) {
    h.E(F_ConvoyStop, h.ArgPtr(0));
    return h.Results();
}
// 0x899EB0 LeaveFormation(unit): UnitGroup_ReleaseMember(e, 0)
template <class H> int LeaveFormation(H& h) {
    h.E(F_GroupRelease, h.ArgPtr(0), {0u});
    return h.Results();
}
// 0x88E1B0 ExplodeToParts(unit): UnitParts_DetachAllLiveParts(UnitInstance_GetPartsObject(e))
template <class H> int ExplodeToParts(H& h) {
    const u32 p = h.E(F_PartsObject, h.ArgPtr(0));
    h.E(F_DetachParts, p);
    return h.Results();
}
// 0x890EF0 GetShipSpeed(unit): pushnumber(float([vt+38h](e))) -- same code as GetEntitySpeed. EXE CRASH: Ptr 0.
template <class H> int GetShipSpeed(H& h) { return GetEntitySpeed(h); }

// 0x89AF40 IsLandingTrafficActive(unit): pushboolean(low byte of [vt+210h](e))
template <class H> int IsLandingTrafficActive(H& h) {
    const u32 e = h.ArgPtr(0);
    h.PushBool(Lo(h.V(e, V_LandingTraffic)));
    return h.Results();
}
// 0x89DEB0 SetPlanePowerControl(unit, x): float [e+9A4h] = x
template <class H> int SetPlanePowerControl(H& h) {
    const u32 e = h.ArgPtr(0);
    h.WF(e + 0x9A4, static_cast<float>(h.ArgNum(1)));
    return h.Results();
}
// 0x89EA00 SquadronSetOldStyleBombing(unit, b): byte [e+3A8h] = toboolean(arg2)
template <class H> int SquadronSetOldStyleBombing(H& h) {
    const u32 e = h.ArgPtr(0);
    h.W8(e + 0x3A8, h.ArgBool(1) ? 1 : 0);
    return h.Results();
}
// 0x898AC0 DeleteScript(unit): byte [e+5Eh] != 0 -> return 0 (no ResultCount); else MissionEntity_Kill(e, 2)
template <class H> int DeleteScript(H& h) {
    const u32 e = h.ArgPtr(0);
    if (h.U8(e + 0x5E) != 0) return 0;
    h.E(F_KillEntity, e, {2u});
    return h.Results();
}
// 0x8AE760 GetAirbaseOrders(unit): b = AirOps_GetBlock(e, dl = 0); push bool byte [b+E0h], bool byte [b+E1h], int [b+E4h]
template <class H> int GetAirbaseOrders(H& h) {
    const u32 b = h.E(F_AirOpsBlock2, h.ArgPtr(0), {0u});
    h.PushBool(h.U8(b + 0xE0) != 0);
    h.PushBool(h.U8(b + 0xE1) != 0);
    h.PushInt(static_cast<i32>(h.U32(b + 0xE4)));
    return h.Results();
}
// 0x8A3CD0 NavigatorSetTorpedoEvasion(unit, b): WeaponDirector_SendTorpedoAvoidanceMessage([e+738h], toboolean(arg2))
template <class H> int NavigatorSetTorpedoEvasion(H& h) {
    const u32 d = h.U32(h.ArgPtr(0) + 0x738);
    h.E(F_TorpAvoid, d, {h.ArgBool(1) ? 1u : 0u});
    return h.Results();
}
// 0x8AD8D0 SetRepairEffectivity(unit, x): float [e+A48h] = x
template <class H> int SetRepairEffectivity(H& h) {
    const u32 e = h.ArgPtr(0);
    h.WF(e + 0xA48, static_cast<float>(h.ArgNum(1)));
    return h.Results();
}
// 0x8A1F40 SquadronSetDropAllBombPercent(unit, x): float [e+390h] = x
template <class H> int SquadronSetDropAllBombPercent(H& h) {
    const u32 e = h.ArgPtr(0);
    h.WF(e + 0x390, static_cast<float>(h.ArgNum(1)));
    return h.Results();
}
// 0x8CBEB0 HackSensitiveUnit(unit): std::set<Entity*>([F8A0C4]+1A4h).insert(e)  (0x8CAEE0(&out, &key) ret 8)
template <class H> int HackSensitiveUnit(H& h) {
    const u32 e = h.ArgPtr(0);
    h.E(F_PtrSetInsert, h.U32(kListenerMgr2) + 0x1A4, {0u, e});
    return h.Results();
}
// 0x8A0000 SquadronEnableVehicleAvoidance(unit, b): [e+3A4h] = b ? v | 2 : v & 0xFD (and eax, imm32: clears 8..31)
template <class H> int SquadronEnableVehicleAvoidance(H& h) {
    const u32 e = h.ArgPtr(0);
    const bool b = h.ArgBool(1);
    const u32 v = h.U32(e + 0x3A4);
    h.W32(e + 0x3A4, b ? (v | 2u) : (v & 0xFDu));
    return h.Results();
}
// 0x8A01B0 SquadronEnableGunfireAvoidance(unit, b): same with bit 4 (and 0xFB)
template <class H> int SquadronEnableGunfireAvoidance(H& h) {
    const u32 e = h.ArgPtr(0);
    const bool b = h.ArgBool(1);
    const u32 v = h.U32(e + 0x3A4);
    h.W32(e + 0x3A4, b ? (v | 4u) : (v & 0xFBu));
    return h.Results();
}
// 0x898150 SetThinkDelay(unit, x): f = float(x); f = f > 0.5 ? f : 0.5 (x87 fcomi: NaN -> 0.5);
//   float [e+1E0h] = f; byte [e+1DCh] = 1
template <class H> int SetThinkDelay(H& h) {
    const u32 e = h.ArgPtr(0);
    const float x = static_cast<float>(h.ArgNum(1));
    const float d = x > 0.5f ? x : h.F32(0xCE3800);
    h.WF(e + 0x1E0, d);
    h.W8(e + 0x1DC, 1);
    return h.Results();
}
// 0x893F40 SetSubmarineDepthLevel(unit, n): if ([e+122Ch] == 2 || [e+1214h] == 0) && n == 1: n = 0;
//   SubmarineUnit_SetDepthLevel(e, n)
template <class H> int SetSubmarineDepthLevel(H& h) {
    const u32 e = h.ArgPtr(0);
    i32 n = LuaGetInteger(h.ArgNum(1));
    if ((h.U32(e + 0x122C) == 2 || h.U32(e + 0x1214) == 0) && n == 1) n = 0;
    h.E(F_SubDepth, e, {u32(n)});
    return h.Results();
}
// 0x8A7780 PilotStop(unit) / 0x8A7940 PilotClearOrders(unit): Entity_IssueCommand(e, cmd, &target, 1) with
//   target = {word 0, word 0, dword 0, float [F87574], [F87578], [F8757C], float 0.0}
template <class H> int PilotCommandZero(H& h, u32 cmd) {
    const u32 e = h.ArgPtr(0);
    const u32 x = h.U32(kZeroVec), y = h.U32(kZeroVec + 4), z = h.U32(kZeroVec + 8);
    h.E(F_IssueCommand, e, {cmd, 0u, 0u, x, y, z, 0u, 1u});
    return h.Results();
}
template <class H> int PilotStop(H& h) { return PilotCommandZero(h, kCmdStop); }
template <class H> int PilotClearOrders(H& h) { return PilotCommandZero(h, kCmdClearOrders); }

// 0x89C740 AAEnable(unit, b): d = [vt+114h](e); if d: WeaponDirector_SendSubKind4Message(d, toboolean(arg2))
template <class H> int AAEnable(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 d = h.VCall0(e, V_Director);
    const bool b = h.ArgBool(1);
    if (d) h.E(F_SubKind4, d, {b ? 1u : 0u});
    return h.Results();
}
// 0x89E050 PlaneSetGunfire(unit, b): e = squadron (IsKind 18h) ? [e+3D0h] : (IsKind 0Fh ? e : skip);
//   if e: byte [e+9B0h] = b ? 1 : -1.  Ptr 0 does not crash (checked first).
template <class H> int PlaneSetGunfire(H& h) {
    u32 e = h.ArgPtr(0);
    if (!e) return h.Results();
    if (Lo(h.VCallB(e, V_IsKind, K_Squadron))) e = h.U32(e + 0x3D0);
    else if (!Lo(h.VCallB(e, V_IsKind, 0x0F))) return h.Results();
    if (!e) return h.Results();
    h.W8(e + 0x9B0, h.ArgBool(1) ? 1 : 0xFF);
    return h.Results();
}
// 0x894F20 SetCrewLevel(unit, n): [vt+128h](e, Skill_FromCrewLevel(ecx = GetInteger(arg2)))
template <class H> int SetCrewLevel(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    const u32 s = h.E(F_SkillOfLevel, u32(n));
    h.V(e, V_SetSkill, {s});
    return h.Results();
}
// 0x8C24B0 HideScoreDisplay(a, b): HudCounters_SendHideScore([[E198C4]+C8h], GetInteger(arg1), GetInteger(arg2))
template <class H> int HideScoreDisplay(H& h) {
    const i32 b = LuaGetInteger(h.ArgNum(1));
    const i32 a = LuaGetInteger(h.ArgNum(0));
    h.E(F_HideScore, h.U32(h.U32(kGui) + 0xC8), {u32(a), u32(b)});
    return h.Results();
}
// 0x8963E0 SetAirBaseSlotCount(unit, n): AirOps_ResizeSlots(AirOps_GetBlock(e, dl = 0), GetInteger(arg2))
template <class H> int SetAirBaseSlotCount(H& h) {
    const u32 b = h.E(F_AirOpsBlock2, h.ArgPtr(0), {0u});
    const i32 n = LuaGetInteger(h.ArgNum(1));
    h.E(F_ResizeSlots, b, {u32(n)});
    return h.Results();
}
// 0x896EE0 RemoveShipyardStock(unit, a, b): Shipyard_ConsumeStock(e, GetInteger(arg2), GetInteger(arg3))
template <class H> int RemoveShipyardStock(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 a = LuaGetInteger(h.ArgNum(1));
    const i32 b = LuaGetInteger(h.ArgNum(2));
    h.E(F_ConsumeStock, e, {u32(a), u32(b)});
    return h.Results();
}
// 0x8A0630 SquadronSetTravelSpeed / 0x8A22B0 SquadronSetAttackAlt / 0x8A24E0 SquadronSetReleaseAlt (unit, x [, b]):
//   f = float(x); flag = top == 3 ? toboolean(arg3) : 0; [e+o05] = 0.5f; byte [e+oFlag] = flag; [e+oVal] = f;
//   byte [e+oSet] = 1 (+ byte [e+3ADh] = 0 for the two altitude setters)
template <class H> int SquadronSetParam(H& h, u32 oHalf, u32 oFlag, u32 oVal, u32 oSet, bool clr3AD) {
    const u32 e = h.ArgPtr(0);
    const float f = static_cast<float>(h.ArgNum(1));
    u32 flag = 0;
    if (h.ArgCount() == 3) flag = h.ArgBool(2) ? 1 : 0;
    h.W32(e + oHalf, BitsOf(h.F32(0xCE3800)));
    h.W8(e + oFlag, flag);
    h.WF(e + oVal, f);
    h.W8(e + oSet, 1);
    if (clr3AD) h.W8(e + 0x3AD, 0);
    return h.Results();
}
template <class H> int SquadronSetTravelSpeed(H& h) { return SquadronSetParam(h, 0x388, 0x38F, 0x3A0, 0x3AC, false); }
template <class H> int SquadronSetAttackAlt(H& h) { return SquadronSetParam(h, 0x37C, 0x38C, 0x398, 0x3AA, true); }
template <class H> int SquadronSetReleaseAlt(H& h) { return SquadronSetParam(h, 0x384, 0x38E, 0x39C, 0x3AB, true); }

// 0x8A62A0 SetCheatTurbo(unit, x): f = float(x); squadron (IsKind 18h): float [m+340h] = f for members
//   m = [e+3D0h+4i], i = 0..4, stop at the first 0; else IsKind 5: float [e+340h] = f
template <class H> int SetCheatTurbo(H& h) {
    const u32 e = h.ArgPtr(0);
    const float f = static_cast<float>(h.ArgNum(1));
    if (Lo(h.VCallB(e, V_IsKind, K_Squadron))) {
        for (u32 i = 0; i <= 4; ++i) {
            const u32 m = h.U32(e + 0x3D0 + 4 * i);
            if (!m) break;
            h.WF(m + 0x340, f);
        }
    } else if (Lo(h.VCallB(e, V_IsKind, 5))) {
        h.WF(e + 0x340, f);
    }
    return h.Results();
}

// 0x88EDC0 GetControlFactor(unit, name [, i]): s = NativeString(tostring(arg2)) (NULL crashes in 0x41E870);
//   i = top == 2 ? 0 : GetInteger(arg3); [vt+1A4h](e, &s, i, &out); pushnumber(float out)
template <class H> int GetControlFactor(H& h) {
    const u32 name = h.ArgStr(1);
    h.StrOrCrash(name);
    i32 i = 0;
    if (h.ArgCount() != 2) i = LuaGetInteger(h.ArgNum(2));
    const u32 e = h.ArgPtr(0);
    u32 a[3] = {name, u32(i), 0};
    h.VOut(e, V_GetCtrlFactor, a, 3);
    h.PushFloat(FloatBits(a[2]));
    return h.Results();
}
// 0x88EB50 SetControlFactor(unit, name, [i,] x): top == 3 -> i = -1, x = arg3; else i = GetInteger(arg3), x = arg4;
//   [vt+1A0h](e, &NativeString(name), i, float(x))
template <class H> int SetControlFactor(H& h) {
    const u32 name = h.ArgStr(1);
    h.StrOrCrash(name);
    i32 i;
    float x;
    if (h.ArgCount() == 3) {
        i = -1;
        x = static_cast<float>(h.ArgNum(2));
    } else {
        i = LuaGetInteger(h.ArgNum(2));
        x = static_cast<float>(h.ArgNum(3));
    }
    const u32 e = h.ArgPtr(0);
    h.V(e, V_SetCtrlFactor, {name, u32(i), BitsOf(x)});
    return h.Results();
}
// 0x897FB0 SetThink(unit, name): Entity_SetThinkScriptName(e, tostring(arg2))   (char*, may be NULL)
template <class H> int SetThink(H& h) {
    const u32 e = h.ArgPtr(0);
    h.E(F_SetThinkName, e, {h.ArgStr(1)});
    return h.Results();
}
// 0x88D560 RemoveWatch(name): WatchRegistryRemove([g+21CCh], NativeString(name) by value)
template <class H> int RemoveWatch(H& h) {
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    h.E(F_WatchRemove, h.U32(h.U32(kGame) + 0x21CC), {s});
    return h.Results();
}
// 0x8C49A0 SetSky(name): Atmosphere_ReplaceSkyBox([g+19E8h], &NativeString(name))
template <class H> int SetSky(H& h) {
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    h.E(F_ReplaceSky, h.U32(h.U32(kGame) + 0x19E8), {s});
    return h.Results();
}
// 0x8C5E20 RemoveTempAddedStuff(name): TrafficManager_RemoveTempAdded([g+21D0h], &NativeString(name))
template <class H> int RemoveTempAddedStuff(H& h) {
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    h.E(F_TrafficRemoveTemp, h.U32(h.U32(kGame) + 0x21D0), {s});
    return h.Results();
}
// ================================================================ batch C (vectors, thisTable results, lists)
// ArgVec(k, v): LuaObject_ReadVector3 0x888760 on Lua argument k: iterates the table (lua_next), for every string key
//   "x" / "y" / "z" stores float(tonumber(value)) (later keys win). EXE: a missing key leaves the caller's stack slot
//   UNINITIALISED (garbage); the port leaves v[] as the host passes it (0 here). A non-table argument -> lua_next error.
constexpr u32 F_MapCursorReset = 0x59AD50, F_MapCursorForce = 0x59AD20, F_MapPingLocal = 0x8E2E50,
              F_CurrentCommand = 0x71BE40, F_ActiveTargetDesc = 0x71EB60, F_ResolveTarget2 = 0x521EA0,
              F_CameraIndexOfName = 0x79F400, F_MovCamEnsure = 0x5CD160, F_SetHandModeDeck = 0x7A6B90,
              F_AddPartyLoss = 0x90ED90;
constexpr u32 V_DirHasFlag = 0x48, V_DirTarget = 0x2C, V_CmdKind = 0x0C, V_TorpLive = 0x38;  // 0x38 on [t+310h]
constexpr u32 kEntLo = 0xF89A0C, kEntSplit = 0xF89A10, kEntTabLo = 0xF89A54, kEntHi = 0xF89A60, kEntTabHi = 0xF89AA8;

// 0x8C0070 ForceMapCursorPos(b | {x,y,z}): isboolean(arg1) ? (!toboolean -> 0x59AD50([[E198C4]+54h])) :
//   HudMapScreen_ForceCursorPos([[E198C4]+54h], &ReadVector3(arg1))
template <class H> int ForceMapCursorPos(H& h) {
    if (h.ArgType(0) == T_Bool) {
        if (!h.ArgBool(0)) h.E(F_MapCursorReset, h.U32(h.U32(kGui) + 0x54));
    } else {
        float v[3] = {0, 0, 0};
        h.ArgVec(0, v);
        h.E(F_MapCursorForce, h.U32(h.U32(kGui) + 0x54), {BitsOf(v[0]), BitsOf(v[1]), BitsOf(v[2])});
    }
    return h.Results();
}
// 0x8C0F90 FakePing(n, {x,y,z}): MapPing_AddLocal(ecx = GetInteger(arg1), float x, float z) ret 8
template <class H> int FakePing(H& h) {
    const i32 n = LuaGetInteger(h.ArgNum(0));
    float v[3] = {0, 0, 0};
    h.ArgVec(1, v);
    h.E(F_MapPingLocal, u32(n), {BitsOf(v[0]), BitsOf(v[2])});
    return h.Results();
}
// 0x8A6DE0 UnitGetAttackTarget(unit): d = [vt+114h](e); [vt+48h](d, 2) ? t = [vt+2Ch](d) :
//   (c = WeaponDirector_CurrentCommand(d); c && [vt+0Ch](c) in {1, 2} ? t = ResolveObject(ActiveTargetDescriptor(d))
//   : nil); t && byte [t+5Dh] == 0 ? thisTable[id16 [t+174h]] : nil.   EXE CRASH: Ptr 0, director 0.
template <class H> int UnitGetAttackTarget(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 d = h.VCall0(e, V_Director);
    u32 t = 0;
    if (Lo(h.V(d, V_DirHasFlag, {2u}))) {
        t = h.V(d, V_DirTarget);
    } else {
        const u32 c = h.E(F_CurrentCommand, d);
        if (c) {
            const u32 k = h.V(c, V_CmdKind);
            if (k == 1 || k == 2) t = h.E(F_ResolveTarget2, h.E(F_ActiveTargetDesc, d));
        }
    }
    if (t && h.U8(t + 0x5D) == 0) h.PushUnit(h.U16(t + 0x174));
    else h.PushNil();
    return h.Results();
}
// 0x8990B0 FindEntityByID(n): x = u16(GetInteger(arg1)); p = x < int [F89A10] ? [[F89A54] + 16(x - [F89A0C]) + 0Ch]
//   : [[F89AA8] + 16(x - [F89A60]) + 0Ch]; p ? thisTable[id16 [p+174h]] : nil   (no bounds check)
template <class H> int FindEntityByID(H& h) {
    const u32 x = static_cast<u32>(LuaGetInteger(h.ArgNum(0))) & 0xFFFF;
    u32 p;
    if (static_cast<i32>(x) < static_cast<i32>(h.U32(kEntSplit)))
        p = h.U32(((x - h.U32(kEntLo)) << 4) + h.U32(kEntTabLo) + 0xC);
    else
        p = h.U32(((x - h.U32(kEntHi)) << 4) + h.U32(kEntTabHi) + 0xC);
    if (p) h.PushUnit(h.U16(p + 0x174));
    else h.PushNil();
    return h.Results();
}
// 0x8BEF80 GetSquadTorpedoes(unit [, all]): t = {}; walk cnt = [L+21Ch] nodes of L = [g+19CCh] from [L+224h]
//   (next = [node], torpedo = [node+8]): if byte [t+5Eh] == 0 and ([vt+38h](t+310h) or all): if [t+3BCh] equals one
//   of the squadron's member slots i < [e+3CCh] (slot i > 4 reads as 0): t[n++] = thisTable[t]
template <class H> int GetSquadTorpedoes(H& h) {
    const u32 e = h.ArgPtr(0);
    bool all = false;
    if (h.ArgCount() == 2) all = h.ArgBool(1);
    h.NewTable();
    const u32 l = h.U32(h.U32(kGame) + 0x19CC);
    const i32 cnt = static_cast<i32>(h.U32(l + 0x21C));
    u32 node = h.U32(l + 0x224);
    i32 idx = 1;
    if (cnt > 0) {
        u32 left = static_cast<u32>(cnt);
        do {
            const u32 t = h.U32(node + 8);
            if (h.U8(t + 0x5E) == 0 && (Lo(h.V(t + 0x310, V_TorpLive)) || all)) {
                const i32 n = static_cast<i32>(h.U32(e + 0x3CC));
                const u32 owner = h.U32(t + 0x3BC);
                for (i32 i = 0; i < n; ++i) {
                    const u32 m = static_cast<u32>(i) <= 4 ? h.U32(e + 0x3D0 + 4 * i) : 0;
                    if (m == owner) {
                        h.SetIndexSelf(idx++, t);
                        break;
                    }
                }
            }
            node = h.U32(node);
        } while (--left != 0);
    }
    return h.Results();
}
// 0x8B2FE0 MovCam_HandMode_Deck(unit, i | name): i = isnumber(arg2) ? GetInteger(arg2) - 1 : isstring(arg2) ?
//   VehicleCameraArray_IndexOfName(ecx = e, edx = &NativeString(name)) : 0;
//   MovCam_SetHandModeDeck(MovCam_EnsureTarget([[E198C4]+98h]), e, i)
template <class H> int MovCam_HandMode_Deck(H& h) {
    const u32 e = h.ArgPtr(0);
    i32 i = 0;
    const int ty = h.ArgType(1);
    if (ty == 3) i = LuaGetInteger(h.ArgNum(1)) - 1;
    else if (ty == 4) i = static_cast<i32>(h.E(F_CameraIndexOfName, e, {h.ArgStr(1)}));
    const u32 c = h.E(F_MovCamEnsure, h.U32(h.U32(kGui) + 0x98));
    h.E(F_SetHandModeDeck, c, {e, u32(i)});
    return h.Results();
}
// 0x8C3FE0 Scoring_AddPartyLoss(a, name [, c]): c = top >= 3 ? GetInteger(arg3) : 1;
//   MissionScoring_AddPartyLoss([g+21A0h], GetInteger(arg1), &NativeString(name), c)
template <class H> int Scoring_AddPartyLoss(H& h) {
    i32 c = 1;
    if (h.ArgCount() >= 3) c = LuaGetInteger(h.ArgNum(2));
    const u32 s = h.ArgStr(1);
    h.StrOrCrash(s);
    const i32 a = LuaGetInteger(h.ArgNum(0));
    h.E(F_AddPartyLoss, h.U32(h.U32(kGame) + 0x21A0), {u32(a), s, u32(c)});
    return h.Results();
}
}  // namespace luabinding