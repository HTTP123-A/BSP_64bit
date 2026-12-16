// mr_rules5_marker.h - mission_rules turn 5 part "marker" (port_mission_rules_1211 luot 5, 11/12/2026). CHUA THU trong game.
// MarkerInstance ctor / dtor / UpdatePose, MarkerClass ctor, MarkerClasses_LoadGlobals (Lua), MarkerManager
// ForgetEntity / SerializeState / DeserializeState, translated from the capstone listings asm/006d74d0, 006d7fc0,
// 006d8750, 006d8fc0, 006d95d0, 006dbeb0, 006dda40, 006de5c0 (bsp_vanilla.exe == bsp_hybrid.exe bytes).
// Same rules as mr_rules.h..4: template<class E>, children stay in the exe (e.call in exe order with the exe
// arguments), x87 -> template R (PC24 float / PC53 double), exe SEH frames not rebuilt. Checked-iterator traps
// (_invalid_parameter_noinfo) are ALL kept exactly as in the exe (cheap; the harness then kills every Jcc mutant).
// Locals: one block per function laid out like the exe frame (F + off == exe [E + off], E = esp after the register
// pushes), so children get pointers to the same slots as in the exe.
//
// Layout (MarkerManager, see marker_update_6dc1a0 in mr_rules.h):
//   +14 map<id, map<NativeString, MarkerInstance*>>: outer node +C key (int), +10 inner map {+4 head}; inner node
//       +C key len, +10 key buf, +14 instance. ++ outer 6D6B70, ++ inner 6D7D20.
//   +20 map<K, map<NativeString, MarkerInstance*>>: outer node +C key (written as kind 5 = pointer to it), +18 inner
//       map {+4 head}. ++ outer 6D7DA0.
//   +2C / +38 set<GuiElement*>: +30 / +3C head, +34 / +40 size, node +C element. ++ 6D6AD0.
// MarkerInstance: +0 vt CF8F68, +4 entity, +8 vec3 offset, +14 MarkerClass*, +18 resource object (+C scene node),
//   +1C phase. MarkerClass: +0 vt CF8F78, +4 NativeString mesh, +C NativeString anim, +14 resource, +18 int,
//   +1C bool, +18 of the class is also read as the pose kind by UpdatePose (0 none, 1 rotX, 2 rotY, 3 rotZ, 4 bob).
// Serialize writer / Deserialize reader: vt+4 BeginGroup(desc), vt+8 EndGroup(), vt+C Write(key desc, value desc),
//   reader vt+10 Read(key desc, dst desc), vt+14 HasKey(desc) -> al. Descriptors = 8 bytes {kind, value} BY VALUE
//   (callee pop). The byte format is the writer's: the port produces exactly the exe call sequence / descriptors.
#pragma once
#include "mr_rules.h"

namespace mr {

constexpr u32 MK_VT_INSTANCE = ::game::exe::var::rdata::rdata_CF8F68;
constexpr u32 MK_VT_CLASS = ::game::exe::var::rdata::rdata_CF8F78;
constexpr u32 MK_EMPTY = ::game::exe::var::data::data_E19980;        // static "" used when a NativeString buffer is null
constexpr u32 MK_REGISTRY = ::game::exe::var::data::data_E19974;     // MarkerClassRegistry (ecx of 6DBC10 LookupOrInsert)
constexpr u32 MK_UPDATE_POSE = ::game::exe::fn::other::BSP_MarkerInstance_UpdatePose;  // ported (fn 84), called through its exe address like the exe
constexpr u32 MK_CLASS_CTOR = ::game::exe::fn::other::BSP_MarkerClass_Construct;   // ported (fn 86), idem
constexpr u32 MK_IT_INNER = ::game::exe::fn::other::fn_6D7D20;     // ++ inner map iterator
constexpr u32 MK_IT_A = ::game::exe::fn::other::fn_6D6B70;         // ++ outer map +14
constexpr u32 MK_IT_B = ::game::exe::fn::other::fn_6D7DA0;         // ++ outer map +20
constexpr u32 MK_IT_SET = ::game::exe::fn::other::fn_6D6AD0;       // ++ set +2C / +38
constexpr u32 MK_COPY44 = ::game::exe::fn::other::BSP_Matrix_Copy4x4X87;       // Matrix_Copy4x4X87(src) thiscall, ret 4
constexpr u32 MK_ROTX = ::game::exe::fn::ship::moveRamps;         // Matrix_BuildRotationX fastcall(ecx = out, edx = &angle) -> eax, ret 0
constexpr u32 MK_ROTY = ::game::exe::fn::matrix::buildRotationY;         // Matrix_BuildRotationY, idem
constexpr u32 MK_ROTZN = ::game::exe::fn::scene::Matrix_SetRotationZNegated;        // Matrix_SetRotationZNegated(float) thiscall -> eax, ret 4
constexpr u32 MK_BUILDPATH = ::game::exe::fn::hud::BSP_GuiElement_BuildPath;    // GuiElement_BuildPath fastcall(ecx = out NativeString, edx = element) -> eax
constexpr u32 MK_FINDWIDGET = ::game::exe::fn::menu::GuiManager_FindWidgetByDottedPath;   // GuiManager_FindWidgetByDottedPath(ecx = NativeString*) -> widget, ret 0
constexpr u32 MK_SET_INSERT = ::game::exe::fn::other::fn_6DA5B0;   // set<GuiElement*>::insert(out pair, const T*) ret 8
// writer / reader key strings (addresses only)
constexpr u32 MK_S_MARKERS = ::game::exe::var::text::entityMarkers, MK_S_NAME = ::game::exe::var::strings::type, MK_S_ENTITY = ::game::exe::var::text::id, MK_S_MARKERS2 = ::game::exe::var::text::positionMarkers,
              MK_S_KEY2 = ::game::exe::var::text::pos, MK_S_SET1 = ::game::exe::var::text::guiHighlights, MK_S_SET2 = ::game::exe::var::text::recursiveGuiHighlights;


// ------------------------------------------------------------------ x87 helpers. NaN rule (HOW_TO_SUBMIT): one NaN
// operand -> that NaN made quiet; two -> the larger significand, equal significands -> positive. Values in double.
inline bool mk_isnan(double v) { return v != v; }
inline double mk_nan2(double a, double b) {
    uint64_t ba, bb;
    std::memcpy(&ba, &a, 8);
    std::memcpy(&bb, &b, 8);
    const uint64_t q = 0x0008000000000000ull, man = 0x000FFFFFFFFFFFFFull;
    uint64_t r;
    if (mk_isnan(a) && mk_isnan(b)) {
        const uint64_t ma = (ba | q) & man, mb = (bb | q) & man;
        r = ma > mb ? ba : (mb > ma ? bb : (((ba ^ bb) >> 63) ? (ba & ~(1ull << 63)) : ba));   // QEMU / CPU
    } else {
        r = mk_isnan(a) ? ba : bb;
    }
    r |= q;
    double d;
    std::memcpy(&d, &r, 8);
    return d;
}
template <class R> inline double mk_add(double a, double b) {
    return (mk_isnan(a) || mk_isnan(b)) ? mk_nan2(a, b) : xadd<R>(a, b);
}
template <class R> inline double mk_mul(double a, double b) {
    return (mk_isnan(a) || mk_isnan(b)) ? mk_nan2(a, b) : xmul<R>(a, b);
}
// FSIN of a float operand, FSTP dword: |x| >= 2^63 -> C2 set, ST0 unchanged; inf -> invalid (default NaN FFC00000).
inline float mk_fsin(float a) {
    if (mk_isnan(a)) return fbits(bitsf(a) | 0x00400000u);
    if (std::isinf(a)) return fbits(0xFFC00000u);
    if (std::fabs((double)a) >= 9223372036854775808.0) return a;
    return (float)std::sin((double)a);
}

// NativeString *dst = *src as the exe inlines it (dst already {0, 0}): skipped when dst == src.
template <class E>
inline void mk_str_copy(E& e, u32 dst, u32 src) {
    if (dst != src) msg_str_copy(e, dst, src);
}
// local NativeString {0, 0} <- C string p (strlen inline, Resize(len, 1), memcpy(buf, p, len + 1) if buf)
template <class E>
inline void mk_str_from_c(E& e, u32 str, u32 p) {
    e.w32(str, 0);
    e.w32(str + 4, 0);
    u32 n = 0;
    while (e.r8(p + n) != 0) ++n;
    call_v(e, G_STR_RESIZE, str, {n, 1});
}

// ================================================================== MarkerInstance
// 006D74D0 MarkerInstance_Destruct (ret 0)
template <class E>
void mk_instance_dtor_6d74d0(E& e, u32 s) {
    e.w32(s, MK_VT_INSTANCE);
    const u32 o = e.r32(s + 0x18);
    if (o) {
        call_v(e, vfn(e, o, 4), o, {1});   // scalar deleting dtor
        e.w32(s + 0x18, 0);
    }
}

// 006D7FC0 MarkerInstance_UpdatePose (ret 0). Frame F (E = esp after push esi): +4 angle, +8 a, +C vec3 position,
// +18 matrix M (identity, row 3 = position) -> resource node vt34(&M); +58 T, +98 R scratch matrices.
template <class R, class E>
void mk_update_pose_6d7fc0_t(E& e, u32 s) {
    if (e.r32(e.r32(s + 0x14) + 0x18) == 0) return;
    const u32 mk = e.local_mark();
    const u32 F = e.local(0xD8);
    const u32 ent = e.r32(s + 4);
    u32 src = s + 8;
    if (ent) {
        if (e.r8(ent + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, ent, {});   // EntityPose_RefreshWorld
        src = ent + 0xFC;
    }
    e.w32(F + 0xC, e.r32(src));
    e.w32(F + 0x10, e.r32(src + 4));
    e.w32(F + 0x14, e.r32(src + 8));
    for (u32 i = 0; i < 16; ++i) e.w32(F + 0x18 + 4 * i, (i % 5) == 0 ? 0x3F800000u : 0u);
    const double t = (double)e.rf(e.r32(G_GAME) + 0x64C);
    const u32 kind = e.r32(e.r32(s + 0x14) + 0x18);
    const float a = (float)mk_add<R>(mk_add<R>(t, t), (double)e.rf(s + 0x1C));   // 2 * time + phase, FSTP dword
    const u32 ab = bitsf(a);
    e.w32(F + 8, ab);
    if (kind == 1 || kind == 2) {
        e.w32(F + 4, is_nan_bits(ab) ? (ab | 0x00400000u) : (ab ^ 0x80000000u));   // -0.0f - a (subss)
        const u32 r = call_x(e, kind == 1 ? MK_ROTX : MK_ROTY, F + 0x98, F + 4, {});
        call_v(e, MK_COPY44, F + 0x58, {r});
        call_v(e, MK_COPY44, F + 0x18, {F + 0x58});
    } else if (kind == 3) {
        const u32 r = call_i(e, MK_ROTZN, F + 0x98, {fcopy(ab)});
        call_v(e, MK_COPY44, F + 0x18, {r});
    } else if (kind == 4) {
        const float sn = fbits(bitsf(mk_fsin(a)) & 0x7FFFFFFFu);
        const double y = mk_add<R>(mk_mul<R>((double)sn, 25.0), (double)e.rf(F + 0x10));
        e.wf(F + 0x10, (float)y);
    }
    e.w32(F + 0x48, e.r32(F + 0xC));
    e.w32(F + 0x4C, e.r32(F + 0x10));
    e.w32(F + 0x50, e.r32(F + 0x14));
    const u32 node = e.r32(e.r32(s + 0x18) + 0xC);
    call_v(e, vfn(e, node, 0x34), node, {F + 0x18});   // SetLocalMatrix(&M)
    e.local_release(mk);
}
template <class E>
void mk_update_pose_6d7fc0(E& e, u32 s) {
    if (pc_mode() == PC53) mk_update_pose_6d7fc0_t<double>(e, s); else mk_update_pose_6d7fc0_t<float>(e, s);
}

// 006D8750 MarkerInstance_Construct(cls, entity, x, y, z) ret 14h -> eax = self.
// Resource = cls->+14->vt8(0, 1.0f); register its node under [Game+19EC]; phase = 0 (cls+1C) or Random(0, 4242).
template <class R, class E>
u32 mk_instance_ctor_6d8750_t(E& e, u32 s, u32 cls, u32 ent, u32 x, u32 y, u32 z) {
    e.w32(s + 4, ent);
    e.w32(s, MK_VT_INSTANCE);
    e.w32(s + 8, x);
    e.w32(s + 0xC, y);
    e.w32(s + 0x10, z);
    e.w32(s + 0x14, cls);
    const u32 res = e.r32(cls + 0x14);
    const u32 o = call_i(e, vfn(e, res, 8), res, {0, 0x3F800000u});   // Create(0, 1.0f)
    e.w32(s + 0x18, o);
    const u32 root = e.r32(e.r32(G_GAME) + 0x19EC);
    call_v(e, ::game::exe::fn::ship::initModel, e.r32(o + 0xC), {root});                       // Node_PropagateRootRegistration
    if (e.r8(e.r32(s + 0x14) + 0x1C) != 0) {
        e.w32(s + 0x1C, 0);
    } else {
        const u32 ra[2] = {0u, ::game::exe::floatBits(4242.0f)};   // fldz / fld [CF8F74] = 4242.0f, FSTP dword
        const double r = e.call(::game::exe::fn::random::between, 1, ra, 2, RET_ST0).st0;
        e.wf(s + 0x1C, (float)r);                                          // Random_UniformFloatRange(0, 4242)
    }
    call_v(e, MK_UPDATE_POSE, s, {});
    return s;
}
template <class E>
u32 mk_instance_ctor_6d8750(E& e, u32 s, u32 cls, u32 ent, u32 x, u32 y, u32 z) {
    return pc_mode() == PC53 ? mk_instance_ctor_6d8750_t<double>(e, s, cls, ent, x, y, z)
                             : mk_instance_ctor_6d8750_t<float>(e, s, cls, ent, x, y, z);
}

// ================================================================== MarkerClass
// 006D8FC0 MarkerClass_Construct(const NativeString* mesh, const NativeString* anim, int a2, bool a3) ret 10h -> eax.
// Resource = Resource_LoadWithGameFactory(NativeString(anim.buf or "")) (temporary freed to the pool).
template <class E>
u32 mk_class_ctor_6d8fc0(E& e, u32 s, u32 mesh, u32 anim, u32 a2, u32 a3) {
    e.w32(s, MK_VT_CLASS);
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    mk_str_copy(e, s + 4, mesh);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    mk_str_copy(e, s + 0xC, anim);
    e.w32(s + 0x18, a2);
    e.w8(s + 0x1C, (u8)a3);
    u32 p = e.r32(s + 0x10);
    if (!p) p = MK_EMPTY;
    const u32 mk = e.local_mark();
    const u32 T = e.local(8);
    call_v(e, MSG_ASSIGN, T, {p});                 // NativeString(const char*) into the uninitialised local
    const u32 r = call_i(e, ::game::exe::fn::effect::load, T, {});       // Resource_LoadWithGameFactory
    const u32 buf = e.r32(T + 4);
    e.w32(s + 0x14, r);
    msg_free(e, buf, buf ? e.r32(T) : 0);
    e.local_release(mk);
    return s;
}

// 006DBEB0 MarkerClasses_LoadGlobals (ret 0, ecx unused): for each (name, t) of Lua global MarkerClasses:
// registry[name] = new MarkerClass(name, t.Mesh, t.Anim, t.Synchronized). Frame F (E = esp after push edi):
// +10 name, +18 mesh (NativeString), +20 synchronized byte, +24 value, +38 key, +4C table, +64 / +78 / +8C LuaObject temps.
template <class E>
void mk_load_globals_6dbeb0(E& e) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0xB0);
    const u32 gl = call_i(e, ::game::exe::fn::lua::globals, e.r32(G_GAME) + 0x1A0C, {F + 0x78});   // LuaStateOwner_GetGlobals
    call_i(e, ::game::exe::fn::lua::byName, gl, {F + 0x4C, ::game::exe::var::text::MarkerClasses});                              // ["MarkerClasses"]
    call_v(e, ::game::exe::fn::lua::end, F + 0x78, {});
    call_v(e, ::game::exe::fn::luaObject::construct, F + 0x38, {});
    call_v(e, ::game::exe::fn::luaObject::construct, F + 0x24, {});
    call_v(e, ::game::exe::fn::mission::firstPair, F + 0x4C, {F + 0x38, F + 0x24});                        // IterateFirst(&key, &value)
    while ((call_i(e, ::game::exe::fn::mission::pairsOver, F + 0x4C, {F + 0x38}) & 0xFF) == 0) {            // !IsUnbound(key)
        const u32 kp = call_i(e, ::game::exe::fn::lua::text, F + 0x38, {});                       // key:GetString()
        mk_str_from_c(e, F + 0x10, kp);
        if (e.r32(F + 0x14)) call_v(e, G_MEMCPY, 0, {e.r32(F + 0x14), kp, e.r32(F + 0x10) + 1});
        u32 o = call_i(e, ::game::exe::fn::lua::byName, F + 0x24, {F + 0x8C, ::game::exe::var::scene::textMesh});            // ["Mesh"]
        const u32 mp = call_i(e, ::game::exe::fn::lua::text, o, {});
        mk_str_from_c(e, F + 0x18, mp);
        const u32 mbuf = e.r32(F + 0x1C), mlen = e.r32(F + 0x18);
        if (mbuf) call_v(e, G_MEMCPY, 0, {mbuf, mp, mlen + 1});
        call_v(e, ::game::exe::fn::lua::end, F + 0x8C, {});
        o = call_i(e, ::game::exe::fn::lua::byName, F + 0x24, {F + 0x64, ::game::exe::var::text::Anim});                // ["Anim"]
        const u32 anim = call_i(e, ::game::exe::fn::scriptArgs::toInteger, o, {});                            // GetInteger
        call_v(e, ::game::exe::fn::lua::end, F + 0x64, {});
        o = call_i(e, ::game::exe::fn::lua::byName, F + 0x24, {F + 0x64, ::game::exe::var::text::Synchronized});                // ["Synchronized"]
        e.w8(F + 0x20, (u8)call_i(e, ::game::exe::fn::mission::yesNo, o, {}));                         // GetBoolean -> al
        call_v(e, ::game::exe::fn::lua::end, F + 0x64, {});
        const u32 nw = call_i(e, G_NEW, 0, {0x20});
        // the 4th argument is the whole dword at F+20: 3 upper bytes = whatever the stack slot held (harness mask FF)
        const u32 cls = nw ? call_i(e, MK_CLASS_CTOR, nw, {F + 0x10, F + 0x18, anim, e.r32(F + 0x20)}) : 0;
        const u32 slot = call_i(e, ::game::exe::fn::other::BSP_MarkerClassRegistry_LookupOrInsert, MK_REGISTRY, {F + 0x10});           // LookupOrInsert(&name)
        e.w32(slot, cls);
        msg_free(e, mbuf, mlen);                                                  // cached ptr / len (exe edi / ebp)
        const u32 nb = e.r32(F + 0x14);
        msg_free(e, nb, nb ? e.r32(F + 0x10) : 0);
        call_v(e, ::game::exe::fn::mission::nextPair, F + 0x4C, {F + 0x38, F + 0x24});                    // IterateNext
    }
    call_v(e, ::game::exe::fn::lua::end, F + 0x24, {});
    call_v(e, ::game::exe::fn::lua::end, F + 0x38, {});
    call_v(e, ::game::exe::fn::lua::end, F + 0x4C, {});
    e.local_release(mk);
}

// ================================================================== MarkerManager
// 006DDA40 MarkerManager_ForgetEntity(id) ret 4: find id in +14, delete every instance of its inner map, erase the
// outer node. Frame F: +10 map, +14/+18 found iterator {cont, node}, +1C/+20 inner iterator, +28 copy of id.
template <class E>
void mk_forget_entity_6dda40(E& e, u32 s, u32 id) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x30);
    const u32 M = s + 0x14;
    e.w32(F + 0x28, id);
    e.w32(F + 0x10, M);
    call_v(e, ::game::exe::fn::scene::function_6D8D10, M, {F + 0x14, F + 0x28});   // find(&out it, &id)
    u32 bx = e.r32(F + 0x14);
    u32 di = e.r32(M + 4);
    if (bx == 0 || bx != M) invalid_param(e);
    u32 bp = e.r32(F + 0x18);
    if (bp != di) {
        if (bx == 0) invalid_param(e);
        if (bp == e.r32(bx + 4)) invalid_param(e);
        di = e.r32(e.r32(bp + 0x14));
        bp += 0x10;
        u32 si = bp;
        e.w32(F + 0x20, di);
        e.w32(F + 0x1C, si);
        for (;;) {
            if (e.r32(F + 0x18) == e.r32(bx + 4)) invalid_param(e);
            bx = e.r32(bp + 4);
            if (si == 0 || si != bp) invalid_param(e);
            if (di == bx) break;
            if (si == 0) invalid_param(e);
            if (di == e.r32(si + 4)) invalid_param(e);
            const u32 o = e.r32(di + 0x14);
            if (o) {
                call_v(e, vfn(e, o, 0), o, {1});
                e.w32(di + 0x14, 0);
            }
            call_v(e, MK_IT_INNER, F + 0x1C, {});
            di = e.r32(F + 0x20);
            si = e.r32(F + 0x1C);
            bx = e.r32(F + 0x14);
        }
        call_v(e, 0x6DD1F0, e.r32(F + 0x10), {F + 0x1C, e.r32(F + 0x14), e.r32(F + 0x18)});   // erase(&out, it)
    }
    e.local_release(mk);
}

// 006D95D0 MarkerManager_SerializeState(writer) ret 4. Frame F: +C counter, +10 self, +14 cont (pass 2/4),
// +18/+1C, +20/+24, +28/+2C iterators, +20 / +30 BuildPath strings, +34 cached head.
template <class E>
void mk_serialize_6d95d0(E& e, u32 s, u32 W) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x48);
    auto beg = [&](u32 k, u32 v) { call_v(e, vfn(e, W, 4), W, {k, v}); };
    auto wr = [&](u32 k1, u32 v1, u32 k2, u32 v2) { call_v(e, vfn(e, W, 0xC), W, {k1, v1, k2, v2}); };
    auto endg = [&]() { call_v(e, vfn(e, W, 8), W, {}); };
    auto trap = [&]() { invalid_param(e); };
    auto cnt_inc = [&]() { e.w32(F + 0xC, e.r32(F + 0xC) + 1); };
    beg(0, MK_S_MARKERS);
    e.w32(F + 0x10, s);
    // ---- pass 1: map +14 (outer key int)
    u32 bx = e.r32(e.r32(s + 0x18));
    u32 di = s + 0x14;
    e.w32(F + 0xC, 0);
    e.w32(F + 0x1C, bx);
    e.w32(F + 0x18, di);
    for (;;) {
        const u32 sf = e.r32(F + 0x10);
        e.w32(F + 0x34, e.r32(sf + 0x18));
        if (di == 0 || di != sf + 0x14) trap();
        if (bx == e.r32(F + 0x34)) break;
        if (di == 0) trap();
        if (bx == e.r32(di + 4)) trap();
        e.w32(F + 0x24, e.r32(e.r32(bx + 0x14)));
        di = bx + 0x10;
        e.w32(F + 0x20, di);
        for (;;) {
            if (bx == e.r32(e.r32(F + 0x18) + 4)) trap();
            e.w32(F + 0x2C, e.r32(bx + 0x14));
            if (di == 0 || di != bx + 0x10) trap();
            if (e.r32(F + 0x24) == e.r32(F + 0x2C)) break;
            if (di == 0) trap();
            if (e.r32(F + 0x24) == e.r32(di + 4)) trap();
            if (e.r32(e.r32(F + 0x24) + 0x14) != 0) {
                beg(1, e.r32(F + 0xC));
                if (e.r32(F + 0x24) == e.r32(di + 4)) trap();
                u32 kb = e.r32(e.r32(F + 0x24) + 0x10);
                if (!kb) kb = MK_EMPTY;
                wr(0, MK_S_NAME, 0, kb);
                if (bx == e.r32(e.r32(F + 0x18) + 4)) trap();
                wr(0, MK_S_ENTITY, 4, e.r32(bx + 0xC));
                endg();
                cnt_inc();
            }
            call_v(e, MK_IT_INNER, F + 0x20, {});
            di = e.r32(F + 0x20);
        }
        call_v(e, MK_IT_A, F + 0x18, {});
        bx = e.r32(F + 0x1C);
        di = e.r32(F + 0x18);
    }
    endg();
    // ---- pass 2: map +20 (outer key by pointer, kind 5)
    beg(0, MK_S_MARKERS2);
    {
        const u32 sf = e.r32(F + 0x10);
        const u32 first = e.r32(e.r32(sf + 0x24));
        bx = sf + 0x20;
        e.w32(F + 0xC, 0);
        e.w32(F + 0x14, bx);
        e.w32(F + 0x24, first);
        e.w32(F + 0x20, bx);
    }
    for (;;) {
        const u32 ea = e.r32(F + 0x14);
        di = e.r32(ea + 4);
        if (bx == 0 || bx != ea) trap();
        if (e.r32(F + 0x24) == di) break;
        if (bx == 0) trap();
        if (e.r32(F + 0x24) == e.r32(bx + 4)) trap();
        di = e.r32(F + 0x24);
        bx = e.r32(e.r32(di + 0x1C));
        di += 0x18;
        e.w32(F + 0x2C, bx);
        e.w32(F + 0x28, di);
        for (;;) {
            if (e.r32(F + 0x24) == e.r32(e.r32(F + 0x20) + 4)) trap();
            const u32 on = e.r32(F + 0x24);
            e.w32(F + 0x34, e.r32(on + 0x1C));
            if (di == 0 || di != on + 0x18) trap();
            if (bx == e.r32(F + 0x34)) break;
            if (di == 0) trap();
            if (bx == e.r32(di + 4)) trap();
            if (e.r32(bx + 0x14) != 0) {
                beg(1, e.r32(F + 0xC));
                if (bx == e.r32(di + 4)) trap();
                bx = e.r32(bx + 0x10);
                wr(0, MK_S_NAME, 0, bx ? bx : MK_EMPTY);
                di = e.r32(F + 0x24);
                if (di == e.r32(e.r32(F + 0x20) + 4)) trap();
                wr(0, MK_S_KEY2, 5, di + 0xC);
                endg();
                cnt_inc();
            }
            call_v(e, MK_IT_INNER, F + 0x28, {});
            bx = e.r32(F + 0x2C);
            di = e.r32(F + 0x28);
        }
        call_v(e, MK_IT_B, F + 0x20, {});
        bx = e.r32(F + 0x20);
    }
    endg();
    // ---- pass 3: set +2C (iterator {+28 cont = bx, +2C node = di})
    if (e.r32(e.r32(F + 0x10) + 0x34) != 0) {
        beg(0, MK_S_SET1);
        bx = e.r32(F + 0x10);
        di = e.r32(e.r32(bx + 0x30));
        bx += 0x2C;
        e.w32(F + 0xC, 0);
        e.w32(F + 0x2C, di);
        e.w32(F + 0x28, bx);
        for (;;) {
            const u32 sf = e.r32(F + 0x10);
            e.w32(F + 0x34, e.r32(sf + 0x30));
            if (bx == 0 || bx != sf + 0x2C) trap();
            if (di == e.r32(F + 0x34)) break;
            if (bx == 0) trap();
            if (di == e.r32(bx + 4)) trap();
            const u32 str = call_x(e, MK_BUILDPATH, F + 0x20, e.r32(di + 0xC), {});
            const u32 bp = e.r32(str + 4);
            wr(1, e.r32(F + 0xC), 0, bp ? bp : MK_EMPTY);
            const u32 b = e.r32(F + 0x24);
            msg_free(e, b, b ? e.r32(F + 0x20) : 0);
            call_v(e, MK_IT_SET, F + 0x28, {});
            cnt_inc();
            di = e.r32(F + 0x2C);
            bx = e.r32(F + 0x28);
        }
        endg();
    }
    // ---- pass 4: set +38 (iterator {+28 cont = di, +2C node = bx})
    if (e.r32(e.r32(F + 0x10) + 0x40) != 0) {
        beg(0, MK_S_SET2);
        di = e.r32(F + 0x10);
        bx = e.r32(e.r32(di + 0x3C));
        di += 0x38;
        e.w32(F + 0xC, 0);
        e.w32(F + 0x14, di);
        e.w32(F + 0x2C, bx);
        e.w32(F + 0x28, di);
        for (;;) {
            const u32 ea = e.r32(F + 0x14);
            e.w32(F + 0x24, e.r32(ea + 4));
            if (di == 0 || di != ea) trap();
            if (bx == e.r32(F + 0x24)) break;
            if (di == 0) trap();
            if (bx == e.r32(di + 4)) trap();
            const u32 str = call_x(e, MK_BUILDPATH, F + 0x30, e.r32(bx + 0xC), {});
            const u32 bp = e.r32(str + 4);
            wr(1, e.r32(F + 0xC), 0, bp ? bp : MK_EMPTY);
            const u32 b = e.r32(F + 0x34);
            msg_free(e, b, b ? e.r32(F + 0x30) : 0);
            call_v(e, MK_IT_SET, F + 0x28, {});
            cnt_inc();
            bx = e.r32(F + 0x2C);
            di = e.r32(F + 0x28);
        }
        endg();
    }
    e.local_release(mk);
}

// 006DE5C0 MarkerManager_DeserializeState(reader) ret 4. The two marker maps are only consumed (name / key read into
// locals and dropped, as in the exe); the GUI sets are rebuilt: FindWidgetByDottedPath(path) inserted into +2C / +38.
// Frame F: +10 self, +14 int / path string (set 1), +20 path string (set 2), +28 name string / insert result,
// +44 widget (the exe uses its argument slot).
template <class E>
void mk_deserialize_6de5c0(E& e, u32 s, u32 Rd) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x48);
    auto beg = [&](u32 k, u32 v) { call_v(e, vfn(e, Rd, 4), Rd, {k, v}); };
    auto endg = [&]() { call_v(e, vfn(e, Rd, 8), Rd, {}); };
    auto rd = [&](u32 k1, u32 v1, u32 k2, u32 v2) { call_v(e, vfn(e, Rd, 0x10), Rd, {k1, v1, k2, v2}); };
    auto has = [&](u32 k, u32 v) { return (call_i(e, vfn(e, Rd, 0x14), Rd, {k, v}) & 0xFF) != 0; };
    e.w32(F + 0x10, s);
    beg(0, MK_S_MARKERS);
    for (int pass = 0; pass < 2; ++pass) {
        if (pass) beg(0, MK_S_MARKERS2);
        for (u32 i = 0;; ++i) {
            if (!has(1, i)) break;
            beg(1, i);
            e.w32(F + 0x28, 0);
            e.w32(F + 0x2C, 0);
            rd(0, MK_S_NAME, 0, F + 0x28);
            rd(0, pass ? MK_S_KEY2 : MK_S_ENTITY, pass ? 5u : 4u, F + 0x14);
            endg();
            const u32 b = e.r32(F + 0x2C);
            msg_free(e, b, b ? e.r32(F + 0x28) : 0);
        }
        endg();
    }
    for (int set = 0; set < 2; ++set) {
        const u32 key = set ? MK_S_SET2 : MK_S_SET1;
        const u32 str = set ? F + 0x20 : F + 0x14;
        if (!has(0, key)) continue;   // set 1 missing -> try set 2 (exe 6DE81A -> 6DE8F7)
        beg(0, key);
        for (u32 i = 0;; ++i) {
            if (!has(1, i)) break;
            e.w32(str, 0);
            e.w32(str + 4, 0);
            rd(1, i, 0, str);
            const u32 w = call_i(e, MK_FINDWIDGET, str, {});
            e.w32(F + 0x44, w);
            call_v(e, MK_SET_INSERT, e.r32(F + 0x10) + (set ? 0x38u : 0x2Cu), {F + 0x28, F + 0x44});
            const u32 b = e.r32(str + 4);
            msg_free(e, b, b ? e.r32(str) : 0);
        }
        endg();
    }
    e.local_release(mk);
}

}  // namespace mr
