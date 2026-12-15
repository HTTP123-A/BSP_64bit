// lua_binding turn 4, group movcam (claude3 port_lua_binding_1211, 11/12/2026). CHUA THU in game.
// Bindings of this group, 1:1 from the exe machine code (capstone). Order of LB_T4_LIST_MOVCAM = BINDS of test/lb_t4_movcam.py.
//
// MovCam_* camera script setters. Eight of them share the same optional tail (MovCamTail below): after their fixed
// arguments, at 0-based Lua argument k:
//   k     bool   flag  (default 1)          read only when top >= k+1 and lua_type == boolean (GetBoolean -> AL)
//   k+1   number f     (default 0.0f)       top >= k+2 and lua_type == number, float(lua_tonumber) (fstp dword)
//   k+2   string name  (default "" CE3A0Ch) top >= k+3 and lua_type == string; NativeString(strlen copy) passed by
//                                           pointer to the camera (the camera copies it only when non empty)
//   k+3.. any    vars  (default 0)          top >= k+4: LuaStateHolder(L) + LuaScriptOverrideList; collect_range
//                                           0x887370(first = k+4 (1-based), last = -1 (top), depth = 4) builds one
//                                           LuaVariant (0x14 bytes, vt D0E6F4h) per Lua argument; then
//                                           vec = operator new(0Ch) {data, size, cap} = 0 and LuaVariantVector_PushBack
//                                           0x6EDF00(vec, &list[i]) for every collected variant; list Tidy 0x887670,
//                                           holder Destruct 0x6B7E50. The camera TAKES OWNERSHIP of vec (stores it at
//                                           e.g. [cam+4ACh], only when the name is non empty: else it leaks, exe).
// The variant vector is the LuaStateHolder effect that is visible to the engine: the port builds it through the host,
//   u32 H::ArgVariants(first, last, depth)  = the exe sequence above (hybrid DLL: call 0x6B7E30 / 0x8875F0 / 0x887370 /
//                                             operator new 0xBF681B / 0x6EDF00 loop / 0x887670 / 0x6B7E50 exactly like
//                                             the binding; native64: the host's own LuaVariant vector of the same args).
//   u32 H::New(n)                            = operator new 0xBF681B (cdecl, ret 0) -- AddInterpolator's interpolator.
// The harness compares the variant vector by content (decoded elements) and records every operator new size.
#pragma once
namespace luabinding {

// ---- engine functions of this group (thiscall unless noted; `ret` = bytes popped by the callee)
constexpr u32 F_InterpInit = 0x7900B0,           // MovCamInterpolator_Init(it, NativeString* name, f, f, f, f) ret 14h -> it
    F_MovCamAddInterp = 0x79F6D0,                // MovCam_AddInterpolator(cam, it) ret 4
    F_BcAddInterp = 0x76E750,                    // Session_BroadcastMovCamAddInterpolator(g+1EF0h, it) ret 4
    F_SetHandModeOverview = 0x7A6BC0,            // (cam, e, b flag, f, NativeString*, vars) ret 14h
    F_SetRefPos = 0x7A6CD0,                      // (cam, e, float* v, b flag, f, NativeString*, vars) ret 18h
    F_SetRefPosPolar = 0x7A6E60,                 // (cam, e, f a, f b, f c, b flag, f, NativeString*, vars) ret 20h
    F_BcRefPosPolar = 0x76D460,                  // (g+1EF0h, e, f a, f b, f c, b flag, f) ret 18h
    F_SetSecondaryTarget = 0x79D870,             // (cam, e, b flag, f, NativeString*, vars) ret 14h
    F_SetTompiModeWeak = 0x7A7F30,               // (cam, e1, float* v1, e2, float* v2, b flag, f, NativeString*, vars) ret 20h
    F_SetViktorMode = 0x7A7DE0,                  // (cam, e1, e2, f a, f b, b flag, f, NativeString*, vars) ret 20h
    F_PathInterface = 0x7AC9D0,                  // Entity_PathInterfaceForKind(ecx = e) fastcall ret 0 -> path*
    F_SetPathWalk = 0x7A7200,                    // (cam, path, i0, i1, f c, b flag, f, NativeString*, vars) ret 20h
    F_SetPathWalkPointProp = 0x7A74F0,           // (cam, LuaObject arg1 BY VALUE 14h, f a, b flag, f, NativeString*,
                                                 //  vars) ret 28h
    F_BcPathWalkPointProp = 0x76D5B0;            // (g+1EF0h, float* junk3, f a, b flag, f) ret 10h
constexpr u32 kSessMode = 0x1FE4;                // [g+1FE4h] == 1: broadcast the camera change
constexpr u32 kSession = 0x1EF0;                 // g + 1EF0h: session (ecx of the broadcasts)

struct MovCamTail {
    bool flag;
    float f;
    u32 name;   // char* (kAnimDefault "" when absent)
    u32 vars;   // LuaVariantVector* or 0
};
// the shared tail, see the header comment (k = 0-based index of the flag argument)
template <class H> MovCamTail ReadMovCamTail(H& h, int k) {
    MovCamTail t{true, 0.0f, kAnimDefault, 0u};
    if (h.ArgCount() >= k + 1 && h.ArgType(k) == 1) t.flag = h.ArgBool(k);
    if (h.ArgCount() >= k + 2 && h.ArgType(k + 1) == 3) t.f = static_cast<float>(h.ArgNum(k + 1));
    if (h.ArgCount() >= k + 3 && h.ArgType(k + 2) == 4) t.name = h.ArgStr(k + 2);
    if (h.ArgCount() >= k + 4) t.vars = h.ArgVariants(k + 4, -1, 4);
    return t;
}
// LuaValue_IsEntityHandle(arg k) ? unit.Ptr : 0
template <class H> u32 ArgEntityOr0(H& h, int k) { return h.ArgIsEntity(k) ? h.ArgPtr(k) : 0u; }
template <class H> u32 MovCamTarget(H& h) { return h.E(F_MovCamEnsure, h.U32(h.U32(kGui) + 0x98)); }

// 0x8B6740 MovCam_AddInterpolator(name, f2, f3, f4, f5): it = operator new(18h); it ? it = Init(it, &NativeString(name),
//   float(arg2), float(arg3), float(arg4), float(arg5)) : 0; MovCam_AddInterpolator(Ensure(cam), it);
//   [g+1FE4h] == 1 ? BroadcastAddInterpolator(g+1EF0h, it).   EXE CRASH: name not a string (NativeString_Assign(NULL)).
//   Init returns its this (0x7901BF mov eax, esi).
template <class H> int MovCam_AddInterpolator(H& h) {
    u32 it = h.New(0x18);
    if (it) {
        const u32 s = h.ArgStr(0);
        h.StrOrCrash(s);
        const float f5 = static_cast<float>(h.ArgNum(4)), f4 = static_cast<float>(h.ArgNum(3));
        const float f3 = static_cast<float>(h.ArgNum(2)), f2 = static_cast<float>(h.ArgNum(1));
        it = h.E(F_InterpInit, it, {s, BitsOf(f2), BitsOf(f3), BitsOf(f4), BitsOf(f5)});
    }
    h.E(F_MovCamAddInterp, MovCamTarget(h), {it});
    const u32 g = h.U32(kGame);
    if (h.U32(g + kSessMode) == 1) h.E(F_BcAddInterp, g + kSession, {it});
    return h.Results();
}

// 0x8B3270 MovCam_HandMode_Overview(unit [, flag, f, name, vars..]): SetHandModeOverview(Ensure, Ptr(arg1), tail)
template <class H> int MovCam_HandMode_Overview(H& h) {
    const u32 e = h.ArgPtr(0);
    const MovCamTail t = ReadMovCamTail(h, 1);
    h.E(F_SetHandModeOverview, MovCamTarget(h), {e, u32(t.flag), BitsOf(t.f), t.name, t.vars});
    return h.Results();
}

// 0x8B47E0 MovCam_PathWalk(unit, i0, i1, c [, flag, f, name, vars..]): p = PathInterfaceForKind(Ptr(arg1));
//   i0 = GetInteger(arg2) - 1, -1 -> 0; i1 = GetInteger(arg3) - 1, -1 -> ([p+8] ? ([p+0Ch] - [p+8]) sar 2 : 0) - 1;
//   SetPathWalk(Ensure, p, i0, i1, float(arg4), tail).   EXE CRASH: p == 0 and i1 == -1 ([0+8]).
template <class H> int MovCam_PathWalk(H& h) {
    const u32 p = h.E(F_PathInterface, h.ArgPtr(0));
    i32 i0 = static_cast<i32>(static_cast<u32>(LuaGetInteger(h.ArgNum(1))) - 1u);
    if (i0 == -1) i0 = 0;
    i32 i1 = static_cast<i32>(static_cast<u32>(LuaGetInteger(h.ArgNum(2))) - 1u);
    if (i1 == -1) {
        const u32 b = h.U32(p + 8);
        const i32 n = b ? (static_cast<i32>(h.U32(p + 0xC) - b) >> 2) : 0;
        i1 = static_cast<i32>(static_cast<u32>(n) - 1u);
    }
    const float c = static_cast<float>(h.ArgNum(3));
    const MovCamTail t = ReadMovCamTail(h, 4);
    h.E(F_SetPathWalk, MovCamTarget(h),
        {p, u32(i0), u32(i1), BitsOf(c), u32(t.flag), BitsOf(t.f), t.name, t.vars});
    return h.Results();
}

// 0x8B4DA0 MovCam_PathWalkPathPointPropertyPotlekokkal(points, a [, flag, f, name, vars..]):
//   SetPathWalkPointProperty(Ensure, <LuaObject arg1 by value (CopyConstruct 0xB66FA0)>, float(arg2), tail);
//   [g+1FE4h] == 1 ? BroadcastPathWalkPointProperty(g+1EF0h, &junk3, a, flag, f).
//   EXE QUIRK: the broadcast's first argument (a Vector3, written by the message as 3 floats) is the address of the
//   binding's LuaStateHolder stack slot: {vt CF8394h, L, owned byte + 3 stack bytes} when top >= 6, UNINITIALISED stack
//   otherwise. Not reproducible: the port passes 0 (DLL host: a zeroed float[3]); the harness does not compare it.
template <class H> int MovCam_PathWalkPathPointPropertyPotlekokkal(H& h) {
    const float a = static_cast<float>(h.ArgNum(1));
    const MovCamTail t = ReadMovCamTail(h, 2);
    h.E(F_SetPathWalkPointProp, MovCamTarget(h), {0u, BitsOf(a), u32(t.flag), BitsOf(t.f), t.name, t.vars});
    const u32 g = h.U32(kGame);
    if (h.U32(g + kSessMode) == 1) h.E(F_BcPathWalkPointProp, g + kSession, {0u, BitsOf(a), u32(t.flag), BitsOf(t.f)});
    return h.Results();
}

// 0x8B3740 MovCam_RefPos(unit|x, {v} [, flag, f, name, vars..]): SetRefPos(Ensure, IsEntity(arg1) ? Ptr : 0,
//   &ReadVector3(arg2), tail)
template <class H> int MovCam_RefPos(H& h) {
    const u32 e = ArgEntityOr0(h, 0);
    float v[3] = {0, 0, 0};
    h.ArgVec(1, v);
    const MovCamTail t = ReadMovCamTail(h, 2);
    h.E(F_SetRefPos, MovCamTarget(h),
        {e, BitsOf(v[0]), BitsOf(v[1]), BitsOf(v[2]), u32(t.flag), BitsOf(t.f), t.name, t.vars});
    return h.Results();
}

// 0x8B3C70 MovCam_RefPos_Polar(unit|x, a, b, c [, flag, f, name, vars..]): SetRefPosPolar(Ensure, IsEntity(arg1) ?
//   Ptr : 0, float(arg2), float(arg3), float(arg4), tail); [g+1FE4h] == 1 ? BroadcastRefPosModePolar(g+1EF0h, e, a, b,
//   c, flag, f)
template <class H> int MovCam_RefPos_Polar(H& h) {
    const u32 e = ArgEntityOr0(h, 0);
    const float a = static_cast<float>(h.ArgNum(1)), b = static_cast<float>(h.ArgNum(2));
    const float c = static_cast<float>(h.ArgNum(3));
    const MovCamTail t = ReadMovCamTail(h, 4);
    h.E(F_SetRefPosPolar, MovCamTarget(h),
        {e, BitsOf(a), BitsOf(b), BitsOf(c), u32(t.flag), BitsOf(t.f), t.name, t.vars});
    const u32 g = h.U32(kGame);
    if (h.U32(g + kSessMode) == 1)
        h.E(F_BcRefPosPolar, g + kSession, {e, BitsOf(a), BitsOf(b), BitsOf(c), u32(t.flag), BitsOf(t.f)});
    return h.Results();
}

// 0x8B60C0 MovCam_SetSecondaryTarget(unit|x [, flag, f, name, vars..]): SetSecondaryTarget(Ensure, IsEntity(arg1) ?
//   Ptr : 0, tail)
template <class H> int MovCam_SetSecondaryTarget(H& h) {
    const u32 e = ArgEntityOr0(h, 0);
    const MovCamTail t = ReadMovCamTail(h, 1);
    h.E(F_SetSecondaryTarget, MovCamTarget(h), {e, u32(t.flag), BitsOf(t.f), t.name, t.vars});
    return h.Results();
}

// 0x8B5870 MovCam_TompiModeWeak(unit1, {v1}, unit2, {v2} [, flag, f, name, vars..]): SetTompiModeWeak(Ensure,
//   Ptr(arg1), &v1, Ptr(arg3), &v2, tail)   (unlike MovCam_TompiMode: no nil check, nil -> Lua error on .Ptr)
template <class H> int MovCam_TompiModeWeak(H& h) {
    const u32 e1 = h.ArgPtr(0);
    float v1[3] = {0, 0, 0};
    h.ArgVec(1, v1);
    const u32 e2 = h.ArgPtr(2);
    float v2[3] = {0, 0, 0};
    h.ArgVec(3, v2);
    const MovCamTail t = ReadMovCamTail(h, 4);
    h.E(F_SetTompiModeWeak, MovCamTarget(h),
        {e1, BitsOf(v1[0]), BitsOf(v1[1]), BitsOf(v1[2]), e2, BitsOf(v2[0]), BitsOf(v2[1]), BitsOf(v2[2]), u32(t.flag),
         BitsOf(t.f), t.name, t.vars});
    return h.Results();
}

// 0x8B52F0 MovCam_ViktorMode(unit1, unit2, a, b [, flag, f, name, vars..]): SetViktorMode(Ensure, Ptr(arg1),
//   Ptr(arg2), float(arg3), float(arg4), tail)
template <class H> int MovCam_ViktorMode(H& h) {
    const u32 e1 = h.ArgPtr(0);
    const u32 e2 = h.ArgPtr(1);
    const float a = static_cast<float>(h.ArgNum(2)), b = static_cast<float>(h.ArgNum(3));
    const MovCamTail t = ReadMovCamTail(h, 4);
    h.E(F_SetViktorMode, MovCamTarget(h), {e1, e2, BitsOf(a), BitsOf(b), u32(t.flag), BitsOf(t.f), t.name, t.vars});
    return h.Results();
}
}  // namespace luabinding

#define LB_T4_LIST_MOVCAM(X)                                                                                          \
    X(MovCam_AddInterpolator, 0x8B6740) X(MovCam_HandMode_Overview, 0x8B3270) X(MovCam_PathWalk, 0x8B47E0)            \
    X(MovCam_PathWalkPathPointPropertyPotlekokkal, 0x8B4DA0) X(MovCam_RefPos, 0x8B3740)                               \
    X(MovCam_RefPos_Polar, 0x8B3C70) X(MovCam_SetSecondaryTarget, 0x8B60C0) X(MovCam_TompiModeWeak, 0x8B5870)         \
    X(MovCam_ViktorMode, 0x8B52F0)
