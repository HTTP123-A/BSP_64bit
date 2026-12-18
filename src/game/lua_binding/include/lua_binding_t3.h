// lua_binding, turn 3 (claude3, port_lua_binding_1211, 11/12/2026): batch D of exe Lua bindings, translated 1:1 from
// the machine code (python capstone, MOD\agents\claude3\port_lua_binding_1211\asm\<addr>.txt). CHUA THU in game.
// Included by lua_binding_core.h (same namespace, same H). All bindings: `int __fastcall f(lua_State*)`, plain `ret`.
//
// Extra H interface used here (on top of lua_binding_core.h / lua_binding_more.h / lua_spawn.h):
//   bool ArgHasID(k)        unit table test of LuaObject_ReadCommandTarget 0x88A810: arg.ID ~= nil (GetByLiteral "ID",
//                           IsNil 0xB65FB0); a non-table argument is a Lua error in GetByLiteral
//   void SetIndexInt(i, v)  LuaObject_SetIntegerAtIndex 0xB665D0 on the table made by NewTable(): t[i] = v
// Argument kinds added to kEng (lua_binding_more.h): 'd' double (2 logical slots, lo first), 'pv6' out float[6].
#pragma once

namespace luabinding {
// ---- engine functions (conventions = ENG in test\lb_harness.py)
constexpr u32 F_DebugLog = 0x4254B0,            // cdecl printf-like logger (fmt, ...), caller pops
    F_ScoreMapErase = 0x7FD510,                 // STL_MissionScoreMapNode_EraseSubtree(map, root) ret 4
    F_PlayerRecordsReset = 0x916980,            // MissionPlayerRecords_Reset(records)
    F_HudCancelCountdown = 0x52AB90,            // HudCounters_CancelCountdown(hud)
    F_CountdownStop = 0x7340A0,                 // MissionCountdown_Stop(cd, float* left) ret 4
    F_BroadcastCountdownStop = 0x770940,        // Session_BroadcastCountdownStop(session = g+1EF0h)
    F_RunScript = 0xB69D40,                     // LuaStateOwner_RunScriptWithOverrides(owner, NativeString*, 0) ret 8
    F_NarrativeToPlayer = 0x734BF0,             // MissionNarrative_SendToPlayer(narr, player, NativeString*) ret 8
    F_RepairIndex = 0x81AD40,                   // RepairCategory_IndexFromName(NativeString by value) ret 8
    F_SetRepairLevel = 0x827A40,                // UnitInstance_SetRepairLevel(e, category, level) ret 8
    F_HasDropKamikaze = 0x7ED880,               // Unit_HasDropKamikazeOrdnance(e, 0) ret 4 -> al
    F_TriggerInvoke = 0x74FBB0,                 // LuaTriggerList_InvokeByName(ecx = list, edx = NativeString*) -> al
    F_SlotShipScore = 0x90C870,                 // MissionScoring_GetSlotShipScore(sc, slot, NativeString*) ret 8
    F_PartsTotal = 0x92BEB0,                    // parts object -> ST0 (total of the leak zones' capacity)
    F_SumLeakZones = 0x74E9C0,                  // LeakManager_SumLeakZones(lm = e+10D4h, float* x6) ret 18h
    F_ByteMapIndex = 0x77EDF0,                  // std::map<Entity*, u8>::operator[](&key) ret 4 -> u8*
    F_ClearWaiting = 0x96BF70,                  // WarningManager_ClearWaitingQueue(mgr)
    F_CommandByName = 0x467170,                 // CommandRegistry_FindByName(ecx = const char*) -> command*
    F_AddActionScore = 0x90F140,                // MissionScoring_AddSlotActionScore(sc, slot, NativeString*, n) ret 0Ch
    F_SetCommandScore = 0x90F230;               // MissionScoring_SetSlotCommandScore(sc, slot, NativeString*, n) ret 0Ch
constexpr u32 V_Bounding = 0x4C;                // [vt+4Ch](float out[6]) ret 4 of [[[e+360h]+160h]+0Ch]
constexpr u32 V_TriggerList = 0x60;             // Entity -> LuaTriggerList*
constexpr u32 V_SetGuiName = 0x0C;              // [vt+0Ch](NativeString*, bool) ret 8 (another class than slot 0Ch of
                                                // UnitGetAttackTarget: the harness keys it per binding, VOVR)
constexpr u32 kCmdMoveToPos = 0xE08F68, kCmdAttackMove = 0xE08F78, kCmdLand = 0xE08FA0, kCmdBombKamikaze = 0xE08F30,
              kCmdBombDive = 0xE08F28, kCmdBomb = 0xE08F20;
constexpr u32 kLogFmt = 0xD1532C;               // "[tick: %d, time: %.3f] %s"
constexpr u32 kScriptDepth = 0xE1AE84;          // DoFileOutsideMPAK: nesting counter (+1 around the run)
constexpr u32 kWarnMgr = 0xF8A0C4;              // EnableMessages: WarningManager*
constexpr double kLeakGain = 1.5;               // [CE3D78]
constexpr double kLeakScale = 10000.0;          // [CE4BD8]

// 0x88A810 LuaObject_ReadCommandTarget(out, arg) as 6 dwords:
//   arg.ID ~= nil: p = arg.Ptr; pos = [F87574..7C]; w0 = p ? 1 : 0; w2 = p ? id16 [p+174h] : 0; [+4] = p
//   else (vector):  {x,y,z} = ReadVector3(arg) (fld/fstp: SNaN quiet); byte0 = 0, byte1 = 1, w2 = 0; [+4] = 0
//   [+14h] = 0.0
template <class H> void ArgTarget(H& h, int k, u32 t[6]) {
    if (h.ArgHasID(k)) {
        const u32 p = h.ArgPtr(k);
        t[1] = p;
        t[2] = h.U32(kZeroVec);
        t[3] = h.U32(kZeroVec + 4);
        t[4] = h.U32(kZeroVec + 8);
        t[0] = p ? (1u | (static_cast<u32>(h.U16(p + 0x174)) << 16)) : 0u;
    } else {
        float v[3] = {0, 0, 0};
        h.ArgVec(k, v);
        t[0] = 0x100u;
        t[1] = 0;
        for (int i = 0; i < 3; ++i) t[2 + i] = BitsOf(spawn::QuietF(v[i]));
    }
    t[5] = 0;
}

// ================================================================ batch D
// 0x8C7E10 dprintf(s): DebugLog("[tick: %d, time: %.3f] %s", int [g+648h], double(float GameTime), tostring(arg1))
template <class H> int dprintf(H& h) {
    const double t = static_cast<double>(h.F32(kGameTime));     // fld dword / fstp qword (SNaN quiet)
    const u32 s = h.ArgStr(0);
    uint64_t b;
    std::memcpy(&b, &t, 8);
    h.E(F_DebugLog, 0, {kLogFmt, h.U32(h.U32(kGame) + 0x648), static_cast<u32>(b), static_cast<u32>(b >> 32), s});
    return h.Results();
}

// 0x8D2D60 ScoringClearAllMissionsScore(): map m = [g+6B4h] (std::map header h = [m+4]): erase(m, [h+4]);
//   [h+4] = h; [m+8] = 0; [h] = h; [h+8] = h; MissionPlayerRecords_Reset([g+21A0h])
template <class H> int ScoringClearAllMissionsScore(H& h) {
    const u32 m = h.U32(h.U32(kGame) + 0x6B4);
    h.E(F_ScoreMapErase, m, {h.U32(h.U32(m + 4) + 4)});
    const u32 hd = h.U32(m + 4);
    h.W32(hd + 4, hd);
    const u32 hd2 = h.U32(m + 4);
    h.W32(m + 8, 0);
    h.W32(hd2, hd2);
    const u32 hd3 = h.U32(m + 4);
    h.W32(hd3 + 8, hd3);
    h.E(F_PlayerRecordsReset, h.U32(h.U32(kGame) + 0x21A0));
    return h.Results();
}

// 0x8B19A0 CountdownCancel(): CancelCountdown(hud) twice (hud = [[E198C4]+C8h], re-read); left = Stop([g+21E8h]);
//   pushnumber(float left); [g+1FE4h] == 1 -> Session_BroadcastCountdownStop(g + 1EF0h)
template <class H> int CountdownCancel(H& h) {
    h.E(F_HudCancelCountdown, h.U32(h.U32(kGui) + 0xC8));
    h.E(F_HudCancelCountdown, h.U32(h.U32(kGui) + 0xC8));
    u32 a[1] = {0};
    h.EOut(F_CountdownStop, h.U32(h.U32(kGame) + 0x21E8), a, 1);
    h.PushFloat(FloatBits(a[0]));
    const u32 g = h.U32(kGame);
    const u32 st = h.U32(g + 0x1FE4);
    if (st != 0 && st == 1) h.E(F_BroadcastCountdownStop, g + 0x1EF0);
    return h.Results();
}

// 0x8A2BC0 NavigatorMoveToPos / 0x8A2F20 NavigatorMoveToRange (same body, same command E08F68h) /
// 0x8A47B0 PilotLand (E08FA0h) / 0x8A30D0 NavigatorAttackMove (E08F78h, the target is copied first):
//   Entity_IssueCommand(unit, cmd, &ReadCommandTarget(arg2), 1)
template <class H> int IssueWithTarget(H& h, u32 cmd) {
    const u32 e = h.ArgPtr(0);
    u32 t[6];
    ArgTarget(h, 1, t);
    h.E(F_IssueCommand, e, {cmd, t[0], t[1], t[2], t[3], t[4], t[5], 1u});
    return h.Results();
}
template <class H> int NavigatorMoveToPos(H& h) { return IssueWithTarget(h, kCmdMoveToPos); }
template <class H> int NavigatorMoveToRange(H& h) { return IssueWithTarget(h, kCmdMoveToPos); }
template <class H> int PilotLand(H& h) { return IssueWithTarget(h, kCmdLand); }
template <class H> int NavigatorAttackMove(H& h) { return IssueWithTarget(h, kCmdAttackMove); }

// 0x8A4F00 PilotBomb(unit, target): cmd = HasDropKamikazeOrdnance(e, 0) ? E08F30h : IsKind(e, 10h) ? E08F28h : E08F20h
template <class H> int PilotBomb(H& h) {
    const u32 e = h.ArgPtr(0);
    u32 t[6];
    ArgTarget(h, 1, t);
    u32 cmd;
    if (Lo(h.E(F_HasDropKamikaze, e, {0u}))) cmd = kCmdBombKamikaze;
    else cmd = Lo(h.VCallB(e, V_IsKind, 0x10)) ? kCmdBombDive : kCmdBomb;
    h.E(F_IssueCommand, e, {cmd, t[0], t[1], t[2], t[3], t[4], t[5], 1u});
    return h.Results();
}

// 0x89A660 Order(unit, name [, target]): cmd = CommandRegistry_FindByName(tostring(arg2)); top == 2 ? target =
//   {0, 0, [F87574..7C], 0.0} : ReadCommandTarget(arg3); Entity_IssueCommand(unit, cmd, &target, 1)
template <class H> int Order(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 cmd = h.E(F_CommandByName, 0, {h.ArgStr(1)});   // ecx = char* (may be NULL)
    u32 t[6];
    if (h.ArgCount() == 2) {
        t[0] = 0;
        t[1] = 0;
        t[2] = h.U32(kZeroVec);
        t[3] = h.U32(kZeroVec + 4);
        t[4] = h.U32(kZeroVec + 8);
        t[5] = 0;
    } else {
        ArgTarget(h, 2, t);
    }
    h.E(F_IssueCommand, e, {cmd, t[0], t[1], t[2], t[3], t[4], t[5], 1u});
    return h.Results();
}

// 0x8ABF90 GetRoleOwner(unit): t = {}; t[i] = int [e+1ACh+4(i-1)], i = 1..9
template <class H> int GetRoleOwner(H& h) {
    const u32 e = h.ArgPtr(0);
    h.NewTable();
    for (int i = 1; i <= 9; ++i) h.SetIndexInt(i, static_cast<i32>(h.U32(e + 0x1AC + 4 * (i - 1))));
    return h.Results();
}

// 0x88BD20 DoFileOutsideMPAK(file): [E1AE84] += 1; RunScriptWithOverrides(owner, &NativeString(file), 0);
//   [E1AE84] -= 1; returns 0 (no ResultCount: the script's results are not passed on)
template <class H> int DoFileOutsideMPAK(H& h) {
    h.W32(kScriptDepth, h.U32(kScriptDepth) + 1);
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    h.E(F_RunScript, 0, {s, 0u});
    h.W32(kScriptDepth, h.U32(kScriptDepth) - 1);
    return 0;
}

// 0x8B13E0 MissionNarrativePlayer(player, text): SendToPlayer([g+21E8h], GetInteger(arg1), &NativeString(text));
//   returns 0 (no ResultCount)
template <class H> int MissionNarrativePlayer(H& h) {
    const u32 s = h.ArgStr(1);
    h.StrOrCrash(s);
    const i32 n = LuaGetInteger(h.ArgNum(0));
    h.E(F_NarrativeToPlayer, h.U32(h.U32(kGame) + 0x21E8), {u32(n), s});
    return 0;
}

// 0x8AD150 SetRepairLevel(unit, category, level): UnitInstance_SetRepairLevel(e,
//   RepairCategory_IndexFromName(NativeString(category) by value), GetInteger(level))
template <class H> int SetRepairLevel(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 level = LuaGetInteger(h.ArgNum(2));
    const u32 s = h.ArgStr(1);
    h.StrOrCrash(s);
    const u32 idx = h.E(F_RepairIndex, 0, {s});
    h.E(F_SetRepairLevel, e, {idx, u32(level)});
    return h.Results();
}

// 0x89B4E0 GetBounding(unit): p = [e+360h]; q = p ? [p+160h] : 0; [vt+4Ch]([q+0Ch], float b[6]) (EXE CRASH q 0);
//   returns {x,y,z} = b[0..2], {x,y,z} = b[3..5]
template <class H> int GetBounding(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 p = h.U32(e + 0x360);
    const u32 q = p ? h.U32(p + 0x160) : 0;
    u32 b[6] = {};
    h.VOut(h.U32(q + 0xC), V_Bounding, b, 6);
    h.NewTable();
    const float v0[3] = {FloatBits(b[0]), FloatBits(b[1]), FloatBits(b[2])};
    h.SetVec(v0);
    h.NewTable();
    const float v1[3] = {FloatBits(b[3]), FloatBits(b[4]), FloatBits(b[5])};
    h.SetVec(v1);
    return h.Results();
}

// 0x8C5FD0 RemoveTrigger(unit, name): pushboolean(LuaTriggerList_InvokeByName([vt+60h](e), &NativeString(name)))
template <class H> int RemoveTrigger(H& h) {
    const u32 e = h.ArgPtr(0);
    const u32 l = h.V(e, V_TriggerList);
    const u32 s = h.ArgStr(1);
    h.StrOrCrash(s);
    h.PushBool(Lo(h.E(F_TriggerInvoke, l, {s})));
    return h.Results();
}

// 0x8BA350 Scoring_GetShipScore([slot,] name): [g+1FE4h] != 0 -> slot = GetInteger(arg1), name = arg2;
//   else slot = [g+18ECh], name = arg1. pushinteger(GetSlotShipScore([g+21A0h], slot, &NativeString(name)))
template <class H> int Scoring_GetShipScore(H& h) {
    const u32 g = h.U32(kGame);
    u32 slot = h.U32(g + 0x18EC);
    int k = 0;
    if (h.U32(g + 0x1FE4) != 0) {
        slot = static_cast<u32>(LuaGetInteger(h.ArgNum(0)));
        k = 1;
    }
    const u32 s = h.ArgStr(k);
    h.StrOrCrash(s);
    h.PushInt(static_cast<i32>(h.E(F_SlotShipScore, h.U32(h.U32(kGame) + 0x21A0), {slot, s})));
    return h.Results();
}

// 0x8918D0 GetLeaks(unit): T = float(PartsTotal(GetPartsObject(e))); L[6] = SumLeakZones(e+10D4h) (out order of the
//   call: L0, L1, L4, L5, L2, L3); s = (((((L0 + 0.0) + L1) + L2) + L3) + L4) + L5 (each fstp dword);
//   r = float(float(s * 10000) * 1.5 / T) -> min(r, 1) (fcomi: NaN stays); push r; then for k = 0..5:
//   r = float(L[k] * 1.5 * 10000 / T) (one x87 chain) -> min(r, 1); push r.  x87 ops at the thread's PC.
template <class H> int GetLeaks(H& h) {
    const spawn::X87 x{h.Pc53()};
    const u32 e = h.ArgPtr(0);
    const u32 parts = h.E(F_PartsObject, e);
    const float T = spawn::F(h.EF(F_PartsTotal, parts));
    u32 o[6] = {};
    h.EOut(F_SumLeakZones, e + 0x10D4, o, 6);
    const float L[6] = {FloatBits(o[0]), FloatBits(o[1]), FloatBits(o[4]), FloatBits(o[5]), FloatBits(o[2]),
                        FloatBits(o[3])};
    float s = spawn::F(x.add(L[0], 0.0));
    for (int k = 1; k < 6; ++k) s = spawn::F(x.add(s, L[k]));
    s = spawn::F(x.mul(s, kLeakScale));
    float r = spawn::F(x.div(x.mul(s, kLeakGain), T));
    if (r > 1.0f) r = h.F32(kOne);
    h.PushFloat(r);
    for (int k = 0; k < 6; ++k) {
        float v = spawn::F(x.div(x.mul(x.mul(L[k], kLeakGain), kLeakScale), T));
        if (v > 1.0f) v = h.F32(kOne);
        h.PushFloat(v);
    }
    return h.Results();
}

// 0x8A8F90 SetGuiName(unit, name [, b]): [vt+0Ch](e, &NativeString(name), top >= 3 ? toboolean(arg3) : 0)
template <class H> int SetGuiName(H& h) {
    const u32 s = h.ArgStr(1);
    h.StrOrCrash(s);
    const u32 e = h.ArgPtr(0);
    u32 b = 0;
    if (h.ArgCount() >= 3) b = h.ArgBool(2) ? 1u : 0u;
    h.V(e, V_SetGuiName, {s, b});
    return h.Results();
}

// 0x8CFE40 EnableMessages([unit,] b): e = top >= 2 ? unit : 0; b = top >= 2 ? toboolean(arg2) : top >= 1 ?
//   toboolean(arg1) : 1; e ? (*map[F8A0C4]+D4h)[e] = !b : (byte [m+D0h] = !b; !b -> ClearWaitingQueue(m))
template <class H> int EnableMessages(H& h) {
    u32 e = 0;
    if (h.ArgCount() >= 2) e = h.ArgPtr(0);
    bool b = true;
    if (h.ArgCount() >= 2) b = h.ArgBool(1);
    else if (h.ArgCount() >= 1) b = h.ArgBool(0);
    if (e) {
        const u32 p = h.E(F_ByteMapIndex, h.U32(kWarnMgr) + 0xD4, {e});
        h.W8(p, b ? 0 : 1);
    } else {
        const u32 m = h.U32(kWarnMgr);
        h.W8(m + 0xD0, b ? 0 : 1);
        if (!b) h.E(F_ClearWaiting, m);
    }
    return h.Results();
}

// 0x8B9E90 Scoring_AddActionScore / 0x8BAE70 Scoring_SetCommandScore([slot,] name, n): slot = [g+18ECh], k = 0;
//   [g+1FE4h] != 0 -> slot = GetInteger(arg1), k = 1; else top == 3 -> GetInteger(arg1) is READ AND DROPPED (exe), k = 1;
//   f([g+21A0h], slot, &NativeString(arg k+1), GetInteger(arg k+2))
template <class H> int ScoringSlotCall(H& h, u32 fn) {
    const u32 g = h.U32(kGame);
    u32 slot = h.U32(g + 0x18EC);
    int k = 0;
    if (h.U32(g + 0x1FE4) != 0) {
        slot = static_cast<u32>(LuaGetInteger(h.ArgNum(0)));
        k = 1;
    } else if (h.ArgCount() == 3) {
        (void)LuaGetInteger(h.ArgNum(0));
        k = 1;
    }
    const u32 s = h.ArgStr(k);
    h.StrOrCrash(s);
    const i32 n = LuaGetInteger(h.ArgNum(k + 1));
    h.E(fn, h.U32(h.U32(kGame) + 0x21A0), {slot, s, u32(n)});
    return h.Results();
}
template <class H> int Scoring_AddActionScore(H& h) { return ScoringSlotCall(h, F_AddActionScore); }
template <class H> int Scoring_SetCommandScore(H& h) { return ScoringSlotCall(h, F_SetCommandScore); }

// ================================================================ batch E
constexpr u32 F_EntityByName = 0x88B1B0,        // MissionEntity_FindByName(NativeString by value) ret 8 -> Entity*
    F_GrantAward = 0x90EDE0,                    // MissionScoring_GrantAward(sc, slot, NativeString*, n, 0) ret 10h
    F_StartAnim = 0x88B4B0,                     // entity_start_anim(e, NativeString*, float) ret 8
    F_SetTompiMode = 0x7A8100,                  // MovCam_SetTompiMode(cam, e1, float* v1, e2, float* v2) ret 10h
    F_AimForTarget = 0x72C170;                  // Gun_ComputeAimForTarget(ecx = gun, edx = n, t, v1*, v2*, f, b) ret 14h
constexpr u32 kAnimDefault = 0xCE3A0C;          // "" (StartVehicleAnim without a name)
constexpr u32 kWeightMul = 0xE0E35C;            // AISetSpawnSceneUnitsWeightMul: float
constexpr u32 kMilli = 0xD7A23C;                // 0.001f

// _ftol2_sse 0xBF7420 on ST0 (SSE2 path: cvttsd2si; out of range / NaN -> 80000000h)
inline i32 Ftol2(double d) {
    if (!(d > -2147483649.0 && d < 2147483648.0)) return INT32_MIN;
    return static_cast<i32>(d);
}
// LuaObject_IsInteger 0xB66A60: number and float(x) == float(cvttss2si(float(x))) (fucompi: NaN -> false)
template <class H> bool ArgIsInteger(H& h, int k) {
    if (h.ArgType(k) != 3) return false;
    const float f = static_cast<float>(h.ArgNum(k));
    return static_cast<double>(bindhot::FtolSse(f)) == static_cast<double>(f);
}

// 0x88C160 Random([a [, b]]): top 0: Random(0, 32767); top 1: Random(0, float(GetInteger(a) + 1)); top 2:
//   Random(float(GetInteger(a)), float(GetInteger(b) + 1)) (cvtsi2ss); pushinteger(_ftol2(ST0)); other top: nothing
//   (Random_UniformFloatRange 0xBD2F10: ecx = 1, (lo, hi) ret 8, ST0)
template <class H> int Random(H& h) {
    const int n = h.ArgCount();
    float lo = 0.0f, hi;
    if (n == 0) {
        hi = h.F32(0xD11318);                              // 32767.0f
    } else if (n == 1) {
        hi = static_cast<float>(static_cast<i32>(static_cast<u32>(LuaGetInteger(h.ArgNum(0))) + 1u));
    } else if (n == 2) {
        hi = static_cast<float>(static_cast<i32>(static_cast<u32>(LuaGetInteger(h.ArgNum(1))) + 1u));
        lo = static_cast<float>(LuaGetInteger(h.ArgNum(0)));
    } else {
        return h.Results();
    }
    h.PushInt(Ftol2(h.EF(spawn::F_Random, 1, {BitsOf(lo), BitsOf(hi)})));
    return h.Results();
}

// 0x898E30 FindEntity(name): e = MissionEntity_FindByName(NativeString(name) by value); e ? thisTable[id16] : nil
template <class H> int FindEntity(H& h) {
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    const u32 e = h.E(F_EntityByName, 0, {s});
    if (e) h.PushUnit(h.U16(e + 0x174));
    else h.PushNil();
    return h.Results();
}

// 0x8BC740 SetAchievements([slot,] name [, n]): slot = IsInteger(arg1) ? GetInteger(arg1) : [g+18ECh] (then name is
//   arg2); n = top > k ? GetInteger : 1; GrantAward([g+21A0h], slot, &NativeString(name), n, 0)
template <class H> int SetAchievements(H& h) {
    u32 slot = h.U32(h.U32(kGame) + 0x18EC);
    int k = 0;
    if (ArgIsInteger(h, 0)) {
        slot = static_cast<u32>(LuaGetInteger(h.ArgNum(0)));
        k = 1;
    }
    const u32 s = h.ArgStr(k);
    h.StrOrCrash(s);
    k += 1;
    i32 n = 1;
    if (h.ArgCount() > k) n = LuaGetInteger(h.ArgNum(k));
    h.E(F_GrantAward, h.U32(h.U32(kGame) + 0x21A0), {slot, s, u32(n), 0u});
    return h.Results();
}

// 0x8C2E00 StartVehicleAnim(unit [, name [, f]]): name = top >= 2 && isstring(arg2) ? arg2 : "" ([CE3A0C]);
//   f = top >= 3 ? float(arg3) : 0.0; entity_start_anim(e, &NativeString(name), f)
template <class H> int StartVehicleAnim(H& h) {
    const u32 e = h.ArgPtr(0);
    u32 s = kAnimDefault;
    if (h.ArgCount() >= 2 && h.ArgType(1) == 4) s = h.ArgStr(1);
    float f = 0.0f;
    if (h.ArgCount() >= 3) f = static_cast<float>(h.ArgNum(2));
    h.E(F_StartAnim, e, {s, BitsOf(f)});
    return h.Results();
}

// 0x8B5DF0 MovCam_TompiMode(e1|nil, {v1}, e2|nil, {v2}): MovCam_SetTompiMode(MovCam_EnsureTarget([[E198C4]+98h]),
//   isnil(arg1) ? 0 : unit1, &v1, isnil(arg3) ? 0 : unit2, &v2)   (none is not nil: Lua error on .Ptr)
template <class H> int MovCam_TompiMode(H& h) {
    const u32 e1 = h.ArgType(0) == 0 ? 0u : h.ArgPtr(0);
    float v1[3] = {0, 0, 0};
    h.ArgVec(1, v1);
    const u32 e2 = h.ArgType(2) == 0 ? 0u : h.ArgPtr(2);
    float v2[3] = {0, 0, 0};
    h.ArgVec(3, v2);
    const u32 c = h.E(F_MovCamEnsure, h.U32(h.U32(kGui) + 0x98));
    h.E(F_SetTompiMode, c, {e1, BitsOf(v1[0]), BitsOf(v1[1]), BitsOf(v1[2]), e2, BitsOf(v2[0]), BitsOf(v2[1]),
                            BitsOf(v2[2])});
    return h.Results();
}

// 0x892F70 HitTarget(gun, n, target, {v1}, {v2}, f, b): Gun_ComputeAimForTarget(ecx = gun, edx = _ftol2(float(n)),
//   target unit, &v1, &v2, float(f), toboolean(b))
template <class H> int HitTarget(H& h) {
    const u32 gun = h.ArgPtr(0);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    const u32 t = h.ArgPtr(2);
    float v1[3] = {0, 0, 0}, v2[3] = {0, 0, 0};
    h.ArgVec(3, v1);
    h.ArgVec(4, v2);
    const float f = static_cast<float>(h.ArgNum(5));
    const u32 b = h.ArgBool(6) ? 1u : 0u;
    h.E(F_AimForTarget, gun, {u32(n), t, BitsOf(v1[0]), BitsOf(v1[1]), BitsOf(v1[2]), BitsOf(v2[0]), BitsOf(v2[1]),
                              BitsOf(v2[2]), BitsOf(f), b});
    return h.Results();
}

// 0xA37EB0 AISetSpawnSceneUnitsWeightMul(x): f = float(x); [E0E35C] = f < 0.001 ? 0.001 : f > 1 ? 1 : f (NaN -> f)
template <class H> int AISetSpawnSceneUnitsWeightMul(H& h) {
    const float f = static_cast<float>(h.ArgNum(0));
    const float lo = h.F32(kMilli);
    float r = f;
    if (lo > f) r = lo;
    else if (f > h.F32(kOne)) r = h.F32(kOne);
    h.WF(kWeightMul, r);
    return h.Results();
}
// ================================================================ batch F (GUI widgets)
// LuaGui_FindWidgetFromStringArg 0x8C9F80(ecx = arg): GuiManager_FindWidgetByDottedPath(ecx = &NativeString(tostring))
// Extra H: void PushNStr(a)  LuaObject_PushNativeString 0xB672B0: lua_pushlstring(buf ? buf : "", len) of the
//          NativeString {len, buf} at a
constexpr u32 F_FindWidgetPath = 0x8C8C20,      // GuiManager_FindWidgetByDottedPath(ecx = NativeString*) -> widget*
    F_AddGuiHighlight = 0x6DAE20,               // MarkerManager_AddGuiHighlight(mm, w, a, b) ret 0Ch
    F_RemoveGuiHighlight = 0x6DC5A0;            // MarkerManager_RemoveGuiHighlight(mm, w) ret 4
template <class H> u32 ArgWidget(H& h, int k) {
    const u32 s = h.ArgStr(k);
    h.StrOrCrash(s);
    return h.E(F_FindWidgetPath, 0, {s});
}
// 0x8CA450 GetRawText(path): push the widget's raw text NativeString (w + F4h).  EXE CRASH: widget not found (0).
template <class H> int GetRawText(H& h) {
    const u32 w = ArgWidget(h, 0);
    h.PushNStr(w + 0xF4);
    return h.Results();
}
// 0x8CA1F0 SetGUIHighlight(path, on [, a [, b]]): w ? (on ? AddGuiHighlight([g+21D4h], w, a, b) :
//   RemoveGuiHighlight([g+21D4h], w)) : nothing
template <class H> int SetGUIHighlight(H& h) {
    const u32 w = ArgWidget(h, 0);
    if (!w) return h.Results();
    const bool on = h.ArgBool(1);
    u32 a = 0, b = 0;
    if (h.ArgCount() >= 3) a = h.ArgBool(2) ? 1u : 0u;
    if (h.ArgCount() >= 4) b = h.ArgBool(3) ? 1u : 0u;
    const u32 mm = h.U32(h.U32(kGame) + 0x21D4);
    if (on) h.E(F_AddGuiHighlight, mm, {w, a, b});
    else h.E(F_RemoveGuiHighlight, mm, {w});
    return h.Results();
}
}  // namespace luabinding
