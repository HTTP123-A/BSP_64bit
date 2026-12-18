// ue_l3_e.h - luot 3 worker e: LandConvoy/LandFort/Projectile/Catapult/misc + 74DFC0 (fn 190-212). CHUA THU trong game.
// Helpers: prefix l3e_ (no clash with other headers). Template<class E> (and R for x87 math), namespace ue.
// Translated from bsp_vanilla.exe (asm/lin/<VA>.asm, capstone); comments give the exe address followed.
// SEH frames of the exe (74DFC0, 742C10, 4F0DB0, 4F2700, 6E6C20, 6E8430, 6FD210, 7AC2C0, 6ED690, 77B0C0, 720180,
// 879070, 87B950) are not rebuilt: the exe children do not throw on these paths (87B950: catch(...) rethrow only on
// bad_alloc of the copy constructors).
#pragma once
#include "ue_env.h"
#include "ue_more2.h"

namespace ue {

// ---------------------------------------------------------------- exe addresses used here
constexpr u32 l3e_kSavedLuaData = ::game::exe::fn::saved::data;      // thiscall(ent)(LuaObject* out) ret 4: constructs the LuaObject at out
constexpr u32 l3e_kLuaReaderCtor = ::game::exe::fn::script::BSP_LuaReader_Construct;     // thiscall(reader)(LuaObject by value, 14h bytes) ret 14h
constexpr u32 l3e_kEnterKey = ::game::exe::fn::saved::enterKey, l3e_kReadField = ::game::exe::fn::saved::readField, l3e_kLeaveKey = ::game::exe::fn::saved::leaveKey, l3e_kReaderDtor = ::game::exe::fn::saved::endReader;
constexpr u32 l3e_kLuaSelf = ::game::exe::fn::scriptArgs::thisTableOf, l3e_kLuaNewTable = ::game::exe::fn::mission::setTableAtName, l3e_kLuaDtor = ::game::exe::fn::lua::end, l3e_kLuaByName = ::game::exe::fn::lua::byName;
constexpr u32 l3e_kPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, l3e_kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;
constexpr u32 l3e_kRefresh = ::game::exe::fn::entity::refreshWorld, l3e_kInvalidatePose = ::game::exe::fn::entity::forgetWorld, l3e_kOrthonormalize = ::game::exe::fn::math::makeSquare;
constexpr u32 l3e_kReadFloatMax = 0x7F7FFFFFu;   // [CFA9D8] FLT_MAX

// ---------------------------------------------------------------- LuaObject by value (74DFC0 / 6ED690)
// exe: sub esp,14h; push esp; call 9238A0 (builds the LuaPlus LuaObject IN the argument slot: it is linked into the
// Lua state's object list by address); call 4425C0 (callee owns + destroys it, ret 14h). Copying the 20 bytes to
// another address would leave the list pointing at the old slot -> Game32Env runs the exact exe sequence in asm.
// HarnessEnv: the stub of 9238A0 writes the 5 dwords (outs), so copying them is the same observable behaviour.
// native64 (Legacy32) must provide the same "construct in the argument slot" call (see L3_e.md).
template <class E> struct l3e_is_g32 { static constexpr bool v = false; };
#if defined(_M_IX86)
template <u32 K> struct l3e_is_g32<Game32EnvT<K>> { static constexpr bool v = true; };
__declspec(noinline) inline void l3e_saved_lua_reader_x86(u32 ent, u32 reader) {
    __asm {
        push esi
        push edi
        mov esi, ent
        mov edi, reader
        sub esp, 0x14
        mov eax, esp
        push eax
        mov ecx, esi
        mov eax, 0x9238A0
        call eax                 // ret 4 -> ESP = the LuaObject
        mov ecx, edi
        mov eax, 0x4425C0
        call eax                 // ret 14h pops the by-value LuaObject
        pop edi
        pop esi
    }
}
#else
inline void l3e_saved_lua_reader_x86(u32, u32) {}
#endif
template <class E> inline void l3e_saved_lua_reader(E& e, u32 ent, u32 reader) {
    if constexpr (l3e_is_g32<E>::v) {
        l3e_saved_lua_reader_x86(ent, reader);
    } else {
        const u32 obj = e.local(0x14);
        call_v(e, l3e_kSavedLuaData, ent, {obj});
        const u32 a[5] = {e.r32(obj), e.r32(obj + 4), e.r32(obj + 8), e.r32(obj + 12), e.r32(obj + 16)};
        e.call(l3e_kLuaReaderCtor, reader, a, 5, RET_VOID);
    }
}

// NativeString {len, buf}: resize(n, keep=1) + memcpy(len+1) of a C string; free = pool ReturnBlock(buf, len+1, 1)
template <class E> inline void l3e_str_set(E& e, u32 str, u32 n, u32 src) {
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, kNativeStringResize, str, {n, 1});
    const u32 b = e.r32(str + 4);
    if (b) call_v(e, kMemcpy, 0, {b, src, e.r32(str) + 1});
}
template <class E> inline void l3e_str_free(E& e, u32 str) {
    const u32 b = e.r32(str + 4);
    if (!b) return;
    const u32 n = e.r32(str) + 1;
    const u32 pool = call_i(e, l3e_kPoolGet, 0, {});
    call_v(e, l3e_kPoolReturn, pool, {b, n, 1});
}

template <class E> inline bool l3e_alive(E& e, u32 u) {
    return e.r8(u + 0x5C) && !e.r8(u + 0x5D) && !e.r8(u + 0x60) && !e.r8(u + 0x5E);
}

// ---------------------------------------------------------------- 0074DFC0 BSP_LandVehicle_LoadSavedState -> eax
template <class E> u32 land_vehicle_load_saved_74dfc0(E& e, u32 s) {
    call_v(e, ::game::exe::fn::planes::readUnitProperties, s, {});                                         // 74DFDC
    const u32 d = e.r32(s + 0xC0);
    if (d && e.r32(d + 4) == 3) {
        const u32 rd = e.local(0x14), tmp = e.local(4);
        l3e_saved_lua_reader(e, s, rd);                                 // 74E005 / 74E00E
        call_v(e, l3e_kEnterKey, rd, {0, ::game::exe::var::text::landVehicle});                    // 74E035
        e.w32(tmp, tmp);                                                // exe slot holds a stack address before vt10
        call_v(e, vfn(e, rd, 0x10), rd, {0, ::game::exe::var::text::convoyID, 4, tmp});         // 74E064
        e.w32(s + 0x738, e.r32(tmp));
        call_v(e, l3e_kReadField, rd, {0, ::game::exe::var::text::convoyPosition, 1, s + 0x73C});     // 74E0A2
        call_v(e, l3e_kLeaveKey, rd, {});
        call_v(e, l3e_kReaderDtor, rd, {});
    }
    return call_i(e, vfn(e, s, 0x148), s, {0x1FF, 8});                  // 74E0D2
}

// ---------------------------------------------------------------- 00741F20 BSP_LandConvoy_SetInvincible (c)(float) ret 4
template <class E> void land_convoy_set_invincible_741f20(E& e, u32 s, u32 f) {
    const u32 v = x87copy(f);
    call_v(e, ::game::exe::fn::planes::setInvincible, s, {v});                                        // 742035
    const u32 vec = s + 0x394;
    u32 p = e.r32(vec + 4);
    if (p > e.r32(vec + 8)) invalid_param(e);                           // 742046
    for (;;) {
        const u32 end = e.r32(vec + 8);                                 // 742050
        if (e.r32(vec + 4) > end) invalid_param(e);
        if (p == end) break;
        if (p >= e.r32(vec + 8)) invalid_param(e);
        if (e.r32(p)) {
            if (p >= e.r32(vec + 8)) invalid_param(e);
            const u32 o = e.r32(p);
            call_v(e, vfn(e, o, 0xF4), o, {v});                         // 742094
        }
        if (p >= e.r32(vec + 8)) invalid_param(e);
        p += 4;
    }
}

// ---------------------------------------------------------------- 00742C10 BSP_LandConvoy_CacheParentAndPlacementLaw
template <class E> void land_convoy_cache_parent_742c10(E& e, u32 s) {
    call_v(e, ::game::exe::fn::entity::readState, s, {});
    const u32 path = e.r32(s + 0x344);
    e.w32(s + 0x3C0, 0);
    e.w32(s + 0x3C4, 0xD01502F9u);                                      // -1e10f
    e.w32(s + 0x3B4, 0);
    if (path) {
        const u32 ent = call_i(e, ::game::exe::fn::other::BSP_PathObject_GetEntity, path, {});                  // 742C62
        e.w8(s + 0x3C8, e.r32(ent + 0x3C) != e.r32(s + 0x3C) ? 1 : 0);
    }
    e.w32(s + 0x3A4, e.r32(s + 0x3C));
    const u32 str = e.local(8), str2 = e.local(8), tbl = e.local(0x14), ta = e.local(0x14), tb = e.local(0x14),
              tc = e.local(0x14);
    l3e_str_set(e, str, 7, ::game::exe::var::text::Members);                                   // 742C8F
    u32 o = call_i(e, l3e_kLuaSelf, s, {ta});
    call_v(e, l3e_kLuaNewTable, o, {str});
    call_v(e, l3e_kLuaDtor, ta, {});
    l3e_str_free(e, str);
    o = call_i(e, l3e_kLuaSelf, s, {ta});                               // 742D0F
    call_v(e, l3e_kLuaByName, o, {tbl, ::game::exe::var::text::Members});
    call_v(e, l3e_kLuaDtor, ta, {});
    auto chk = [&](u32 i) {
        const u32 b = e.r32(s + 0x398);
        if (!b || !(i < (u32)((i32)(e.r32(s + 0x39C) - b) >> 2))) invalid_param(e);
    };
    for (u32 i = 0; (i32)i < (i32)(e.r32(s + 0x354) * e.r32(s + 0x358)); ++i) {   // 742D44 imul / 742E4B jl
        chk(i);
        if (e.r32(e.r32(s + 0x398) + 4 * i) == 0) {
            call_v(e, ::game::exe::fn::script::BSP_LuaObject_SetNilAtIndex, tbl, {i + 1});                          // 742E37
            continue;
        }
        const u32 par = e.r32(e.r32(s + 0x3A4) + 0x3D0);
        chk(i);
        const u32 slot = e.r32(s + 0x398) + 4 * i;                      // 742DB9
        const u32 r = call_i(e, vfn(e, par, 0x40), par, {});
        call_v(e, ::game::exe::fn::node::putBelow, e.r32(e.r32(slot) + 0x4A4), {r});           // 742DD0
        chk(i);
        const u32 m = e.r32(e.r32(s + 0x398) + 4 * i);
        const u32 lo = call_i(e, l3e_kLuaSelf, m, {tb});
        call_v(e, ::game::exe::fn::mission::setValueAtIndex, tbl, {i + 1, lo});                          // 742E18
        call_v(e, l3e_kLuaDtor, tb, {});
    }
    l3e_str_set(e, str, 5, ::game::exe::var::text::Class);                                   // 742E61
    o = call_i(e, l3e_kLuaSelf, s, {tb});
    call_v(e, l3e_kLuaNewTable, o, {str});
    call_v(e, l3e_kLuaDtor, tb, {});
    l3e_str_free(e, str);
    o = call_i(e, l3e_kLuaSelf, s, {tc});                               // 742EDF
    const u32 o2 = call_i(e, l3e_kLuaByName, o, {tb, ::game::exe::var::text::Class});
    call_v(e, ::game::exe::fn::mission::setTextAtName, o2, {::game::exe::var::planes::nameType, ::game::exe::var::text::LandVehicle});                      // 742F11
    call_v(e, l3e_kLuaDtor, tb, {});
    call_v(e, l3e_kLuaDtor, tc, {});
    const u32 path2 = e.r32(s + 0x344);
    if (path2) {
        const u32 ent = call_i(e, ::game::exe::fn::other::BSP_PathObject_GetEntity, path2, {});                 // 742F40
        if (ent && (call_i(e, vfn(e, ent, 0x5C), ent, {1}) & 0xFF)) {
            l3e_str_set(e, str2, 4, ::game::exe::var::text::Path);
            const u32 eo = call_i(e, l3e_kLuaSelf, ent, {tb});
            const u32 so = call_i(e, l3e_kLuaSelf, s, {tc});
            call_v(e, ::game::exe::fn::mission::setValueAtName, so, {str2, eo});                        // 742FCA
            call_v(e, l3e_kLuaDtor, tc, {});
            call_v(e, l3e_kLuaDtor, tb, {});
            l3e_str_free(e, str2);
        }
    }
    call_v(e, ::game::exe::fn::units::placeConvoy, s, {});                                         // 743010
    call_v(e, vfn(e, s + 0x310, 0xC), s + 0x310, {});
    call_v(e, vfn(e, s, 0x148), s, {0x1FF, 8});
    call_v(e, l3e_kLuaDtor, tbl, {});                                   // 743045
}

// ---------------------------------------------------------------- 007416F0 BSP_LandConvoy_GetProperty (c)(lua, key) ret 8
template <class R, class E> u32 land_convoy_get_property_7416f0(E& e, u32 s, u32 lo, u32 key) {
    call_i(e, ::game::exe::fn::entity::property, s, {lo, key});                                  // 7416FF (result unused)
    const u32 nm = e.r32(key + 4);
    if (nm && call_i(e, ::game::exe::fn::other::stricmp, 0, {nm, ::game::exe::var::text::InitialSize}) == 0)              // 741711 _stricmp
        return call_i(e, ::game::exe::fn::planes::pushNumber, lo, {e.r32(s + 0x3B8)});
    constexpr u32 kEq = ::game::exe::fn::nativeString::equalsCStringInsensitive;
    u32 r = call_i(e, kEq, key, {::game::exe::var::text::ActualSize});
    if (r & 0xFF) return call_i(e, ::game::exe::fn::planes::pushNumber, lo, {e.r32(s + 0x3BC)});
    r = call_i(e, kEq, key, {::game::exe::var::text::CollectedDamage});
    if (r & 0xFF) return call_i(e, ::game::exe::fn::script::BSP_LuaObject_PushFloat, lo, {x87copy(e.r32(s + 0x3C0))});
    r = call_i(e, kEq, key, {::game::exe::var::text::LastHit});
    if (r & 0xFF) {
        const float d = st<R>(ld<R>(e, ::game::exe::var::gameTime) - ld<R>(e, s + 0x3C4));    // 741798 fsub; fstp
        return call_i(e, ::game::exe::fn::script::BSP_LuaObject_PushFloat, lo, {bitsf(d)});
    }
    r = call_i(e, kEq, key, {::game::exe::var::text::Reverse});
    if (r & 0xFF) return call_i(e, ::game::exe::fn::planes::pushYesNo, lo, {(u32)e.r8(s + 0x3A9)});
    u32 off;
    r = call_i(e, kEq, key, {::game::exe::var::text::Speed});
    if (r & 0xFF) {
        off = 0x368;
    } else {
        r = call_i(e, kEq, key, {::game::exe::var::text::Offset});
        if (r & 0xFF) {
            off = 0x3AC;
        } else {
            r = call_i(e, kEq, key, {::game::exe::var::text::DistanceTraveled});
            if (!(r & 0xFF)) return r;                                  // 74184E: eax of the last compare
            off = 0x3B4;
        }
    }
    const float x = e.rf(s + off);
    const u32 al = (x == 0.0f) ? 0u : 1u;                               // 741827 ucomiss 0; NaN -> 1
    return call_i(e, ::game::exe::fn::planes::pushYesNo, lo, {(r & 0xFFFFFF00u) | al});
}

// ---------------------------------------------------------------- 007455F0 BSP_LandFort_Serialize (f)(archive) ret 4
template <class E> void landfort_serialize_7455f0(E& e, u32 s, u32 ar) {
    call_v(e, ::game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, s, {ar});
    call_v(e, vfn(e, ar, 4), ar, {0, ::game::exe::var::text::landFort});                        // 745619
    if (e.r32(s + 0x738)) {
        call_v(e, vfn(e, ar, 4), ar, {0, ::game::exe::var::text::gazdi});
        call_v(e, vfn(e, ar, 0xC), ar, {0, ::game::exe::var::text::ID, 4, e.r32(s + 0x738)});   // 74566B
        u32 idx = 0xFFFFFFFFu;
        for (u32 i = 0;; ++i) {
            const u32 d = e.r32(s + 0x738);
            const u32 b = e.r32(d + 0x348);
            if (!b || !(i < (u32)((i32)(e.r32(d + 0x34C) - b) >> 2))) break;           // 74568C / 74569D
            if (!b || !(i < (u32)((i32)(e.r32(d + 0x34C) - b) >> 2))) invalid_param(e);
            if (e.r32(d + 0x348) + 4 * i == e.r32(s + 0x73C)) idx = i;
        }
        call_v(e, vfn(e, ar, 0xC), ar, {0, ::game::exe::var::text::section, 1, idx});          // 7456FC
        call_v(e, vfn(e, ar, 8), ar, {});
    }
    const u32 wd = e.r32(s + 0x74C);
    call_v(e, vfn(e, ar, 4), ar, {0, ::game::exe::var::text::gameUnit});                        // 74571D
    call_v(e, ::game::exe::fn::weapons::BSP_WeaponDirector_VisitProperties, wd, {ar});
    call_v(e, vfn(e, ar, 8), ar, {});
    call_v(e, vfn(e, ar, 8), ar, {});
}

// ---------------------------------------------------------------- 0074F090 BSP_LeakManager_AddLeak (m)(amount, pos*) ret 8
// _ftol2 at BF7420: the game takes the SSE2 branch ([109EEA4] != 0): cvttsd2si -> 80000000h out of range / NaN.
inline u32 l3e_ftol_sse(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return 0x80000000u;
    return (u32)(i32)v;
}
// x87 pow sequence: fyl2x; fld st0; frndint; fsub st1,st0; fxch; f2xm1; fld1; faddp; fscale (x > 0 or NaN here).
// fyl2x / f2xm1 / fscale ignore the PC bits (double log2 / exp2 here); fsub (fraction) and fadd (1 + f2xm1) round to R.
// Non-finite y*log2(x) -> inf - inf in the fsub -> default NaN (FFC00000 as float).
template <class R> inline float l3e_x87_pow(float x, float y) {
    if (x != x) return fbits(bitsf(x) | 0x00400000u);
    if (y != y) return fbits(bitsf(y) | 0x00400000u);
    const double l = (double)y * std::log2((double)x);                 // fyl2x
    if (!std::isfinite(l)) return fbits(0xFFC00000u);
    const double n = std::nearbyint(l);                                 // frndint (round to nearest)
    const R f = (R)(l - n);                                             // fsub st(1), st(0)
    const double p = std::exp2((double)f) - 1.0;                        // f2xm1
    const R q = (R)(1.0 + p);                                           // fld1; faddp
    if (n > 4000.0) return fbits(0x7F800000u);                          // fscale overflow / underflow
    if (n < -4000.0) return 0.0f;
    return (float)std::ldexp((double)q, (int)n);                        // fscale; fstp dword
}
template <class R> inline float l3e_abs_pow(float t, float y) {        // 74F1D0..74F21C: 0 -> 0, |t| ^ y
    if (t == 0.0f) return 0.0f;
    if (0.0f > t) t = -0.0f - t;                                        // subss from -0.0
    return l3e_x87_pow<R>(t, y);
}
template <class R, class E> void leak_manager_add_leak_74f090(E& e, u32 s, u32 amt, u32 pos) {
    const u32 u = e.r32(s + 0x10);
    if (l3e_alive(e, u) && !e.r8(e.r32(u + 0x538) + 0xD0)) return;      // 74F0BF
    if (!e.r8(u + 0xC8)) call_v(e, l3e_kRefresh, u, {});
    const float d0 = st<R>(ld<R>(e, pos) - ld<R>(e, u + 0xFC));         // 74F0D9 (base = first unit ptr)
    const u32 u2 = e.r32(s + 0x10);
    const float d1 = st<R>(ld<R>(e, pos + 4) - ld<R>(e, u + 0x100));
    const float d2 = st<R>(ld<R>(e, pos + 8) - ld<R>(e, u + 0x104));
    if (!e.r8(u2 + 0xC8)) call_v(e, l3e_kRefresh, u2, {});              // 74F10A
    const R A = (R)fbits(x87copy(e.r32(u2 + 0xEC)));
    const u32 u3 = e.r32(s + 0x10);
    const R B = (R)fbits(x87copy(e.r32(u2 + 0xF4)));
    const u32 cls = e.r32(u3 + 0x538);
    const R P = ld<R>(e, u2 + 0xF0) * (R)d1;                            // 74F132
    const R Q = A * (R)d0 + P;                                          // 74F142 / 74F146
    const float S = st<R>(B * (R)d2 + Q);                               // 74F154 / 74F158 / 74F15A
    const float T = st<R>((R)S + ld<R>(e, cls + 0xA0) * (R)0.5);        // 74F168 / 74F16E
    const R U = (R)T / ld<R>(e, s + 4);                                 // 74F178
    i32 idx = (i32)l3e_ftol_sse((double)U);                             // 74F17B
    if (idx < 0) {
        idx = 0;
    } else {
        const i32 half = (i32)e.r32(s + 0x14) >> 1;
        if (idx >= half) idx = half - 1;
    }
    const R V = (R)d0 * B - (R)d2 * A;                                  // 74F196..74F19A
    if (V > (R)0) idx += (i32)e.r32(s + 0x14) >> 1;                     // 74F1A0 fcompi; jbe
    const float t1 = st<R>(ld<R>(e, s + 0x2C) / ld<R>(e, s + 0x34));    // 74F1B8
    const float y1 = st<R>((R)1 / ld<R>(e, ::game::exe::var::data::data_E1AECC));                  // 74F1CA fdivrp
    const float r1 = l3e_abs_pow<R>(t1, y1);
    const u32 K = x87copy(e.r32(s + 0x38));                             // 74F22C fld/fstp
    const float m = st<R>((R)fbits(K) * (R)r1);                         // 74F239
    const float z = st<R>(((R)m + (R)fbits(amt)) / (R)fbits(K));        // 74F245 / 74F249 fdivrp
    const float r2 = l3e_abs_pow<R>(z, e.rf(::game::exe::var::data::data_E1AECC));
    const u32 arr = e.r32(s + 0x18);
    const float n = st<R>((R)r2 * ld<R>(e, s + 0x34));                  // 74F2B1
    const float delta = st<R>((R)n - ld<R>(e, s + 0x2C));               // 74F2C1
    e.wf(s + 0x2C, n);
    const u32 a = arr + 4 * (u32)idx;
    e.wf(a, st<R>(ld<R>(e, a) + (R)delta));                             // 74F2CD
}

// ---------------------------------------------------------------- 004F0DB0 / 004F2700 CreateFromScene
// __fastcall(ecx unused, edx = name)(a0, a1, a2, a3) ret 10h -> eax = new entity.
template <class E>
u32 l3e_create_from_scene(E& e, u32 size, u32 ctor, u32 name, u32 a0, u32 a1, u32 a2) {
    const u32 p = call_i(e, kOperatorNew, 0, {size});
    call_v(e, kMemset, 0, {p, 0, size});
    const u32 o = p ? call_i(e, ctor, p, {0}) : 0;                      // 4F0DFB
    const u32 pool = call_i(e, ::game::exe::fn::app::BSP_FrameJobPool_GetSingleton, 0, {});
    if (call_i(e, vfn(e, pool + 4, 0x10), pool + 4, {}) & 0xFF) {       // 4F0E1B
        const u32 a[1] = {a1};
        e.call(::game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, a2, a, 1, RET_VOID, a0);                       // 4F0E4E fastcall(a2, a0)(a1)
    } else {
        call_v(e, vfn(e, o, 0x98), o, {a0, e.r32(e.r32(kGame) + 0x19CC), a1});   // 4F0E42
    }
    u32 n = 0;
    if (name)
        while (e.r8(name + n)) ++n;                                     // 4F0E62 inline strlen
    call_v(e, kNativeStringResize, o + 0x154, {n, 0});
    const u32 buf = e.r32(o + 0x158);
    if (buf) call_v(e, kMemcpy, 0, {buf, name, e.r32(o + 0x154)});      // 4F0E87
    return o;
}
template <class E> u32 entity5b_create_from_scene_4f0db0(E& e, u32, u32 name, u32 a0, u32 a1, u32 a2, u32) {
    return l3e_create_from_scene(e, 0x1EC, ::game::exe::fn::scene::Entity5B_Construct, name, a0, a1, a2);
}
template <class E> u32 land_convoy_create_from_scene_4f2700(E& e, u32, u32 name, u32 a0, u32 a1, u32 a2, u32) {
    return l3e_create_from_scene(e, 0x3CC, ::game::exe::fn::other::BSP_LandConvoy_Construct, name, a0, a1, a2);
}

// ---------------------------------------------------------------- 007470B0 BSP_UnitInstance_AddDamageWithCriticalRoll (u)(dmg) ret 4
template <class R, class E> void unit_add_damage_crit_7470b0(E& e, u32 s, u32 dmg) {
    const u32 vb = e.r32(e.r32(s + 0x538) + 0x164);
    if (fbits(vb) > 0.0f) {                                             // 7470C4 comiss; jbe
        const R H = (R)fbits(x87copy(e.r32(s + 0x36C)));                // 7470D3 fld/fstp/fld
        const R F = (H - ld<R>(e, s + 0x370)) / H;                      // 7470EB / 7470F1
        const R D = (R)fbits(dmg) / H;                                  // 7470F7 fdivrp
        const R V = (R)fbits(vb) * (R)10.0;                             // 7470FD
        const float X = st<R>(F * (D * V));                             // 747103 / 747105
        const double r = call_d(e, kRandomUniform, 1, {0u, 0x3F800000u});    // 747116 ecx = 1
        if ((double)X > r) call_v(e, ::game::exe::fn::ships::LandFort_StartFire, s, {});                  // 74711F fcompi; jbe
    }
    call_v(e, ::game::exe::fn::other::BSP_UnitInstance_AddDamage, s, {x87copy(dmg)});                             // 747136
    if (e.r32(s + 0x738)) {
        const u32 c = e.r32(s + 0x738);
        call_v(e, vfn(e, c, 0x1AC), c, {x87copy(dmg)});
    }
}

// ---------------------------------------------------------------- 006E6C20 BSP_ProjectileShot_OnSpawn
// 868420 PointEffect_CreateFromMatrix: fastcall(out*, edx = fx system)(smart ptr by value, mat*, flag, 0) ret 10h.
// The by-value smart pointer is only a pointer whose refcount was raised (callee releases it): plain dword.
template <class E> u32 l3e_point_effect(E& e, u32 out, u32 ptr, u32 mat, u32 flag) {
    const u32 fx = e.r32(e.r32(kGame) + 0x19EC);
    if (ptr) ref_add(e, ptr);
    const u32 a[4] = {ptr, mat, flag, 0};
    return e.call(::game::exe::fn::effect::startAtMatrix, out, a, 4, RET_EAX, fx).eax;
}
template <class R, class E> void projectile_shot_on_spawn_6e6c20(E& e, u32 s) {
    const u32 cls = e.r32(s + 4);
    if (e.r32(cls + 0x40)) {                                            // 6E6C3F
        const u32 which = (e.r8(s + 0x5C) && e.r32(cls + 0x44)) ? 0x44u : 0x40u;
        const u32 L = e.local(4);
        e.w32(L, L);                                                    // 6E6C86: slot holds a stack address
        const u32 r = l3e_point_effect(e, L, e.r32(cls + which), e.r32(s + 0xCC) + 0x74, (u32)e.r8(s + 0x44));
        call_v(e, ::game::exe::fn::effect::keepEffect, s + 0x28, {r});                             // 6E6D10
        const u32 lv = e.r32(L);
        if (lv) ref_release(e, lv);
        const u32 c = e.r32(s + 0x28);
        if (c) call_v(e, ::game::exe::fn::other::BSP_Effect_UpdateChildren, c, {0u, e.r32(e.r32(kGame) + 0x19FC)});   // 6E6D60
    }
    const u32 cls2 = e.r32(s + 4);
    if (!e.r32(cls2 + 0x48)) return;                                    // 6E6D75
    const u32 L2 = e.local(4);
    const u32 r = l3e_point_effect(e, L2, e.r32(cls2 + 0x48), e.r32(s + 0xCC) + 0x74, e.r8(s + 0x44) == 0 ? 1u : 0u);
    const u32 nv = e.r32(r);                                            // 6E6DC6
    const u32 old = e.r32(s + 0x24);
    if (old != nv) {
        e.w32(s + 0x24, nv);
        if (nv) ref_add(e, nv);
        if (old) ref_release(e, old);
    }
    const u32 lv = e.r32(L2);
    if (lv) {
        ref_release(e, lv);
        e.w32(L2, 0);
    }
    const u32 o = e.r32(s + 0x24);
    if (!o) return;
    const u32 c4 = e.r32(s + 4);
    const R v = (R)call_d(e, vfn(e, c4, 0x1C), c4, {});                 // 6E6E4A
    e.wf(o + 0x50, st<R>((R)1 / v));                                    // 6E6E4E fdivrp
    call_v(e, ::game::exe::fn::other::BSP_Effect_UpdateChildren, e.r32(s + 0x24), {0u, e.r32(e.r32(kGame) + 0x19FC)});
}

// ---------------------------------------------------------------- 006E8430 BSP_ProjectileClass_CreateProjectile (cls)(7 args) ret 1Ch
template <class E> inline void l3e_copy3(E& e, u32 dst, u32 src) {
    for (u32 i = 0; i < 3; ++i) e.w32(dst + 4 * i, x87copy(e.r32(src + 4 * i)));
}
template <class R, class E>
u32 projectile_class_create_6e8430(E& e, u32 cls, u32, u32 a1, u32 pos, u32 dir, u32 a4, u32 a5, u32) {
    const u32 p = call_i(e, kOperatorNew, 0, {0x284});
    call_v(e, kMemset, 0, {p, 0, 0x284});
    const u32 o = p ? call_i(e, ::game::exe::fn::bullet::construct, p, {}) : 0;
    e.w32(o + 0x174, cls);
    const u32 m = e.local(0x40);
    ident16(e, m);
    call_v(e, ::game::exe::fn::entity::enterScene, o, {0, e.r32(e.r32(kGame) + 0x19CC), m});      // 6E8511
    e.w32(o + 0x54, a1);
    l3e_copy3(e, o + 0xA4, pos);
    e.w8(o + 0xC8, 1);
    e.w8(o + 0x10C, 0);
    l3e_copy3(e, o + 0xFC, pos);
    l3e_copy3(e, o + 0x1D0, pos);
    l3e_copy3(e, o + 0x1DC, pos);
    const u32 c = e.r32(o + 0x174);
    const R S = (R)fbits(x87copy(e.r32(c + 0x50)));                     // 6E8594 fld/fstp/fld
    const u32 kind = e.r32(c + 8);
    const float v0 = st<R>(ld<R>(e, dir) * S);
    float v1 = st<R>(ld<R>(e, dir + 4) * S);
    const float v2 = st<R>(S * ld<R>(e, dir + 8));
    if (kind == 4 || kind == 5 || kind == 6 || kind == 7)
        v1 = st<R>((R)v1 - (R)0.05f * (R)9.8100004196166992);           // 6E85D6 / 6E85DC fmul qword / 6E85E2
    e.wf(o + 0x178, v0);
    e.wf(o + 0x17C, v1);
    e.wf(o + 0x180, v2);
    e.wf(o + 0x94, v0);
    e.wf(o + 0x98, v1);
    e.wf(o + 0x9C, v2);
    call_v(e, l3e_kOrthonormalize, o + 0x74, {});                       // 6E8625
    const u32 first = e.r32(o + 0x48);
    e.w8(o + 0xC8, 0);
    e.w8(o + 0x10C, 0);
    for (u32 n = first; n; n = e.r32(n + 0x44)) call_v(e, l3e_kInvalidatePose, n, {});
    if (!e.r8(o + 0xC8)) call_v(e, l3e_kRefresh, o, {});
    const u32 wy = x87copy(e.r32(o + 0x100));
    const u32 wl = e.r32(e.r32(kGame) + 0x19F0);
    const double h = call_d(e, ::game::exe::fn::sea::waveHeight, wl, {x87copy(e.r32(o + 0xFC)), wy});   // 6E8680
    const u32 vt = o + 0x170;
    if ((double)e.rf(o + 0x100) > h) call_v(e, vfn(e, vt, 0x24), vt, {0});    // 6E868D fcompi; jbe
    else call_v(e, vfn(e, vt, 0x28), vt, {0});
    e.w32(o + 0x1C8, 0);
    e.w8(o + 0x278, (u8)a4);
    e.w8(o + 0x1CC, (u8)a5);
    if ((u8)a4) call_v(e, vfn(e, vt, 0x3C), vt, {});
    return vt;
}

// ---------------------------------------------------------------- 006FD210 / 007AC2C0 (cls)(ctor arg, a1, pos*, dir*, ...) ret 1Ch
template <class R, class E>
u32 l3e_create_with_pose(E& e, u32 cls, u32 a0, u32 a1, u32 pos, u32 dir, u32 size, u32 ctor, bool null_ret) {
    const u32 p = call_i(e, kOperatorNew, 0, {size});
    call_v(e, kMemset, 0, {p, 0, size});
    const u32 o = p ? call_i(e, ctor, p, {a0}) : 0;
    if (null_ret && !o) return 0;                                       // 7AC324
    e.w32(o + 0x54, a1);
    e.w32(o + 0x314, cls);
    const u32 m = e.local(0x40);
    ident16(e, m);
    call_v(e, vfn(e, o, 0x98), o, {0, e.r32(e.r32(kGame) + 0x19CC), m});    // 6FD308
    const R S = (R)fbits(x87copy(e.r32(e.r32(o + 0x314) + 0x50)));
    e.wf(o + 0x318, st<R>(ld<R>(e, dir) * S));
    e.wf(o + 0x31C, st<R>(ld<R>(e, dir + 4) * S));
    e.wf(o + 0x320, st<R>(S * ld<R>(e, dir + 8)));
    l3e_copy3(e, o + 0x94, dir);
    call_v(e, l3e_kOrthonormalize, o + 0x74, {});                       // 6FD36D
    l3e_copy3(e, o + 0xA4, pos);
    l3e_copy3(e, o + 0x370, pos);
    l3e_copy3(e, o + 0x37C, pos);
    e.w8(o + 0xC8, 0);
    e.w8(o + 0x10C, 0);
    for (u32 n = e.r32(o + 0x48); n; n = e.r32(n + 0x44)) call_v(e, l3e_kInvalidatePose, n, {});
    return o + 0x310;
}
template <class R, class E>
u32 depth_charge_class_create_6fd210(E& e, u32 cls, u32 a0, u32 a1, u32 pos, u32 dir, u32, u32, u32) {
    return l3e_create_with_pose<R>(e, cls, a0, a1, pos, dir, 0x474, ::game::exe::fn::other::BSP_DepthChargeProjectile_Construct, false);
}
template <class R, class E>
u32 paratrooper_class_create_7ac2c0(E& e, u32 cls, u32 a0, u32 a1, u32 pos, u32 dir, u32, u32, u32) {
    return l3e_create_with_pose<R>(e, cls, a0, a1, pos, dir, 0x4BC, ::game::exe::fn::units::paratrooper, true);
}

// ---------------------------------------------------------------- 006FF2F0 BSP_DummyShot_BindOwnerCommand (s)(a, b) ret 8
template <class E> u32 dummy_shot_bind_owner_6ff2f0(E& e, u32 s, u32 a0, u32 a1) {
    constexpr u32 kAnc = ::game::exe::fn::entity::ancestor;
    u32 u = s - 0x310;
    if (call_i(e, kAnc, u, {1})) {
        u = call_i(e, kAnc, u, {1});                                    // 6FF30F
        while (call_i(e, kAnc, u, {1})) {                               // 6FF31A / 6FF341
            if (call_i(e, vfn(e, u, 0x5C), u, {5}) & 0xFF) break;
            u = call_i(e, kAnc, u, {1});
        }
        if (call_i(e, vfn(e, u, 0x140), u, {})) {
            const u32 o = call_i(e, vfn(e, u, 0x140), u, {});
            const u32 c = call_i(e, vfn(e, o, 0x114), o, {});
            if (c) {
                const u32 t = call_i(e, vfn(e, c, 0x18), c, {});
                call_v(e, ::game::exe::fn::ships::ObserverMember_SetTarget, s + 0x158, {t});
            }
        }
        e.w32(s - 0x1C, (e.r8(::game::exe::var::showsAll) || e.r8(u + 0x2F0)) ? 0x3F800000u : e.r32(u + 0x2F4));
        e.w32(s - 0x18, (!e.r8(::game::exe::var::showsAll) && !e.r8(u + 0x2F0)) ? e.r32(u + 0x2F8) : 0x3F800000u);
    }
    return call_i(e, ::game::exe::fn::weapons::BSP_BombRack_DropCone, s, {a0, a1});                            // 6FF3E2
}

// ---------------------------------------------------------------- 006ED000 BSP_MCatapult_LaunchHeading (c)(float) ret 4 -> st0
// _CIfmod (BF857A) is fmod of the extended values: exact -> std::fmod in double (both inputs are floats / a float const).
template <class R, class E> float catapult_launch_heading_6ed000(E& e, u32 s, u32 wb) {
    const u32 arr = e.r32(e.r32(s + 0x3F0) + 0x538) + 0x94;
    u32 best = e.r32(s + 0x4AC);
    const i32 idx = (i32)e.r32(s + 0x38C);
    u32 bestd = ::game::exe::floatBits(1e+01f);                                            // [CE38B8] 10.0f
    if (!(idx < (i32)e.r32(arr + 4))) call_v(e, ::game::exe::fn::mountArray::resize, arr, {(u32)idx + 1});   // 6ED044
    const u32 slot = e.r32(arr) + 4 * (u32)idx;
    constexpr double kTwoPi = 6.2831854820251465, kPi = 3.1415927410125732;
    float w = (float)std::fmod((double)fbits(wb), kTwoPi);              // 6ED058 / 6ED05D fstp dword
    if ((double)w <= -kPi) w = st<R>((R)w + (R)kTwoPi);                 // 6ED073 fcompi; jb
    else if ((double)w > kPi) w = st<R>((R)w - (R)kTwoPi);              // 6ED08B fcomi; jbe
    const u32 wbits = bitsf(w);
    u32 arc = e.r32(e.r32(slot) + 0x3C);
    u32 end = arc + e.r32(e.r32(slot) + 0x40) * 20;
    if (arc == end) return fbits(x87copy(best));
    do {
        if ((e.r8(arc) >> 1) & 1) {
            if (call_i(e, ::game::exe::fn::weapons::BSP_GunArc_HorizontalAngleInWindow, arc, {wbits}) & 0xFF) return w;     // 6ED0CF
            const u32 a1 = bitsf((float)call_d(e, ::game::exe::fn::math::turnBetween, 0, {wbits, x87copy(e.r32(arc + 4))})) & 0x7FFFFFFFu;
            const u32 a2 = bitsf((float)call_d(e, ::game::exe::fn::math::turnBetween, 0, {wbits, x87copy(e.r32(arc + 8))})) & 0x7FFFFFFFu;
            const float f1 = fbits(a1), f2 = fbits(a2), bd = fbits(bestd);
            if (!(f2 < f1) && f1 == f1 && f2 == f2) {                   // 6ED133 fcomi; jb (unordered -> jb)
                if (bd > f1) {
                    bestd = a1;
                    best = e.r32(arc + 4);
                }
            } else if (bd > f2) {
                bestd = a2;
                best = e.r32(arc + 8);
            }
        }
        const u32 h = e.r32(slot);                                      // 6ED179
        end = e.r32(h + 0x3C) + e.r32(h + 0x40) * 20;
        arc += 0x14;
    } while (arc != end);
    return fbits(x87copy(best));
}

// ---------------------------------------------------------------- 006ED690 BSP_MCatapult_LoadSavedState
template <class E> void catapult_load_saved_6ed690(E& e, u32 s) {
    call_v(e, ::game::exe::fn::gun::load, s, {});
    const u32 d = e.r32(s + 0xC0);
    if (d && e.r32(d + 4) == 3) {
        const u32 rd = e.local(0x14);
        l3e_saved_lua_reader(e, s, rd);                                 // 6ED6D4 / 6ED6DD
        call_v(e, l3e_kEnterKey, rd, {0, ::game::exe::var::text::catapult});
        call_v(e, l3e_kReadField, rd, {0, ::game::exe::var::text::ammo, 1, s + 0x480});
        call_v(e, l3e_kReadField, rd, {0, ::game::exe::var::text::orgAmmo, 1, s + 0x484});
        call_v(e, l3e_kReadField, rd, {0, ::game::exe::var::text::startLaunch, 3, s + 0x488});
        call_v(e, l3e_kReadField, rd, {0, ::game::exe::var::text::launchTick, 1, s + 0x490});
        call_v(e, l3e_kLeaveKey, rd, {});
        call_v(e, l3e_kReaderDtor, rd, {});
    }
    if (e.r32(s + 0x480) == 0) call_v(e, ::game::exe::fn::gun::setReload, s, {0, l3e_kReadFloatMax, 0});   // 6ED818
}

// ---------------------------------------------------------------- 006EC140 BSP_MCatapult_DebugDump (c)(archive) ret 4
template <class E> void catapult_debug_dump_6ec140(E& e, u32 s, u32 ar) {
    call_v(e, ::game::exe::fn::weapons::BSP_Gun_DebugDumpFields, s, {ar});
    call_v(e, vfn(e, ar, 4), ar, {0, ::game::exe::var::text::catapult});
    call_v(e, vfn(e, ar, 0xC), ar, {0, ::game::exe::var::text::ammo, 1, e.r32(s + 0x480)});
    call_v(e, vfn(e, ar, 0xC), ar, {0, ::game::exe::var::text::orgAmmo, 1, e.r32(s + 0x484)});
    call_v(e, vfn(e, ar, 0xC), ar, {0, ::game::exe::var::text::startLaunch, 3, (u32)e.r8(s + 0x488)});  // 6EC1D2 byte store: upper = stack garbage
    call_v(e, vfn(e, ar, 0xC), ar, {0, ::game::exe::var::text::launchTick, 1, e.r32(s + 0x490)});
    call_v(e, vfn(e, ar, 8), ar, {});
}

// ---------------------------------------------------------------- 0077CE60 BSP_Unit_RecordDamageAttribution (u)(hit) ret 4
template <class E> void unit_record_damage_attr_77ce60(E& e, u32 s, u32 hit) {
    if (!l3e_alive(e, s)) return;
    const u32 fn = e.r32(hit + 0x34) != 0xFFFFFFFFu ? ::game::exe::fn::ship::rollFromTorpedo : ::game::exe::fn::other::BSP_HitRecord_MaxPartDamage;
    const float dmg = (float)call_d(e, fn, hit, {0u});                  // 77CEA1 / 77CEA8 (0.0f)
    if (dmg > 0.0f) {
        e.w32(s + 0x2E4, e.r32(::game::exe::var::gameTime));
        const u32 sh = e.r32(hit + 4);
        const u32 pr = sh ? call_i(e, vfn(e, sh, 0x108), sh, {}) : 0;   // 77CEEF
        if (pr && l3e_alive(e, s)) {
            e.w32(s + 0x2D4, e.r32(e.r32(pr + 4) + 8));
            e.w32(s + 0x2D0, e.r32(e.r32(pr + 0xCC) + 0x54));
            if (e.r16(pr + 0xB0)) {                                     // 77CF44
                if ((i32)e.r32(s + 0x2E8) < 0) {
                    e.w32(s + 0x2E8, 1);
                } else {
                    const u32 c = e.r32(s + 0x2C4);
                    if (c && c != e.r32(pr + 0xAC)) e.w32(s + 0x2E8, 0);
                }
                call_v(e, ::game::exe::fn::ships::AttributionRef_Assign, s + 0x2B0, {pr + 0x98});            // 77CF84
                const u32 w = e.r32(pr + 0xAC);
                if (w) {
                    const u32 loc = e.r32(w + 0x1B0);
                    u32 b = e.r32(w + 0x180);
                    const u32 k = call_i(e, vfn(e, w + 0x170, 0), w + 0x170, {});   // 77CFB5
                    e.w32(s + 0x2CC, k);
                    if (b > 8) b = e.r32(pr + 0x1C);
                    e.w32(s + 0x2D8, b);
                    if (call_i(e, vfn(e, w, 0x5C), w, {0xF}) & 0xFF) e.w32(s + 0x2DC, e.r32(pr + 0x1C));
                    if ((call_i(e, vfn(e, w, 0x5C), w, {6}) & 0xFF) || (call_i(e, vfn(e, w, 0x5C), w, {0x1B}) & 0xFF)) {
                        const u32 cat = call_i(e, ::game::exe::fn::mission::weaponSlot, e.r32(pr + 4), {});
                        e.w32(s + 0x2DC, e.r32(w + cat * 4 + 0x1AC));
                    }
                    if ((call_i(e, vfn(e, w, 0x5C), w, {0xF}) & 0xFF) && loc <= 7) e.w32(s + 0x2DC, loc);
                    if ((call_i(e, vfn(e, w, 0x5C), w, {0x1B}) & 0xFF) && e.r32(s + 0x2D8) > 7) {
                        const u32 q = call_i(e, ::game::exe::fn::camera_and_input::Entity_AsKind1B, w, {});
                        if (q) {
                            const u32 r = e.r32(q + 0x71C);
                            if (r) e.w32(s + 0x2D8, e.r32(r + 0x180));
                        }
                    }
                    e.w16(s + 0x2E0, e.r16(e.r32(pr + 0xAC) + 0x174));  // 77D07E
                } else {
                    e.w32(s + 0x2D8, e.r32(pr + 0x1C));
                }
                bool kam = false;
                if ((call_i(e, vfn(e, sh, 0x5C), sh, {0xF}) & 0xFF) && (call_i(e, ::game::exe::fn::armedPlane::carriesPilotedBomb, sh, {0}) & 0xFF)) kam = true;
                else if (call_i(e, vfn(e, sh, 0x5C), sh, {0x17}) & 0xFF) kam = true;
                else if ((call_i(e, vfn(e, sh, 0x5C), sh, {6}) & 0xFF) && (call_i(e, ::game::exe::fn::plane::isKamikaze, sh, {}) & 0xFF)) kam = true;
                if (kam) {
                    e.w32(pr + 0x1C, e.r32(sh + 0x1AC));
                    e.w32(s + 0x2CC, 0xC);
                }
                const u32 t = call_i(e, vfn(e, s, 0x140), s, {});      // 77D0F2
                if (t && t != s && (call_i(e, vfn(e, t, 0x5C), t, {2}) & 0xFF)) {
                    call_v(e, ::game::exe::fn::ships::AttributionRef_Assign, t + 0x2B0, {pr + 0x98});
                    e.w32(t + 0x2D8, e.r32(pr + 0x1C));
                }
            }
        }
    }
    call_v(e, ::game::exe::fn::score::hit, e.r32(e.r32(kGame) + 0x21A0), {s, hit});        // 77D13C
    call_v(e, ::game::exe::fn::other::BSP_WarningManager_DispatchHitChannel, e.r32(::game::exe::var::missionEvents), {s, hit});
    const u32 c = e.r32(hit + 4);
    if (c && (call_i(e, vfn(e, c, 0x5C), c, {0xF}) & 0xFF)) {
        const u32 c2 = e.r32(hit + 4);
        if (!(call_i(e, vfn(e, c2, 0x5C), c2, {0x17}) & 0xFF) && !(call_i(e, vfn(e, s, 0x5C), s, {0xF}) & 0xFF))
            call_v(e, ::game::exe::fn::planes::scoreHit, e.r32(e.r32(kGame) + 0x21A0), {e.r32(hit + 4), 0});   // 77D193
    }
}

// ---------------------------------------------------------------- 0077B0C0 BSP_Unit_SetReconLevel (r)(slot, a1, level) ret 0Ch
template <class E> void unit_set_recon_level_77b0c0(E& e, u32 s, u32 slot, u32 a1, u32 lvl) {
    call_v(e, ::game::exe::fn::other::BSP_Recon_MarkSlotDirty, slot, {});                                      // 77B0E3
    const u32 unit = s - 0x1E4;
    if (e.r32(e.r32(kGame) + 0x1FE4) != 2) {
        const u32 o1 = e.local(0x14), o2 = e.local(0x14);
        const u32 lo = call_i(e, l3e_kLuaSelf, unit, {o1});
        const u32 t = call_i(e, l3e_kLuaByName, lo, {o2, ::game::exe::var::text::reconlevel});
        call_v(e, ::game::exe::fn::luaObject::setIntegerAtIndex, t, {slot, lvl});                            // 77B12C
        call_v(e, l3e_kLuaDtor, o2, {});
        call_v(e, l3e_kLuaDtor, o1, {});
    }
    call_v(e, ::game::exe::fn::other::BSP_WarningManager_DispatchReconChannel, e.r32(::game::exe::var::missionEvents), {slot, unit, a1, lvl});        // 77B16B
    const u32 hud = e.r32(::game::exe::var::view);
    if (hud) call_v(e, ::game::exe::fn::menu::HudMapScreen_RefreshUnitIconTexture, e.r32(hud + 0x54), {unit});
    u32 g = e.r32(kGame);
    if (e.r32(g + 0x1FE4) == 1) {
        const u32 msg = e.local(0x30);
        call_v(e, ::game::exe::fn::network::SessionMessage_RECONLEVEL_Construct, msg, {unit, slot});                         // 77B196
        g = e.r32(kGame);
        if ((i32)e.r32(e.r32(g + 0x5FC) + 0x988) > 0) {
            u32 i = 0, off = 0x18CC;
            do {
                const u32 pl = e.r32(g + off);
                if (e.r32(pl + 0x28) == slot && !e.r8(pl + 9) && e.r8(pl + 0xB)) {
                    e.w16(msg + 0x18, e.r16(s - 0x70));
                    call_v(e, ::game::exe::fn::mission::sendToPeer, g + 0x1EF0, {e.r32(pl + 0x50), msg});   // 77B1EC
                    g = e.r32(kGame);
                }
                ++i;
                off += 4;
            } while ((i32)i < (i32)e.r32(e.r32(g + 0x5FC) + 0x988));
        }
    }
    const u32 cur = e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC));          // 77B214
    if (slot == e.r32(cur + 0x28)) e.w32(s + 0x114, (i32)lvl >= 2 ? 0x3F800000u : 0u);
    const u32 mode = e.r32(s - 0x190);
    if ((i32)mode < 2 && slot == (mode == 0 ? 1u : 0u)) {               // 77B241..77B24F
        e.w32(s + 0x11C, e.r32(::game::exe::var::gameTime));
        if ((i32)lvl > 0) e.w32(s + 0x118, lvl);
    }
}

// ---------------------------------------------------------------- 00720450 BSP_CommandControllerBase_CopyStateFrom (d)(src) ret 4
// Target record (1Ch, 10 of them at +58h): -4 type, +0 valid byte, +1 byte, +2 word id, +4 cached ptr, +8..+14 floats.
template <class E> u32 l3e_target_lookup(E& e, u32 rec) {              // 720523..720556
    const i32 id = (i32)e.r16(rec + 2);
    if (id < (i32)e.r32(::game::exe::var::data::endOfFirstUnits))
        return e.r32((u32)((id - (i32)e.r32(::game::exe::var::planes::lowNumbers)) << 4) + e.r32(::game::exe::var::data::firstUnitTable) + 0xC);
    return e.r32((u32)((id - (i32)e.r32(::game::exe::var::planes::highNumbers)) << 4) + e.r32(::game::exe::var::data::secondUnitTable) + 0xC);
}
template <class E> void l3e_observer_pair(E& e, u32 fn, u32 rec, u32 d) {
    if (!e.r8(rec)) return;
    if (!e.r32(rec + 4)) {
        const u32 v = l3e_target_lookup(e, rec);
        e.w32(rec + 4, v);
        if (!v) return;
    }
    u32 c = 0;
    if (e.r8(rec)) {
        if (!e.r32(rec + 4)) e.w32(rec + 4, l3e_target_lookup(e, rec));
        c = e.r32(rec + 4);
    }
    const u32 none[1] = {0};
    e.call(fn, c, none, 0, RET_VOID, d + 0x1C);                         // 7205A9 / 720701 (ecx, edx)
}
template <class E> void cmd_ctrl_copy_state_720450(E& e, u32 d, u32 src) {
    e.w8(d + 0x3C, e.r8(src + 0x3C));
    e.w8(d + 0x3D, e.r8(src + 0x3D));
    e.w32(d + 0x16C, e.r32(src + 0x16C));
    e.w8(d + 0x170, e.r8(src + 0x170));
    e.w8(d + 0x171, e.r8(src + 0x171));
    e.w16(d + 0x172, e.r16(src + 0x172));
    e.w32(d + 0x174, e.r32(src + 0x174));
    for (u32 o = 0x178; o <= 0x184; o += 4) e.w32(d + o, x87copy(e.r32(src + o)));
    e.w32(d + 0x30, e.r32(src + 0x30));
    call_v(e, ::game::exe::fn::weapons::BSP_WeaponDirector_ClearOverrideCommand, d, {});                                         // 7204E3
    for (u32 i = 0; i < 10; ++i) {
        const u32 S = d + 0x58 + 0x1C * i, T = src + 0x58 + 0x1C * i;
        l3e_observer_pair(e, ::game::exe::fn::entity::watchEnds, S, d);
        e.w32(S - 4, e.r32(T - 4));
        e.w8(S, e.r8(T));
        e.w8(S + 1, e.r8(T + 1));
        e.w16(S + 2, e.r16(T + 2));
        e.w32(S + 4, e.r32(T + 4));
        for (u32 o = 8; o <= 0x14; o += 4) e.w32(S + o, x87copy(e.r32(T + o)));
        const u32 ow = e.r32(d + 0x34);
        if ((call_i(e, vfn(e, ow, 0x5C), ow, {6}) & 0xFF) && e.r32(S - 4) == ::game::exe::var::ship::moveCommand) {   // 7205F1 / 7205F7
            const u32 tmp = e.local(0x10);
            e.w32(S - 4, ::game::exe::var::attackMoveOrder);
            call_v(e, ::game::exe::fn::orderTarget::position, S, {tmp});
            const u32 u = call_i(e, ::game::exe::fn::weapons::BSP_WeaponDirector_NearestUnitInList16C, tmp, {});
            e.w32(S + 8, e.r32(::game::exe::var::nowhere));
            e.w32(S + 0xC, e.r32(::game::exe::var::data::data_F87578));
            e.w32(S + 0x10, e.r32(::game::exe::var::data::data_F8757C));
            e.w16(S, 0);
            e.w32(S + 4, u);
            if (!u) {
                e.w8(S, 0);
                e.w16(S + 2, 0);
            } else {
                e.w8(S, 1);
                e.w16(S + 2, e.r16(u + 0x174));
            }
            e.w32(S + 0x14, 0);
        }
        l3e_observer_pair(e, ::game::exe::fn::entity::watch, S, d);
        const u32 P = d + 0x1A4 + 4 * i;
        call_v(e, ::game::exe::fn::scene::DirectorPathObject_CopyFrom, e.r32(P), {e.r32(src + 0x1A4 + 4 * i)});    // 720714
    }
    e.w32(d + 0x188, 0);
    e.w16(d + 0x18C, 0);
    e.w16(d + 0x18E, 0);
    e.w32(d + 0x190, 0);
    e.w32(d + 0x194, e.r32(::game::exe::var::nowhere));
    e.w32(d + 0x198, e.r32(::game::exe::var::data::data_F87578));
    e.w32(d + 0x19C, e.r32(::game::exe::var::data::data_F8757C));
    e.w32(d + 0x1A0, 0);
    e.w8(d + 0x4C, 0);
    e.w8(d + 0x44, 0);
    e.w32(d + 0x50, 0);
    e.w32(d + 0x48, 0);
}

// ---------------------------------------------------------------- 00720180 BSP_CommandControllerBase_Construct (c)(owner) ret 4
template <class E> u32 cmd_ctrl_construct_720180(E& e, u32 s, u32 own) {
    e.w32(s, ::game::exe::var::rdata::rdata_CFD99C);
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0);
    e.w8(s + 0x10, 0);
    e.w8(s + 0x11, 1);
    e.w32(s + 0x14, 0);
    e.w32(s + 0x18, 2);
    call_v(e, ::game::exe::fn::step::move, own, {s});                                      // 7201CB
    e.w32(s + 0x1C, ::game::exe::vtable::Observer);
    e.w32(s + 0x20, 0);
    e.w32(s + 0x24, 0);
    e.w32(s + 0x28, 0);
    e.w8(s + 0x2C, 0);
    e.w32(s, ::game::exe::var::rdata::rdata_CFDA40);
    e.w32(s + 0x1C, ::game::exe::var::rdata::rdata_CFDA28);
    e.w32(s + 0x30, 0);
    e.w32(s + 0x34, e.r32(own + 0x28));
    e.w32(s + 0x38, 0);
    e.w8(s + 0x3C, 0);
    e.w8(s + 0x3D, 0);
    e.w32(s + 0x40, ::game::exe::floatBits(-1.0f));                                       // [D7A260] -1.0f
    e.w8(s + 0x44, 0);
    e.w32(s + 0x48, 0);
    e.w8(s + 0x4C, 0);
    e.w32(s + 0x50, 0);
    call_v(e, ::game::exe::fn::other::fn_BF7CD1, 0, {s + 0x54, 0x1C, 0xA, ::game::exe::fn::mission::CommandWithTarget_Clear, ::game::exe::fn::shared::fn_5F9640});  // 720236 eh vector ctor iterator
    e.w32(s + 0x16C, 0);
    e.w32(s + 0x178, e.r32(::game::exe::var::nowhere));
    e.w32(s + 0x17C, e.r32(::game::exe::var::data::data_F87578));
    e.w32(s + 0x180, e.r32(::game::exe::var::data::data_F8757C));
    e.w16(s + 0x170, 0);
    e.w32(s + 0x174, 0);
    e.w8(s + 0x170, 0);
    e.w16(s + 0x172, 0);
    e.w32(s + 0x184, 0);
    e.w32(s + 0x188, 0);
    e.w32(s + 0x194, e.r32(::game::exe::var::nowhere));
    e.w32(s + 0x198, e.r32(::game::exe::var::data::data_F87578));
    e.w32(s + 0x19C, e.r32(::game::exe::var::data::data_F8757C));
    e.w16(s + 0x18C, 0);
    e.w32(s + 0x190, 0);
    e.w8(s + 0x18C, 0);
    e.w16(s + 0x18E, 0);
    e.w32(s + 0x1A0, 0);
    e.w32(s + 0x1CC, 0x1FF);
    for (u32 o = 0x220; o <= 0x223; ++o) e.w8(s + o, 1);
    const u32 c = e.r32(s + 4);
    e.w32(s + 0x18, 1);
    if (c) call_v(e, ::game::exe::fn::mission::TickSubnode_Requeue, c, {s});                                 // 720329
    for (u32 o = 0x1D0; o <= 0x21C; o += 4) e.w32(s + o, 0xD01502F9u);
    for (u32 i = 0; i < 10; ++i) {
        const u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x50});                   // 7203C2
        if (p) {
            e.w32(p, ::game::exe::var::rdata::rdata_CFDB24);
            e.w32(p + 4, s);
            e.w32(p + 8, 1);
            e.w32(p + 0xC, 5);
            e.w32(p + 0x14, 0);
            e.w32(p + 0x18, 0);
            e.w32(p + 0x1C, 1);
            e.w8(p + 0x20, 1);
            e.w32(p + 0x10, ::game::exe::var::rdata::rdata_CFDB10);
            e.w32(p + 0x24, s);
            e.w8(p + 0x28, 0);
            e.w32(p + 0x2C, 0xFFFFFFFFu);
            e.w32(p + 0x3C, ::game::exe::floatBits(-1.0f));
            e.w32(p + 0x44, 0);
            e.w32(p + 0x48, 0);
            e.w32(p + 0x4C, 0);
        }
        e.w32(s + 0x1A4 + 4 * i, p);
    }
    return s;
}

// ---------------------------------------------------------------- 0087B950 BSP_DamageableSectionVector_InsertCount (v)(?, where, n, val*) ret 10h
// std::vector<DamageableSection (30h)>::_Insert_n. try/catch(...) of the exe not rebuilt (bad_alloc in the copies).
inline u32 l3e_cnt48(u32 b, u32 p) { return b ? (u32)((i32)(p - b) / 48) : 0u; }
template <class E> void section_vector_insert_count_87b950(E& e, u32 v, u32, u32 where, u32 cnt, u32 val) {
    const u32 tmp = e.local(0x30);
    call_v(e, ::game::exe::fn::other::BSP_DamageableSection_CopyConstruct, tmp, {val});                                    // 87B97D
    const u32 b = e.r32(v + 4);
    u32 cap = l3e_cnt48(b, e.r32(v + 0xC));
    if (cnt) {
        if (0x5555555u - l3e_cnt48(b, e.r32(v + 8)) < cnt) call_v(e, ::game::exe::fn::scene::STL_xlen_throw_87A580, 0, {});   // 87B9D8
        if (cap >= l3e_cnt48(b, e.r32(v + 8)) + cnt) {                  // 87B9FF jae
            const u32 last = e.r32(v + 8);
            const u32 bytes = cnt * 48;
            if ((u32)((i32)(last - where) / 48) < cnt) {
                call_v(e, ::game::exe::fn::app::BSP_DamageableSection_UninitializedCopyWrapper, v, {where, last, where + bytes});   // 87BB5A
                const u32 l2 = e.r32(v + 8);
                call_v(e, ::game::exe::fn::ships::DamageableSection_UninitializedFillWrapper, v, {l2, cnt - (u32)((i32)(l2 - where) / 48), tmp});
                e.w32(v + 8, e.r32(v + 8) + bytes);
                call_v(e, ::game::exe::fn::ships::DamageableSection_AssignFill, 0, {where, e.r32(v + 8) - bytes, tmp});   // 87BBA2
            } else {
                e.w32(v + 8, call_i(e, ::game::exe::fn::app::BSP_DamageableSection_UninitializedCopyWrapper, v, {last - bytes, last, last}));   // 87BBE4
                call_v(e, ::game::exe::fn::other::BSP_DamageableSection_CopyBackwardWrapper, 0, {where, last - bytes, last});
                call_v(e, ::game::exe::fn::ships::DamageableSection_AssignFill, 0, {where, where + bytes, tmp});
            }
        } else {
            const u32 half = cap >> 1;
            cap = (0x5555555u - half < cap) ? 0 : cap + half;           // 87BA05..87BA18
            if (cap < l3e_cnt48(b, e.r32(v + 8)) + cnt) cap = call_i(e, ::game::exe::fn::other::BSP_Vector30_Size, v, {}) + cnt;
            const u32 none[1] = {0};
            const u32 p = e.call(::game::exe::fn::scene::DamageableSection_Allocate, cap, none, 0, RET_EAX, 0).eax;    // 87BA4D (ecx = count, edx = 0)
            const u32 a1[4] = {p, v, p, 0};
            u32 q = e.call(::game::exe::fn::ships::DamageableSection_UninitializedCopy, e.r32(v + 4), a1, 4, RET_EAX, where).eax;   // 87BA70
            q = call_i(e, ::game::exe::fn::ships::DamageableSection_UninitializedFillWrapper, v, {q, cnt, tmp});
            const u32 a2[4] = {q, v, q, 0};
            e.call(::game::exe::fn::ships::DamageableSection_UninitializedCopy, where, a2, 4, RET_EAX, e.r32(v + 8));      // 87BA9C
            const u32 b2 = e.r32(v + 4);
            const u32 nsz = cnt + l3e_cnt48(b2, e.r32(v + 8));
            if (b2) {
                call_v(e, ::game::exe::fn::ships::DamageableSection_DestroyRange, v, {b2, e.r32(v + 8)});
                call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {e.r32(v + 4)});                 // _free
            }
            e.w32(v + 0xC, p + cap * 48);
            e.w32(v + 8, p + nsz * 48);
            e.w32(v + 4, p);
        }
    }
    const u32 rp = e.r32(tmp + 0x24);                                   // 87BC0A ~DamageableSection (smart ptr +24h)
    if (rp) ref_release(e, rp);
}

}  // namespace ue
