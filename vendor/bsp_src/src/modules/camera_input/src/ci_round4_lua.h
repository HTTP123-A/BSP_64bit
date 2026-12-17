// ci_round4_lua.h - Lua bindings luaMW_MovCam_* (port_camera_input_1211 luot 4, group lua, claude3, 11/12/2026). CHUA THU trong game.
// Translated from the exe listing (capstone, agents\claude3\port_camera_input_1211\tools\c.py), not guessed.
// All bindings share one shape (Lua4Begin / Lua4Tail / Lua4End below):
//   1. error text "luaMW_<name> failed:" built into a NativeString and freed again at once (dead in the exe, kept for call order);
//   2. static "luakod" string guard (bit 0 of a per-binding dword, dword - 4 zeroed);
//   3. LuaStateOwner borrowed from L (B66C00), call frame (B679B0), arguments through ArgumentAt (B677E0) temporaries;
//   4. engine call on MovCam = EnsureTarget([[E198C4] + 98h]) (stack args pushed before EnsureTarget belong to the Set*);
//   5. ResultCount (B66400) -> eax, frame Destruct, owner Close.
// SEH frame (fs:[0]) and the unwind state byte [esp+5xx] are compiler EH only: not mirrored (native uses C++ EH).
// Every Lua / string / pool helper is an exe child called through the Env (e.call) in exe order; temporaries live in e.local.
#pragma once
#include "ci_env.h"

namespace ci {
namespace lua4 {
enum : u32 {
    STR_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize, MEMMOVE = ::game::exe::fn::other::memcpy, POOL_GET = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, POOL_RET = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, STR_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign,
    OWNER_BORROW = ::game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, OPEN_FRAME = ::game::exe::fn::script::BSP_LuaObject_OpenCallFrame, ARG_AT = ::game::exe::fn::scriptArgs::argument, HANDLE_FROM = ::game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, DESTRUCT = ::game::exe::fn::lua::end,
    READ_VEC3 = ::game::exe::fn::script::BSP_LuaObject_ReadVector3, ARG_COUNT = ::game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, IS_BOOL = ::game::exe::fn::luaObject::isBoolean, GET_BOOL = ::game::exe::fn::mission::yesNo, IS_NUM = ::game::exe::fn::script::BSP_LuaObject_IsNumber,
    GET_NUM = ::game::exe::fn::scriptArgs::toNumber, IS_STR = ::game::exe::fn::script::BSP_LuaObject_IsString, GET_STR = ::game::exe::fn::lua::text, IS_NIL = ::game::exe::fn::planes::luaIsNil, GET_INT = ::game::exe::fn::scriptArgs::toInteger, IS_ENT = ::game::exe::fn::script::BSP_LuaValue_IsEntityHandle,
    HOLDER_CTOR = ::game::exe::fn::luaStateHolder::construct, OVR_CTOR = ::game::exe::fn::luaScriptOverrideList::construct, COLLECT = ::game::exe::fn::result::sinkCollectRange, OP_NEW = ::game::exe::fn::crt::newMemory, VAR_PUSH = ::game::exe::fn::luaVariantVector::pushBack,
    VAR_TIDY = ::game::exe::fn::luaVariantVector::tidy, HOLDER_DTOR = ::game::exe::fn::luaStateHolder::destruct, RESULT_COUNT = ::game::exe::fn::script::BSP_LuaObject_ResultCount, OWNER_CLOSE = ::game::exe::fn::mission::endScripts,
    ENSURE_TARGET = ::game::exe::fn::movCam::ensureTarget, EMPTY_CSTR = ::game::exe::var::strings::empty, LUAKOD = ::game::exe::var::text::luakod, MOVCAM_HOST = ::game::exe::var::view, SESSION = ::game::exe::var::theGame,
    INDEX_OF_NAME = ::game::exe::fn::camera_and_input::VehicleCameraArray_IndexOfName, PATH_IFACE = ::game::exe::fn::entity::pathOf, INTERP_INIT = ::game::exe::fn::app::BSP_MovCamInterpolator_Init_007900b0,
};
}

struct Lua4Call { u32 L, owner, frame, tmp, tmp2, str; };
struct Lua4Opt { u32 b; float num; u32 vec; };

// NativeString {len, char*}: pool block of len + 1 returned when the pointer is set
template <class E> void Lua4FreeStr(E& e, u32 s) {
    const u32 p = e.r32(s + 4);
    if (!p) return;
    const u32 n = e.r32(s) + 1;
    const u32 pool = e.call(lua4::POOL_GET, 0);
    e.call(lua4::POOL_RET, pool, {p, n, 1});
}

template <class E> Lua4Call Lua4Begin(E& e, u32 L, u32 errLen, u32 errText, u32 guard) {
    using namespace lua4;
    Lua4Call c{};
    c.L = L;
    const u32 s = e.local(8);
    e.w32(s, 0); e.w32(s + 4, 0);
    e.call(STR_RESIZE, s, {errLen, 1});
    if (const u32 p = e.r32(s + 4)) {
        const u32 n = e.r32(s) + 1;
        e.call(MEMMOVE, 0, {p, errText, n});
        const u32 pool = e.call(POOL_GET, 0);
        e.call(POOL_RET, pool, {p, n, 1});
    }
    if (!(e.r8(guard) & 1)) {
        e.w32(guard, e.r32(guard) | 1);
        const u32 s2 = e.local(8);
        e.call(STR_ASSIGN, s2, {LUAKOD});
        e.w32(guard - 4, 0);
        Lua4FreeStr(e, s2);
    }
    // LuaStateOwner = 4C8h bytes: B66C00 writes +4C4h (ref high-water mark, rewritten by the LuaObject registry
    // 0122F619). ResetSpeedLimits: [esp+30h] .. 4F8h (sub esp,4E8h + 4 pushes), not 4E8h.
    c.owner = e.local(0x4C8);
    e.call(OWNER_BORROW, c.owner, {L});
    c.frame = e.local(0x20);
    e.call(OPEN_FRAME, c.owner, {c.frame});
    c.tmp = e.local(0x20);
    c.tmp2 = e.local(0x20);
    c.str = e.local(8);
    return c;
}
template <class E> u32 Lua4At(E& e, const Lua4Call& c, u32 out, u32 idx) { return e.call(lua4::ARG_AT, c.frame, {out, idx}); }
template <class E> u32 Lua4ArgCount(E& e, const Lua4Call& c) { return e.call(lua4::ARG_COUNT, c.frame); }
template <class E> void Lua4Destruct(E& e, u32 obj) { e.call(lua4::DESTRUCT, obj); }
// At(idx) -> handle (888AA0), temporary destructed
template <class E> u32 Lua4Handle(E& e, const Lua4Call& c, u32 idx) {
    const u32 h = e.call(lua4::HANDLE_FROM, Lua4At(e, c, c.tmp, idx));
    Lua4Destruct(e, c.tmp);
    return h;
}
// At(idx) -> GetNumber (st0, stored to a float slot)
template <class E> float Lua4Number(E& e, const Lua4Call& c, u32 idx) {
    const float v = e.callf(lua4::GET_NUM, Lua4At(e, c, c.tmp, idx));
    Lua4Destruct(e, c.tmp);
    return v;
}
// ReadVector3 888760 fastcall(out, luaObj) into out
template <class E> void Lua4Vec3(E& e, const Lua4Call& c, u32 idx, u32 out) {
    const u32 o = Lua4At(e, c, c.tmp, idx);
    e.d().raw(lua4::READ_VEC3, out, o, nullptr, 0, R_EAX);
    Lua4Destruct(e, c.tmp);
}
// handle that is 0 unless IsEntityHandle (RefPos / RefPos_Polar)
template <class E> u32 Lua4OptEntity(E& e, const Lua4Call& c, u32 idx) {
    const u8 ise = u8(e.call(lua4::IS_ENT, Lua4At(e, c, c.tmp, idx)));
    Lua4Destruct(e, c.tmp);
    return ise ? Lua4Handle(e, c, idx) : 0;
}
// handle that is 0 when the argument IsNil (TompiMode): the IsNil temporary outlives the second one
template <class E> u32 Lua4HandleUnlessNil(E& e, const Lua4Call& c, u32 idx) {
    u32 h = 0;
    if (!u8(e.call(lua4::IS_NIL, Lua4At(e, c, c.tmp, idx)))) {
        h = e.call(lua4::HANDLE_FROM, Lua4At(e, c, c.tmp2, idx));
        Lua4Destruct(e, c.tmp2);
    }
    Lua4Destruct(e, c.tmp);
    return h;
}

// Optional tail from argument k: bool (default 1) at k, number (default 0) at k+1, string (default "") at k+2 into c.str,
// variant list (args k+3 .. end, collected from Lua index k+4) into a new 12-byte LuaVariantVector when the count reaches k+4 (else 0).
template <class E> Lua4Opt Lua4Tail(E& e, const Lua4Call& c, u32 k) {
    using namespace lua4;
    Lua4Opt o{1, 0.0f, 0};
    u8 is = 0;
    if (i32(Lua4ArgCount(e, c)) >= i32(k + 1)) { is = u8(e.call(IS_BOOL, Lua4At(e, c, c.tmp, k))); Lua4Destruct(e, c.tmp); }
    if (is) { o.b = u8(e.call(GET_BOOL, Lua4At(e, c, c.tmp, k))); Lua4Destruct(e, c.tmp); }
    is = 0;
    if (i32(Lua4ArgCount(e, c)) >= i32(k + 2)) { is = u8(e.call(IS_NUM, Lua4At(e, c, c.tmp, k + 1))); Lua4Destruct(e, c.tmp); }
    if (is) o.num = Lua4Number(e, c, k + 1);
    e.w32(c.str, 0); e.w32(c.str + 4, 0);
    e.call(STR_RESIZE, c.str, {0, 1});
    if (const u32 p = e.r32(c.str + 4)) e.call(MEMMOVE, 0, {p, EMPTY_CSTR, e.r32(c.str) + 1});
    is = 0;
    if (i32(Lua4ArgCount(e, c)) >= i32(k + 3)) { is = u8(e.call(IS_STR, Lua4At(e, c, c.tmp, k + 2))); Lua4Destruct(e, c.tmp); }
    if (is) {
        const u32 src = e.call(GET_STR, Lua4At(e, c, c.tmp, k + 2));
        u32 n = 0;
        if (src) while (e.r8(src + n)) ++n;
        e.call(STR_RESIZE, c.str, {n, 0});
        if (const u32 p = e.r32(c.str + 4)) e.call(MEMMOVE, 0, {p, src, e.r32(c.str)});
        Lua4Destruct(e, c.tmp);
    }
    if (i32(Lua4ArgCount(e, c)) >= i32(k + 4)) {
        const u32 holder = e.local(0x10), list = e.local(0x20);
        e.call(HOLDER_CTOR, holder, {c.L});
        e.call(OVR_CTOR, list, {holder});
        e.call(COLLECT, list, {k + 4, 0xFFFFFFFFu, 4});   // first = k + 4 (1-based Lua stack index of argument k + 3)
        const u32 v = e.call(OP_NEW, 0, {0xC});
        if (v) { e.w32(v, 0); e.w32(v + 4, 0); e.w32(v + 8, 0); }
        for (i32 i = 0; i < i32(e.r32(list + 0xC)); ++i) e.call(VAR_PUSH, v, {e.r32(list + 8) + 0x14u * u32(i)});
        e.call(VAR_TIDY, list);
        e.call(HOLDER_DTOR, holder);
        o.vec = v;
    }
    return o;
}
template <class E> u32 Lua4MovCam(E& e) { return e.call(lua4::ENSURE_TARGET, e.r32(e.r32(lua4::MOVCAM_HOST) + 0x98)); }
// session broadcast only when [[E188A8] + 1FE4h] == 1; returns this (session + 1EF0h) or 0
template <class E> u32 Lua4BroadcastTarget(E& e) {
    const u32 s = e.r32(lua4::SESSION);
    return e.r32(s + 0x1FE4) == 1 ? s + 0x1EF0 : 0;
}
template <class E> u32 Lua4End(E& e, const Lua4Call& c, bool str) {
    const u32 rc = e.call(lua4::RESULT_COUNT, c.frame);
    if (str) Lua4FreeStr(e, c.str);
    Lua4Destruct(e, c.frame);
    e.call(lua4::OWNER_CLOSE, c.owner);
    return rc;
}

// 008B6ED0 luaMW_MovCam_ResetSpeedLimits thiscall(L) -> eax: MovCam_ResetSpeedLimits 005CB970 (no EnsureTarget)
template <class E> u32 LuaMovCamResetSpeedLimits_8B6ED0(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x25, int(::game::exe::var::text::luaMW_MovCam_ResetSpeedLimits_failed), int(::game::exe::var::data::data_F883E4));
    e.call(::game::exe::fn::camera_and_input::MovCam_ResetSpeedLimits, e.r32(e.r32(lua4::MOVCAM_HOST) + 0x98));
    return Lua4End(e, c, false);
}

// 008B2FE0 luaMW_MovCam_HandMode_Deck(target, deck) thiscall(L) -> eax: deck = integer (1-based) or camera name
template <class E> u32 LuaMovCamHandModeDeck_8B2FE0(E& e, u32 L) {
    using namespace lua4;
    const Lua4Call c = Lua4Begin(e, L, 0x22, int(::game::exe::var::text::luaMW_MovCam_HandMode_Deck_failed), int(::game::exe::var::data::data_F8836C));
    const u32 h = Lua4Handle(e, c, 0);
    const u8 isn = u8(e.call(IS_NUM, Lua4At(e, c, c.tmp, 1)));
    Lua4Destruct(e, c.tmp);
    u32 idx = 0;
    if (isn) {
        idx = e.call(GET_INT, Lua4At(e, c, c.tmp, 1)) - 1;
        Lua4Destruct(e, c.tmp);
    } else {
        const u8 iss = u8(e.call(IS_STR, Lua4At(e, c, c.tmp, 1)));
        Lua4Destruct(e, c.tmp);
        if (iss) {
            const u32 src = e.call(GET_STR, Lua4At(e, c, c.tmp, 1));
            const u32 s = e.local(8);
            e.call(STR_ASSIGN, s, {src});
            idx = e.d().raw(INDEX_OF_NAME, h, s, nullptr, 0, R_EAX).eax;   // fastcall(cameraArray, NativeString*)
            Lua4FreeStr(e, s);
            Lua4Destruct(e, c.tmp);
        }
    }
    e.call(::game::exe::fn::camera_and_input::MovCam_SetHandModeDeck, Lua4MovCam(e), {h, idx});
    return Lua4End(e, c, false);
}

// 008B5DF0 luaMW_MovCam_TompiMode(target|nil, vec, ref|nil, vec) thiscall(L) -> eax
template <class E> u32 LuaMovCamTompiMode_8B5DF0(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x1E, int(::game::exe::var::text::luaMW_MovCam_TompiMode_failed), int(::game::exe::var::data::data_F883B4));
    const u32 v1 = e.local(12), v2 = e.local(12);
    const u32 h1 = Lua4HandleUnlessNil(e, c, 0);
    Lua4Vec3(e, c, 1, v1);
    const u32 h2 = Lua4HandleUnlessNil(e, c, 2);
    Lua4Vec3(e, c, 3, v2);
    e.call(::game::exe::fn::other::BSP_MovCam_SetTompiMode, Lua4MovCam(e), {h1, v1, h2, v2});
    return Lua4End(e, c, false);
}

// 008B5870 luaMW_MovCam_TompiModeWeak(target, vec, ref, vec[, bool, number, string, variants...]) thiscall(L) -> eax
template <class E> u32 LuaMovCamTompiModeWeak_8B5870(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x22, int(::game::exe::var::text::luaMW_MovCam_TompiModeWeak_failed), int(::game::exe::var::data::data_F883AC));
    const u32 v1 = e.local(12), v2 = e.local(12);
    const u32 h1 = Lua4Handle(e, c, 0);
    Lua4Vec3(e, c, 1, v1);
    const u32 h2 = Lua4Handle(e, c, 2);
    Lua4Vec3(e, c, 3, v2);
    const Lua4Opt o = Lua4Tail(e, c, 4);
    e.call(::game::exe::fn::other::BSP_MovCam_SetTompiModeWeak, Lua4MovCam(e), {h1, v1, h2, v2, o.b, bf(o.num), c.str, o.vec});
    return Lua4End(e, c, true);
}

// 008B3270 luaMW_MovCam_HandMode_Overview(target[, bool, number, string, variants...]) thiscall(L) -> eax
template <class E> u32 LuaMovCamHandModeOverview_8B3270(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x26, int(::game::exe::var::text::luaMW_MovCam_HandMode_Overview_failed), int(::game::exe::var::data::data_F88374));
    const u32 h = Lua4Handle(e, c, 0);
    const Lua4Opt o = Lua4Tail(e, c, 1);
    e.call(::game::exe::fn::camera_and_input::MovCam_SetHandModeOverview, Lua4MovCam(e), {h, o.b, bf(o.num), c.str, o.vec});
    return Lua4End(e, c, true);
}

// 008B3740 luaMW_MovCam_RefPos(entity|x, vec[, bool, number, string, variants...]) thiscall(L) -> eax
template <class E> u32 LuaMovCamRefPos_8B3740(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x1B, int(::game::exe::var::text::luaMW_MovCam_RefPos_failed), int(::game::exe::var::data::data_F8837C));
    const u32 v = e.local(12);
    const u32 h = Lua4OptEntity(e, c, 0);
    Lua4Vec3(e, c, 1, v);
    const Lua4Opt o = Lua4Tail(e, c, 2);
    e.call(::game::exe::fn::camera_and_input::MovCam_SetRefPos, Lua4MovCam(e), {h, v, o.b, bf(o.num), c.str, o.vec});
    return Lua4End(e, c, true);
}

// 008B3C70 luaMW_MovCam_RefPos_Polar(entity|x, n1, n2, n3[, bool, number, string, variants...]) thiscall(L) -> eax
// + session broadcast 0076D460 (same values, no string / variants) when the session mode is 1
template <class E> u32 LuaMovCamRefPosPolar_8B3C70(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x21, int(::game::exe::var::text::luaMW_MovCam_RefPos_Polar_failed), int(::game::exe::var::data::data_F88384));
    const u32 h = Lua4OptEntity(e, c, 0);
    const float n1 = Lua4Number(e, c, 1), n2 = Lua4Number(e, c, 2), n3 = Lua4Number(e, c, 3);
    const Lua4Opt o = Lua4Tail(e, c, 4);
    e.call(::game::exe::fn::other::BSP_MovCam_SetRefPosPolar, Lua4MovCam(e), {h, bf(n1), bf(n2), bf(n3), o.b, bf(o.num), c.str, o.vec});
    if (const u32 bt = Lua4BroadcastTarget(e)) e.call(::game::exe::fn::network::Session_BroadcastMovCamRefPosModePolar, bt, {h, bf(n1), bf(n2), bf(n3), o.b, bf(o.num)});
    return Lua4End(e, c, true);
}

// 008B52F0 luaMW_MovCam_ViktorMode(target, ref, n1, n2[, bool, number, string, variants...]) thiscall(L) -> eax
template <class E> u32 LuaMovCamViktorMode_8B52F0(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x1F, int(::game::exe::var::text::luaMW_MovCam_ViktorMode_failed), int(::game::exe::var::data::data_F883A4));
    const u32 h1 = Lua4Handle(e, c, 0), h2 = Lua4Handle(e, c, 1);
    const float n1 = Lua4Number(e, c, 2), n2 = Lua4Number(e, c, 3);
    const Lua4Opt o = Lua4Tail(e, c, 4);
    e.call(::game::exe::fn::camera_and_input::MovCam_SetViktorMode, Lua4MovCam(e), {h1, h2, bf(n1), bf(n2), o.b, bf(o.num), c.str, o.vec});
    return Lua4End(e, c, true);
}

// 008B47E0 luaMW_MovCam_PathWalk(entity, from, to, speed[, bool, number, string, variants...]) thiscall(L) -> eax
// from/to are 1-based; from 0 -> 0, to 0 -> last point of the entity's path ((end - begin) / 4 - 1, -1 when empty)
template <class E> u32 LuaMovCamPathWalk_8B47E0(E& e, u32 L) {
    using namespace lua4;
    const Lua4Call c = Lua4Begin(e, L, 0x1D, int(::game::exe::var::text::luaMW_MovCam_PathWalk_failed), int(::game::exe::var::data::data_F88394));
    const u32 pi = e.call(PATH_IFACE, e.call(HANDLE_FROM, Lua4At(e, c, c.tmp, 0)));
    Lua4Destruct(e, c.tmp);
    u32 i1 = e.call(GET_INT, Lua4At(e, c, c.tmp, 1)) - 1;
    Lua4Destruct(e, c.tmp);
    if (i1 == 0xFFFFFFFFu) i1 = 0;
    u32 i2 = e.call(GET_INT, Lua4At(e, c, c.tmp, 2)) - 1;
    Lua4Destruct(e, c.tmp);
    if (i2 == 0xFFFFFFFFu) {
        const u32 b = e.r32(pi + 8);
        i2 = (b ? u32(i32(e.r32(pi + 0xC) - b) >> 2) : 0u) - 1;
    }
    const float sp = Lua4Number(e, c, 3);
    const Lua4Opt o = Lua4Tail(e, c, 4);
    e.call(::game::exe::fn::camera_and_input::MovCam_SetPathWalk, Lua4MovCam(e), {pi, i1, i2, bf(sp), o.b, bf(o.num), c.str, o.vec});
    return Lua4End(e, c, true);
}

// 008B6740 luaMW_MovCam_AddInterpolator(name, a, b, c, d) thiscall(L) -> eax: new 18h-byte MovCamInterpolator (Init 007900B0)
// handed to MovCam_AddInterpolator 0079F6D0 (+ session broadcast 0076E750 when the session mode is 1).
// Argument temporaries are taken in the exe order 0, 4, 3, 2, 1 and the numbers read 4, 3, 2, 1; destructed 1, 2, 3, 4, string, 0.
template <class E> u32 LuaMovCamAddInterpolator_8B6740(E& e, u32 L) {
    using namespace lua4;
    const Lua4Call c = Lua4Begin(e, L, 0x24, int(::game::exe::var::text::luaMW_MovCam_AddInterpolator_failed), int(::game::exe::var::data::data_F883CC));
    u32 obj = e.call(OP_NEW, 0, {0x18});
    if (obj) {
        const u32 t0 = e.local(0x20), t4 = e.local(0x20), t3 = e.local(0x20), t2 = e.local(0x20), t1 = e.local(0x20), s = e.local(8);
        const u32 src = e.call(GET_STR, Lua4At(e, c, t0, 0));
        e.call(STR_ASSIGN, s, {src});
        const u32 o4 = Lua4At(e, c, t4, 4), o3 = Lua4At(e, c, t3, 3), o2 = Lua4At(e, c, t2, 2), o1 = Lua4At(e, c, t1, 1);
        const float n4 = e.callf(GET_NUM, o4), n3 = e.callf(GET_NUM, o3), n2 = e.callf(GET_NUM, o2), n1 = e.callf(GET_NUM, o1);
        obj = e.call(INTERP_INIT, obj, {s, bf(n1), bf(n2), bf(n3), bf(n4)});
        Lua4Destruct(e, t1); Lua4Destruct(e, t2); Lua4Destruct(e, t3); Lua4Destruct(e, t4);
        Lua4FreeStr(e, s);
        Lua4Destruct(e, t0);
    }
    e.call(::game::exe::fn::other::BSP_MovCam_AddInterpolator, Lua4MovCam(e), {obj});
    if (const u32 bt = Lua4BroadcastTarget(e)) e.call(::game::exe::fn::network::Session_BroadcastMovCamAddInterpolator, bt, {obj});
    return Lua4End(e, c, false);
}

// ---- other bindings at the top of the remaining list (same shape)
namespace lua4 {
// fld/fstp of a float slot quiets a signalling NaN (x87); every other bit pattern unchanged
inline u32 FldCopy(u32 b) { return ((b & 0x7F800000u) == 0x7F800000u && (b & 0x7FFFFFu) && !(b & 0x400000u)) ? (b | 0x400000u) : b; }
}

// 008BFEE0 luaMW_GetMapCursorPos() thiscall(L) -> eax: new result table {map+554h, 0, map+558h} (map = [[E198C4] + 54h]),
// filled by SetVector3Fields 0088BA30 fastcall(table, vec*). movss copies: bits unchanged.
template <class E> u32 LuaGetMapCursorPos_8BFEE0(E& e, u32 L) {
    const Lua4Call c = Lua4Begin(e, L, 0x1D, int(::game::exe::var::text::luaMW_GetMapCursorPos_failed), int(::game::exe::var::data::data_F885F4));
    const u32 tbl = e.local(0x20), v = e.local(12);
    e.call(::game::exe::fn::luaObject::newTable, c.frame, {tbl});   // LuaObject_NewTable(frame, out)
    const u32 map = e.r32(e.r32(lua4::MOVCAM_HOST) + 0x54);
    e.w32(v, e.r32(map + 0x554)); e.w32(v + 4, 0); e.w32(v + 8, e.r32(map + 0x558));
    e.d().raw(int(::game::exe::fn::script::BSP_LuaObject_SetVector3Fields), tbl, v, nullptr, 0, R_EAX);
    Lua4Destruct(e, tbl);
    return Lua4End(e, c, false);
}

// 008C0070 luaMW_ForceMapCursorPos(vec | false) thiscall(L) -> eax: bool false -> 0059AD50 (release, thiscall map);
// bool true -> nothing; otherwise HudMapScreen_ForceCursorPos 0059AD20(map, vec*)
template <class E> u32 LuaForceMapCursorPos_8C0070(E& e, u32 L) {
    using namespace lua4;
    const Lua4Call c = Lua4Begin(e, L, 0x1F, int(::game::exe::var::text::luaMW_ForceMapCursorPos_failed), int(::game::exe::var::data::data_F885FC));
    const u8 isb = u8(e.call(IS_BOOL, Lua4At(e, c, c.tmp, 0)));
    Lua4Destruct(e, c.tmp);
    if (isb) {
        const bool release = u8(e.call(GET_BOOL, Lua4At(e, c, c.tmp, 0))) == 0;
        Lua4Destruct(e, c.tmp);
        if (release) e.call(::game::exe::fn::script::function_59AD50, e.r32(e.r32(MOVCAM_HOST) + 0x54));
    } else {
        const u32 v = e.local(12);
        Lua4Vec3(e, c, 0, v);
        e.call(::game::exe::fn::hud::BSP_HudMapScreen_ForceCursorPos, e.r32(e.r32(MOVCAM_HOST) + 0x54), {v});
    }
    return Lua4End(e, c, false);
}

// 0088EDC0 luaMW_GetControlFactor(entity, controlName[, index]) thiscall(L) -> eax: entity vt+1A4h(&name, index, float* out),
// result pushed with LuaObject_PushFloat 00B66480(frame, float). index = 0 when exactly 2 arguments.
template <class E> u32 LuaGetControlFactor_88EDC0(E& e, u32 L) {
    using namespace lua4;
    const Lua4Call c = Lua4Begin(e, L, 0x1E, int(::game::exe::var::text::luaMW_GetControlFactor_failed), int(::game::exe::var::data::data_F879F4));
    const u32 out = e.local(4);
    e.call(STR_ASSIGN, c.str, {e.call(GET_STR, Lua4At(e, c, c.tmp, 1))});
    Lua4Destruct(e, c.tmp);
    u32 idx = 0;
    if (Lua4ArgCount(e, c) != 2) { idx = e.call(GET_INT, Lua4At(e, c, c.tmp, 2)); Lua4Destruct(e, c.tmp); }
    const u32 h = Lua4Handle(e, c, 0);
    e.v(h, 0x1A4, {c.str, idx, out});
    e.call(::game::exe::fn::script::BSP_LuaObject_PushFloat, c.frame, {FldCopy(e.r32(out))});
    return Lua4End(e, c, true);
}

#if defined(_M_IX86)
// x86 thunk env for this group: the LuaStateOwner (4B8h bytes) + LuaObject temporaries do not fit GameEnv's 512-byte local area.
struct Lua4GameEnv : EnvBase<Lua4GameEnv> {
    u8 mem[0x800]; u32 used = 0;
    u8 r8(u32 a) { return *reinterpret_cast<u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<u32*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<u32*>(a) = v; }
    u32 mark() { return used; }
    void release(u32 m) { used = m; }
    u32 local(u32 n) { u32 p = used; used += (n + 15u) & ~15u; return x32::low32(mem) + p; }   // the env lives on the stack (below 4 GB), never static
    Ret raw(u32 t, u32 ecx, u32 edx, const u32* a, int n, int kind) { Ret r{0, 0}; r.eax = CallX86(t, ecx, edx, a, n, kind, &r.st0); return r; }
};
#endif
}  // namespace ci