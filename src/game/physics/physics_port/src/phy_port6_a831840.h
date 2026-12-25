// phy_port6_a831840.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
// 00831840 BSP_ShipClass_ReadLuaFields(LuaObject* t) thiscall ret 4 (SEH; ~2776 lenh). Chia khoi theo thu tu exe.
// Doi tuong LuaObject tam (exe: tren stack, 14h byte) -> Env.local(0x14); cac doi tuong "song tron ham" (exe huy o cuoi
// ham theo thu tu nguoc) giu den cuoi va huy dung thu tu exe. Ham con chua port goi qua exe.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {
namespace p6a831840 {

constexpr u32 kLuaSz = 0x14;
enum : u32 {
    GetByName = ::game::exe::fn::lua::byName, Destruct = ::game::exe::fn::lua::end, GetNumber = ::game::exe::fn::scriptArgs::toNumber, GetFloatOrDef = ::game::exe::fn::luaReference::getFloatOrDefault, GetIntOrDef = ::game::exe::fn::luaReference::getIntegerOrDefault,
    GetInteger = ::game::exe::fn::scriptArgs::toInteger, IsInteger = ::game::exe::fn::mission::isWhole, IsNil = ::game::exe::fn::planes::luaIsNil, IsTable = ::game::exe::fn::luaObject::isTable, IsNumber = ::game::exe::fn::script::BSP_LuaObject_IsNumber,
    Assign = ::game::exe::fn::mission::valueAssign, Construct = ::game::exe::fn::luaObject::construct, GetByIndex = ::game::exe::fn::lua::byIndex, IterFirst = ::game::exe::fn::mission::firstPair, IterNext = ::game::exe::fn::mission::nextPair,
    IsUnbound = ::game::exe::fn::mission::pairsOver, GetString = ::game::exe::fn::lua::text, GetFloat4 = ::game::exe::fn::script::BSP_LuaObject_GetFloat4, GetVector3 = ::game::exe::fn::script::BSP_LuaObject_GetVector3, ArgumentAt = ::game::exe::fn::scriptArgs::argument,
    FxAcquire = ::game::exe::fn::units::effectByName, RefVecPushBack = ::game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, StrResize = ::game::exe::fn::other::BSP_NativeString_Resize, Memcpy = ::game::exe::fn::other::memcpy, PoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton,
    PoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, VehGetOrCreate = ::game::exe::fn::unitClass::byNumber, GameSettings = ::game::exe::fn::settings::get
};

inline bool b8(u32 v) { return (v & 0xFF) != 0; }

// x = t[name] vao local moi (exe: GetByName(out, name) -> eax = out)
template <class E> u32 by_name(E& e, u32 t, u32 name, u32* out_obj) {
    const u32 o = e.local(kLuaSz);
    if (out_obj) *out_obj = o;
    return call_i(e, GetByName, t, {o, name});
}
template <class E> u32 by_index(E& e, u32 t, u32 i, u32* out_obj) {
    const u32 o = e.local(kLuaSz);
    if (out_obj) *out_obj = o;
    return call_i(e, GetByIndex, t, {o, i});
}
template <class E> void destruct(E& e, u32 o) { call_v(e, Destruct, o, {}); }
template <class E> bool is_(E& e, u32 fn, u32 o) { return b8(call_i(e, fn, o, {})); }

// refptr: InterlockedIncrement/Decrement qua IAT CE221C/CE2220; dec = 0 -> vt+0 (giai phong)
template <class E> void ref_inc(E& e, u32 p) { call_i(e, e.r32(::game::exe::var::imports::interlockedIncrement), 0, {p + 4}); }
template <class E> void ref_dec(E& e, u32 p) {
    if (call_i(e, e.r32(::game::exe::var::imports::interlockedDecrement), 0, {p + 4}) == 0) call_v(e, e.r32(e.r32(p)), p, {});
}
// Acquire(ecx = H, edx = id, flag) -> eax = H; *dst = *H (refptr gan), roi tha H.
template <class E> void fx_assign(E& e, u32 dst, u32 id, u32 flag) {
    const u32 mk = e.local_mark();
    const u32 h = e.local(4);
    const u32 r = e.call(FxAcquire, h, &flag, 1, RET_EAX, id).eax;
    const u32 p = e.r32(r);
    const u32 old = e.r32(dst);
    if (old != p) {
        e.w32(dst, p);
        if (p) ref_inc(e, p);
        if (old) ref_dec(e, old);
    }
    const u32 q = e.r32(h);
    if (q) { ref_dec(e, q); e.w32(h, 0); }
    e.local_release(mk);
}
// Acquire vao H, PushBack(ecx = vec; eax Acquire = &H), tha H. (vong 7D4/7F4)
template <class E> void fx_push(E& e, u32 vec, u32 id) {
    const u32 mk = e.local_mark();
    const u32 h = e.local(4);
    const u32 one = 1;
    const u32 r = e.call(FxAcquire, h, &one, 1, RET_EAX, id).eax;
    call_v(e, RefVecPushBack, vec, {r});
    const u32 q = e.r32(h);
    if (q) { ref_dec(e, q); e.w32(h, 0); }
    e.local_release(mk);
}
// vector<int>::push_back inline cua exe (+4 first, +8 last, +Ch end); day -> 441F30(out, vec, last, &v) (insert)
template <class E> void push_int(E& e, u32 vec, u32 v) {
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(4);
    e.w32(tmp, v);
    const u32 first = e.r32(vec + 4);
    const u32 size = first ? (u32)((i32)(e.r32(vec + 8) - first) >> 2) : 0u;
    if (first && size < (u32)((i32)(e.r32(vec + 0xC) - first) >> 2)) {
        const u32 last = e.r32(vec + 8);
        e.w32(last, v);
        e.w32(vec + 8, last + 4);
    } else {
        const u32 last = e.r32(vec + 8);
        if (first > last) invalid_param(e);
        const u32 o = e.local(8);
        call_v(e, ::game::exe::fn::other::fn_441F30, vec, {o, vec, last, tmp});
    }
    e.local_release(mk);
}
// NativeString S (+0 size, +4 ptr) <- C string src: Resize(strlen, 1); memcpy(ptr, src, size + 1)
template <class E> u32 c_strlen(E& e, u32 s) {
    u32 n = 0;
    while (e.r8(s + n)) ++n;
    return n;
}
template <class E> void str_from(E& e, u32 S, u32 src) {
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, StrResize, S, {c_strlen(e, src), 1});
    const u32 p = e.r32(S + 4);
    if (p) call_v(e, Memcpy, 0, {p, src, e.r32(S) + 1});
}
template <class E> void str_free(E& e, u32 ptr, u32 size) {
    if (!ptr) return;
    const u32 pool = call_i(e, PoolGet, 0, {});
    call_v(e, PoolReturn, pool, {ptr, size + 1, 1});
}
// _ftol2 (BF7420): game co SSE2 (__sse2_available [109EEA4] = 1) -> cvttsd2si: cat ve 0, ngoai int32 / NaN ->
// 80000000h. (Nhanh x87 cua _ftol2 - harness, co = 0 - cho 32 bit thap int64; giong nhau trong mien int32.)
inline u32 ftol2(double d) {
    if (!(d > -2147483649.0 && d < 2147483648.0)) return 0x80000000u;
    return (u32)(i32)d;
}
template <class E> float num(E& e, u32 o) { return (float)call_d(e, GetNumber, o, {}); }
template <class E> float num_def(E& e, u32 o, u32 defbits) { return (float)call_d(e, GetFloatOrDef, o, {defbits}); }

// ---------------------------------------------------------------- khoi 1: so co ban, hieu ung 55C/51C, 6B4/6B8
template <class E> void blk_basic(E& e, u32 s, u32 t) {
    u32 o;
    static constexpr u32 nums[][2] = {{::game::exe::var::text::MaxRotAngle, 0x4F8}, {::game::exe::var::text::MaxRotAngleChangeRatio, 0x4FC}, {::game::exe::var::text::MaxSpeed, 0x500}, {::game::exe::var::text::MaxAccel, 0x504},
                                  {::game::exe::var::text::Retardation, 0x508}};
    for (auto& f : nums) {
        const u32 mk = e.local_mark();
        const u32 r = by_name(e, t, f[0], &o);
        e.wf(s + f[1], num(e, r));
        destruct(e, o);
        e.local_release(mk);
    }
    static constexpr u32 defs[][3] = {{::game::exe::var::text::CollisionMaxSpeedDamage, 0x50C, 0}, {::game::exe::var::text::KamikazeDamage, 0x510, 0}, {::game::exe::var::text::KamikazeBlastDamage, 0x514, 0}, {::game::exe::var::text::KamikazeBlastRange, 0x518, 0},
                                  {::game::exe::var::text::RotorSpdTurnDiff, 0x69C, 0}, {::game::exe::var::text::RotorSpd, 0x6A0, ::game::exe::floatBits(15.0f) /*15*/}};
    for (auto& f : defs) {
        const u32 mk = e.local_mark();
        const u32 r = by_name(e, t, f[0], &o);
        e.wf(s + f[1], num_def(e, r, f[2]));
        destruct(e, o);
        e.local_release(mk);
    }
    {
        const u32 mk = e.local_mark();
        // D09CA0: IsInteger -> +55Ch = hieu ung GetIntegerOrDefault(0), co 1
        bool ok = is_(e, IsInteger, by_name(e, t, ::game::exe::var::text::DeathEfx, &o));
        destruct(e, o);
        if (ok) {
            const u32 r = by_name(e, t, ::game::exe::var::text::DeathEfx, &o);
            const u32 id = call_i(e, GetIntOrDef, r, {0});
            fx_assign(e, s + 0x55C, id, 1);
            destruct(e, o);
        }
        // CE44AC: IsInteger -> +51Ch = hieu ung GetInteger, co 1
        ok = is_(e, IsInteger, by_name(e, t, ::game::exe::var::text::ExplosionEfx, &o));
        destruct(e, o);
        if (ok) {
            const u32 r = by_name(e, t, ::game::exe::var::text::ExplosionEfx, &o);
            const u32 id = call_i(e, GetInteger, r, {});
            fx_assign(e, s + 0x51C, id, 1);
            destruct(e, o);
        }
        e.local_release(mk);
    }
    static constexpr u32 defs2[][3] = {{::game::exe::var::text::UnderwaterArmour, 0x6B4, 0}, {::game::exe::var::text::DamageThreshold, 0x6B8, ::game::exe::floatBits(1e+02f) /*100*/}};
    for (auto& f : defs2) {
        const u32 mk = e.local_mark();
        const u32 r = by_name(e, t, f[0], &o);
        e.wf(s + f[1], num_def(e, r, f[2]));
        destruct(e, o);
        e.local_release(mk);
    }
}

// ---------------------------------------------------------------- D09B80: 20 hang (tu 0) -> bo/vector int tai 138h+30h*i
template <class E> void blk_rows(E& e, u32 s, u32 T) {
    for (u32 i = 0; i < 0x14; ++i) {
        const u32 mk = e.local_mark();
        const u32 base = s + 0x15C + 0x30 * i;
        u32 row;
        by_index(e, T, i, &row);
        if (is_(e, IsTable, row)) {
            const u32 A = e.local(kLuaSz), B = e.local(kLuaSz);
            call_v(e, Construct, A, {});
            call_v(e, Construct, B, {});
            u32 sub;
            // D09B78: bo (442190 insert) tai base-24h
            by_name(e, row, ::game::exe::var::text::Flag, &sub);
            if (is_(e, IsTable, sub)) {
                call_v(e, IterFirst, sub, {A, B});
                if (!b8(call_i(e, IsUnbound, sub, {B}))) {
                    const u32 tmp = e.local(4);
                    do {
                        e.w32(tmp, call_i(e, GetInteger, B, {}));
                        call_i(e, ::game::exe::fn::other::fn_442190, base - 0x24, {tmp});
                        call_v(e, IterNext, sub, {A, B});
                    } while (!b8(call_i(e, IsUnbound, sub, {B})));
                }
            }
            destruct(e, sub);
            // CE72E4: vector<int> tai base-14h
            by_name(e, row, ::game::exe::var::text::Smoke, &sub);
            if (is_(e, IsTable, sub)) {
                call_v(e, IterFirst, sub, {A, B});
                if (!b8(call_i(e, IsUnbound, sub, {B}))) {
                    do {
                        push_int(e, base - 0x14, call_i(e, GetInteger, B, {}));
                        call_v(e, IterNext, sub, {A, B});
                    } while (!b8(call_i(e, IsUnbound, sub, {B})));
                }
            }
            destruct(e, sub);
            // D09B70: vector<int> tai base-4
            by_name(e, row, ::game::exe::var::text::Idle, &sub);
            if (is_(e, IsTable, sub)) {
                call_v(e, IterFirst, sub, {A, B});
                if (!b8(call_i(e, IsUnbound, sub, {B}))) {
                    do {
                        push_int(e, base - 4, call_i(e, GetInteger, B, {}));
                        call_v(e, IterNext, sub, {A, B});
                    } while (!b8(call_i(e, IsUnbound, sub, {B})));
                }
            }
            destruct(e, sub);
            destruct(e, B);
            destruct(e, A);
        }
        destruct(e, row);
        e.local_release(mk);
    }
}

// ---------------------------------------------------------------- D09B34: ban ghi giao thong (vector 6DCh, phan tu 50h)
template <class E> void blk_traffic(E& e, u32 s, u32 T) {
    u32 r;
    by_index(e, T, 1, &r);
    bool nil = is_(e, IsNil, r);
    destruct(e, r);
    if (nil) return;
    const u32 vec = s + 0x6DC;
    u32 idx = 1;
    for (;;) {
        const u32 mk = e.local_mark();
        u32 row;
        by_index(e, T, idx, &row);
        const u32 rec = e.local(0x50);
        call_v(e, ::game::exe::fn::other::BSP_TrafficRecord_Construct, rec, {});           // TrafficRecord_Construct (exe: tai cho, vung doi so tren stack)
        e.w32(rec + 0x4C, 0);
        u32 args[21];
        args[0] = idx;
        for (u32 k = 0; k < 20; ++k) args[1 + k] = e.r32(rec + 4 * k);
        e.call(::game::exe::fn::ships::BSP_ShipClass_ResizeTrafficRecords, vec, args, 21, RET_VOID);   // ResizeTrafficRecords(n, TrafficRecord theo gia tri; callee huy)
        const u32 last = e.r32(vec + 8);
        if (e.r32(vec + 4) > last) invalid_param(e);
        const u32 el = last - 0x50;
        if (el > e.r32(vec + 8) || el < e.r32(vec + 4)) invalid_param(e);
        if (el >= e.r32(vec + 8)) invalid_param(e);
        u32 o;
        const u32 q = by_name(e, row, ::game::exe::var::text::pathID, &o);
        e.w32(el + 0x4C, call_i(e, GetInteger, q, {}) - 1);
        destruct(e, o);
        call_v(e, ::game::exe::fn::script::BSP_TrafficRecord_ApplyFromLua, el, {row});           // TrafficRecord_ApplyFromLua
        destruct(e, row);
        ++idx;
        by_index(e, T, idx, &r);
        nil = is_(e, IsNil, r);
        destruct(e, r);
        e.local_release(mk);
        if (nil) break;
    }
}

// ---------------------------------------------------------------- D09B70: ban ghi dung (vector 6FCh, phan tu 1Ch)
template <class E> void blk_idle(E& e, u32 s, u32 T) {
    u32 r;
    by_index(e, T, 1, &r);
    bool nil = is_(e, IsNil, r);
    destruct(e, r);
    if (nil) return;
    const u32 vec = s + 0x6FC;
    u32 idx = 1;
    for (;;) {
        const u32 mk = e.local_mark();
        u32 row;
        by_index(e, T, idx, &row);
        const u32 rec = e.local(0x1C);
        call_v(e, ::game::exe::fn::ships::BSP_ShipIdleRecord_Construct, rec, {});           // ShipIdleRecord_Construct
        u32 args[8];
        args[0] = idx;
        for (u32 k = 0; k < 7; ++k) args[1 + k] = e.r32(rec + 4 * k);
        e.call(::game::exe::fn::ships::BSP_ShipClass_ResizeIdleRecords, vec, args, 8, RET_VOID);    // ResizeIdleRecords(n, ShipIdleRecord theo gia tri)
        const u32 last = e.r32(vec + 8);
        if (e.r32(vec + 4) > last) invalid_param(e);
        const u32 el = last - 0x1C;
        if (el > e.r32(vec + 8) || el < e.r32(vec + 4)) invalid_param(e);
        if (el >= e.r32(vec + 8)) invalid_param(e);
        u32 o;
        const u32 q = by_name(e, row, ::game::exe::var::text::posID, &o);
        e.w32(el + 0x18, call_i(e, GetInteger, q, {}) - 1);
        destruct(e, o);
        u32 X;                                     // CE66F4 (sau gan lai CE66EC)
        by_name(e, row, ::game::exe::var::text::templates, &X);
        const u32 K = e.local(kLuaSz), V = e.local(kLuaSz);
        call_v(e, Construct, K, {});
        call_v(e, Construct, V, {});
        call_v(e, IterFirst, X, {K, V});
        if (!b8(call_i(e, IsUnbound, X, {K}))) {
            const u32 S = e.local(8), key = e.local(4);
            do {
                const u32 str = call_i(e, GetString, K, {});
                str_from(e, S, str);
                u32 cs = e.r32(S + 4);
                const u32 sym = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {::game::exe::var::text::LandVehicleclasses});   // EnumTable_ReadWord
                const bool has = b8(call_i(e, ::game::exe::fn::other::BSP_EnumSymbol_Contains, sym, {cs ? cs : ::game::exe::var::data::data_F87538}));   // EnumSymbol_Contains
                cs = e.r32(S + 4);
                if (!has) {
                    const u32 sy2 = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {::game::exe::var::text::SoldierTypes});
                    e.w32(key, call_i(e, ::game::exe::fn::sceneEnumeration::valueOf, sy2, {cs ? cs : ::game::exe::var::data::data_F87538}));
                    call_i(e, ::game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, S, {});
                } else {
                    const u32 sy2 = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {::game::exe::var::text::LandVehicleclasses});
                    const u32 id = call_i(e, ::game::exe::fn::sceneEnumeration::valueOf, sy2, {cs ? cs : ::game::exe::var::data::data_F87538});
                    e.w32(key, id);
                    e.call(VehGetOrCreate, id, nullptr, 0, RET_EAX, 1);    // dl = 1 (exe chi dat dl)
                }
                const u32 f = call_i(e, ::game::exe::fn::shared::fn_499030, el, {key});
                e.wf(f, num(e, V));
                str_free(e, e.r32(S + 4), e.r32(S));
                call_v(e, IterNext, X, {K, V});
            } while (!b8(call_i(e, IsUnbound, X, {K})));
        }
        {
            const u32 m2 = e.local_mark();
            u32 tmp;
            const u32 g = by_name(e, row, ::game::exe::var::text::anims, &tmp);
            call_i(e, Assign, X, {g});
            destruct(e, tmp);
            e.local_release(m2);
        }
        call_v(e, IterFirst, X, {K, V});
        if (!b8(call_i(e, IsUnbound, X, {K}))) {
            const u32 S = e.local(8);
            do {
                const u32 str = call_i(e, GetString, K, {});
                str_from(e, S, str);
                const u32 ptr = e.r32(S + 4), size = e.r32(S);
                const u32 f = call_i(e, ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, el + 0xC, {S});     // WeatherFloatMap_LookupOrInsert
                e.wf(f, num(e, V));
                str_free(e, ptr, size);
                call_v(e, IterNext, X, {K, V});
            } while (!b8(call_i(e, IsUnbound, X, {K})));
        }
        ++idx;
        destruct(e, V);
        destruct(e, K);
        destruct(e, X);
        destruct(e, row);
        by_index(e, T, idx, &r);
        nil = is_(e, IsNil, r);
        destruct(e, r);
        e.local_release(mk);
        if (nil) break;
    }
}

// ---------------------------------------------------------------- D09B24: vector refptr 70Ch (doi tuong moi 2Ch)
template <class E> void blk_70c(E& e, u32 s, u32 T) {
    const u32 K = e.local(kLuaSz), V = e.local(kLuaSz);
    call_v(e, Construct, K, {});
    call_v(e, Construct, V, {});
    call_v(e, IterFirst, T, {K, V});
    if (!b8(call_i(e, IsUnbound, T, {K}))) {
        const u32 vec = s + 0x70C;
        do {
            const u32 mk = e.local_mark();
            const u32 idx = call_i(e, GetInteger, K, {});
            call_v(e, ::game::exe::fn::script::fn_82D7F0, vec, {idx + 1, 0});      // resize(idx + 1, refptr null theo gia tri)
            const u32 obj = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x2C});   // operator new (cdecl)
            if (obj) {
                e.w32(obj, ::game::exe::vtable::EffectsCounted);
                e.w32(obj + 4, 1);
                e.w32(obj, ::game::exe::var::rdata::rdata_D099B0);
                e.w32(obj + 0xC, 0);
                e.w32(obj + 0x10, 0);
                e.w32(obj + 0x14, 0);
            }
            {
                const u32 f = e.r32(vec + 4);
                if (!f || idx >= (u32)((i32)(e.r32(vec + 8) - f) >> 2)) invalid_param(e);
            }
            const u32 slot = e.r32(vec + 4) + idx * 4;
            const u32 old = e.r32(slot);
            if (old) {
                ref_dec(e, old);
                e.w32(slot, 0);
            }
            e.w32(slot, obj);
            {
                const u32 f = e.r32(vec + 4);
                if (!f || idx >= (u32)((i32)(e.r32(vec + 8) - f) >> 2)) invalid_param(e);
            }
            const u32 rec = e.r32(e.r32(vec + 4) + idx * 4);
            u32 sub;
            by_name(e, V, ::game::exe::var::text::TextureRemaps, &sub);
            if (!is_(e, IsNil, sub)) {
                const u32 W = e.local(kLuaSz);
                call_v(e, Construct, W, {});
                u32 r;
                by_index(e, sub, 1, &r);
                bool tab = is_(e, IsTable, r);
                destruct(e, r);
                if (tab) {
                    u32 j = 1;
                    do {
                        const u32 m2 = e.local_mark();
                        u32 p;
                        by_index(e, sub, j, &p);
                        const u32 S1 = e.local(8), S2 = e.local(8), pr = e.local(0x20);
                        const u32 q = e.local(kLuaSz), q2 = e.local(kLuaSz);
                        const u32 s1 = call_i(e, GetString, call_i(e, GetByIndex, p, {q, 2}), {});
                        str_from(e, S1, s1);
                        const u32 s2 = call_i(e, GetString, call_i(e, GetByIndex, p, {q2, 1}), {});
                        str_from(e, S2, s2);
                        const u32 s2p = e.r32(S2 + 4), s2n = e.r32(S2);
                        const u32 pp = call_i(e, ::game::exe::fn::other::BSP_NativeStringPair_Construct, pr, {S2, S1});   // NativeStringPair_Construct
                        call_v(e, ::game::exe::fn::other::fn_82E160, rec + 8, {pp});
                        call_v(e, ::game::exe::fn::other::BSP_NativeStringPair_Destruct, pr, {});                        // NativeStringPair_Destruct
                        str_free(e, s2p, s2n);
                        destruct(e, q2);
                        str_free(e, e.r32(S1 + 4), e.r32(S1));
                        destruct(e, q);
                        destruct(e, p);
                        ++j;
                        by_index(e, sub, j, &r);
                        tab = is_(e, IsTable, r);
                        destruct(e, r);
                        e.local_release(m2);
                    } while (tab);
                }
                destruct(e, W);
            }
            u32 c;
            by_name(e, V, ::game::exe::var::text::GunColor, &c);
            if (is_(e, IsNil, c)) {
                e.w8(rec + 0x18, 0);
            } else {
                e.w8(rec + 0x18, 1);
                const u32 out = e.local(0x10);
                const u32 v4 = call_i(e, GetFloat4, c, {out});
                for (u32 k = 0; k < 4; ++k) e.w32(rec + 0x1C + 4 * k, e.r32(v4 + 4 * k));
            }
            destruct(e, c);
            destruct(e, sub);
            call_v(e, IterNext, T, {K, V});
            e.local_release(mk);
        } while (!b8(call_i(e, IsUnbound, T, {K})));
    }
    destruct(e, V);
    destruct(e, K);
}

// ---------------------------------------------------------------- bang so nguyen y[...] -> vector int (tru dec)
template <class E> void iter_push(E& e, u32 y, u32 K, u32 V, u32 vec, u32 dec) {
    call_v(e, IterFirst, y, {K, V});
    if (b8(call_i(e, IsUnbound, y, {K}))) return;
    do {
        push_int(e, vec, call_i(e, GetInteger, V, {}) - dec);
        call_v(e, IterNext, y, {K, V});
    } while (!b8(call_i(e, IsUnbound, y, {K})));
}
template <class E> void assign_from(E& e, u32 dst, u32 t, u32 name) {
    const u32 mk = e.local_mark();
    u32 tmp;
    const u32 g = by_name(e, t, name, &tmp);
    call_i(e, Assign, dst, {g});
    destruct(e, tmp);
    e.local_release(mk);
}

}  // namespace p6a831840

// =====================================================================================================================
// 00831840 BSP_ShipClass_ReadLuaFields(LuaObject* t) thiscall ret 4. CHUA THU trong game.
template <class E> void ship_class_read_lua(E& e, u32 s, u32 t) {
    using namespace p6a831840;
    const u32 mk0 = e.local_mark();
    call_v(e, ::game::exe::fn::script::BSP_VehicleClass_ReadLuaFields, s, {t});                       // VehicleClass_ReadLuaFields
    blk_basic(e, s, t);

    // v (D09C68, song tron ham): IsNil ? mac dinh : GetNumber; gan lai tu ten ke tiep
    u32 v;
    by_name(e, t, ::game::exe::var::text::CaptainCameraHeight, &v);
    e.w32(s + 0x538, is_(e, IsNil, v) ? ::game::exe::floatBits(1e+01f) /*10, movss*/ : bitsf(num(e, v)));
    struct NF { u32 name, dst, defoff; };
    static constexpr NF nf[] = {{::game::exe::var::text::CameraDistanceFront, 0x53C, 0xA0}, {::game::exe::var::text::CameraDistanceSide, 0x540, 0x53C}, {::game::exe::var::text::CameraDistanceVertical, 0x544, 0x53C},
                            {::game::exe::var::text::CameraMinHeight, 0x548, 0x538}};
    for (auto& f : nf) {
        assign_from(e, v, t, f.name);
        const u32 b = is_(e, IsNil, v) ? x87copy(e.r32(s + f.defoff)) : bitsf(num(e, v));
        e.w32(s + f.dst, b);
    }
    static constexpr u32 defs3[][3] = {{::game::exe::var::text::DamageToDeath, 0x54C, ::game::exe::floatBits(-1.0f)}, {::game::exe::var::text::TimeToDeath, 0x550, ::game::exe::floatBits(-1.0f)},
                                   {::game::exe::var::text::PumpTimeToEmpty, 0x554, ::game::exe::floatBits(-1.0f)}, {::game::exe::var::text::WaterForceMultiplier, 0x558, 0x3F800000u}};
    for (auto& f : defs3) {
        const u32 mk = e.local_mark();
        u32 o;
        const u32 r = by_name(e, t, f[0], &o);
        e.wf(s + f[1], num_def(e, r, f[2]));
        destruct(e, o);
        e.local_release(mk);
    }
    // hieu ung tren doi tuong song tron ham: D09BC8 -> 5ACh, D09BC0 -> 630h, D09BB4 -> 634h, (gan) D09BA4 -> 65Ch (co 0)
    u32 o3d8, o3ec, o1d0;
    by_name(e, t, ::game::exe::var::text::BowParticle, &o3d8);
    if (is_(e, IsInteger, o3d8)) fx_assign(e, s + 0x5AC, call_i(e, GetInteger, o3d8, {}), 1);
    by_name(e, t, ::game::exe::var::text::BowWave, &o3ec);
    if (is_(e, IsInteger, o3ec)) fx_assign(e, s + 0x630, call_i(e, GetInteger, o3ec, {}), 1);
    by_name(e, t, ::game::exe::var::text::WaveStern, &o1d0);
    if (is_(e, IsInteger, o1d0)) fx_assign(e, s + 0x634, call_i(e, GetInteger, o1d0, {}), 1);
    assign_from(e, o1d0, t, ::game::exe::var::text::RotorParticle);
    if (is_(e, IsInteger, o1d0)) fx_assign(e, s + 0x65C, call_i(e, GetInteger, o1d0, {}), 0);

    // D09B98: +660h so luong / vector refptr +664h
    u32 o2ac;
    by_name(e, t, ::game::exe::var::text::DamageSmoke, &o2ac);
    if (is_(e, IsTable, o2ac)) {
        const u32 mk = e.local_mark();
        u32 o;
        u32 r = by_name(e, o2ac, ::game::exe::var::text::MaxNumber, &o);
        e.w32(s + 0x660, call_i(e, GetInteger, r, {}));
        destruct(e, o);
        u32 T2;
        by_name(e, o2ac, ::game::exe::var::text::Effect_D09B84, &T2);
        const u32 h = e.local(4);
        u32 i = 1;
        by_index(e, T2, i, &o);
        bool ok = is_(e, IsInteger, o);
        destruct(e, o);
        while (ok) {
            const u32 m2 = e.local_mark();
            r = by_index(e, T2, i, &o);
            const u32 id = call_i(e, GetIntOrDef, r, {0});
            const u32 one = 1;
            e.call(FxAcquire, h, &one, 1, RET_EAX, id);
            destruct(e, o);
            u32 p = e.r32(h);
            if (!p) {
                e.w32(s + 0x660, 0);
            } else {
                call_v(e, RefVecPushBack, s + 0x664, {h});
                p = e.r32(h);
            }
            ++i;
            if (p) { ref_dec(e, p); e.w32(h, 0); }
            by_index(e, T2, i, &o);
            ok = is_(e, IsInteger, o);
            destruct(e, o);
            e.local_release(m2);
        }
        destruct(e, T2);
        if (i == 1 || (i32)e.r32(s + 0x660) < 0) e.w32(s + 0x660, 0);     // memreview: an empty Effect list (the smoke takes one of them by chance: division by 0) or a number below 0
        e.local_release(mk);
    } else {
        e.w32(s + 0x660, 0);
        const u32 vec = s + 0x664;
        const u32 last0 = e.r32(vec + 8);
        if (e.r32(vec + 4) > last0) invalid_param(e);
        const u32 first = e.r32(vec + 4);
        if (first > e.r32(vec + 8)) invalid_param(e);
        const u32 mk = e.local_mark();
        const u32 out = e.local(8);
        call_v(e, ::game::exe::fn::network::fn_4D17C0, vec, {out, vec, first, vec, last0});   // erase(begin, end)
        e.local_release(mk);
    }

    // D09B80: 20 hang
    u32 o39c;
    by_name(e, t, ::game::exe::var::text::HoD, &o39c);
    if (is_(e, IsTable, o39c)) blk_rows(e, s, o39c);

    // D09B60: so nguyen 1..23 -> mang POD +690h
    u32 o2e8;
    by_name(e, t, ::game::exe::var::text::ExplosionTypes, &o2e8);
    if (is_(e, IsTable, o2e8)) {
        for (u32 i = 1; i < 0x18; ++i) {
            const u32 mk = e.local_mark();
            u32 o;
            const bool ok = is_(e, IsInteger, by_index(e, o2e8, i, &o));
            destruct(e, o);
            if (ok) {
                const u32 val = call_i(e, GetInteger, by_index(e, o2e8, i, &o), {});
                const u32 arr = s + 0x690;
                if (e.r32(arr + 4) == e.r32(arr + 8)) {
                    i32 nc = (i32)(e.r32(arr + 8) * 2);
                    if (nc <= 1) nc = 1;
                    call_v(e, ::game::exe::fn::other::BSP_PodPointerArray_Reserve, arr, {(u32)nc});    // PodPointerArray_Reserve
                }
                const u32 pp = e.r32(arr) + e.r32(arr + 4) * 4;
                if (pp) e.w32(pp, val);
                e.w32(arr + 4, e.r32(arr + 4) + 1);
                destruct(e, o);
            }
            e.local_release(mk);
        }
    }

    // CE72E4 -> hieu ung +674h; hang so 3Dh -> +6A4h, 4Ah -> +6A8h
    {
        const u32 mk = e.local_mark();
        u32 o;
        const u32 r = by_name(e, t, ::game::exe::var::text::Smoke, &o);
        const u32 id = call_i(e, GetIntOrDef, r, {0});
        fx_assign(e, s + 0x674, id, 1);
        destruct(e, o);
        e.local_release(mk);
    }
    fx_assign(e, s + 0x6A4, 0x3D, 1);
    fx_assign(e, s + 0x6A8, 0x4A, 1);

    // D09B58: bang -> +71Ch so, +720h = _ftol2(so)
    u32 o2c0;
    by_name(e, t, ::game::exe::var::text::Hull, &o2c0);
    if (is_(e, IsTable, o2c0)) {
        const u32 mk = e.local_mark();
        u32 o;
        u32 r = by_name(e, o2c0, ::game::exe::var::text::WaterLineRatio, &o);
        e.wf(s + 0x71C, num(e, r));
        destruct(e, o);
        r = by_name(e, o2c0, ::game::exe::var::text::Segments, &o);
        e.w32(s + 0x720, ftol2(call_d(e, GetNumber, r, {})));
        destruct(e, o);
        e.local_release(mk);
    }

    // D09B34: ban ghi giao thong
    u32 o270;
    by_name(e, t, ::game::exe::var::text::Traffic, &o270);
    if (!is_(e, IsNil, o270)) blk_traffic(e, s, o270);
    // D09B70: ban ghi dung
    u32 o248;
    by_name(e, t, ::game::exe::var::text::Idle, &o248);
    if (!is_(e, IsNil, o248)) blk_idle(e, s, o248);
    // D09B24: vector refptr 70Ch
    u32 o1a8;
    by_name(e, t, ::game::exe::var::text::Camos, &o1a8);
    if (is_(e, IsTable, o1a8)) {
        const u32 mk = e.local_mark();
        blk_70c(e, s, o1a8);
        e.local_release(mk);
    }

    // D09AFC: +724h; D09AF0 doi so 1..8 -> Vector3 +728h..+784h; D09AE4 -> +788h = 1/so
    u32 o374;
    by_name(e, t, ::game::exe::var::text::LSClassId, &o374);
    if (!is_(e, IsNil, o374)) {
        const u32 mk = e.local_mark();
        e.w32(s + 0x724, call_i(e, GetInteger, o374, {}));
        u32 B;
        by_name(e, t, ::game::exe::var::text::LSPoints, &B);
        const u32 vout = e.local(0x10);
        for (u32 i = 1; i <= 8; ++i) {
            const u32 m2 = e.local_mark();
            const u32 a = e.local(kLuaSz);
            const u32 r = call_i(e, ArgumentAt, B, {a, i});
            const u32 pv = call_i(e, GetVector3, r, {vout});
            const u32 d = s + 0x728 + 0xC * (i - 1);
            e.w32(d, x87copy(e.r32(pv)));
            e.w32(d + 4, x87copy(e.r32(pv + 4)));
            e.w32(d + 8, x87copy(e.r32(pv + 8)));
            destruct(e, a);
            e.local_release(m2);
        }
        u32 o;
        const u32 r = by_name(e, t, ::game::exe::var::text::LSReload, &o);
        const double xv = call_d(e, GetNumber, r, {});
        e.wf(s + 0x788, (float)(1.0 / xv));          // fld1; fdivrp (PC24 lam tron 24 bit; kiem bang nguong)
        destruct(e, o);
        destruct(e, B);
        e.local_release(mk);
    }

    // CEB7BC: +78Ch lop phuong tien (vt+18h(0Ch) xac nhan); D09AD0 -> +790h; D09ABC -> +794h (mac dinh 3Ch)
    {
        const u32 mk = e.local_mark();
        e.w32(s + 0x78C, 0);
        u32 o;
        u32 r = by_name(e, t, ::game::exe::var::text::LandingShip, &o);
        const u32 n = call_i(e, GetIntOrDef, r, {0});
        destruct(e, o);
        if (n) {
            const u32 cls = e.call(VehGetOrCreate, n, nullptr, 0, RET_EAX, 1).eax;
            if (cls != 0 && b8(call_i(e, vfn(e, cls, 0x18), cls, {0xC}))) e.w32(s + 0x78C, cls);   // 0: a class whose Type is none (964790 said so in the log)
        }
        r = by_name(e, t, ::game::exe::var::text::LandingShipAmount, &o);
        e.w32(s + 0x790, call_i(e, GetIntOrDef, r, {0}));
        destruct(e, o);
        r = by_name(e, t, ::game::exe::var::text::LandingShipCoolDown, &o);
        e.w32(s + 0x794, call_i(e, GetIntOrDef, r, {0x3C}));
        destruct(e, o);
        e.local_release(mk);
    }

    // CE7310 (song tron ham): +574h = G[D09AA4] neu la so, khong thi GameSettings+74Ch
    u32 o34c;
    by_name(e, t, ::game::exe::var::text::Fire, &o34c);
    const u32 gs = call_i(e, GameSettings, 0, {});
    if (!is_(e, IsNil, o34c)) {
        const u32 mk = e.local_mark();
        u32 o;
        by_name(e, o34c, ::game::exe::var::text::FireDamagePerFireTick, &o);
        const u32 b = is_(e, IsNumber, o) ? bitsf(num(e, o)) : x87copy(e.r32(gs + 0x74C));
        e.w32(s + 0x574, b);
        destruct(e, o);
        e.local_release(mk);
    } else {
        e.w32(s + 0x574, x87copy(e.r32(gs + 0x74C)));
    }

    // x (song tron ham, gan lai nhieu lan)
    u32 x;
    by_name(e, t, ::game::exe::var::text::MaxTorpedoStock, &x);
    e.w32(s + 0x7A0, is_(e, IsNil, x) ? 0u : call_i(e, GetInteger, x, {}));
    assign_from(e, x, t, ::game::exe::var::text::DamagedGFXRemove);
    if (!is_(e, IsNil, x)) {
        const u32 mk = e.local_mark();
        u32 y;
        by_name(e, x, ::game::exe::var::text::Slots, &y);
        const u32 K = e.local(kLuaSz), V = e.local(kLuaSz);
        call_v(e, Construct, K, {});
        call_v(e, Construct, V, {});
        if (!is_(e, IsNil, y)) iter_push(e, y, K, V, s + 0x7A4, 0);
        assign_from(e, y, x, ::game::exe::var::text::Funnels);
        if (!is_(e, IsNil, y)) iter_push(e, y, K, V, s + 0x7B4, 1);
        assign_from(e, y, x, ::game::exe::var::text::Flags);
        if (!is_(e, IsNil, y)) iter_push(e, y, K, V, s + 0x7C4, 1);
        destruct(e, V);
        destruct(e, K);
        destruct(e, y);
        e.local_release(mk);
    }
    assign_from(e, x, t, ::game::exe::var::text::InnerExplosionEfx);
    if (!is_(e, IsNil, x)) {
        const u32 mk = e.local_mark();
        const u32 K = e.local(kLuaSz), V = e.local(kLuaSz);
        call_v(e, Construct, K, {});
        call_v(e, Construct, V, {});
        call_v(e, IterFirst, x, {K, V});
        if (!b8(call_i(e, IsUnbound, x, {K}))) {
            do {
                push_int(e, s + 0x7D4, call_i(e, GetInteger, V, {}));
                fx_push(e, s + 0x7E4, call_i(e, GetInteger, V, {}));
                call_v(e, IterNext, x, {K, V});
            } while (!b8(call_i(e, IsUnbound, x, {K})));
        }
        destruct(e, V);
        destruct(e, K);
        e.local_release(mk);
    }
    assign_from(e, x, t, ::game::exe::var::text::StructuralDamageEfx);
    if (!is_(e, IsNil, x)) {
        const u32 mk = e.local_mark();
        const u32 K = e.local(kLuaSz), V = e.local(kLuaSz);
        call_v(e, Construct, K, {});
        call_v(e, Construct, V, {});
        call_v(e, IterFirst, x, {K, V});
        if (!b8(call_i(e, IsUnbound, x, {K}))) {
            do {
                fx_push(e, s + 0x7F4, call_i(e, GetInteger, V, {}));
                call_v(e, IterNext, x, {K, V});
            } while (!b8(call_i(e, IsUnbound, x, {K})));
        }
        destruct(e, V);
        destruct(e, K);
        e.local_release(mk);
    }
    assign_from(e, x, t, ::game::exe::var::text::HackShipRotationAdd);
    {
        const u32 g = call_i(e, GameSettings, 0, {});
        e.wf(s + 0x798, num_def(e, x, x87copy(e.r32(g + 0x238))));
    }
    assign_from(e, x, t, ::game::exe::var::text::HackShipHeightAdd);
    {
        const u32 g = call_i(e, GameSettings, 0, {});
        e.wf(s + 0x79C, num_def(e, x, x87copy(e.r32(g + 0x23C))));
    }
    {
        const u32 mk = e.local_mark();
        u32 o;
        const u32 r = by_name(e, t, ::game::exe::var::text::CapturePower, &o);
        e.wf(s + 0x804, (float)(i32)call_i(e, GetIntOrDef, r, {0xA}));   // cvtsi2ss
        destruct(e, o);
        e.local_release(mk);
    }
    // huy cac doi tuong song tron ham (thu tu exe)
    for (u32 o : {x, o34c, o374, o1a8, o248, o270, o2c0, o2e8, o39c, o2ac, o1d0, o3ec, o3d8, v}) destruct(e, o);
    e.local_release(mk0);
}

template <class E>
int dispatch6_a831840(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::ships::BSP_ShipClass_ReadLuaFields: ship_class_read_lua(e, self, A(0)); return 0;
    default: return 1;
    }
}

}  // namespace phy
