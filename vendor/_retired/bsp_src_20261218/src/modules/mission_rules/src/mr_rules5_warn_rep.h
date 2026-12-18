// mr_rules5_warn_rep.h - mission_rules turn 5 part "warn_rep" (fn 101..103). CHUA THU trong game.
// Translated from the capstone listings asm/009781e0_*, 00978a70_*, 00979b50_* (bsp_vanilla.exe == bsp_hybrid.exe).
// Children stay in the exe (e.call, exe order / arguments). NativeString = {len +0, ptr +4}. Reuses hw_append_free /
// hw_append_destroy (mr_rules4_hit.h) and str_free (mr_rules3.h). 4254B0 (printf, body `ret`) is not called.
#pragma once
#include "mr_rules.h"
namespace mr {

// ================================================================== 009781E0 WarningManager_ReportCapturePoint
// ReportCapturePoint(Unit* u, int side, int a3) ret 0Ch. Lock {m+24}; host only ([Game+1FE4] != 0), not muted (+D0),
// local side 0..7, time > 4 (comiss [CE3D34]), 9761D0 IsEntityReportable(u). Builds the message id M ("D1B654" +
// suffixes chosen from u+54 / u+7B0 / a3 / RelativeTo(team, a3) / u+78C / player list / distance to the camera unit
// [E188D8]), then EntityWarning(new 84h, 974150(u, &M)) -> Report 9763E0 if the id is known (96DBB0 on [F8A0C4]),
// else M = "" (41E350 CE3A0C). Prolog 55 8B EC 83 E4 F8 (aligned frame, no effect). Distance test: 427E30 ST0 is
// stored as a qword then compared with u->vt218() ST0 (no x87 arithmetic in the function -> no R template).
// team = [player(local side) + 28h] is passed as ECX of 803510 Party_RelativeTo (fastcall, EDX = a3) and compared
// with u+54 (exe 978648 / 97879F).
template <class E>
void wr_capture_point_9781e0(E& e, u32 m, u32 u, u32 a2, u32 a3) {
    const u32 cs = e.r32(m + 0x24);
    if (cs) {
        call_v(e, e.r32(IAT_ENTER_CS), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    const u32 mk = e.local_mark();
    do {
        u32 g = e.r32(G_GAME);
        if (e.r32(g + 0x1FE4) == 0) break;
        if (e.r8(m + 0xD0) != 0) break;
        const i32 ls0 = (i32)e.r32(g + 0x18EC);
        if (ls0 < 0 || ls0 > 7) break;
        if (!(e.rf(G_TIME) > 4.0f)) break;                                  // comiss [CE3D34] = 4.0f, jbe
        if ((call_i(e, ::game::exe::fn::scene::WarningManager_IsEntityReportable, m, {u}) & 0xFF) == 0) break;              // IsEntityReportable
        g = e.r32(G_GAME);
        const u32 ls = e.r32(g + 0x18EC);
        const u32 team = e.r32(e.r32(g + ls * 4 + 0x18CC) + 0x28);
        const u32 k7b0 = e.r32(u + 0x7B0);
        const u32 u54 = e.r32(u + 0x54);
        const u32 M = e.local(8), T = e.local(8), V = e.local(16);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, M, {::game::exe::var::text::capture_D1B654});                                  // NativeString_Assign
        if (call_i(e, vfn(e, u, 0x5C), u, {0x1C}) & 0xFF) {
            hw_append_free(e, M, T, ::game::exe::var::text::commandbuilding);
            const bool blockB = e.r32(u + 0x54) != 2;
            if ((k7b0 == 2 || a3 == 2) && !blockB) goto known;
            if (!blockB) {   // block A (978347): u+54 == 2, u+7B0 != 2, a3 != 2
                hw_append_destroy(e, M, T, ::game::exe::var::text::neutralize);
                if (call_x(e, ::game::exe::fn::entity::areHostile, team, a3, {}) == 1) {               // Party_RelativeTo (fastcall)
                    const u32 r2 = call_x(e, ::game::exe::fn::entity::areHostile, team, a3, {});
                    hw_append_destroy(e, M, T, e.r32(::game::exe::var::data::data_E0CFE0 + r2 * 4));
                    if (e.r32(u + 0x78C) != 0) {
                        hw_append_destroy(e, M, T, ::game::exe::var::text::base);
                        const u32 p = e.r32(::game::exe::var::playerObject);
                        if (p == 0) goto known;
                        if ((call_i(e, vfn(e, p, 0x5C), p, {6}) & 0xFF) == 0) goto known;
                        const u32 pa = call_i(e, ::game::exe::fn::entity::worldPosition, u, {});           // EntityPose_GetWorldPositionRefreshed
                        const u32 pb = call_i(e, ::game::exe::fn::entity::worldPosition, e.r32(::game::exe::var::playerObject), {});
                        const u32 d = call_i(e, ::game::exe::fn::other::BSP_Vector3f_SubtractTo, pb, {V, pa});      // Vector3f_SubtractTo(out, rhs)
                        const double d2 = call_d(e, ::game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, d, {});        // LengthSquared, FSTP qword
                        const double rg = e.call(vfn(e, u, 0x218), u, nullptr, 0, RET_ST0).st0;
                        if (rg > d2) hw_append_destroy(e, M, T, ::game::exe::var::text::player);   // fcompi: jbe skips (<=, unordered)
                    } else {
                        hw_append_destroy(e, M, T, ::game::exe::var::text::supply);
                    }
                } else {
                    if (call_x(e, ::game::exe::fn::entity::areHostile, team, a3, {}) != 0) goto known;
                    const u32 r4 = call_x(e, ::game::exe::fn::entity::areHostile, team, a3, {});
                    hw_append_destroy(e, M, T, e.r32(::game::exe::var::data::data_E0CFE0 + r4 * 4));
                    if (e.r32(u + 0x78C) == 0) goto known;
                    hw_append_destroy(e, M, T, ::game::exe::var::text::base);
                    const u32 gg = e.r32(G_GAME);
                    u32 n = e.r32(e.r32(gg + 0x19CC) + 0x16C);
                    u32 cnt = 0;
                    for (; n; n = e.r32(n + 4))
                        if (e.r32(e.r32(n + 8) + 0x180) == ls) ++cnt;
                    if (cnt == 1 && a2 == ls) {
                        hw_append_destroy(e, M, T, ::game::exe::var::text::oneleft);
                    } else if (cnt == 0 && a2 == ls) {
                        hw_append_destroy(e, M, T, ::game::exe::var::text::last);
                    } else if (a2 == e.r32(gg + 0x18EC)) {
                        hw_append_destroy(e, M, T, ::game::exe::var::text::player);
                    }
                }
                goto known;
            }
            // block B (9785DF)
            hw_append_destroy(e, M, T, ::game::exe::var::text::cap);
            if (k7b0 == 2) {
                hw_append_destroy(e, M, T, ::game::exe::var::text::neut);
            } else {
                if (a3 != 2) goto known;
                hw_append_destroy(e, M, T, ::game::exe::var::text::nmy);
            }
            if (u54 == team) {
                hw_append_destroy(e, M, T, ::game::exe::var::text::own_D08E60);
                if (e.r32(u + 0x78C) != 0) {
                    hw_append_destroy(e, M, T, ::game::exe::var::text::base);
                    if (e.r32(u + 0x180) != e.r32(e.r32(G_GAME) + 0x18EC)) goto known;
                    hw_append_destroy(e, M, T, ::game::exe::var::text::player);
                } else {
                    hw_append_destroy(e, M, T, ::game::exe::var::text::supply);
                }
            } else {
                hw_append_destroy(e, M, T, ::game::exe::var::text::nmy);
                hw_append_destroy(e, M, T, e.r32(u + 0x78C) != 0 ? ::game::exe::var::text::base : ::game::exe::var::text::supply);
            }
        }
    known:
        if (call_i(e, ::game::exe::fn::other::BSP_WarningManager_IsMessageIdKnown, e.r32(G_WARNMGR), {M}) & 0xFF) {          // IsMessageIdKnown
            const u32 o = call_i(e, G_NEW, 0, {0x84});
            const u32 w = o ? call_i(e, ::game::exe::fn::other::BSP_EntityWarning_ConstructWithId, o, {u, M}) : 0u;          // EntityWarning_ConstructWithId
            call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});                                     // Report
        } else {
            call_v(e, G_STR_ASSIGN_C, M, {::game::exe::var::strings::empty});                        // M = ""
        }
        str_free(e, M);
    } while (false);
    e.local_release(mk);
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        call_v(e, e.r32(IAT_LEAVE_CS), 0, {cs});
    }
}

// ================================================================== 00978A70 WarningManager_ReportCommandBuilding
// ReportCommandBuilding(obj, unused) ret 8. S = "D1B65C" (Resize(13h, 1) + memcpy len+1); kind = obj+18:
// 2 -> "D1B3F8", 0 -> "D1B3E0" (append written inline: Resize(old + n, 1) + memcpy, then T to the pool),
// 1 -> "D1B3CC" (425E10 Append, T to the pool). MessageWarning(new 6Ch, 975AC0(&S)) -> Report 9763E0; S to the pool.
template <class E>
void wr_command_building_978a70(E& e, u32 m, u32 obj) {
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), T = e.local(8);
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, G_STR_RESIZE, S, {0x13, 1});
    u32 slen = e.r32(S), sptr = e.r32(S + 4);
    if (sptr) call_v(e, G_MEMCPY, 0, {sptr, ::game::exe::var::text::hitweareunderattack, slen + 1});
    const u32 kind = e.r32(obj + 0x18);
    if (kind == 2 || kind == 0) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, T, {kind == 2 ? ::game::exe::var::text::navalsupply : ::game::exe::var::text::commandbuildingplayer});
        const u32 tlen = e.r32(T), tptr = e.r32(T + 4);
        if (tlen) {
            call_v(e, G_STR_RESIZE, S, {tlen + slen, 1});
            sptr = e.r32(S + 4);
            call_v(e, G_MEMCPY, 0, {sptr + slen, tptr, tlen});
            slen = e.r32(S);
        }
        if (tptr) {
            const u32 pool = call_i(e, G_POOL_GET, 0, {});
            call_v(e, G_POOL_RET, pool, {tptr, tlen + 1, 1});
        }
    } else if (kind == 1) {
        hw_append_free(e, S, T, ::game::exe::var::text::commandbuildinglast);
        slen = e.r32(S);
        sptr = e.r32(S + 4);
    }
    const u32 o = call_i(e, G_NEW, 0, {0x6C});
    const u32 w = o ? call_i(e, ::game::exe::fn::mission::makeTextWarning, o, {S}) : 0u;                      // MessageWarning_ConstructWithId
    call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});                                             // Report
    if (sptr) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {sptr, slen + 1, 1});
    }
    e.local_release(mk);
}

// ================================================================== 00979B50 WarningMessageTable_PickVariant
// PickVariant(const vector<NativeString>* v) ret 4 -> eax = &v[k]. One element -> it. Else pass 1 finds the least
// used count (map this+144, case-insensitive; find = 4BF370 lower_bound + _stricmp inline, operator[] 5070C0) and the
// latest time among the ties (float map this+150, 444BE0); BD2FC0(ecx = 1) % (ties - (ties > 1 && min > 0)) picks
// the r-th tie whose time <= latest in pass 2. Chosen: count += 1, time = now (movss copy). Checked-iterator traps
// kept where data can fire them (index >= size, chosen = -1 -> exe goes on with v[-1]); the two that test a pointer
// known to be the map (non-null, same container) are dropped. Times are only FLD/FSTP-copied and compared (fcompi,
// exact) -> no R template. Empty vector: exe divides by 0 (same in the port).
template <class E>
u32 wr_map_find_count(E& e, u32 mp, u32 key) {   // map<NativeString, int>::find -> count or 0 (exe inline)
    const u32 h0 = e.r32(mp + 4);
    const u32 nd = call_i(e, ::game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, mp, {key});                         // lower_bound
    u32 it = nd;
    if (nd == e.r32(mp + 4)) {
        it = e.r32(mp + 4);
    } else {
        i32 c;
        if (e.r32(key) == 0) c = e.r32(nd + 0xC) ? -1 : 0;
        else if (e.r32(nd + 0xC) == 0) c = 0;
        else c = (i32)call_i(e, ::game::exe::fn::other::stricmp, 0, {e.r32(key + 4), e.r32(nd + 0x10)});   // _stricmp (cdecl)
        if (c < 0) it = e.r32(mp + 4);
    }
    if (it == h0) return 0;
    return e.r32(call_i(e, ::game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, mp, {key}));                          // operator[]
}
template <class E>
inline void wr_check_index(E& e, u32 v, u32 i) {
    const u32 b = e.r32(v + 4);
    if (b == 0 || !(i < (u32)((i32)(e.r32(v + 8) - b) >> 3))) invalid_param(e);
}
template <class E>
u32 wr_pick_variant_979b50(E& e, u32 t, u32 v) {
    u32 sel;
    {
        const u32 b = e.r32(v + 4);
        if (b != 0 && ((i32)(e.r32(v + 8) - b) >> 3) == 1) {
            sel = e.r32(v + 4);
            goto done;
        }
    }
    {
        i32 minc = 0x7FFFFFFF;
        u32 ties = 0;
        u32 best = 0xD01502F9u;                                              // [CE4ADC] = -1e10f
        u32 n = call_i(e, ::game::exe::fn::other::BSP_NativeStringVector_Size, v, {});                                   // NativeStringVector_Size
        if (n) {
            for (u32 i = 0;;) {
                wr_check_index(e, v, i);
                const u32 key = e.r32(v + 4) + i * 8;
                const i32 c = (i32)wr_map_find_count(e, t + 0x144, key);
                if (c < minc) {
                    minc = c;
                    ties = 1;
                    if (c > 0) best = e.r32(call_i(e, ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, t + 0x150, {key}));   // movss copy
                } else if (c == minc) {
                    ++ties;
                    if (c > 0) {
                        const u32 tb = fcopy(e.r32(call_i(e, ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, t + 0x150, {key})));   // fld / fstp
                        if (fbits(tb) > fbits(best)) best = tb;
                    }
                }
                ++i;
                n = call_i(e, ::game::exe::fn::other::BSP_NativeStringVector_Size, v, {});
                if (!(i < n)) break;
            }
        }
        u32 chosen = 0xFFFFFFFFu;
        const u32 dv = ((i32)ties > 1 && minc > 0) ? ties - 1 : ties;
        u32 r = call_i(e, ::game::exe::fn::random::bits, 1, {}) % dv;                            // RandomThreads_NextU32, div
        n = call_i(e, ::game::exe::fn::other::BSP_NativeStringVector_Size, v, {});
        if (n) {
            for (u32 i = 0;;) {
                wr_check_index(e, v, i);
                const u32 key = e.r32(v + 4) + i * 8;
                const i32 c = (i32)wr_map_find_count(e, t + 0x144, key);
                if (c == minc) {
                    bool take = ties == 1 || c == 0;
                    if (!take) {
                        const float tv = e.rf(call_i(e, ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, t + 0x150, {key}));
                        take = fbits(best) >= tv;                            // jb skips (<, unordered)
                    }
                    if (take) {
                        if ((i32)r <= 0) { chosen = i; break; }
                        r -= 1;
                    }
                }
                ++i;
                n = call_i(e, ::game::exe::fn::other::BSP_NativeStringVector_Size, v, {});
                if (!(i < n)) break;
            }
        }
        {
            const u32 b = e.r32(v + 4);
            if (b == 0 || !(chosen < (u32)((i32)(e.r32(v + 8) - b) >> 3))) invalid_param(e);
        }
        sel = e.r32(v + 4) + chosen * 8;
    }
done:
    {
        const u32 pc = call_i(e, ::game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, t + 0x144, {sel});
        e.w32(pc, e.r32(pc) + 1);
        const u32 now = e.r32(G_TIME);
        const u32 pt = call_i(e, ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, t + 0x150, {sel});
        e.w32(pt, now);
    }
    return sel;
}

}  // namespace mr
