// vfsa_r4_3_resolve.h - vfs/asset port luot 4, worker 3 (tag resolve), 11/12/2026. CHUA THU trong game.
// 00BDDC80 BSP_VFS_ResolveOrderedCandidates(name) ret 4 -> AL (fn 114). Read with capstone (tools/fdis.py BDDC80,
// 1091 insn, bsp_vanilla.exe == bsp_hybrid.exe). Every child stays in the exe (Env::call), same order / arguments,
// including the 48 checked-iterator _invalid_parameter_noinfo (0xBF6713) calls and TryConstructedCandidate 0xBDC680
// (fn 58, called through its exe address so the hook - if installed - runs it).
//
// Layout (VfsManager s): +60h list of extension groups {?, head*}; group node: +0 next, +4 prev, +10h ext list
// {?, head* at +14h}, +1Ch prefix list {?, head* at +20h}; list element: +0 next, +4 prev, +8 NativeString.
// Exe frame locals handed to children (Env locals here): IT {cont, node} [esp+18h], EXT [esp+20h] (text after the
// dot), BASE [esp+28h] (file stem, after the last '/'), STEM [esp+30h] (whole name up to the dot), T1 [esp+10h],
// T2 [esp+40h], T3 [esp+38h], LIT {cont, node} [esp+48h].
#pragma once
#include "vfsa_r3.h"

namespace vfsa {
namespace w3 {

constexpr u32 kResolveInMounts = ::game::exe::fn::files::BSP_VFS_ResolveInMounts;  // BSP_VFS_ResolveInMounts thiscall(name, out) ret 8 -> AL
constexpr u32 kRFindAny = ::game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte;         // BSP_NativeString_ReverseFindAnyByte thiscall(set, pos) ret 8 -> EAX
constexpr u32 kStrcspn = ::game::exe::fn::other::strcspn;          // _strcspn cdecl(str, set)
constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;          // __stricmp cdecl(a, b)
constexpr u32 kCopyCtor = ::game::exe::fn::other::BSP_NativeString_CopyConstruct;         // BSP_NativeString_CopyConstruct thiscall(src) ret 4
constexpr u32 kAssignHdr = ::game::exe::fn::other::BSP_NativeString_AssignHeader;        // BSP_NativeString_AssignHeader thiscall(src) ret 4
constexpr u32 kNotEqI = ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive;           // BSP_NativeString_NotEqualCaseInsensitive thiscall(other) ret 4 -> AL
constexpr u32 kTryExtPrefixes = ::game::exe::fn::scene::VFS_TryExtensionPrefixes;   // BSP_VFS_TryExtensionPrefixes thiscall(name, a, b) ret 0Ch -> AL
constexpr u32 kFindFirstGroup = ::game::exe::fn::scene::VFS_FindFirstExtensionGroup;   // BSP_VFS_FindFirstExtensionGroup thiscall(it_out, ext) ret 8
constexpr u32 kGroupDeref = ::game::exe::fn::menu::function_BDAE40;       // list iterator operator* thiscall(it) -> EAX = node + 8
constexpr u32 kListInc = ::game::exe::fn::menu::function_4BF5A0;          // list iterator ++ thiscall(it) -> EAX = it
constexpr u32 kTryCandidate = ::game::exe::fn::files::BSP_VFS_TryConstructedCandidate;     // BSP_VFS_TryConstructedCandidate thiscall(name, a, b) ret 0Ch -> AL
constexpr u32 kSlashSet = ::game::exe::var::rdata::rdata_CE7898;         // "/"
constexpr u32 kDotSet = ::game::exe::var::strings::dot;           // "."
constexpr u32 kEmptyCStr = ::game::exe::var::data::data_109CEF0;       // "" when NativeString ptr == 0

// inline pool return with values the exe keeps in registers (not re-read from the string)
template <class E>
inline void pool_ret(E& e, u32 p, u32 n) {
    const u32 pool = call_i(e, kPoolGet, 0, {});
    call_v(e, kPoolReturn, pool, {p, n + 1, 1});
}
// element (NativeString at v) differs from EXT, case-insensitive: inline neg/sbb + _stricmp only when both non-empty
template <class E>
inline bool ext_differs(E& e, u32 v, u32 ext) {
    if (e.r32(v) == 0) return e.r32(ext) != 0;
    if (e.r32(ext) == 0) return true;
    return call_i(e, kStricmp, 0, {e.r32(v + 4), e.r32(ext + 4)}) != 0;
}
// success tail: *name = T with T's ptr/len cached before the copy (exe edi/esi), then pool return of the cached block
template <class E>
inline void assign_cached(E& e, u32 name, u32 t) {
    const u32 p = e.r32(t + 4), n = e.r32(t);
    if (name != t) {
        call_v(e, kStrResize, name, {n, 1});
        if (n) crt_memcpy(e, e.r32(name + 4), p, e.r32(name));
    }
    if (p) pool_ret(e, p, n);
}
// checked iterator "deref end" test: IT.node == IT.cont->head
template <class E>
inline void chk_it(E& e, u32 it, u32 node) {
    if (node == e.r32(e.r32(it) + 4)) invalid_param(e);
}

// ------------------------------------------------------------------ 00BDDC80 VFS_ResolveOrderedCandidates(name) ret 4
// lowercase + '\' -> '/'; ResolveInMounts(name, name) -> 1. Else split at the last '/' and the first '.' after it
// (strcspn): BASE = stem, EXT = extension, STEM = name[0..dot). Tries in order (first hit -> 1, all locals freed):
//  1 TryExtensionPrefixes(name, STEM, EXT)
//  2 group = FindFirstExtensionGroup(EXT); if STEM != BASE: each prefix P of group: TryConstructedCandidate(P, STEM, EXT)
//    -> AssignHeader(name, P')
//  3 if STEM != BASE: TryExtensionPrefixes(name, BASE, EXT)
//  4 each prefix P (copy): TryConstructedCandidate(P, BASE, EXT) -> name = P'
//  5 if STEM != BASE: ext list X != EXT: TryExtensionPrefixes(name, STEM, X); then X != EXT: TryConstructedCandidate
//    ("", STEM, X) and each prefix P: TryConstructedCandidate(P, STEM, X)
//  6 ext list X != EXT: TryExtensionPrefixes(name, BASE, X); then X != EXT: each prefix P: TryConstructedCandidate
//    (P, BASE, X)
// No group (IT at end) after step 3 -> 0. Locals freed in exe order (pool return), cached ptr/len where the exe
// keeps them in registers (STEM in step 1, T1/T2/T3 after a hit).
template <class E>
u32 vfs_resolve_ordered_bddc80(E& e, u32 s, u32 name) {
    const u32 m = e.local_mark();
    const u32 IT = e.local(8), EXT = e.local(8), BASE = e.local(8), STEM = e.local(8);
    const u32 T1 = e.local(8), T2 = e.local(8), T3 = e.local(8), LIT = e.local(8);
    const u32 G = s + 0x60;
    u32 ret = 0, slash = 0, pos = 0, dot = 0, p = 0, sl = 0, sp = 0;
    u32 lst = 0, el = 0, nd = 0, keep = 0;

    call_v(e, kStrLower, name, {});
    {
        const i32 n = (i32)e.r32(name);
        for (i32 i = 0; i < n; ++i) {
            const u32 q = e.r32(name + 4) + (u32)i;
            if (e.r8(q) == 0x5C) e.w8(q, 0x2F);
        }
    }
    if (call_i(e, kResolveInMounts, s, {name, name}) & 0xFFu) { ret = 1; goto out; }
    slash = call_i(e, kRFindAny, name, {kSlashSet, 0x7FFFFFFFu});
    pos = slash == 0xFFFFFFFFu ? 0u : slash;
    p = e.r32(name + 4);
    if (p == 0) goto out;
    {
        const u32 n0 = e.r32(name);
        if (n0 == 0) goto out;
        if ((i32)pos < 0) pos = 0;
        else if (pos > n0) goto out;
    }
    dot = call_i(e, kStrcspn, 0, {p + pos, kDotSet}) + pos;
    if (dot == e.r32(name) || (i32)dot <= 0) goto out;

    p = e.r32(name + 4);
    if (!p) p = kEmptyCStr;
    call_v(e, kStrAssign, BASE, {p + slash + 1});
    p = e.r32(name + 4);
    if (!p) p = kEmptyCStr;
    call_v(e, kStrAssign, EXT, {p + dot + 1});
    call_v(e, kCopyCtor, STEM, {name});
    {
        const u32 old = e.r32(BASE);
        call_v(e, kStrResize, BASE, {dot - slash - 1, 1});
        if (old < e.r32(BASE)) crt_memset(e, e.r32(BASE + 4) + old, 0x20, e.r32(BASE) - old);
    }
    {
        const u32 old = e.r32(STEM);
        call_v(e, kStrResize, STEM, {dot, 1});
        sl = e.r32(STEM);
        sp = e.r32(STEM + 4);
        if (old < sl) crt_memset(e, sp + old, 0x20, sl - old);
    }
    // 1
    if (call_i(e, kTryExtPrefixes, s, {name, STEM, EXT}) & 0xFFu) {
        if (sp) pool_ret(e, sp, sl);
        str_free(e, EXT);
        str_free(e, BASE);
        ret = 1;
        goto out;
    }
    // 2
    call_v(e, kFindFirstGroup, s, {IT, EXT});
    {
        const u32 c = e.r32(IT), end = e.r32(G + 4);
        if (c == 0 || c != G) invalid_param(e);
        if (e.r32(IT + 4) == end) goto L074;
    }
    if (!(call_i(e, kNotEqI, STEM, {BASE}) & 0xFFu)) goto L074;
    {
        const u32 v = call_i(e, kGroupDeref, IT, {});
        u32 lnode = e.r32(e.r32(v + 0x18)), lcont = v + 0x14;
        e.w32(LIT + 4, lnode);
        e.w32(LIT, lcont);
        for (;;) {
            const u32 c = e.r32(IT);
            if (c == 0) invalid_param(e);
            if (e.r32(IT + 4) == e.r32(c + 4)) invalid_param(e);
            const u32 n2 = e.r32(IT + 4);
            const u32 lend = e.r32(n2 + 0x20);
            if (lcont == 0 || lcont != n2 + 0x1C) invalid_param(e);
            if (lnode == lend) goto L074;
            if (lcont == 0) invalid_param(e);
            if (lnode == e.r32(lcont + 4)) invalid_param(e);
            call_v(e, kCopyCtor, T2, {lnode + 8});
            if (call_i(e, kTryCandidate, s, {T2, STEM, EXT}) & 0xFFu) {
                call_v(e, kAssignHdr, name, {T2});
                str_free(e, T2);
                goto hit;
            }
            str_free(e, T2);
            call_i(e, kListInc, LIT, {});
            lnode = e.r32(LIT + 4);
            lcont = e.r32(LIT);
        }
    }
L074:  // 3
    if (call_i(e, kNotEqI, STEM, {BASE}) & 0xFFu) {
        if (call_i(e, kTryExtPrefixes, s, {name, BASE, EXT}) & 0xFFu) goto hit;
    }
    {
        const u32 c = e.r32(IT), end = e.r32(G + 4);
        if (c == 0 || c != G) invalid_param(e);
        const u32 n2 = e.r32(IT + 4);
        if (n2 == end) goto miss;
        if (c == 0) invalid_param(e);
        if (n2 == e.r32(c + 4)) invalid_param(e);
    }
    // 4: prefix list, copy of each prefix
    nd = e.r32(IT + 4);
    el = e.r32(e.r32(nd + 0x20));
    lst = nd + 0x1C;
    for (;;) {
        chk_it(e, IT, nd);
        const u32 lend = e.r32(lst + 4);
        if (e.r32(IT + 4) + 0x1C != lst) invalid_param(e);
        if (el == lend) break;
        if (el == e.r32(e.r32(IT + 4) + 0x20)) invalid_param(e);
        e.w32(T1, 0);
        e.w32(T1 + 4, 0);
        str_copy(e, T1, el + 8);
        if (call_i(e, kTryCandidate, s, {T1, BASE, EXT}) & 0xFFu) {
            assign_cached(e, name, T1);
            goto hit;
        }
        str_free(e, T1);
        if (el == e.r32(e.r32(IT + 4) + 0x20)) invalid_param(e);
        el = e.r32(el);
        nd = e.r32(IT + 4);
    }
    // 5 (STEM)
    if (!(call_i(e, kNotEqI, STEM, {BASE}) & 0xFFu)) goto L622;
    nd = e.r32(IT + 4);
    chk_it(e, IT, nd);
    el = e.r32(e.r32(nd + 0x14));
    lst = nd + 0x10;
    for (;;) {
        chk_it(e, IT, nd);
        const u32 lend = e.r32(e.r32(IT + 4) + 0x14);
        if (lst != e.r32(IT + 4) + 0x10) invalid_param(e);
        if (el == lend) break;
        if (el == e.r32(lst + 4)) invalid_param(e);
        if (ext_differs(e, el + 8, EXT)) {
            if (el == e.r32(lst + 4)) invalid_param(e);
            if (call_i(e, kTryExtPrefixes, s, {name, STEM, el + 8}) & 0xFFu) goto hit;
        }
        if (el == e.r32(lst + 4)) invalid_param(e);
        el = e.r32(el);
        nd = e.r32(IT + 4);
    }
    chk_it(e, IT, e.r32(IT + 4));
    el = e.r32(e.r32(lst + 4));
    for (;;) {
        keep = el;
        chk_it(e, IT, e.r32(IT + 4));
        const u32 lend = e.r32(e.r32(IT + 4) + 0x14);
        if (lst != e.r32(IT + 4) + 0x10) invalid_param(e);
        if (el == lend) goto L622;
        if (el == e.r32(lst + 4)) invalid_param(e);
        if (ext_differs(e, el + 8, EXT)) {
            e.w32(T2, 0);
            e.w32(T2 + 4, 0);
            if (el == e.r32(lst + 4)) invalid_param(e);
            if (call_i(e, kTryCandidate, s, {T2, STEM, el + 8}) & 0xFFu) {
                assign_cached(e, name, T2);
                goto hit;
            }
            chk_it(e, IT, e.r32(IT + 4));
            const u32 plst = e.r32(IT + 4) + 0x1C;
            u32 pe = e.r32(e.r32(e.r32(IT + 4) + 0x20));
            for (;;) {
                chk_it(e, IT, e.r32(IT + 4));
                const u32 pend = e.r32(e.r32(IT + 4) + 0x20);
                if (plst != e.r32(IT + 4) + 0x1C) invalid_param(e);
                if (pe == pend) break;
                if (pe == e.r32(plst + 4)) invalid_param(e);
                e.w32(T3, 0);
                e.w32(T3 + 4, 0);
                str_copy(e, T3, pe + 8);
                if (keep == e.r32(lst + 4)) invalid_param(e);
                if (call_i(e, kTryCandidate, s, {T3, STEM, keep + 8}) & 0xFFu) {
                    assign_cached(e, name, T3);
                    str_free(e, T2);
                    goto hit;
                }
                str_free(e, T3);
                if (pe == e.r32(plst + 4)) invalid_param(e);
                pe = e.r32(pe);
            }
            str_free(e, T2);
            el = keep;
        }
        if (el == e.r32(lst + 4)) invalid_param(e);
        el = e.r32(el);
    }
L622:  // 6 (BASE)
    nd = e.r32(IT + 4);
    chk_it(e, IT, nd);
    el = e.r32(e.r32(nd + 0x14));
    lst = nd + 0x10;
    for (;;) {
        chk_it(e, IT, nd);
        const u32 lend = e.r32(e.r32(IT + 4) + 0x14);
        if (lst != e.r32(IT + 4) + 0x10) invalid_param(e);
        if (el == lend) break;
        if (el == e.r32(lst + 4)) invalid_param(e);
        if (ext_differs(e, el + 8, EXT)) {
            if (el == e.r32(lst + 4)) invalid_param(e);
            if (call_i(e, kTryExtPrefixes, s, {name, BASE, el + 8}) & 0xFFu) goto hit;
        }
        if (el == e.r32(lst + 4)) invalid_param(e);
        el = e.r32(el);
        nd = e.r32(IT + 4);
    }
    chk_it(e, IT, e.r32(IT + 4));
    el = e.r32(e.r32(lst + 4));
    for (;;) {
        keep = el;
        chk_it(e, IT, e.r32(IT + 4));
        const u32 lend = e.r32(e.r32(IT + 4) + 0x14);
        if (lst != e.r32(IT + 4) + 0x10) invalid_param(e);
        if (el == lend) goto miss;
        if (el == e.r32(lst + 4)) invalid_param(e);
        if (ext_differs(e, el + 8, EXT)) {
            chk_it(e, IT, e.r32(IT + 4));
            const u32 plst = e.r32(IT + 4) + 0x1C;
            u32 pe = e.r32(e.r32(e.r32(IT + 4) + 0x20));
            for (;;) {
                chk_it(e, IT, e.r32(IT + 4));
                const u32 pend = e.r32(e.r32(IT + 4) + 0x20);
                if (plst != e.r32(IT + 4) + 0x1C) invalid_param(e);
                if (pe == pend) break;
                if (pe == e.r32(plst + 4)) invalid_param(e);
                e.w32(T3, 0);
                e.w32(T3 + 4, 0);
                str_copy(e, T3, pe + 8);
                if (keep == e.r32(lst + 4)) invalid_param(e);
                if (call_i(e, kTryCandidate, s, {T3, BASE, keep + 8}) & 0xFFu) {
                    assign_cached(e, name, T3);
                    goto hit;
                }
                str_free(e, T3);
                if (pe == e.r32(plst + 4)) invalid_param(e);
                pe = e.r32(pe);
            }
        }
        el = keep;
        if (el == e.r32(lst + 4)) invalid_param(e);
        el = e.r32(el);
    }
hit:
    str_free(e, STEM);
    str_free(e, EXT);
    str_free(e, BASE);
    ret = 1;
    goto out;
miss:
    str_free(e, STEM);
    str_free(e, EXT);
    str_free(e, BASE);
out:
    e.local_release(m);
    return ret;
}

}  // namespace w3
}  // namespace vfsa
