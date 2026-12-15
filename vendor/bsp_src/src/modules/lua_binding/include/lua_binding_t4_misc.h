// lua_binding turn 4, group misc (claude3 port_lua_binding_1211, 11/12/2026). CHUA THU in game.
// Bindings of this group, 1:1 from the exe machine code (capstone). Order of LB_T4_LIST_MISC = BINDS of test/lb_t4_misc.py.
//
// Extra H interface of this group (harness: test\lb_ref_t4_misc.inc, ops 200-219):
//   u32 ME(fn, ecx, {a..}) / MEOut(fn, ecx, u32* a, n) / double MEF(fn, ecx, {a..})
//                          engine call with the convention of misc::kMiscEng below (argument kinds as kEng of
//                          lua_binding_more.h; this-kind "ecx" = fastcall, ecx is the first argument; "T6" = ecx points
//                          at a 0x18-byte CommandTarget, given as 6 logical values in front of the arguments). Kept
//                          apart from kEng: the same address has another argument list here (DebugLog is variadic).
//   int ClassRace(owner, const char* path, double* v)
//                          GetGlobals(owner = [E188A8h]+1A0Ch) + LuaObject_ResolveDotPath 0xB68D70(path) -> lua_type of the result
//                          (-1 none) and its lua_tonumber in *v
//   bool ArgTablePtr(k, i, u32* p)
//                          i-th pair (lua_next order) of table argument k: false past the end, else *p = value.Ptr
//                          (LuaTable_GetPtrField 0x888D20); non-table argument / value: Lua error
//   bool ArgPair(k, i, int* kt, u32* ks, int* vt)
//                          i-th pair (lua_next order) of table argument k: false past the end, else lua_type of key /
//                          value and the key's tostring (char*, 0 if not a string)
//   void SetLightUd(key, p)  LuaObject_SetLightUserdata 0xB67530 on the table made by NewTable(): t[key] = p
//   void Spin()            DLL: nothing (the exe's own endless loop); harness: abort after 1e6 turns
//   u32 TraceText()        MissionLuaResultSink_AppendAllAsText 0x885A30 of the sink filled by CallNamed: the text
//                          buffer (char*, 0 = empty NativeString). The DLL host keeps the sink between the two calls.
//
// DLL host (hybrid) calling conventions = the kMiscEng rows (callee `ret N` = pop).
#pragma once
#include <cstdio>
#include <emmintrin.h>

namespace luabinding {
namespace misc {
// ---- engine functions (conventions = MSPEC in test\lb_t4_misc.py)
constexpr u32 F_DebugLog = 0x4254B0,       // cdecl printf-like logger (fmt, ...), caller pops
    F_CallNamed = 0x887750,                // MissionLuaHost_CallNamed(host, 0, NativeString* name, 0, 0, -1, sink*, bool) ret 1Ch
    F_MarkParty = 0x95BA60,                // VehicleClass_MarkPartyRequired fastcall(ecx = class id, edx = 0/1)
    F_ClassGetOrCreate = 0x964790,         // VehicleClass_GetOrCreate fastcall(ecx = class id, dl = 1) -> class*
    F_SetWorldPose = 0x741E90,             // Entity_SetWorldPoseMatrix(e, const float m[16]*) ret 4
    F_MatMul = 0x413920,                   // Matrix_Multiply4x4(a, out, b) ret 8 -> out (shared kEng row "pm i")
    F_RouteMessage = 0x77C2A0,             // Session_RouteMessage(e, SessionMessage*, 0, 0) ret 0Ch
    F_ResolveObject = 0x521EA0,            // CommandTarget_ResolveObject(ecx = &target) -> Entity*
    F_ChooseAttack = 0x7EEC50,             // Unit_ChooseAttackCommand(e, target, bool, bool) ret 0Ch -> command*
    F_TargetWeightInsert = 0xA32500,       // Ai_ForcedTargetWeightInsert fastcall(ecx = &rec 20h bytes, dl = 1, int -1) ret 4
    F_New = 0xBF681B,                      // operator new(n) cdecl
    F_GroupRemove = 0xA2D9D0,              // AiGroup_RemoveEntity(group, e, 1) ret 8
    F_GroupConstruct = 0xA2DFA0,           // AiGroup_Construct(mem, e) ret 4 -> mem
    F_GroupAdd = 0xA2D8E0,                 // AiGroup_AddEntity(group, e) ret 4
    F_GenerateObject = 0x4C6BE0,
    F_AcquireEffect = 0x871BA0,            // EffectHandle_AcquireByName fastcall(ecx = &handle out, edx = NativeString*, 1) ret 4
    F_PointEffectCreate = 0x8689C0,        // PointEffect_Create fastcall(ecx = &out, edx = transform, handle (by value),
                                           //   const float v[3]*, 1, 0, 0) ret 14h -> [out] = effect (one reference)
    F_PointEffectAt = 0x8685E0,            // PointEffect_CreateFromPosition(ecx = &out, edx = [g+19ECh], handle,
                                           //   const float v[3]*, 0, 0) ret 10h
    F_EffectUpdate = 0x867790;             // Effect_UpdateChildren(effect, float dt, [g+19FCh]) ret 8           // Game_GenerateObject(g, char* cls, char* name, const float v[3]*, float r) ret 10h
constexpr u32 V_Transform = 0x18;          // entity [vt+18h]() -> transform (Effect on a unit)
constexpr u32 V_Destroy = 0x00;            // refcounted object [vt+0]() when the count drops to 0
constexpr u32 kPointerKey = 0xD133CC;      // "Pointer"
constexpr double kStep = 0.20000000298023224;   // [CE3D10h] (double of 0.2f)
constexpr u32 kStepF = 0x3E4CCCCD;         // [CE54A0h] 0.2f
constexpr u32 kKeyX = 0xCEB488, kKeyY = 0xD045F8, kKeyZ = 0xCFD718;   // "x" "y" "z"
constexpr u32 kTargetTypeNames = 0xE0CD80; // const char*[0x61] (AISetTargetWeight type names)
constexpr u32 kNativeEmpty = 0xE17654;     // "" of NativeString_DataOrEmpty 0x419CA0
constexpr u32 V_GetVec = 0x34;             // [vt+34h](float out[3]) ret 4 -> out (entity of ReplaceDeviceWithEntity)
constexpr u32 V_TakeVec = 0x40;            // [vt+40h](const float v[3]*) ret 4 (replacement entity)
constexpr u32 V_Sub310Reset = 0x0C;        // [vt+0Ch]() of the sub-object at e+310h
constexpr u32 kMsgMoveOnPathVt = 0xD02E84; // SessionMessage 5Bh (PilotMoveOnPath) vtable
constexpr u32 kTraceName = 0xD153C8;       // "debug.traceback"
constexpr u32 kEmptyStr = 0xF8790C;        // "" (DebugTrap: empty traceback)
constexpr u32 kPrepareFmt = 0xD153E8;      // "Prepare class %d"
constexpr i32 K_Device = 0x1E;             // IsKind id of GetDevice / ReplaceDeviceWithEntity children

struct MiscEngSpec { u32 fn; const char* thiscall; const char* args; int pop; const char* ret; };
constexpr MiscEngSpec kMiscEng[] = {
    {F_DebugLog, "no", "s i | s", 0, "void"},          // PrepareClass (fmt, int) / DebugTrap (fmt only)
    {F_CallNamed, "yes", "i n i i i po b", 0x1C, "void"},
    {F_MarkParty, "ecx", "edx", 0, "void"},
    {F_ClassGetOrCreate, "ecx", "dl", 0, "ptr"},
    {F_SetWorldPose, "yes", "i", 4, "void"},
    {F_RouteMessage, "yes", "mxmsg i i", 0xC, "void"},  // mxmsg = SessionMessage* (12 fields, see MsgFields)
    {F_ResolveObject, "T6", "", 0, "ptr"},
    {F_ChooseAttack, "yes", "i b b", 0xC, "int"},
    {F_TargetWeightInsert, "no", "mxtw dl i", 4, "void"},   // mxtw = ecx -> the 20h-byte record (10 fields)
    {F_New, "no", "i", 0, "ptr"},
    {F_GroupRemove, "yes", "i i", 8, "void"},
    {F_GroupConstruct, "yes", "i", 4, "ecx"},
    {F_GroupAdd, "yes", "i", 4, "void"},
    {F_GenerateObject, "yes", "s s V f", 0x10, "ptr"},
    {F_AcquireEffect, "out", "edxn i", 4, "ptr"},            // "out": the result is stored at [ecx] (a stack slot)
    {F_PointEffectCreate, "out", "edx i V i i i", 0x14, "ptr"},
    {F_PointEffectAt, "out", "edx i V i i", 0x10, "ptr"},
    {F_EffectUpdate, "yes", "f i", 8, "void"},
};

// ASCII case-insensitive equality of two C strings in game memory (_stricmp 0xBF7FBF / NativeString_
// EqualsCStringInsensitive 0x425850, "C" locale)
template <class H> bool MemStrIEq(H& h, u32 a, u32 b) {
    for (;; ++a, ++b) {
        uint8_t x = h.U8(a), y = h.U8(b);
        if (x >= 'A' && x <= 'Z') x = static_cast<uint8_t>(x + 32);
        if (y >= 'A' && y <= 'Z') y = static_cast<uint8_t>(y + 32);
        if (x != y) return false;
        if (!x) return true;
    }
}
// LuaObject_IsVector3Table 0x88B840 on argument k: a table whose every key is a string equal (no case) to x, y or z
// with a number value (lua_type 3), exactly 3 such pairs (so {x, X, y} is not one; an extra key -> false)
template <class H> bool IsVec3Table(H& h, int k) {
    if (h.ArgType(k) != 5) return false;
    int n = 0, kt = 0, vt = 0;
    u32 ks = 0;
    for (int i = 0; h.ArgPair(k, i, &kt, &ks, &vt); ++i) {
        if (kt != 4 || vt != 3) return false;
        if (!(MemStrIEq(h, ks, kKeyX) || MemStrIEq(h, ks, kKeyY) || MemStrIEq(h, ks, kKeyZ))) return false;
        ++n;
    }
    return n == 3;
}

// strcmp of two C strings in game memory (the exe's 2-bytes-per-step inline compare: equal iff same bytes up to NUL)
template <class H> bool MemStrEq(H& h, u32 a, u32 b) {
    for (;; ++a, ++b) {
        const uint8_t x = h.U8(a);
        if (x != h.U8(b)) return false;
        if (!x) return true;
    }
}
// AISetTargetWeight: Lua string -> NativeString copy (strlen bytes) -> DataOrEmpty -> index in kTargetTypeNames, -1
template <class H> i32 TargetTypeIndex(H& h, u32 s) {
    const u32 p = (s && h.U8(s)) ? s : kNativeEmpty;
    for (u32 i = 0; i < 0x61; ++i)
        if (MemStrEq(h, p, h.U32(kTargetTypeNames + 4 * i))) return static_cast<i32>(i);
    return -1;
}

// SessionMessage_ConstructBase 0x75B430(msg, kind) + the fields the bindings set, as the 12 logical values the
// harness compares: [0] vtable, [4], [8], [0Ch], byte [10h] kind, [14h] player slot ([g+18CCh+4i], i = [g+18ECh]
// in 0..7, else 0), word [18h], byte [1Ah], byte [1Ch], word [20h], [24h], [28h]. The DLL host builds the real
// 2Ch-byte message (0x75B430 + these stores) and passes its address.
template <class H> void MsgBase(H& h, u32 m[12], u32 kind) {
    m[0] = 0xD02C68;
    m[1] = 3;
    m[2] = 0;
    m[3] = 0;
    m[4] = kind & 0xFF;
    const u32 g = h.U32(kGame);
    const i32 i = static_cast<i32>(h.U32(g + 0x18EC));
    m[5] = (i >= 0 && i <= 7) ? h.U32(g + 0x18CC + 4 * static_cast<u32>(i)) : 0u;
    for (int k = 6; k < 12; ++k) m[k] = 0;
}

// BSP_LuaObject_IsInteger 0xB66A60 on a Lua value of type t / number v:
//   t == 3 && f = float(v) (fstp dword) && f == (float) cvttss2si(f) (fucompi; NaN / out of range -> false)
inline bool IsIntegerValue(int t, double v) {
    if (t != 3) return false;
    const float f = static_cast<float>(v);
    const i32 i = _mm_cvttss_si32(_mm_set_ss(f));   // NaN / out of range -> 0x80000000 like the exe
    return static_cast<double>(f) == static_cast<double>(i);   // unordered -> false
}
}  // namespace misc

// 0x8C8F70 PrepareClass(id, ...): for every argument i: id = GetInteger(arg i); DebugLog("Prepare class %d", id);
//   race = VehicleClass.<id>.Race (global Lua path); IsInteger(race) -> MarkPartyRequired(id, race == 1 || race == 4);
//   VehicleClass_GetOrCreate(id, 1).
template <class H> int PrepareClass(H& h) {
    for (int i = 0; i < h.ArgCount(); ++i) {
        const i32 id = LuaGetInteger(h.ArgNum(i));
        h.ME(misc::F_DebugLog, 0, {misc::kPrepareFmt, static_cast<u32>(id)});
        char path[64];
        std::snprintf(path, sizeof path, "VehicleClass.%d.Race", id);
        double v = 0;
        const int t = h.ClassRace(h.U32(kGame) + 0x1A0C, path, &v);
        if (misc::IsIntegerValue(t, v)) {
            const i32 r = LuaGetInteger(v);
            h.ME(misc::F_MarkParty, static_cast<u32>(id), {(r == 1 || r == 4) ? 1u : 0u});
        }
        h.ME(misc::F_ClassGetOrCreate, static_cast<u32>(LuaGetInteger(h.ArgNum(i))), {1u});
    }
    return h.Results();
}

// 0x8C3610 GetDevice(unit, n): first child c of [e+48h] (siblings [c+44h]) with IsKind(c, 1Eh) and [c+38Ch] == n ->
//   thisTable[id16 [c+174h]], else nil.   EXE CRASH: Ptr 0 -> [0+48h].
template <class H> int GetDevice(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    for (u32 c = h.U32(e + 0x48); c; c = h.U32(c + 0x44)) {
        if (Lo(h.VCallB(c, V_IsKind, misc::K_Device)) && static_cast<i32>(h.U32(c + 0x38C)) == n) {
            h.PushUnit(h.U16(c + 0x174));
            return h.Results();
        }
    }
    h.PushNil();
    return h.Results();
}

// 0x8C8390 DebugTrap(...): CallNamed([g+1A08h], 0, "debug.traceback", 0, 0, -1, &sink, 0); text = sink as text;
//   argc != 0: DebugLog(tostring(arg1)) (the string IS the format; non-string -> NULL format: the logger's
//   vsnprintf faults in the game); DebugLog(text or ""). Returns 0 WITHOUT ResultCount (no Lua result).
template <class H> int DebugTrap(H& h) {
    h.ME(misc::F_CallNamed, h.U32(h.U32(kGame) + 0x1A08), {0u, misc::kTraceName, 0u, 0u, 0xFFFFFFFFu, 0u, 0u});
    const u32 txt = h.TraceText();
    if (h.ArgCount() != 0) h.ME(misc::F_DebugLog, 0, {h.ArgStr(0)});
    h.ME(misc::F_DebugLog, 0, {txt ? txt : misc::kEmptyStr});
    return 0;
}

// 0x89BEF0 ReplaceDeviceWithEntity(unit, n, ent): dev = GetDevice's child (0 if none); p = ent.Ptr;
//   byte [dev+C8h] == 0: parent = [dev+3Ch]: RefreshWorld(parent); world = parent ? Multiply4x4(dev+74h, parent+CCh)
//   : dev+74h; copy to dev+CCh (fld/fstp: SNaN -> QNaN); byte [dev+C8h] = 1, byte [dev+10Ch] = 0;
//   SetWorldPoseMatrix(p, dev+CCh); [p vt+40h]([e vt+34h](&v)); [[p+310h] vt+0Ch](); MissionEntity_Kill(dev, 2).
//   EXE CRASH: no such device (dev 0) -> [0+C8h] (after ent.Ptr is read); Ptr 0 -> [0+48h]; p 0 -> SetWorldPose.
template <class H> int ReplaceDeviceWithEntity(H& h) {
    const u32 e = h.ArgPtr(0);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    u32 dev = 0;
    for (u32 c = h.U32(e + 0x48); c; c = h.U32(c + 0x44)) {
        if (Lo(h.VCallB(c, V_IsKind, misc::K_Device)) && static_cast<i32>(h.U32(c + 0x38C)) == n) {
            dev = c;
            break;
        }
    }
    const u32 p = h.ArgPtr(2);
    if (h.U8(dev + 0xC8) == 0) {
        const u32 par = h.U32(dev + 0x3C);
        if (par) h.CallVoid(F_RefreshWorld, par);
        const u32 par2 = h.U32(dev + 0x3C);
        u32 m[17] = {};
        if (par2) {
            m[16] = par2 + 0xCC;
            h.EOut(misc::F_MatMul, dev + 0x74, m, 17);
        } else {
            for (u32 k = 0; k < 16; ++k) m[k] = h.U32(dev + 0x74 + 4 * k);
        }
        for (u32 k = 0; k < 16; ++k) h.WF(dev + 0xCC + 4 * k, spawn::QuietF(FloatBits(m[k])));
        h.W8(dev + 0xC8, 1);
        h.W8(dev + 0x10C, 0);
    }
    h.ME(misc::F_SetWorldPose, p, {dev + 0xCC});
    u32 v[3] = {};
    h.VOut(e, misc::V_GetVec, v, 3);
    h.V(p, misc::V_TakeVec, {v[0], v[1], v[2]});
    h.V(p + 0x310, misc::V_Sub310Reset);
    h.E(F_KillEntity, dev, {2u});
    return h.Results();
}

// 0x8A3E70 PilotMoveOnPath(unit, target [, a [, b]]): a = 1, b = 5 (argc >= 3: a = GetInteger(arg3); argc >= 4:
//   b = GetInteger(arg4)); t = ReadCommandTarget(arg2); tgt = byte t[0] ? (t.ptr ? t.ptr : entity of id t.w2 by the
//   FindEntityByID tables) : 0; msg = SessionMessage(5Bh) {[4] = 1, w18 = 0, b1A = 0, b1C = 0, vt D02E84h,
//   w20 = id16 [tgt+174h], [24h] = a, [28h] = b}; Session_RouteMessage(e, &msg, 0, 0).
//   EXE CRASH: position target / Ptr 0 (tgt 0) -> [0+174h].
template <class H> int PilotMoveOnPath(H& h) {
    const u32 e = h.ArgPtr(0);
    i32 a = 1, b = 5;
    if (h.ArgCount() >= 3) {
        a = LuaGetInteger(h.ArgNum(2));
        if (h.ArgCount() >= 4) b = LuaGetInteger(h.ArgNum(3));
    }
    u32 t[6];
    ArgTarget(h, 1, t);
    u32 tgt = 0;
    if (t[0] & 0xFF) {
        tgt = t[1];
        if (!tgt) {
            const u32 x = t[0] >> 16;
            if (static_cast<i32>(x) < static_cast<i32>(h.U32(kEntSplit)))
                tgt = h.U32(((x - h.U32(kEntLo)) << 4) + h.U32(kEntTabLo) + 0xC);
            else
                tgt = h.U32(((x - h.U32(kEntHi)) << 4) + h.U32(kEntTabHi) + 0xC);
        }
    }
    u32 m[12];
    misc::MsgBase(h, m, 0x5B);
    m[6] = 0;
    m[7] = 0;
    m[1] = 1;
    m[8] = 0;
    m[0] = misc::kMsgMoveOnPathVt;
    m[9] = h.U16(tgt + 0x174);
    m[10] = static_cast<u32>(a);
    m[11] = static_cast<u32>(b);
    h.ME(misc::F_RouteMessage, e, {m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], 0u, 0u});
    return h.Results();
}

// 0x8A4C90 PilotSetTarget(unit, target [, mode]): e = unit.Ptr; e && byte [e+5Ch] && !byte [e+5Dh] && !byte [e+60h]
//   && !byte [e+5Eh] (alive / active): t = ReadCommandTarget(arg2); mode = argc == 3 ? GetInteger(arg3) : 1;
//   o = ResolveObject(&t); r = ChooseAttackCommand(e, o, mode != 2, mode != 3); o with the same 4 flags ok:
//   r == 0 -> r = ChooseAttackCommand(e, o, mode != 2, mode != 3) again; r -> Entity_IssueCommand(e, r, &t, 1).
template <class H> int PilotSetTarget(H& h) {
    const u32 e = h.ArgPtr(0);
    auto active = [&h](u32 o) {
        return o && h.U8(o + 0x5C) != 0 && h.U8(o + 0x5D) == 0 && h.U8(o + 0x60) == 0 && h.U8(o + 0x5E) == 0;
    };
    if (!active(e)) return h.Results();
    u32 t[6];
    ArgTarget(h, 1, t);
    i32 mode = 1;
    if (h.ArgCount() == 3) mode = LuaGetInteger(h.ArgNum(2));
    const u32 o = h.ME(misc::F_ResolveObject, 0, {t[0], t[1], t[2], t[3], t[4], t[5]});
    const u32 a = mode != 2 ? 1u : 0u, b = mode != 3 ? 1u : 0u;
    u32 r = h.ME(misc::F_ChooseAttack, e, {o, a, b});
    if (active(o)) {
        if (!r) r = h.ME(misc::F_ChooseAttack, e, {o, a, b});
        if (r) h.E(F_IssueCommand, e, {r, t[0], t[1], t[2], t[3], t[4], t[5], 1u});
    }
    return h.Results();
}

// 0xA38A50 AICreateGroup({unit, ...}): v = [value.Ptr for the table's pairs (lua_next order)]; grp = 0; for e in v:
//   [e+16Ch] -> AiGroup_RemoveEntity([e+16Ch], e, 1); grp == 0 ? (mem = new(5660h); grp = mem ? AiGroup_Construct(mem,
//   e) : 0) : AiGroup_AddEntity(grp, e); finally byte [grp+5648h] = 0.
//   EXE CRASH: empty table (or every new failed) -> byte [0+5648h]; entry with nil Ptr -> [0+16Ch];
//   non-table argument / value -> Lua error (lua_next / GetByName).
template <class H> int AICreateGroup(H& h) {
    std::vector<u32> v;
    u32 p = 0;
    for (int i = 0; h.ArgTablePtr(0, i, &p); ++i) v.push_back(p);
    u32 grp = 0;
    for (const u32 e : v) {
        const u32 g0 = h.U32(e + 0x16C);
        if (g0) h.ME(misc::F_GroupRemove, g0, {e, 1u});
        if (!grp) {
            const u32 mem = h.ME(misc::F_New, 0, {0x5660u});
            grp = mem ? h.ME(misc::F_GroupConstruct, mem, {e}) : 0u;
        } else {
            h.ME(misc::F_GroupAdd, grp, {e});
        }
    }
    h.W8(grp + 0x5648, 0);
    return h.Results();
}

// 0xA38430 AISetTargetWeight(type1, type2, b, [a3, a4, b5,] w): record r (20h bytes) for Ai_ForcedTargetWeightInsert:
//   r+0 / r+4 = type index of arg1 / arg2 (string: index in kTargetTypeNames or -1, else GetInteger), byte r+1Dh /
//   r+1Eh = 0 for a string, 1 for a number; byte r+8 = GetBoolean(arg3); argc > 4: byte r+10h = 1, r+14h =
//   GetInteger(arg4), r+18h = GetInteger(arg5), byte r+1Ch = GetBoolean(arg6), float r+0Ch = arg7; else byte r+10h = 0,
//   float r+0Ch = arg4 (r+14h..1Ch stay uninitialised stack in the exe: copied into the table but never compared while
//   r+10h == 0; the port leaves them 0). Insert(&r, 1, -1).
template <class H> int AISetTargetWeight(H& h) {
    u32 r[10] = {};
    for (int k = 0; k < 2; ++k) {
        if (h.ArgType(k) == 4) {
            r[k] = static_cast<u32>(misc::TargetTypeIndex(h, h.ArgStr(k)));
            r[8 + k] = 0;
        } else {
            r[k] = static_cast<u32>(LuaGetInteger(h.ArgNum(k)));
            r[8 + k] = 1;
        }
    }
    r[2] = h.ArgBool(2) ? 1u : 0u;
    int wk = 3;
    if (h.ArgCount() > 4) {
        r[4] = 1;
        r[5] = static_cast<u32>(LuaGetInteger(h.ArgNum(3)));
        r[6] = static_cast<u32>(LuaGetInteger(h.ArgNum(4)));
        r[7] = h.ArgBool(5) ? 1u : 0u;
        wk = 6;
    }
    r[3] = BitsOf(static_cast<float>(h.ArgNum(wk)));
    h.ME(misc::F_TargetWeightInsert, 0, {r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9], 1u, 0xFFFFFFFFu});
    return h.Results();
}

// 0x944FD0 GenerateObject(cls [, name | {x,y,z}] [, {x,y,z}] [, r]) (next to Spawn, same engine helpers):
//   s1 = NativeString(tostring(arg1)); s2 = argc > 1 && IsString(arg2) ? copy of arg2 : copy of s1;
//   argc > 1 && IsVector3Table(arg2) -> k = 2, else argc > 2 -> k = 3, else none;
//   k: r = argc > k ? float(arg k+1) : 10.0; o = Game_GenerateObject(g, s1, s2, &ReadVector3(arg k), r)
//   else: o = Game_SpawnEntityByName(g, s1, s2, 0);  (empty NativeString -> "" at F89B40h)
//   RunExtraFixedStep(1); push thisTable[id16 [o+174h]]; SceneDatabase_ResolveDeferredReferences([E18680h]).
//   EXE CRASH: cls not a string (strlen NULL); o == 0 -> [0+174h]; k = 3 with a non-table arg3 -> Lua error.
template <class H> int GenerateObject(H& h) {
    const u32 s1 = h.ArgStr(0);
    h.StrOrCrash(s1);
    const int argc = h.ArgCount();
    u32 s2 = s1;
    if (argc > 1 && h.ArgType(1) == 4) s2 = h.ArgStr(1);
    auto data = [&h](u32 p) { return (p && h.U8(p)) ? p : spawn::kEmptyStr; };
    int k = -1;
    if (argc > 1 && misc::IsVec3Table(h, 1)) k = 1;
    else if (argc > 2) k = 2;
    u32 o;
    if (k >= 0) {
        float r = 10.0f;
        if (argc > k + 1) r = spawn::QuietF(static_cast<float>(h.ArgNum(k + 1)));
        float v[3] = {0, 0, 0};
        h.ArgVec(k, v);
        o = h.ME(misc::F_GenerateObject, h.U32(kGame),
                 {data(s1), data(s2), BitsOf(spawn::QuietF(v[0])), BitsOf(spawn::QuietF(v[1])),
                  BitsOf(spawn::QuietF(v[2])), BitsOf(r)});
    } else {
        o = h.E(spawn::F_SpawnByName, h.U32(kGame), {data(s1), data(s2), 0u});
    }
    h.E(spawn::F_ExtraStep, 0, {1u});
    h.PushUnit(h.U16(o + 0x174));
    h.E(spawn::F_ResolveDeferred, h.U32(spawn::kSceneDb));
    return h.Results();
}

// 0x8A9730 Effect(name, {x,y,z} [, unit [, t]]): (IsString(arg1) / IsVector3Table(arg2) are evaluated, results unused)
//   argc > 2 && IsEntityHandle(arg3): p = arg3.Ptr; p == 0 -> no effect; else e = PointEffect_Create(
//     [p vt+18h](), AcquireByName(tostring(arg1), 1), &ReadVector3(arg2), 1, 0, 0)
//   else: e = PointEffect_CreateFromPosition([g+19ECh], AcquireByName(..), &ReadVector3(arg2), 0, 0)
//   the binding drops the reference it got (InterlockedDecrement [e+4]; 0 -> [e vt+0]()) and keeps using e;
//   e: byte [e+9] = 1; argc > 3: t = float(arg4); while t > 0: UpdateChildren(e, t > 0.2 ? 0.2f : t, [g+19FCh]);
//   t = float(t - 0.2) (x87, PC of the thread); result {Pointer = lightuserdata e}; no effect -> no result.
//   Project note (memory bsp-effect-preload): an effect class first created in mid-mission can crash the game (exit 1)
//   -- that is inside the engine, the port keeps the exe behaviour. EXE CRASH: name not a string (strlen NULL);
//   arg2 not a table (ReadVector3 Lua error). EXE HANG: t = +inf (t - 0.2 == t; the harness stops it with Spin()).
template <class H> int Effect(H& h) {
    const int argc = h.ArgCount();
    u32 e = 0;
    float v[3] = {0, 0, 0};
    auto release = [&h](u32 o) {
        if (!o) return;
        const u32 n = h.U32(o + 4) - 1;
        h.W32(o + 4, n);
        if (n == 0) h.V(o, misc::V_Destroy);
    };
    if (argc > 2 && h.ArgIsEntity(2)) {
        const u32 p = h.ArgPtr(2);
        if (p) {
            const u32 name = h.ArgStr(0);
            h.StrOrCrash(name);
            h.ArgVec(1, v);
            const u32 tr = h.V(p, misc::V_Transform);
            const u32 hd = h.ME(misc::F_AcquireEffect, 0, {name, 1u});
            e = h.ME(misc::F_PointEffectCreate, 0, {tr, hd, BitsOf(spawn::QuietF(v[0])), BitsOf(spawn::QuietF(v[1])),
                                                    BitsOf(spawn::QuietF(v[2])), 1u, 0u, 0u});
            release(e);
        }
    } else {
        const u32 name = h.ArgStr(0);
        h.StrOrCrash(name);
        h.ArgVec(1, v);
        const u32 at = h.U32(h.U32(kGame) + 0x19EC);
        const u32 hd = h.ME(misc::F_AcquireEffect, 0, {name, 1u});
        e = h.ME(misc::F_PointEffectAt, 0, {at, hd, BitsOf(spawn::QuietF(v[0])), BitsOf(spawn::QuietF(v[1])),
                                            BitsOf(spawn::QuietF(v[2])), 0u, 0u});
        release(e);
    }
    if (!e) return h.Results();
    h.W8(e + 9, 1);
    if (argc > 3) {
        float t = static_cast<float>(h.ArgNum(3));
        const spawn::X87 x{h.Pc53()};
        while (t > 0.0f) {
            const u32 dt = static_cast<double>(t) > misc::kStep ? misc::kStepF : BitsOf(t);
            h.ME(misc::F_EffectUpdate, e, {dt, h.U32(h.U32(kGame) + 0x19FC)});
            t = static_cast<float>(x.sub(t, misc::kStep));
            h.Spin();
        }
    }
    h.NewTable();
    h.SetLightUd(misc::kPointerKey, e);
    return h.Results();
}
}  // namespace luabinding

#define LB_T4_LIST_MISC(X)                                                                                            \
    X(PrepareClass, 0x8C8F70) X(Effect, 0x8A9730) X(GetDevice, 0x8C3610) X(ReplaceDeviceWithEntity, 0x89BEF0) X(DebugTrap, 0x8C8390)      \
    X(PilotMoveOnPath, 0x8A3E70) X(PilotSetTarget, 0x8A4C90) X(GenerateObject, 0x944FD0) X(AICreateGroup, 0xA38A50)                                  X(AISetTargetWeight, 0xA38430)
