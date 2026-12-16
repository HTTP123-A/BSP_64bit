// mr_rules5_ping.h - mission_rules turn 5 part "ping" (fn 131..134). CHUA THU trong game.
// Translated from bsp_vanilla.exe capstone listings (asm/008dc210, 008e2ee0, 008e6170, 008ec650; hybrid bytes identical).
//   131 008DC210 MapPingEntry_DescribeProperties(writer)          ret 4
//   132 008E2EE0 MapPing_SendLocal(x, y)  (ecx = ping kind)       ret 8, x87 (time + 8, x / 100 -> __ftol2_sse)
//   133 008E6170 PowerupFaction_Destroy()                         ret 0
//   134 008EC650 Powerup_PickFromBracketList(out, NativeString name by value) ret 0Ch, eax = out
// Children stay in the exe (e.call, exe order and arguments). Frame-local NativeStrings / vectors live in one local
// block laid out like the exe frame (offsets = exe [esp+N] after the register pushes) so the code reads like the listing.
#pragma once
#include "mr_rules.h"
namespace mr {

// NativeString {len, ptr} release as the exe inlines it: if (ptr) pool->ReturnBlock(ptr, len + 1, 1)
template <class E>
inline void pg_str_free(E& e, u32 str) {
    const u32 p = e.r32(str + 4);
    if (!p) return;
    const u32 pool = call_i(e, G_POOL_GET, 0, {});
    call_v(e, G_POOL_RET, pool, {p, e.r32(str) + 1, 1});
}

// ================================================================== 008DC210 MapPingEntry_DescribeProperties(writer)
// writer vtable: +4 BeginTable(desc 8 B) ret 8, +8 EndTable() ret 0, +C Property(key desc, value desc) ret 10h.
// Descriptors are by value {kind, value}: 0 = string, 1 = number, 3 = bool, 4 = entity, 5 = vec3*.
// "quiet": the exe writes only the low byte of the value dword; the upper 3 bytes are what the previous call left in
// that stack slot = the "text" value (callee does not touch its by-value args) -> passed the same way here.
template <class E>
void mpe_describe_8dc210(E& e, u32 s, u32 w) {
    u32 v = e.r32(s + 8);
    if (!v) v = ::game::exe::var::data::data_F88C14;   // "" (bss)
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::ID, 0, v});   // "ID"
    u32 v2 = e.r32(s + 0x10);
    if (!v2) v2 = ::game::exe::var::data::data_F88C14;
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::text, 0, v2});   // "text"
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::quiet, 3, (v2 & 0xFFFFFF00u) | e.r8(s + 0x14)});   // "quiet"
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::strings::type, 1, e.r32(s + 0x18)});   // "type"
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::state, 1, e.r32(s + 0x1C)});   // "state"
    call_v(e, vfn(e, w, 4), w, {0, ::game::exe::var::text::positions});                         // begin "positions"
    u32 node = e.r32(e.r32(s + 0x24));
    // checked-iterator traps dropped: 8DC322 compares the list with itself, 8DC336 / 8DC3AA node == end (just tested)
    for (u32 idx = 0; node != e.r32(s + 0x24); ++idx) {
        call_v(e, vfn(e, w, 4), w, {1, idx});   // begin [idx]
        const u32 el = e.r32(node + 8);
        const u32 ent = e.r32(el);
        if (ent) call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::entity, 4, ent});       // "entity"
        else call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::pos, 5, el + 4});        // "pos"
        call_v(e, vfn(e, w, 8), w, {});
        node = e.r32(node);
    }
    call_v(e, vfn(e, w, 8), w, {});
}

// ================================================================== 008E2EE0 MapPing_SendLocal(x, y), ecx = kind
// __ftol2_sse (BF7420) with SSE2 present ([109EEA4] != 0 in the game): fstp qword + cvttsd2si -> 80000000h when out of
// range / NaN. x87 x / 100.0 (fdiv qword): PC24 rounds to 24 bits (wide exponent), PC53 to 53.
template <class R>
inline u32 pg_ftol_div100(u32 xb) {
    double q = (double)fbits(xb) / 100.0;
    if (sizeof(R) == 4) q = r24(q);
    if (q != q || q >= 2147483648.0 || q <= -2147483649.0) return 0x80000000u;
    return (u32)(i32)q;
}

template <class R, class E>
void mp_send_local_8e2ee0_t(E& e, u32 kind, u32 x, u32 y) {
    const float t = e.rf(G_TIME), cd = e.rf(G_MAPPING_CD);
    if (cd > t) {   // FCOMPI cd, t: jbe (cd <= t or unordered) sends
        const u32 q = call_i(e, ::game::exe::fn::sound::requests, kind, {});   // SoundRequestQueue_GetSingleton
        e.w8(q + 0x1C, 1);                            // "denied" blip
        return;
    }
    e.wf(G_MAPPING_CD, st<R>((R)t + (R)8.0));
    const u32 g = e.r32(G_GAME);
    const u32 pl = e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC));   // local participant
    const u32 pid = e.r32(pl + 0x20);
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x90);   // exe frame [esp+0 .. 8F]
    const u32 S18 = F + 0x18, S20 = F + 0x20, S28 = F + 0x28, S30 = F + 0x30, S38 = F + 0x38, S40 = F + 0x40,
              S48 = F + 0x48, S50 = F + 0x50, S58 = F + 0x58, msg = F + 0x60;
    call_v(e, ::game::exe::fn::message::construct, msg, {0x24});   // SessionMessage_ConstructBase(0x24)
    e.w32(msg + 0x20, x);               // movss copies (no x87)
    e.w32(msg + 4, 1);
    e.w32(msg, ::game::exe::var::rdata::rdata_D03608);
    e.w32(msg + 0x18, pid);
    e.w32(msg + 0x1C, kind);
    e.w32(msg + 0x24, y);
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 2) call_v(e, ::game::exe::fn::planes::sendBySecondWay, e.r32(G_GAME) + 0x1EF0, {msg});   // client -> host
    else call_v(e, ::game::exe::fn::other::BSP_MapPing_HandleReceived, msg, {});                                                          // MapPing_HandleReceived
    // chat line: <name> " has pinged on " "<" x/100 "," y/100 ">" [" (attack)" | " (defend)"]
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S20, {::game::exe::var::text::has_pinged_on});                 // " has pinged on "
    u32 r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S30, {pl + 0x58});        // player name
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {S18, S20});                   // S18 = name + S20
    pg_str_free(e, S30);
    pg_str_free(e, S20);
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S28, {::game::exe::var::rdata::rdata_CFD358});                 // ">"
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S20, {::game::exe::var::rdata::rdata_CE4BFC});                 // ","
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S58, {::game::exe::var::rdata::rdata_CFD354});             // "<"
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_ConcatInt, r, {S50, pg_ftol_div100<R>(x)});   // ConcatInt
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {S48, S20});
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_ConcatInt, r, {S40, pg_ftol_div100<R>(y)});
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {S38, S28});
    {   // S18 += *r (inline append)
        const u32 n = e.r32(r);
        if (n) {
            const u32 old = e.r32(S18);
            call_v(e, G_STR_RESIZE, S18, {old + n, 1});
            call_v(e, G_MEMCPY, 0, {e.r32(S18 + 4) + old, e.r32(r + 4), n});
        }
    }
    pg_str_free(e, S38);
    pg_str_free(e, S40);
    pg_str_free(e, S48);
    pg_str_free(e, S50);
    pg_str_free(e, S58);
    pg_str_free(e, S20);
    pg_str_free(e, S28);
    if (kind == 1) {
        call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S58, {::game::exe::var::text::attack_D16178});   // " (attack)"
        const u32 n = e.r32(S58), p = e.r32(S58 + 4);
        if (n) {
            const u32 old = e.r32(S18);
            call_v(e, G_STR_RESIZE, S18, {n + old, 1});
            call_v(e, G_MEMCPY, 0, {e.r32(S18 + 4) + old, p, n});
        }
        if (p) {
            const u32 pool = call_i(e, G_POOL_GET, 0, {});
            call_v(e, G_POOL_RET, pool, {p, n + 1, 1});
        }
    } else if (kind == 2) {
        call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S28, {::game::exe::var::text::defend_D1616C});   // " (defend)"
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Append, S18, {S28});        // NativeString_Append
        pg_str_free(e, S28);
    }
    const u32 chan = (e.r32(pl + 0x28) != 0 ? 1u : 0u) + 9;
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S20, {::game::exe::var::strings::empty});   // ""
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S28, {::game::exe::var::strings::empty});   // ""
    call_v(e, ::game::exe::fn::network::BSP_Session_SendChat, e.r32(G_GAME) + 0x1EF0, {S28, chan, 4, S18, S20, 0xFFFFFFFFu, 0xFFFFFFFFu});   // Session_SendChat
    pg_str_free(e, S28);
    pg_str_free(e, S20);
    pg_str_free(e, S18);
    e.local_release(mk);
}
template <class E>
void mp_send_local_8e2ee0(E& e, u32 kind, u32 x, u32 y) {
    if (pc_mode() == PC53) mp_send_local_8e2ee0_t<double>(e, kind, x, y); else mp_send_local_8e2ee0_t<float>(e, kind, x, y);
}

// ================================================================== 008E6170 PowerupFaction_Destroy
// +24 ref-counted object (InterlockedDecrement via IAT CE2220 on +4, 0 -> vt0 Release), +8 / +0 NativeStrings.
template <class E>
void pu_faction_dtor_8e6170(E& e, u32 s) {
    const u32 o = e.r32(s + 0x24);
    if (o) {
        if (call_i(e, e.r32(::game::exe::var::imports::interlockedDecrement), 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
        e.w32(s + 0x24, 0);
    }
    pg_str_free(e, s + 8);
    pg_str_free(e, s);
}

// ================================================================== 008EC650 Powerup_PickFromBracketList(out, name)
// Verified (capstone): name = prefix char + "[a,b,*,...]"; the list is cached in the map this+1AC (name -> vector of
// NativeString, 8EC460 LookupOrInsert / 8E5BB0 lower_bound, case-insensitive). On a miss the list is parsed: strip
// prefix and "[]", append ",", split on ','; an item "*" gets the prefix char inserted ("A*" ...); an item that names a
// group in map this+1B8 (8E65E0 find) expands to the group's strings, otherwise the item itself is kept. Prefix 'A':
// the cached list is ONE random pick (sticky, later calls return element 0); other prefixes return a random element,
// 'T' also erases it (draw without replacement). Empty / unknown -> "". Returns out (hidden return pointer).
// The NativeString argument is by value and owned (freed at the end); children get the address of a local copy.
template <class E>
inline u32 pk_vec_size(E& e, u32 v) {   // (last - first) >> 3 (sar) of {+4 first, +8 last}; 0 when first == 0
    const u32 f = e.r32(v + 4);
    return f ? (u32)((i32)(e.r32(v + 8) - f) >> 3) : 0u;
}
template <class E>
inline void pk_vec_destroy(E& e, u32 V, u32 out) {   // V = {+0 proxy, +4 first, +8 last, +C end}
    const u32 f = e.r32(V + 4);
    if (f) {
        call_x(e, ::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, f, e.r32(V + 8), {V, out}, RET_VOID);   // NativeStringRange_Destroy(ecx, edx); arg 2 dead
        call_v(e, G_FREE, 0, {e.r32(V + 4)});
    }
    e.w32(V + 4, 0);
    e.w32(V + 8, 0);
    e.w32(V + 0xC, 0);
}
template <class E>
inline void pk_copy_str(E& e, u32 dst, u32 src) {   // inline NativeString assign (dst != src)
    call_v(e, G_STR_RESIZE, dst, {e.r32(src), 1});
    if (e.r32(src) != 0) call_v(e, G_MEMCPY, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}

template <class E>
u32 pick_bracket_8ec650(E& e, u32 s, u32 out, u32 nlen, u32 nptr) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x88);   // exe frame [esp+0 .. 87] (name at +80)
    const u32 NAME = F + 0x80, S24 = F + 0x24, S2C = F + 0x2C, S34 = F + 0x34, S3C = F + 0x3C, S44 = F + 0x44,
              S4C = F + 0x4C, S54 = F + 0x54, V = F + 0x5C;
    constexpr u32 SUBSTR = ::game::exe::fn::other::BSP_NativeString_Substring, FIND = ::game::exe::fn::scene::function_8E65E0, LOOKUP = ::game::exe::fn::mission::variantsOf, APPEND = ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, STRICMP = ::game::exe::fn::other::stricmp;
    e.w32(NAME, nlen);
    e.w32(NAME + 4, nptr);
    e.w32(F + 0x20, 0);
    e.w32(S2C, 0);
    e.w32(S2C + 4, 0);
    e.w32(V + 4, 0);
    e.w32(V + 8, 0);
    e.w32(V + 0xC, 0);
    // prefix = name.substr(0, 1)[0]
    u32 r = call_i(e, SUBSTR, NAME, {S34, 0, 1});
    u32 p = e.r32(r + 4);
    if (!p) p = ::game::exe::var::data::data_F88C34;
    const u32 pre = e.r8(p);
    pg_str_free(e, S34);
    // S24 = name, erase(0, 1), trim "[]", += ","
    const u32 len0 = e.r32(NAME);
    e.w32(S24, 0);
    e.w32(S24 + 4, 0);
    call_v(e, G_STR_RESIZE, S24, {len0, 1});
    {
        const u32 dp = e.r32(S24 + 4), dl = e.r32(S24);
        if (len0) call_v(e, G_MEMCPY, 0, {dp, e.r32(NAME + 4), dl});
        if (dl != 0) {
            const u32 k = dl < 1 ? dl : 1u;
            const u32 rest = dl - k;
            call_v(e, ::game::exe::fn::other::memmove, 0, {dp, dp + k, rest});   // memmove
            call_v(e, G_STR_RESIZE, S24, {rest, 1});
        }
    }
    call_v(e, ::game::exe::fn::other::BSP_NativeString_TrimLeftSet, S24, {::game::exe::var::rdata::rdata_D16234});   // TrimLeftSet("[]")
    call_v(e, ::game::exe::fn::other::BSP_NativeString_TrimRightSet, S24, {::game::exe::var::rdata::rdata_D16234});   // TrimRightSet("[]")
    e.w32(S34, 0);
    e.w32(S34 + 4, 0);
    call_v(e, G_STR_RESIZE, S34, {1, 1});
    {
        const u32 cp = e.r32(S34 + 4), cl = e.r32(S34);
        if (cp) call_v(e, G_MEMCPY, 0, {cp, ::game::exe::var::rdata::rdata_CE4BFC, cl + 1});   // ","
        if (cl) {
            const u32 old = e.r32(S24);
            call_v(e, G_STR_RESIZE, S24, {cl + old, 1});
            call_v(e, G_MEMCPY, 0, {e.r32(S24 + 4) + old, cp, cl});
        }
        if (cp) {
            const u32 pool = call_i(e, G_POOL_GET, 0, {});
            call_v(e, G_POOL_RET, pool, {cp, cl + 1, 1});
        }
    }
    // V.clear() (EraseRange(begin, end)); the 2 first > last traps cannot fire (V just zeroed)
    {
        const u32 last = e.r32(V + 8), first = e.r32(V + 4);
        call_i(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, V, {S54, V, first, V, last});
    }
    const u32 map = s + 0x1AC;
    const u32 endn = e.r32(s + 0x1B0);
    e.w32(F + 0x14, map);
    r = call_i(e, FIND, map, {S54, NAME});
    {
        const u32 c = e.r32(r);
        if (c == 0 || c != map) invalid_param(e);
    }
    if (e.r32(r + 4) == endn) {   // not cached: parse the list
        if (e.r32(S24) != 0) {
            u32 pos = 0;
            do {
                // idx = S24.find_first_of(",", pos) (inline: strcspn)
                u32 idx = 0xFFFFFFFFu;
                const u32 sp = e.r32(S24 + 4);
                if (sp) {
                    const u32 sl = e.r32(S24);
                    if (sl) {
                        u32 from = pos;
                        bool go = true;
                        if ((i32)pos < 0) from = 0;
                        else if (pos > sl) go = false;
                        if (go) {
                            const u32 k = call_i(e, ::game::exe::fn::other::strcspn, 0, {sp + from, ::game::exe::var::rdata::rdata_CE4BFC}) + from;   // strcspn
                            if (k != sl) idx = k;
                        }
                    }
                }
                e.w32(F + 0x10, idx);
                u32 cur = idx;
                // item "*" -> insert the prefix char at pos
                r = call_i(e, SUBSTR, S24, {S3C, pos, 1});
                const u32 cp = e.r32(r + 4);
                const bool star = cp ? call_i(e, STRICMP, 0, {cp, ::game::exe::var::menu::staysForEver}) == 0 : false;   // "*"
                pg_str_free(e, S3C);
                if (star) {
                    // exe pushes the dword [esp+18h]: low byte = prefix, upper 3 bytes stack garbage (harness mask)
                    const u32 b = call_i(e, ::game::exe::fn::other::BSP_NativeString_ConstructByte, S44, {pre});   // NativeString_ConstructByte
                    call_i(e, ::game::exe::fn::mission::NativeString_InsertAt, S24, {b, pos});              // NativeString_InsertAt
                    pg_str_free(e, S44);
                    cur += 1;
                    e.w32(F + 0x10, cur);
                }
                if (!((i32)pos > (i32)cur) && e.r32(F + 0x10) != 0xFFFFFFFFu) {
                    const u32 cnt = e.r32(F + 0x10) - pos;
                    r = call_i(e, SUBSTR, S24, {S4C, pos, cnt});
                    const u32 m2 = s + 0x1B8;   // group map
                    call_i(e, FIND, m2, {S34, r});
                    pg_str_free(e, S4C);
                    const u32 end2 = e.r32(m2 + 4);
                    {
                        const u32 c = e.r32(S34);
                        if (c == 0 || c != m2) invalid_param(e);
                    }
                    const u32 node = e.r32(S34 + 4);
                    if (node == end2) {   // plain item
                        r = call_i(e, SUBSTR, S24, {S54, pos, cnt});
                        call_v(e, APPEND, V, {r});
                        pg_str_free(e, S54);
                    } else {              // group: append every string of the group's vector (+18 first, +1C last)
                        for (u32 i = 0;; ++i) {
                            if (e.r32(S34) == 0) invalid_param(e);
                            if (node == e.r32(e.r32(S34) + 4)) invalid_param(e);
                            const u32 gf = e.r32(node + 0x18);
                            if (!gf) break;
                            if (i >= (u32)((i32)(e.r32(node + 0x1C) - gf) >> 3)) break;
                            // 8ECA01..8ECA22 re-test the same two conditions (no write in between): dropped
                            call_v(e, APPEND, V, {e.r32(node + 0x18) + i * 8});
                        }
                    }
                }
                pos = e.r32(F + 0x10) + 1;
            } while (pos < e.r32(S24));
        }
        if (pre == 0x41) {   // 'A': cache one random pick
            const u32 n = pk_vec_size(e, V);
            const u32 rnd = call_i(e, ::game::exe::fn::random::bits, 0, {});   // RandomThreads_NextU32
            const u32 k = n ? rnd % n : 0u;               // n == 0: #DE in the exe (cannot happen: the list ends with ",")
            const u32 el = e.r32(V + 4) + k * 8;          // trap first == 0 / k >= n cannot fire after the div
            const u32 vec = call_i(e, LOOKUP, e.r32(F + 0x14), {NAME});
            call_v(e, APPEND, vec, {el});
        } else {
            const u32 vec = call_i(e, LOOKUP, e.r32(F + 0x14), {NAME});
            call_v(e, ::game::exe::fn::other::BSP_StringVector_Assign, vec, {V});   // StringVector_Assign
        }
    }
    // find the cached list: lower_bound + !(name < key)
    const u32 endm = e.r32(map + 4);
    const u32 lb = call_i(e, ::game::exe::fn::other::STL_NameVectorMap_LowerBound, map, {NAME});
    e.w32(F + 0x58, lb);
    e.w32(F + 0x54, map);
    u32 hit = e.r32(map + 4);
    if (lb != hit) {
        i32 c;
        if (e.r32(NAME) == 0) c = e.r32(lb + 0xC) != 0 ? -1 : 0;
        else if (e.r32(lb + 0xC) == 0) c = 0;
        else c = (i32)call_i(e, STRICMP, 0, {e.r32(NAME + 4), e.r32(lb + 0x10)});
        if (c >= 0) hit = lb;
    }
    if (hit != endm) {
        if (pre == 0x41) {   // sticky pick: element 0
            const u32 vec = call_i(e, LOOKUP, map, {NAME});
            {
                const u32 f = e.r32(vec + 4);
                if (f == 0 || ((i32)(e.r32(vec + 8) - f) >> 3) == 0) invalid_param(e);
            }
            const u32 src = e.r32(vec + 4);
            e.w32(out, 0);
            e.w32(out + 4, 0);
            if (out != src) pk_copy_str(e, out, src);
            e.w32(F + 0x20, 1);
            pg_str_free(e, S24);
            pk_vec_destroy(e, V, out);
            pg_str_free(e, NAME);
            e.local_release(mk);
            return out;
        }
        u32 vec = call_i(e, LOOKUP, map, {NAME});
        const u32 f1 = e.r32(vec + 4);
        if (f1 && ((i32)(e.r32(vec + 8) - f1) >> 3) != 0) {
            vec = call_i(e, LOOKUP, map, {NAME});
            const u32 n = pk_vec_size(e, vec);
            const u32 rnd = call_i(e, ::game::exe::fn::random::bits, 0, {});
            const u32 k = n ? rnd % n : 0u;   // n == 0: #DE in the exe
            vec = call_i(e, LOOKUP, map, {NAME});
            {
                const u32 f = e.r32(vec + 4);
                if (f == 0 || k >= (u32)((i32)(e.r32(vec + 8) - f) >> 3)) invalid_param(e);
            }
            const u32 src = e.r32(vec + 4) + k * 8;
            if (S2C != src) pk_copy_str(e, S2C, src);
            if (pre == 0x54) {   // 'T': erase the pick
                vec = call_i(e, LOOKUP, map, {NAME});
                const u32 first = e.r32(vec + 4);
                if (first > e.r32(vec + 8)) invalid_param(e);
                e.w32(F + 0x58, first);
                const u32 wh = first + k * 8;
                if (wh > e.r32(vec + 8) || wh < e.r32(vec + 4)) invalid_param(e);
                const u32 v5 = call_i(e, LOOKUP, map, {NAME});
                call_i(e, ::game::exe::fn::shared::STL_NativeStringVector_Erase, v5, {S54, vec, wh});   // vector<NativeString>::erase(out, where)
            }
        }
    }
    // out = S2C
    const u32 sl = e.r32(S2C);
    e.w32(out, 0);
    e.w32(out + 4, 0);
    if (out != S2C) {
        call_v(e, G_STR_RESIZE, out, {sl, 1});
        if (sl) call_v(e, G_MEMCPY, 0, {e.r32(out + 4), e.r32(S2C + 4), e.r32(out)});
    }
    e.w32(F + 0x20, 1);
    pg_str_free(e, S24);
    pk_vec_destroy(e, V, out);
    {
        const u32 sp = e.r32(S2C + 4);
        if (sp) {
            const u32 pool = call_i(e, G_POOL_GET, 0, {});
            call_v(e, G_POOL_RET, pool, {sp, sl + 1, 1});
        }
    }
    pg_str_free(e, NAME);
    e.local_release(mk);
    return out;
}

}  // namespace mr
