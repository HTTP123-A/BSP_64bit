// vfsa_r4_2_sfread.h - vfs/asset port round 4, worker 2 (tag sfread, port_vfs_asset_1211 luot 4, 11/12/2026).
// CHUA THU trong game.
// 0046DF00 BSP_SceneFile_Read (1119 insn, ret 18h), read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe).
// Every exe child stays in the exe (Env::call), same order, same arguments; exe stack locals handed to children are
// one Env local laid out like the exe frame (F + off == [esp+off] of the exe body, ESP0 = esp after `push edi`).
#pragma once
#include "vfsa_r3.h"

namespace vfsa {
namespace w2 {

// ---- statics of SceneFile_Read
constexpr u32 kSceneBase = ::game::exe::var::data::data_E18568;   // char[256]: path up to the last '.' (strncpy + NUL at [dot])
constexpr u32 kSceneExt = ::game::exe::var::data::data_E18668;    // char[16]:  text after the last '.' (UNBOUNDED copy, as the exe) - the 16
                                       //            bytes are followed by 0E18678 (SceneDatabase*), 0E1867C, 0E18680
// ---- exe children
constexpr u32 kClearPending = ::game::exe::fn::other::BSP_SceneDatabase_ClearPendingReferences, kTokCtor = ::game::exe::fn::other::BSP_SceneTokenizer_Construct, kReportPhase = ::game::exe::fn::other::BSP_LoadingProgress_ReportPhase, kStrncpy = ::game::exe::fn::other::strncpy;
constexpr u32 kBagCtor = ::game::exe::fn::bag::make, kLsoCtor = ::game::exe::fn::mission::constructScripts, kLsoOpen = ::game::exe::fn::mission::openScripts, kLsoRun = ::game::exe::fn::mission::runFile, kLsoClose = ::game::exe::fn::mission::endScripts;
constexpr u32 kLuaGlobals = ::game::exe::fn::lua::globals, kLuaByName = ::game::exe::fn::lua::byName, kLuaDestruct = ::game::exe::fn::lua::end, kLuaByIndex = ::game::exe::fn::lua::byIndex;
constexpr u32 kLuaIsNil = ::game::exe::fn::planes::luaIsNil, kLuaGetString = ::game::exe::fn::lua::text, kLuaGetNumber = ::game::exe::fn::scriptArgs::toNumber, kLuaIsTable = ::game::exe::fn::luaObject::isTable;
constexpr u32 kLuaIsString = ::game::exe::fn::script::BSP_LuaObject_IsString, kStricmp = ::game::exe::fn::other::stricmp, kBagParse = ::game::exe::fn::other::BSP_ScenePropertyBag_Parse, kBagDestroyOwned = ::game::exe::fn::bag::end;
constexpr u32 kTokDestroy = ::game::exe::fn::other::BSP_SceneTokenizer_Destroy, kBagFind = ::game::exe::fn::scenePropertyBag::find, kPropSetToken = ::game::exe::fn::other::BSP_SceneProperty_SetValueFromToken, kTokPeek = ::game::exe::fn::other::BSP_SceneTokenizer_PeekToken;
constexpr u32 kCStrCmpI = ::game::exe::fn::cString::compareInsensitive, kTokConsume = ::game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, kReadHeader = ::game::exe::fn::files::BSP_SceneFile_ReadHeaderBlock, kTrafficClear = ::game::exe::fn::other::BSP_TrafficRecordVector_Clear;
constexpr u32 kReadEntity = ::game::exe::fn::files::BSP_SceneFile_ReadEntityBlock, kEntityInitAll = ::game::exe::fn::sEntity::initAll, kReadTraffic = ::game::exe::fn::scene::SceneFile_ReadTrafficBlock, kReadGroups = ::game::exe::fn::scene::SceneFile_ReadGroupsBlock;
constexpr u32 kReadBrowser = ::game::exe::fn::files::BSP_SceneFile_ReadBrowserGroupsBlock, kDrainStock = ::game::exe::fn::files::BSP_SceneFile_DrainStockClassQueue, kVecInsert = ::game::exe::fn::other::fn_441F30, kVehGetOrCreate = ::game::exe::fn::unitClass::byNumber;
constexpr u32 kResolveDeferred = ::game::exe::fn::sceneDatabase::resolveDeferredReferences, kStrEqCStrI = ::game::exe::fn::nativeString::equalsCStringInsensitive, kVecAt = ::game::exe::fn::scene::fn_418140, kVehPreload = ::game::exe::fn::other::BSP_VehicleClass_RegisterPreload;
constexpr u32 kTraffic = ::game::exe::var::data::data_F8A084, kGame = ::game::exe::var::theGame;

// ---- vfsa_diag reasons of this worker (bits; DIAG_COUNT_FULL/DOUBLE_RETURN/LEVEL_INDEX = 1/2/4 in vfsa_env.h)
enum : u32 {
    DIAG_SCENE_EXT_OVERFLOW = 8,    // strlen(text after last '.') >= 16: the copy writes past 0E18678 (SceneDatabase*)
    DIAG_SCENE_BASE_OVERFLOW = 16,  // index of the last '.' >= 256: strncpy/NUL write past 0E18667 (into 0E18668..)
};
constexpr u32 kSceneSite = ::game::exe::fn::files::BSP_SceneFile_Read;

// Diag line. Harness: child kDiagLog(ecx = 46DF00, {path, dot, ext_len, caller, reason}).
// Game: "vfsa diag 0046DF00: path=\"<first 96 chars>\" dot=%u ext_len=%u ret=%08X reason=ext_overflow|base_overflow
// |ext_overflow+base_overflow" through vfsa_diag_log (null = dropped).
inline void scene_diag(HarnessEnv& e, u32 path, u32 dot, u32 extlen, u32 caller, u32 why) {
    call_v(e, kDiagLog, kSceneSite, {path, dot, extlen, caller, why});
}
#if defined(_M_IX86)
template <u32 K>
inline void scene_diag(Game32EnvT<K>& e, u32 path, u32 dot, u32 extlen, u32 caller, u32 why) {
    void(__cdecl * f)(const char*) = vfsa_diag_log;
    if (!f) return;
    char p[100];
    u32 i = 0;
    for (; i < 96; ++i) {
        const u8 c = e.r8(path + i);
        if (!c) break;
        p[i] = (c < 0x20 || c == '"') ? '?' : (char)c;
    }
    p[i] = 0;
    char buf[256];
    const bool x = (why & DIAG_SCENE_EXT_OVERFLOW) != 0, b = (why & DIAG_SCENE_BASE_OVERFLOW) != 0;
    std::snprintf(buf, sizeof buf, "vfsa diag %08X: path=\"%s%s\" dot=%u ext_len=%u ret=%08X reason=%s%s%s", kSceneSite, p,
                  i == 96 ? "..." : "", dot, extlen, caller, x ? "ext_overflow" : "", (x && b) ? "+" : "",
                  b ? "base_overflow" : "");
    f(buf);
}
#endif

// fild [a] / fidiv [b] at PC24 then fstp dword: ONE rounding of the exact quotient to 24 bits (round to nearest even).
// (float)((double)a / b) would round twice (53 then 24 bits) = what the exe does at PC53 only.
inline float idiv_pc24(i32 a, i32 b) {
    if (b == 0 || a == 0) return (float)((double)a / (double)b);   // +-inf / default NaN / +-0 (no rounding involved)
    const bool neg = (a < 0) != (b < 0);
    uint64_t n = a < 0 ? (uint64_t)(-(int64_t)a) : (uint64_t)a;
    uint64_t d = b < 0 ? (uint64_t)(-(int64_t)b) : (uint64_t)b;
    int ex = 0;   // n/d in [1, 2) * 2^ex
    while (n >= 2 * d) { d <<= 1; ++ex; }
    while (n < d) { n <<= 1; --ex; }
    uint32_t m = 0;   // 25 quotient bits: 1 + 23 fraction bits + round bit
    for (int i = 0; i < 25; ++i) {
        m <<= 1;
        if (n >= d) { m |= 1; n -= d; }
        n <<= 1;
    }
    uint32_t mant = m >> 1;
    if ((m & 1) && (n != 0 || (mant & 1))) ++mant;
    if (mant == (1u << 24)) { mant >>= 1; ++ex; }
    const float v = std::ldexp((float)mant, ex - 23);   // |a/b| in [2^-31, 2^31]: always a normal float
    return neg ? -v : v;
}

template <class E>
inline u32 cstrlen(E& e, u32 p) {
    u32 n = 0;
    while (e.r8(p + n)) ++n;
    return n;
}
template <class E>
inline u32 lua_bool(E& e, u32 fn, u32 obj) { return call_i(e, fn, obj, {}) & 0xFFu; }

// NativeString {0,0}; Resize(len(cstr), 1); ptr ? memcpy(ptr, cstr, len + 1) (inline in the exe, len re-read)
template <class E>
inline void str_from_cstr(E& e, u32 s, u32 cstr) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, kStrResize, s, {cstrlen(e, cstr), 1});
    const u32 p = e.r32(s + 4);
    if (p) crt_memcpy(e, p, cstr, e.r32(s) + 1);
}

// SubScenes[j] matched (ID == a4): parse the descriptor into the scene bag (F+128h) and apply the 4 terrain overrides.
template <class E>
void sub_scene_overrides(E& e, u32 F) {
    const u32 bag = F + 0x128, sub = F + 0x3C, tmp = F + 0x54;
    call_v(e, kBagParse, bag, {F + 0x820, 1, 0});
    u32 o = call_i(e, kLuaByName, sub, {tmp, ::game::exe::var::text::g_StaticShadowTexture});
    u32 has = lua_bool(e, kLuaIsNil, o) == 0;
    call_v(e, kLuaDestruct, tmp, {});
    if (has) {
        const u32 p = call_i(e, kBagFind, bag, {::game::exe::var::text::g_Terrain_g_StaticShadowTexture});
        if (p) {
            o = call_i(e, kLuaByName, sub, {tmp, ::game::exe::var::text::g_StaticShadowTexture});
            const u32 str = call_i(e, kLuaGetString, o, {});
            call_v(e, kPropSetToken, p, {str});
            call_v(e, kLuaDestruct, tmp, {});
        }
    }
    static constexpr u32 num[3][2] = {{::game::exe::var::text::ga_StaticShadowShotOffsetX, ::game::exe::var::text::g_Terrain_ga_StaticShadowShotOffsetX}, {::game::exe::var::text::ga_StaticShadowShotOffsetZ, ::game::exe::var::text::g_Terrain_ga_StaticShadowShotOffsetZ}, {::game::exe::var::text::ga_StaticShadowShotSize, ::game::exe::var::text::g_Terrain_ga_StaticShadowShotSize}};
    for (int k = 0; k < 3; ++k) {
        o = call_i(e, kLuaByName, sub, {tmp, num[k][0]});
        has = lua_bool(e, kLuaIsNil, o) == 0;
        call_v(e, kLuaDestruct, tmp, {});
        if (!has) continue;
        const u32 p = call_i(e, kBagFind, bag, {num[k][1]});
        if (!p) continue;
        o = call_i(e, kLuaByName, sub, {tmp, num[k][0]});
        const double v = call_d(e, kLuaGetNumber, o, {});   // lua_Number (double) in ST0
        e.wf(p + 0xC, (float)v);                             // fstp dword [L18]; fld; fstp dword [p+0Ch]
        call_v(e, kLuaDestruct, tmp, {});
    }
}

// Weathers[i] whose sceneFile == path: every SubScenes[j] with a non-empty Descriptor is tokenized; the one whose ID
// equals a4 (both empty = equal) is parsed into the scene bag + overrides, the others into a throw-away bag.
template <class E>
void sub_scenes(E& e, u32 F, u32 a4) {
    const u32 subs = F + 0x68, sub = F + 0x3C;
    call_v(e, kLuaByName, F + 0x98, {subs, ::game::exe::var::text::SubScenes});
    if (lua_bool(e, kLuaIsNil, subs) == 0) {
        u32 o = call_i(e, kLuaByIndex, subs, {sub, 1});
        u32 more = lua_bool(e, kLuaIsNil, o) == 0;
        call_v(e, kLuaDestruct, sub, {});
        for (u32 j = 1; more;) {
            call_v(e, kLuaByIndex, subs, {sub, j});
            o = call_i(e, kLuaByName, sub, {F + 0x100, ::game::exe::var::text::ID});   // "ID"
            str_from_cstr(e, F + 0x20, call_i(e, kLuaGetString, o, {}));
            call_v(e, kLuaDestruct, F + 0x100, {});
            o = call_i(e, kLuaByName, sub, {F + 0xEC, ::game::exe::var::text::Descriptor});    // "Descriptor"
            str_from_cstr(e, F + 0x28, call_i(e, kLuaGetString, o, {}));
            call_v(e, kLuaDestruct, F + 0xEC, {});
            // empty NativeString L7C (literal "") compared with the descriptor
            const u32 ev = F + 0x7C;
            e.w32(ev, 0);
            e.w32(ev + 4, 0);
            call_v(e, kStrResize, ev, {0, 1});
            const u32 ep = e.r32(ev + 4), en = e.r32(ev);
            if (ep) crt_memcpy(e, ep, ::game::exe::var::strings::empty, en + 1);
            u32 c;
            if (e.r32(F + 0x28) == 0) c = en ? 0xFFFFFFFFu : 0u;
            else if (en == 0) c = 1;
            else c = call_i(e, kStricmp, 0, {e.r32(F + 0x2C), ep});
            const bool nonempty = c != 0;
            if (ep) {
                const u32 pool = call_i(e, kPoolGet, 0, {});
                call_v(e, kPoolReturn, pool, {ep, en + 1, 1});
            }
            if (nonempty) {
                // NativeString by value (8-byte argument slot) = copy of the descriptor; the tokenizer owns it
                const u32 m = e.local_mark();
                const u32 slot = e.local(8);
                e.w32(slot, 0);
                e.w32(slot + 4, 0);
                const u32 dn = e.r32(F + 0x28);
                call_v(e, kStrResize, slot, {dn, 1});
                if (dn) crt_memcpy(e, e.r32(slot + 4), e.r32(F + 0x2C), e.r32(slot));
                call_v(e, kTokCtor, F + 0x820, {e.r32(slot), e.r32(slot + 4), ::game::exe::var::rdata::rdata_CE599C});
                e.local_release(m);
                const u32 idp = e.r32(F + 0x24);
                bool match;
                if (idp) {
                    if (!a4) match = e.r32(F + 0x20) == 0;
                    else match = call_i(e, kStricmp, 0, {idp, a4}) == 0;
                } else {
                    match = !a4 || e.r8(a4) == 0;
                }
                if (match) {
                    sub_scene_overrides(e, F);
                } else {
                    call_v(e, kBagCtor, F + 0x240, {0});
                    call_v(e, kBagParse, F + 0x240, {F + 0x820, 1, 0});
                    call_v(e, kBagDestroyOwned, F + 0x240, {});
                }
                call_v(e, kTokDestroy, F + 0x820, {});
            }
            str_free(e, F + 0x28);
            str_free(e, F + 0x20);
            call_v(e, kLuaDestruct, sub, {});
            ++j;
            o = call_i(e, kLuaByIndex, subs, {sub, j});
            more = lua_bool(e, kLuaIsNil, o) == 0;
            call_v(e, kLuaDestruct, sub, {});
        }
    }
    call_v(e, kLuaDestruct, subs, {});
}

// i < size of the vector {?, begin +4, end +8, cap +0Ch} at v (exe: checked iterator -> _invalid_parameter_noinfo)
template <class E>
inline u32 vec_size(E& e, u32 v) {
    const u32 b = e.r32(v + 4);
    return b ? (u32)((i32)(e.r32(v + 8) - b) >> 2) : 0u;
}
template <class E>
inline void vec_check(E& e, u32 v, u32 i) {
    if (!e.r32(v + 4) || i >= vec_size(e, v)) invalid_param(e);
}

// ------------------------------------------------------------------ 0046DF00 BSP_SceneFile_Read
// thiscall(this = SceneDatabase, path, a1, a2 (byte: full load), a3, a4 (sub-scene ID), a5 (byte: stock classes
// only)) ret 18h. EAX = EAX of the last ScenePropertyBag_DestroyOwnedRecords (exe leaves it).
// Locals: F = exe frame [esp+0 .. +105Fh]: 13h flag, 20h/28h/30h/7Ch NativeString, 3Ch/54h/68h/84h/98h/ECh/100h/114h
// LuaObject, 128h scene property bag, 240h scratch bag, 358h LuaStateOwner, 820h SceneTokenizer.
// caller = return address of the x86 entry (diag line only).
// SEH frame of the exe not rebuilt: on a C++ exception thrown by a child the exe destroys its locals, the port does not.
template <class E>
u32 scene_file_read_46df00(E& e, u32 s, u32 path, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 caller = 0) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x1060);
    call_v(e, kClearPending, s + 0x14C, {});
    const u32 T = call_i(e, kNew, 0, {0x838});
    u32 tok = 0;
    if (T) {
        const u32 slot = e.local(8);   // NativeString argument by value, built in place by the ctor
        call_v(e, kStrCtor, slot, {path});
        tok = call_i(e, kTokCtor, T, {e.r32(slot), e.r32(slot + 4), ::game::exe::var::rdata::rdata_CE4F40});
    }
    {   // progress = (float)(tok.[834h] / tok.[830h]): fild / fidiv at the caller's precision, fstp dword
        const i32 num = (i32)e.r32(tok + 0x834), den = (i32)e.r32(tok + 0x830);
        const float pr = pc_mode() == PC53 ? (float)((double)num / (double)den) : idiv_pc24(num, den);
        call_v(e, kReportPhase, 2, {bitsf(pr)});
    }
    // this+13Ch = path; this+144h = path up to the last '.'; 0E18668 = text after it
    const u32 sp = s + 0x13C;
    call_v(e, kStrResize, sp, {path ? cstrlen(e, path) : 0u, 0});
    if (e.r32(sp + 4)) crt_memcpy(e, e.r32(sp + 4), path, e.r32(sp));
    const u32 n = e.r32(sp);
    const u32 sb = s + 0x144;
    if (n) {
        u32 i = n;
        bool dot = false;
        for (;;) {
            if (e.r8(path + i - 1) == '.') { dot = true; break; }
            if (--i == 0) break;
        }
        if (dot) {
            if (vfsa_diag) {   // extra reads only when diag is on; behaviour below unchanged (overflow kept)
                const u32 xl = cstrlen(e, path + i);
                const u32 why = (xl >= 16 ? (u32)DIAG_SCENE_EXT_OVERFLOW : 0u) |
                                (i - 1 >= 256 ? (u32)DIAG_SCENE_BASE_OVERFLOW : 0u);
                if (why) scene_diag(e, path, i - 1, xl, caller, why);
            }
            for (u32 k = 0;; ++k) {   // unbounded strcpy(0E18668, path + i), byte order of the exe
                const u8 c = e.r8(path + i + k);
                e.w8(kSceneExt + k, c);
                if (!c) break;
            }
            --i;
        }
        call_v(e, kStrncpy, 0, {kSceneBase, path, i});
        e.w8(kSceneBase + i, 0);
        call_v(e, kStrResize, sb, {cstrlen(e, kSceneBase), 0});
        const u32 p = e.r32(sb + 4);
        if (p) crt_memcpy(e, p, kSceneBase, e.r32(sb));
    } else {
        call_v(e, kStrResize, sb, {0, 0});
        const u32 p = e.r32(sb + 4);
        if (p) crt_memcpy(e, p, ::game::exe::var::strings::empty, e.r32(sb));
    }
    // ---- SCRIPTS\datatables\Weather.lua: Weathers[i].sceneFile == path -> SubScenes
    call_v(e, kBagCtor, F + 0x128, {0});
    call_v(e, kLsoCtor, F + 0x358, {});
    call_v(e, kLsoOpen, F + 0x358, {4});
    e.w32(F + 0x20, 0);
    e.w32(F + 0x24, 0);
    str_lit(e, F + 0x20, ::game::exe::var::text::SCRIPTS_datatables_Weather_lua, 0x1E);
    call_v(e, kLsoRun, F + 0x358, {F + 0x20, 0});
    str_free(e, F + 0x20);
    {
        const u32 g = call_i(e, kLuaGlobals, F + 0x358, {F + 0x114});
        call_v(e, kLuaByName, g, {F + 0x84, ::game::exe::var::text::Weathers});   // "Weathers"
        call_v(e, kLuaDestruct, F + 0x114, {});
        const u32 ws = F + 0x84, w = F + 0x98;
        u32 o = call_i(e, kLuaByIndex, ws, {w, 1});
        u32 more = lua_bool(e, kLuaIsNil, o) == 0;
        call_v(e, kLuaDestruct, w, {});
        for (u32 i = 1; more;) {
            call_v(e, kLuaByIndex, ws, {w, i});
            o = call_i(e, kLuaByName, w, {F + 0x68, ::game::exe::var::text::sceneFile});   // "sceneFile"
            const u32 str = call_i(e, kLuaGetString, o, {});
            const u32 sf = F + 0x30;
            e.w32(sf, 0);
            e.w32(sf + 4, 0);
            call_v(e, kStrResize, sf, {cstrlen(e, str), 1});
            const u32 bp = e.r32(sf + 4);
            bool same;
            if (bp) {
                const u32 cnt = e.r32(sf) + 1;
                crt_memcpy(e, bp, str, cnt);
                if (path) same = call_i(e, kStricmp, 0, {bp, path}) == 0;
                else same = e.r32(sf) == 0;
                const u32 pool = call_i(e, kPoolGet, 0, {});
                call_v(e, kPoolReturn, pool, {bp, cnt, 1});
            } else {
                same = !path || e.r8(path) == 0;
            }
            call_v(e, kLuaDestruct, F + 0x68, {});
            if (same) sub_scenes(e, F, a4);
            call_v(e, kLuaDestruct, w, {});
            ++i;
            o = call_i(e, kLuaByIndex, ws, {w, i});
            more = lua_bool(e, kLuaIsNil, o) == 0;
            call_v(e, kLuaDestruct, w, {});
        }
        call_v(e, kLuaDestruct, ws, {});
    }
    call_v(e, kLsoClose, F + 0x358, {});
    // ---- scene file body
    const u32 tk = tok;
    if (e.call(kCStrCmpI, call_i(e, kTokPeek, tk, {}), nullptr, 0, RET_EAX, ::game::exe::var::text::header).eax == 0) {   // "header"
        call_v(e, kTokConsume, tk, {});
        call_v(e, kReadHeader, s, {tk, a3, a2, F + 0x128});
    }
    if ((a2 & 0xFF) || (a5 & 0xFF)) {
        const bool stock = (a5 & 0xFF) != 0;
        call_v(e, kTrafficClear, kTraffic, {});
        bool inited = false;
        auto init_once = [&]() {
            if (!inited) {
                call_v(e, kEntityInitAll, 0, {});   // CL = 0 (upper ECX bits: register garbage in the exe)
                inited = true;
            }
        };
        auto is_kw = [&](u32 kw) {
            return e.call(kCStrCmpI, call_i(e, kTokPeek, tk, {}), nullptr, 0, RET_EAX, kw).eax == 0;
        };
        for (;;) {
            call_v(e, kTokPeek, tk, {});
            if (e.r8(tk + 0x80A)) break;
            if (e.r8(tk + 5) == 0 && e.r8(tk + 4) == 0) break;
            if (is_kw(::game::exe::var::text::entity)) {   // "entity": identity matrix 4x4 by value
                call_v(e, kTokConsume, tk, {});
                const u32 I = 0x3F800000u;
                const u32 args[22] = {tk, 0, a1, a4, I, 0, 0, 0, 0, I, 0, 0, 0, 0, I, 0, 0, 0, 0, I, 1, a5};
                e.call(kReadEntity, s, args, 22, RET_VOID);
                continue;
            }
            if (is_kw(::game::exe::var::planes::nameTraffic)) {   // "traffic"
                if (stock) {
                    call_v(e, kDrainStock, 0, {});
                    break;
                }
                init_once();
                call_v(e, kReadTraffic, kTraffic, {tk});
                continue;
            }
            if (is_kw(::game::exe::var::text::groups)) {   // "groups"
                if (stock) break;
                init_once();
                call_v(e, kReadGroups, s, {tk});
                continue;
            }
            if (is_kw(::game::exe::var::text::SceneBrowserGroups)) {   // "SceneBrowserGroups"
                if (stock) break;
                init_once();
                call_v(e, kReadBrowser, s, {tk});
            }
            // unknown token: loop again without consuming (as the exe)
        }
        const u32 v = s + 8;   // vector<int> {?, begin, end, cap}
        for (u32 off = 0x1910; off < 0x1930; off += 4) {
            const u32 pv = e.r32(kGame) + off;
            if ((i32)e.r32(pv) <= 0) continue;
            const u32 b = e.r32(v + 4);
            const u32 size = b ? (u32)((i32)(e.r32(v + 8) - b) >> 2) : 0u;
            if (b && size < (u32)((i32)(e.r32(v + 0xC) - b) >> 2)) {
                const u32 en = e.r32(v + 8);
                e.w32(en, e.r32(pv));
                e.w32(v + 8, en + 4);
            } else {
                const u32 en = e.r32(v + 8);
                if (b > en) invalid_param(e);
                call_v(e, kVecInsert, v, {F + 0x7C, v, en, pv});
            }
        }
        if (!stock) {
            for (u32 i = 0; e.r32(v + 4) && i < vec_size(e, v); ++i) {
                vec_check(e, v, i);
                e.call(kVehGetOrCreate, e.r32(e.r32(v + 4) + i * 4), nullptr, 0, RET_EAX, 1);   // DL = 1
            }
            u32 g = e.r32(kGame);
            if (e.r32(g + 0x1FE4)) {
                for (u32 k = 0, o = 0x18F0; o < 0x1910; o += 4, k += 0x118) {
                    const u32 id = e.r32(k + g + 0x858);
                    if (id == 0xFFFFFFFFu) continue;
                    const u32 r = e.call(kVehGetOrCreate, id, nullptr, 0, RET_EAX, 1).eax;
                    e.w32(o + e.r32(kGame), r);
                    g = e.r32(kGame);
                }
            }
        } else {
            for (u32 i = 0; e.r32(v + 4) && i < vec_size(e, v); ++i) {
                vec_check(e, v, i);
                if (e.r32(e.r32(v + 4) + i * 4) == 0x47) continue;
                const u32 gl = call_i(e, kLuaGlobals, e.r32(kGame) + 0x1A0C, {F + 0x54});
                call_v(e, kLuaByName, gl, {F + 0x68, ::game::exe::var::text::VehicleClass});   // "VehicleClass"
                call_v(e, kLuaDestruct, F + 0x54, {});
                if (lua_bool(e, kLuaIsTable, F + 0x68)) {
                    vec_check(e, v, i);
                    call_v(e, kLuaByIndex, F + 0x68, {F + 0x3C, e.r32(e.r32(v + 4) + i * 4)});
                    if (lua_bool(e, kLuaIsTable, F + 0x3C)) {
                        call_v(e, kLuaByName, F + 0x3C, {F + 0x84, ::game::exe::var::planes::nameType});   // "Type"
                        if (lua_bool(e, kLuaIsString, F + 0x84)) {
                            const u32 o = call_i(e, kLuaByName, F + 0x3C, {F + 0xEC, ::game::exe::var::planes::nameType});
                            call_v(e, kStrCtor, F + 0x30, {call_i(e, kLuaGetString, o, {})});
                            call_v(e, kLuaDestruct, F + 0xEC, {});
                            const u32 p = e.r32(F + 0x34);
                            bool skip = p && call_i(e, kStricmp, 0, {p, ::game::exe::var::text::CommandBuilding}) == 0;   // CommandBuilding
                            if (!skip) skip = (call_i(e, kStrEqCStrI, F + 0x30, {::game::exe::var::text::LandFort}) & 0xFF) != 0;   // LandFort
                            if (!skip) skip = (call_i(e, kStrEqCStrI, F + 0x30, {::game::exe::var::text::LandVehicle}) & 0xFF) != 0;   // LandVehicle
                            if (!skip) call_v(e, kVehPreload, e.r32(call_i(e, kVecAt, v, {i})), {});
                            if (p) {
                                const u32 cnt = e.r32(F + 0x30) + 1;
                                const u32 pool = call_i(e, kPoolGet, 0, {});
                                call_v(e, kPoolReturn, pool, {p, cnt, 1});
                            }
                        }
                        call_v(e, kLuaDestruct, F + 0x84, {});
                    }
                    call_v(e, kLuaDestruct, F + 0x3C, {});
                }
                call_v(e, kLuaDestruct, F + 0x68, {});
            }
        }
        init_once();
    }
    call_v(e, vfn(e, tk, 0), tk, {1});   // scalar deleting destructor of the file tokenizer
    if (a2 & 0xFF) call_v(e, kResolveDeferred, s, {});
    const u32 r = call_i(e, kBagDestroyOwned, F + 0x128, {});
    e.local_release(mk);
    return r;
}

}  // namespace w2
}  // namespace vfsa
