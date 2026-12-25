// mr_rules3.h - mission_rules port, turn 3 (port_mission_rules_1211 luot 3, claude3 11/12/2026). CHUA THU trong game.
// Same rules as mr_rules.h / mr_rules2.h: translated instruction by instruction from the capstone listings in ../asm
// (bsp_vanilla.exe == bsp_hybrid.exe bytes); children stay in the exe (e.call in exe order with exe arguments);
// checked-iterator traps that compare a value with one it is already known to equal / differ from are dropped.
#pragma once

namespace mr {

// ================================================================== channel dispatch, more shared steps
// vector<Condition*>::push_back written inline by the compiler (Chat 985F30): room -> store + last += 4, else
// vector::insert(out, {cont, where = last}, &val) at 9736E0 (ret 10h). The first > last trap is dropped.
template <class E>
void wm_cond_push_ins(E& e, const WmDisp& d, u32 obj, u32 outit) {
    e.w32(d.tmp, obj);
    const u32 f = e.r32(d.V + 4), l = e.r32(d.V + 8);
    if (f && (u32)((i32)(l - f) >> 2) < (u32)((i32)(e.r32(d.V + 12) - f) >> 2)) {
        e.w32(l, obj);
        e.w32(d.V + 8, l + 4);
        return;
    }
    call_v(e, 0x9736E0, d.V, {outit, d.V, l, d.tmp});
}
// WarningEventRecord (new 0Ch) from a NativeString copied inline into the by-value argument (Resize + memcpy of len)
template <class E>
u32 wm_event_record_inline(E& e, u32 src) {
    const u32 o = call_i(e, G_NEW, 0, {0xC});
    if (!o) return 0;
    const u32 sv = e.local(8);
    e.w32(sv, 0);
    e.w32(sv + 4, 0);
    if (sv != src) {
        call_v(e, G_STR_RESIZE, sv, {e.r32(src), 1});
        if (e.r32(src)) call_v(e, G_MEMCPY, 0, {e.r32(sv + 4), e.r32(src + 4), e.r32(sv)});
    }
    return call_i(e, ::game::exe::fn::other::BSP_WarningEventRecord_Construct, o, {e.r32(sv), e.r32(sv + 4)});
}
// same with NativeString_CopyConstruct 426060 into the argument slots (HpEvent / FireFailure / Zone)
template <class E>
u32 wm_event_record_copy(E& e, u32 src) {
    const u32 o = call_i(e, G_NEW, 0, {0xC});
    if (!o) return 0;
    const u32 sv = e.local(8);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_CopyConstruct, sv, {src});
    return call_i(e, ::game::exe::fn::other::BSP_WarningEventRecord_Construct, o, {e.r32(sv), e.r32(sv + 4)});
}
// channel by name assigned from a C string (41E870) instead of Resize+memcpy (Recon 980E50, HpEvent 986B00)
template <class E>
u32 wm_channel_assign(E& e, u32 m, const WmDisp& d, u32 name) {
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, d.S, {name});
    const u32 ch = call_i(e, ::game::exe::fn::mission::listenersOf, m + 0xF8, {d.S});
    const u32 p = e.r32(d.S + 4);
    if (p) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {p, e.r32(d.S) + 1, 1});
    }
    return ch;
}
// delete the condition objects of V (vt0(1)) and null their slots, without WarningChannel_Evaluate (HpEvent)
template <class E>
void wm_eval_free_only(E& e, const WmDisp& d) {
    for (u32 i = 0;; ++i) {
        const u32 f = e.r32(d.V + 4);
        if (!f || i >= (u32)((i32)(e.r32(d.V + 8) - f) >> 2)) break;
        const u32 slot = f + 4 * i;
        const u32 c = e.r32(slot);
        if (c) {
            call_v(e, vfn(e, c, 0), c, {1});
            e.w32(slot, 0);
        }
    }
}
// Lua part of a dispatch without the +105 flag (HpEvent)
template <class E>
void wm_call_lua_noflag(E& e, const WmDisp& d, u32 av) {
    for (u32 i = 0;; ++i) {
        const u32 f = e.r32(d.R + 4);
        if (!f || i >= (u32)((i32)(e.r32(d.R + 8) - f) >> 3)) break;
        call_v(e, ::game::exe::fn::menu::callLua, e.r32(e.r32(G_GAME) + 0x1A08), {0, f + 8 * i, av, 0, 0xFFFFFFFFu});
    }
    if (av) {
        call_v(e, ::game::exe::fn::script::BSP_LuaVariantVector_Resize, av, {0});
        call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(av)});
        call_v(e, G_FREE, 0, {av});
    }
}

// 00985F30 WarningManager_DispatchChatChannel(const NativeString* player, int a2, const NativeString* text) ret 0Ch
// ("chat" D1B860, len 4). idx = first active non-pending participant whose name (+58) equals player (stricmp; empty
// name matches an empty / null player), else -1. Conditions {D1AF2C idx}, WarningEventRecord(text), {D1AF2C a2}
// pushed inline; Lua args (int idx, string text, int a2).
template <class E>
void wm_disp_chat_985f30(E& e, u32 m, u32 a1, u32 a2, u32 a3) {
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    const u32 outit = e.local(8);
    u32 idx = 0xFFFFFFFFu;
    for (u32 i = 0; i < 8; ++i) {
        const u32 p = e.r32(e.r32(G_GAME) + 0x18CC + 4 * i);
        if (e.r8(p + 8) == 0 || e.r8(p + 9) != 0) continue;
        const u32 s = e.r32(a1 + 4);
        const u32 nm = p + 0x58;
        bool match;
        if (s == 0) match = nm == 0 || e.r8(nm) == 0;
        else if (nm == 0) match = e.r32(a1) == 0;
        else match = call_i(e, ::game::exe::fn::other::stricmp, 0, {s, nm}) == 0;   // __stricmp (cdecl)
        if (match) {
            idx = i;
            break;
        }
    }
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel(e, m, d, ::game::exe::var::text::chat, 4);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        u32 o = call_i(e, G_NEW, 0, {8});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_D1AF2C);
            e.w32(o + 4, idx);
        }
        wm_cond_push_ins(e, d, o, outit);
        wm_cond_push_ins(e, d, wm_event_record_inline(e, a3), outit);
        o = call_i(e, G_NEW, 0, {8});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_D1AF2C);
            e.w32(o + 4, a2);
        }
        wm_cond_push_ins(e, d, o, outit);
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, idx);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_string_00884fc0, a3);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, a2);
            wm_call_lua(e, m, d, av);
        }
        wm_disp_cleanup(e, d);
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// 00980E50 WarningManager_DispatchReconChannel(int side, Unit* unit, int a3, int a4) ret 10h ("recon" CE74A0).
// Only for a live / eligible unit (+5C set, +5D/+60/+5E clear; else return before locking). Result strings freed
// by 432050 (ecx = first, edx = last, 2 dead stack args, ret 8). Tail: ReconWarning (9741E0) reported for the local
// side when not yet warned (map +D4), a3 < 2 <= a4, t >= 4.5 (NaN passes), unit vt5C(5), relation 1/3, not vt5C(19h);
// that path releases the lock through the guard object (411EE0 on {CE37FC, cs}).
template <class E>
void wm_disp_recon_980e50(E& e, u32 m, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 u = a2;
    if (e.r8(u + 0x5C) == 0 || e.r8(u + 0x5D) != 0 || e.r8(u + 0x60) != 0 || e.r8(u + 0x5E) != 0) return;
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    const u32 guard = e.local(8);
    e.w32(guard, ::game::exe::var::rdata::rdata_CE37FC);
    e.w32(guard + 4, cs);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel_assign(e, m, d, ::game::exe::var::text::recon);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        wm_cond_unit(e, d, u);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, a3);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, a4);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, a1);
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, u);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, a3);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, a4);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, a1);
            wm_call_lua(e, m, d, av);
        }
        const u32 f = e.r32(d.R + 4);
        if (f) {
            call_x(e, ::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, f, e.r32(d.R + 8), {d.R, u}, RET_VOID);   // NativeStringRange_Destroy
            call_v(e, G_FREE, 0, {e.r32(d.R + 4)});
        }
        wm_vec_zero(e, d.R);
        const u32 v = e.r32(d.V + 4);
        if (v) call_v(e, G_FREE, 0, {v});
    }
    if (e.r8(m + 0x104) == 0 && e.r8(m + 0xD0) == 0) {
        const i32 ls = (i32)e.r32(e.r32(G_GAME) + 0x18EC);
        const float t = e.rf(G_TIME);
        if (ls >= 0 && ls <= 7 && t > 4.0f && e.r8(u + 0x5C) != 0 && e.r8(u + 0x5D) == 0 && e.r8(u + 0x60) == 0 &&
            e.r8(u + 0x5E) == 0) {
            const u32 slot = e.local(4);
            e.w32(slot, u);
            const u32 p = call_i(e, ::game::exe::fn::role::toBeShown, m + 0xD4, {slot});
            if (e.r8(p) == 0) {
                const u32 g = e.r32(G_GAME);
                const u32 pl = e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC));
                if (e.r32(pl + 0x28) == a1 && (i32)a3 < 2 && (i32)a4 >= 2 && !(4.5f > e.rf(G_TIME)) &&
                    (call_i(e, vfn(e, u, 0x5C), u, {5}) & 0xFF) && call_i(e, ::game::exe::fn::scene::Entity_LocalRelation, u, {}) != 0 &&
                    call_i(e, ::game::exe::fn::scene::Entity_LocalRelation, u, {}) != 2 && (call_i(e, vfn(e, u, 0x5C), u, {0x19}) & 0xFF) == 0) {
                    const u32 o = call_i(e, G_NEW, 0, {0x9C});
                    const u32 w = o ? call_i(e, ::game::exe::fn::ships::ReconWarning_Construct, o, {u, a3, a4}) : 0u;   // ReconWarning_Construct
                    call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});
                    call_v(e, ::game::exe::fn::app::BSP_SystemSingletonGuard_Destroy, guard, {});                              // guard dtor = unlock
                    e.local_release(mk);
                    return;
                }
            }
        }
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// 00986B00 WarningManager_DispatchHpEventChannel(Unit* unit, const NativeString* kind, float before, float after)
// ret 10h ("hpevent" D1B83C). No +104/+105 flags. A unit with an ancestor (923810(1)) passes only if the ancestor is
// kind 44h. Listeners of the channel (map list [ch+4], node +14 = listener) are walked here: vtC(&V) accepts, then
// kind CFD7C8: before > thr > after, kind CFD994: before < thr < after (thr = listener +2C) -> append the listener's
// handler name (+4) to R (450540). Iterator ++ = 966960 on {cont, node}.
template <class E>
void wm_disp_hp_event_986b00(E& e, u32 m, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    const u32 it = e.local(8);
    bool go = true;
    if (call_i(e, ::game::exe::fn::entity::ancestor, a1, {1}) != 0) {
        const u32 an = call_i(e, ::game::exe::fn::entity::ancestor, a1, {1});
        if ((call_i(e, vfn(e, an, 0x5C), an, {0x44}) & 0xFF) == 0) go = false;
    }
    if (go) {
        const u32 ch = wm_channel_assign(e, m, d, ::game::exe::var::text::hpEvent);
        if (e.r32(ch + 8)) {
            wm_vec_zero(e, d.V);
            wm_cond_unit(e, d, a1);
            wm_cond_push(e, d, wm_event_record_copy(e, a2));
            wm_vec_zero(e, d.R);
            e.w32(it, ch);
            e.w32(it + 4, e.r32(e.r32(ch + 4)));
            const float b = fbits(a3), af = fbits(a4);
            for (;;) {
                const u32 n = e.r32(it + 4);
                if (n == e.r32(ch + 4)) break;
                const u32 ls = e.r32(n + 0x14);
                if (call_i(e, vfn(e, ls, 0xC), ls, {d.V}) & 0xFF) {
                    const u32 l2 = e.r32(n + 0x14);
                    bool add = false;
                    if (e.r32(a2 + 4) && call_i(e, ::game::exe::fn::other::stricmp, 0, {e.r32(a2 + 4), ::game::exe::var::text::damage}) == 0) {
                        const float v = e.rf(l2 + 0x2C);
                        if (b > v && v > af) add = true;
                    }
                    if (e.r32(a2 + 4) && call_i(e, ::game::exe::fn::other::stricmp, 0, {e.r32(a2 + 4), ::game::exe::var::text::repair}) == 0) {
                        const float v = e.rf(l2 + 0x2C);
                        if (v > b && af > v) add = true;
                    }
                    if (add) call_v(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, d.R, {e.r32(n + 0x14) + 4});   // vector<NativeString>::push_back
                }
                call_v(e, ::game::exe::fn::other::fn_966960, it, {});   // ++it
            }
            wm_eval_free_only(e, d);
            if (wm_results(e, d)) {
                const u32 av = wm_args_new(e);
                wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, a1);
                wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_string_00884fc0, a2);
                wm_call_lua_noflag(e, d, av);
            }
            wm_disp_cleanup(e, d);
        }
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// 00982C50 WarningManager_FireFailure(Unit* unit, const NativeString* system, float amount) ret 0Ch ("failure"
// D1B88C, len 7). Channel part = Zone/Fire pattern (unit, event record, {D1AF3C amount}). Tail: for the local
// player's unit (or vt5C(45h) / vt5C(46h)) the id "failure"+system, replaced by D1B8DC (45h) / D1B8CC (46h) when the
// unit is on the local side, is looked up in the warning table (8E65E0 on [F8A0C4]+108); found -> EntityWarning.
template <class E>
void wm_fire_failure_982c50(E& e, u32 m, u32 a1, u32 a2, u32 a3) {
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel(e, m, d, ::game::exe::var::text::failure, 7);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        wm_cond_unit(e, d, a1);
        wm_cond_push(e, d, wm_event_record_copy(e, a2));
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF3C, a3);
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, a1);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_string_00884fc0, a2);
            wm_arg(e, d, av, ::game::exe::fn::mixed::variant_construct_number, fcopy(a3));
            wm_call_lua(e, m, d, av);
        }
        wm_disp_cleanup(e, d);
    }
    if (e.r8(m + 0x104) == 0 && e.r8(m + 0xD0) == 0) {
        const i32 ls = (i32)e.r32(e.r32(G_GAME) + 0x18EC);
        const u32 u = a1;
        if (ls >= 0 && ls <= 7 && e.rf(G_TIME) > 4.0f && e.r8(u + 0x5C) != 0 && e.r8(u + 0x5D) == 0 &&
            e.r8(u + 0x60) == 0 && e.r8(u + 0x5E) == 0) {
            const u32 slot = e.local(4);
            e.w32(slot, u);
            const u32 p = call_i(e, ::game::exe::fn::role::toBeShown, m + 0xD4, {slot});
            if (e.r8(p) == 0) {
                const u32 k45 = call_i(e, vfn(e, u, 0x5C), u, {0x45}) & 0xFF;
                const u32 k46 = call_i(e, vfn(e, u, 0x5C), u, {0x46}) & 0xFF;
                bool mine;
                if (call_i(e, vfn(e, u, 0x5C), u, {0xF}) & 0xFF) mine = e.r32(u + 0x9D4) == e.r32(::game::exe::var::playerObject);
                else mine = u == e.r32(::game::exe::var::playerObject);
                if (mine || k45 || k46) {
                    const u32 T = e.local(8), U = e.local(8), tmp = e.local(8);
                    e.w32(T, 0);
                    e.w32(T + 4, 0);
                    call_v(e, G_STR_RESIZE, T, {7, 1});
                    const u32 tp = e.r32(T + 4), tn = e.r32(T);
                    if (tp) call_v(e, G_MEMCPY, 0, {tp, ::game::exe::var::text::failure, tn + 1});
                    call_v(e, ::game::exe::fn::other::BSP_NativeString_Concat, T, {U, a2});   // U = T + *system
                    if (tp) {
                        const u32 pool = call_i(e, G_POOL_GET, 0, {});
                        call_v(e, G_POOL_RET, pool, {tp, tn + 1, 1});
                    }
                    if (e.r32(u + 0x180) == e.r32(e.r32(G_GAME) + 0x18EC)) {
                        if (k45) {
                            const u32 src = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, T, {::game::exe::var::text::failureairfield});
                            if (U != src) {
                                call_v(e, G_STR_RESIZE, U, {e.r32(src), 1});
                                if (e.r32(src)) call_v(e, G_MEMCPY, 0, {e.r32(U + 4), e.r32(src + 4), e.r32(U)});
                            }
                            const u32 q = e.r32(T + 4);
                            if (q) {
                                const u32 pool = call_i(e, G_POOL_GET, 0, {});
                                call_v(e, G_POOL_RET, pool, {q, e.r32(T) + 1, 1});
                            }
                        } else if (k46) {
                            const u32 src = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, T, {::game::exe::var::text::failureshipyard});
                            call_v(e, ::game::exe::fn::other::BSP_NativeString_AssignHeader, U, {src});   // NativeString operator=
                            const u32 q = e.r32(T + 4);
                            if (q) {
                                const u32 pool = call_i(e, G_POOL_GET, 0, {});
                                call_v(e, G_POOL_RET, pool, {q, e.r32(T) + 1, 1});
                            }
                        }
                        const u32 wm = e.r32(G_WARNMGR);
                        const u32 endn = e.r32(wm + 0x10C);
                        const u32 r = call_i(e, ::game::exe::fn::scene::function_8E65E0, wm + 0x108, {tmp, U});   // map find -> iterator*
                        if (e.r32(r + 4) != endn) {
                            const u32 o = call_i(e, G_NEW, 0, {0x84});
                            const u32 w = o ? call_i(e, ::game::exe::fn::other::BSP_EntityWarning_ConstructWithId, o, {u, U}) : 0u;
                            call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});
                        }
                    }
                    const u32 q = e.r32(U + 4);
                    if (q) {
                        const u32 pool = call_i(e, G_POOL_GET, 0, {});
                        call_v(e, G_POOL_RET, pool, {q, e.r32(U) + 1, 1});
                    }
                }
            }
        }
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// ================================================================== ReportLoss
template <class E>
void str_free(E& e, u32 s) {   // NativeString dtor: storage back to the pool
    const u32 p = e.r32(s + 4);
    if (p) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {p, e.r32(s) + 1, 1});
    }
}
// ObserverMember9348 local O (exe esp+74h, 1Ah bytes): vt +0, target +14h, word id +18h
template <class E>
void loss_observer_release(E& e, u32 O) {   // vt CF9348 + Observer_UnregisterPair + CallbackOwner_Destroy
    e.w32(O, ::game::exe::vtable::OwnerWatcher);
    const u32 t = e.r32(O + 0x14);
    if (t) call_x(e, ::game::exe::fn::entity::watchEnds, t, O, {}, RET_VOID);
    call_v(e, ::game::exe::fn::observer::end, O, {});
}
// conditions + Lua of the "loss" channel (twice in 9813A0: unit, then the attacker repointed into O)
template <class E>
void loss_channel_body(E& e, u32 m, u32 ch, const WmDisp& d, u32 u, u32 O, bool range_destroy) {
    wm_vec_zero(e, d.V);
    wm_cond_unit(e, d, u);
    {
        const u32 o = call_i(e, G_NEW, 0, {8});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_D1AF24);
            e.w16(o + 4, e.r16(O + 0x18));
        }
        wm_cond_push(e, d, o);
    }
    wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, e.r32(u + 0x2D8));
    wm_eval_and_free_conds(e, m, ch, d);
    if (wm_results(e, d)) {
        const u32 av = wm_args_new(e);
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, u);
        wm_arg(e, d, av, ::game::exe::fn::mission::variant_construct_entity_record, O);   // variant_construct_entity_record
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, e.r32(u + 0x2D8));
        wm_call_lua(e, m, d, av);
    }
    if (!range_destroy) {
        wm_disp_cleanup(e, d);
        return;
    }
    const u32 f = e.r32(d.R + 4);
    if (f) {
        call_x(e, ::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, f, e.r32(d.R + 8), {d.R, e.r32(d.tmp)}, RET_VOID);
        call_v(e, G_FREE, 0, {e.r32(d.R + 4)});
    }
    wm_vec_zero(e, d.R);
    const u32 v = e.r32(d.V + 4);
    if (v) call_v(e, G_FREE, 0, {v});
}

// 009813A0 WarningManager_ReportLoss(Unit* unit) ret 4.
// 1) units of sides 0/1 that are vt5C(18h) or vt5C(6): chat line "<player> lost <class>" (5CF3D0, ecx = side, edx = 5)
//    with the player name of the loss-counting slot (9FFD20), D1B8B8 / D1B8A0 when empty, prefixed by the clan tag
//    (+78, CF5980 .. CF5984) when present, class name = E0B630[unit+170 vt0()].
// 2) locked: CancelByTarget, air-raid stop for vt5C(6), "loss" channel (D18A84) for the unit and, unless the first
//    dispatch set +105, for its last attacker (O = ObserverMember9348 copy of unit+2B0, repointed to target vt140()).
// 3) tail (local player, t > 4, not yet warned, detection level >= 2): own-unit losses throttled to one per 8 s
//    ([F8A0CC], x87 x - 8.0 at the caller precision), KillWarning (9744C0) by relation / attacker / unit kind.
template <class R, class E>
void wm_report_loss_9813a0_t(E& e, u32 m, u32 u) {
    const u32 mk = e.local_mark();
    if ((i32)e.r32(u + 0x54) < 2 &&
        ((call_i(e, vfn(e, u, 0x5C), u, {0x18}) & 0xFF) || (call_i(e, vfn(e, u, 0x5C), u, {6}) & 0xFF))) {
        const u32 side = e.r32(u + 0x54);
        const u32 A = e.local(8), B = e.local(8), C = e.local(8), D = e.local(8), Ee = e.local(8), F = e.local(8),
                  H = e.local(8);
        const i32 slot = (i32)call_i(e, ::game::exe::fn::mission::lossSlot, u, {});   // Unit_LossCountingSlot
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, A, {::game::exe::var::strings::empty});
        if (slot != -1)
            call_v(e, G_STR_ASSIGN_C, A, {e.r32(e.r32(G_GAME) + 0x18CC + 4 * (u32)slot) + 0x58});
        e.w32(B, 0);
        e.w32(B + 4, 0);
        if (e.r32(A) == 0) {
            call_v(e, G_STR_ASSIGN_C, A, {side == 0 ? ::game::exe::var::text::globals_warn_uslost : ::game::exe::var::text::globals_warn_japanlost});
        } else {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, D, {e.r32(e.r32(G_GAME) + 0x18CC + 4 * (u32)slot) + 0x78});
            const u32 dlen = e.r32(D);
            if (dlen) {
                call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, C, {::game::exe::var::rdata::rdata_CF5984});
                const u32 h = call_x(e, ::game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, H, ::game::exe::var::rdata::rdata_CF5980, {D});          // H = CF5980 + D
                const u32 f = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, h, {F, C});                 // F = H + C
                const u32 x = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, f, {Ee, A});                // E = F + A
                call_v(e, ::game::exe::fn::other::BSP_NativeString_AssignHeader, A, {x});                                  // A = E
                str_free(e, Ee);
                str_free(e, F);
                str_free(e, H);
                str_free(e, C);
            }
            const u32 dp = e.r32(D + 4);
            if (dp) {
                const u32 pool = call_i(e, G_POOL_GET, 0, {});
                call_v(e, G_POOL_RET, pool, {dp, dlen + 1, 1});
            }
        }
        const u32 sub = u + 0x170;
        const u32 ci = call_i(e, e.r32(e.r32(sub)), sub, {});
        call_v(e, G_STR_ASSIGN_C, B, {e.r32(::game::exe::var::data::data_E0B630 + 4 * ci)});
        call_x(e, ::game::exe::fn::other::BSP_WarningManager_PostLossChatLine, side, 5, {B, A}, RET_VOID);   // PostLossChatLine
        str_free(e, B);
        str_free(e, A);
        e.local_release(mk);
    }
    const u32 cs = wm_lock(e, m);
    const WmDisp d = wm_disp_locals(e);
    const u32 guard = e.local(8), O = e.local(0x20), slot = e.local(4);
    e.w32(guard, ::game::exe::var::rdata::rdata_CE37FC);
    e.w32(guard + 4, cs);
    call_v(e, ::game::exe::fn::ai::BSP_WarningManager_CancelByTarget, m, {u});   // CancelByTarget
    if (call_i(e, vfn(e, u, 0x5C), u, {6}) & 0xFF) {
        e.w32(slot, u);
        const u32 r = call_i(e, ::game::exe::fn::mission::raidSoundOf, m + 0x184, {slot});
        call_v(e, ::game::exe::fn::effects::ShipNoiseInfo_StopAirRaidEffect, m, {r});   // StopAirRaidEffect
        e.w32(slot, u);
        call_v(e, ::game::exe::fn::mission::function_975E30, m + 0x184, {slot});
    }
    call_v(e, ::game::exe::fn::other::BSP_ObserverMember9348_CopyConstruct, O, {u + 0x2B0});   // ObserverMember9348_CopyConstruct
    const u16 oid = e.r16(u + 0x2B0 + 0x18);
    e.w32(O, ::game::exe::vtable::TargetWatcher);
    e.w16(O + 0x18, oid);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    {
        const u32 ch = wm_channel(e, m, d, ::game::exe::var::text::kill, 4);
        if (e.r32(ch + 8)) loss_channel_body(e, m, ch, d, u, O, false);
    }
    if (e.r8(m + 0x104) != 0) {
        loss_observer_release(e, O);
        e.local_release(mk);
        wm_unlock(e, cs);
        return;
    }
    if (e.r8(m + 0x105) == 0 && e.r32(O + 0x14) != 0) {
        const u32 t = e.r32(O + 0x14);
        if (call_i(e, vfn(e, t, 0x5C), t, {0xF}) & 0xFF) {
            const u32 t2 = e.r32(O + 0x14);
            const u32 att = call_i(e, vfn(e, t2, 0x140), t2, {});
            call_v(e, ::game::exe::fn::mission::AttackerHandle_Repoint, O, {att});   // AttackerHandle_Repoint
            e.w8(m + 0x104, 0);
            e.w8(m + 0x105, 0);
            const u32 ch2 = wm_channel_assign(e, m, d, ::game::exe::var::text::kill);
            if (e.r32(ch2 + 8)) loss_channel_body(e, m, ch2, d, u, O, true);
            if (e.r8(m + 0x104) != 0) {
                loss_observer_release(e, O);
                e.local_release(mk);
                wm_unlock(e, cs);
                return;
            }
        }
    }
    // tail
    bool release = true;   // 9820B5 path: observer release + unlock
    if (e.r8(m + 0xD0) == 0) {
        const i32 ls = (i32)e.r32(e.r32(G_GAME) + 0x18EC);
        if (ls >= 0 && ls <= 7 && e.rf(G_TIME) > 4.0f) {
            e.w32(slot, u);
            const u32 p = call_i(e, ::game::exe::fn::role::toBeShown, m + 0xD4, {slot});
            if (e.r8(p) == 0) {
                release = false;
                const u32 g = e.r32(G_GAME);
                const u32 rs = e.r32(e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC)) + 0x28);
                const u32 sl = rs * 0x34 + u + 0x1E8;
                const i32 lvl = (i32)(e.r8(sl + 0x10) ? e.r32(sl + 8) : e.r32(sl + 4));
                bool go = lvl >= 2;
                if (go && (call_i(e, vfn(e, u, 0x5C), u, {0xF}) & 0xFF)) {
                    const u32 g2 = e.r32(G_GAME);
                    if ((e.r32(::game::exe::var::data::data_F8A0D0) & 1) == 0) {
                        e.w32(::game::exe::var::data::data_F8A0D0, e.r32(::game::exe::var::data::data_F8A0D0) | 1);
                        e.w32(::game::exe::var::data::data_F8A0CC, 0xD01502F9);   // -1e10f
                    }
                    const u32 xb = fcopy(e.r32(g2 + 0x64C));
                    const float x = fbits(xb);
                    if (e.rf(::game::exe::var::data::data_F8A0CC) > x) e.w32(::game::exe::var::data::data_F8A0CC, 0xD01502F9);
                    const double xm8 = xadd<R>((double)x, -8.0);
                    if ((double)e.rf(::game::exe::var::data::data_F8A0CC) > xm8) go = false;
                    else e.w32(::game::exe::var::data::data_F8A0CC, xb);
                }
                if (!go) {
                    call_v(e, ::game::exe::fn::director::destructTargetWatcher, O, {});   // ObserverMember9348_Destruct
                } else {
                    const u32 g3 = e.r32(G_GAME);
                    const u32 rel = call_x(e, ::game::exe::fn::side::relation, e.r32(e.r32(g3 + 0x18CC + 4 * e.r32(g3 + 0x18EC)) + 0x28), u, {});
                    u32 att = 0;
                    {
                        const u32 c = e.r32(u + 0x2C4);
                        if (c && (call_i(e, vfn(e, c, 0x5C), c, {2}) & 0xFF)) att = e.r32(u + 0x2C4);
                    }
                    int act;   // 0 = destruct + unlock, 1 = create warning, 2 = destruct + guard dtor (return)
                    if (rel == 0) {
                        if ((call_i(e, vfn(e, u, 0x5C), u, {6}) & 0xFF) || (call_i(e, vfn(e, u, 0x5C), u, {0xF}) & 0xFF) ||
                            (call_i(e, vfn(e, u, 0x5C), u, {0x18}) & 0xFF) || (call_i(e, vfn(e, u, 0x5C), u, {0x45}) & 0xFF))
                            act = 1;
                        else
                            act = 2;
                    } else if (rel == 1) {
                        if (att == 0 && (call_i(e, vfn(e, u, 0x5C), u, {0xF}) & 0xFF)) act = 2;
                        else if (call_i(e, vfn(e, u, 0x5C), u, {0x45}) & 0xFF) act = 1;
                        else act = (call_i(e, ::game::exe::fn::ocean::ClassIdIsLandFamily, u, {}) & 0xFF) ? 2 : 1;   // ClassIdIsLandFamily
                    } else if (rel == 2) {
                        act = 0;
                    } else {
                        act = 1;
                    }
                    if (act == 1) {
                        const u32 o = call_i(e, G_NEW, 0, {0x70});
                        const u32 w = o ? call_i(e, ::game::exe::fn::other::BSP_KillWarning_Construct, o, {u}) : 0u;   // KillWarning_Construct
                        call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});
                    }
                    call_v(e, ::game::exe::fn::director::destructTargetWatcher, O, {});
                    if (act == 2) {
                        call_v(e, ::game::exe::fn::app::BSP_SystemSingletonGuard_Destroy, guard, {});
                        e.local_release(mk);
                        return;
                    }
                }
            }
        }
    }
    if (release) loss_observer_release(e, O);
    e.local_release(mk);
    wm_unlock(e, cs);
}
template <class E>
void wm_report_loss_9813a0(E& e, u32 m, u32 u) {
    if (pc_mode() == PC53) wm_report_loss_9813a0_t<double>(e, m, u); else wm_report_loss_9813a0_t<float>(e, m, u);
}

// ================================================================== PowerUp item ops (turn 3)
// std::vector<4-byte>::push_back as the compiler inlines it: room -> store + last += 4, else insert(out, v, last, &val)
template <class E>
void vec_push4(E& e, u32 v, u32 val, u32 ins, u32 out, u32 slot) {
    const u32 f = e.r32(v + 4);
    const u32 n = f ? (u32)((i32)(e.r32(v + 8) - f) >> 2) : 0u;
    if (f && n < (u32)((i32)(e.r32(v + 12) - f) >> 2)) {
        const u32 l = e.r32(v + 8);
        e.w32(l, val);
        e.w32(v + 8, l + 4);
        return;
    }
    e.w32(slot, val);
    call_v(e, ins, v, {out, v, e.r32(v + 8), slot});
}
// cooldown / duration of a slot record (617030 map value): +14 running ? [+8]->field + now (x87) : stored float
template <class R, class E>
u32 powerup_rec_time(E& e, u32 rec, u32 fld_off, u32 stored_off) {
    if (e.r8(rec + 0x14)) return bitsf((float)xadd<R>((double)e.rf(e.r32(rec + 8) + fld_off), (double)e.rf(G_TIME)));   // FSTP dword
    return e.r32(rec + stored_off);
}

// 008EDDC0 PowerUpManager_GrantItem(int side, LuaObject* def) ret 8: new item node appended to list side (+20+12*side),
// loaded from Lua (LuaReader built from a BY-VALUE LuaObject copy: call_inplace), reported (9789A0), HUD rebuilt,
// first-time hint D162B4, net announce when hosting.
template <class E>
void powerup_grant_item_8eddc0(E& e, u32 s, u32 side, u32 lobj) {
    if (e.r8(::game::exe::var::modifiersOn) == 0) return;
    if (side >= 8) {                                                      // memreview: the number is the first word of AddPowerup; behind the 8 lists stand those of the modifiers
        x32::glog("AddPowerup: there is no player %d", (i32)side);
        return;
    }
    const u32 mk = e.local_mark();
    const u32 T = e.local(0x20), reader = e.local(0x20), S = e.local(8), msg = e.local(0x30);
    e.w32(T, 0);
    e.w32(T + 4, 0);
    e.w32(T + 8, 0);
    e.w32(T + 0xC, 0xFFFFFFFFu);
    e.w32(T + 0x14, call_i(e, ::game::exe::fn::other::STL_List_BuyHeadNode_008E58C0, T + 0x10, {}));   // list _Buynode (head)
    e.w32(T + 0x18, 0);
    const u32 L = s + 0x20 + 12 * side;
    const u32 head = e.r32(L + 4);
    const u32 nd = call_i(e, ::game::exe::fn::mission::fn_8EBBE0, L, {head, e.r32(head + 4), T});   // _Buynode(next, prev, val)
    call_v(e, ::game::exe::fn::other::fn_8E7E10, L, {1});                                          // _Incsize
    e.w32(head + 4, nd);
    e.w32(e.r32(nd + 4), nd);
    call_v(e, ::game::exe::fn::other::STL_List_Clear_008E58E0, T + 0x10, {});                                    // ~list of the temp
    const u32 it = e.r32(e.r32(L + 4) + 4) + 8;
    const u32 ca[1] = {lobj};
    const u32 r = e.call_inplace(::game::exe::fn::luaObject::copyConstruct, ca, 1, 0x14, ::game::exe::fn::script::BSP_LuaReader_Construct, reader, RET_EAX).eax;   // LuaReader(LuaObject)
    call_v(e, ::game::exe::fn::script::BSP_PowerupItem_LoadLua, it, {r});            // PowerupItem_LoadLua
    call_v(e, ::game::exe::fn::saved::endReader, reader, {});         // LuaReader_DestroyStackInstance
    if (e.r32(it + 4) == 0) {                                             // memreview: a classID nobody knows (FindClassByName found none); every user of the item reads its class
        x32::glog("AddPowerup: there is no power-up of this class, nothing is added");
        call_v(e, ::game::exe::fn::other::BSP_PowerUpManager_RemoveItem, s, {it});
        e.local_release(mk);
        return;
    }
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::text::pup_gain});
    call_v(e, ::game::exe::fn::other::BSP_WarningManager_ReportPowerup, e.r32(G_WARNMGR), {side, it, S});   // WarningManager_ReportPowerup
    str_free(e, S);
    const u32 app = e.r32(G_APP);
    if (app) {
        const u32 sc = e.r32(app + 0xC0);
        if (e.r8(sc + 5)) call_v(e, ::game::exe::fn::powerups::refresh, sc, {});
    }
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::text::PUM1STGET});
    u32 tr = call_i(e, ::game::exe::fn::hud::awards, 0, {});     // AwardTracker_GetSingleton
    const bool show = (call_i(e, ::game::exe::fn::awardTracker::hasHintBeenShown, tr, {S}) & 0xFF) == 0;   // HasHintBeenShown
    str_free(e, S);
    if (show) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::text::PUM1STGET});
        tr = call_i(e, ::game::exe::fn::hud::awards, 0, {});
        call_v(e, ::game::exe::fn::awardTracker::triggerHint, tr, {S, 0});      // TriggerHint
        str_free(e, S);
    }
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 1) {
        const u32 mm = call_i(e, ::game::exe::fn::mission::messagePowerup, msg, {side, it, 0, 0, 0});
        call_v(e, ::game::exe::fn::mission::sendToAll, e.r32(G_GAME) + 0x1EF0, {mm, 0});
        call_v(e, ::game::exe::fn::network::BSP_SessionMessage67_Destroy, msg, {});
    }
    e.local_release(mk);
}

// 008EADA0 PowerUpManager_UseItem(PowerupItem* item, int side, Unit* unit) ret 0Ch. Client (+1FE4 == 2): request the
// host. Cooldown (slot map +14C+12*side, key = class) must be over. Class kind 1: spawn request (94BFF0, callback
// 8EABB0) for the unit's scope; else modifiers 0..15 (class +8C, != 1.0) inserted (8EA250) and kind 2 marks it used.
// Then net announce, GaAe award, cooldown restart (8E4B00 -> map value), charge count and HUD.
template <class R, class E>
void powerup_use_item_8eada0_t(E& e, u32 s, u32 item, u32 side, u32 unit) {
    if (e.r8(::game::exe::var::modifiersOn) == 0) return;
    const u32 mk = e.local_mark();
    const u32 msg = e.local(0x40), key = e.local(4), S = e.local(8), Rr = e.local(0x18);
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 2) {
        const u32 mm = call_i(e, ::game::exe::fn::mission::messagePowerup, msg, {side, item, 1, 0, unit});
        call_v(e, ::game::exe::fn::planes::sendBySecondWay, e.r32(G_GAME) + 0x1EF0, {mm});   // Session_SendMessageToSecondaryFirstPeer
        call_v(e, ::game::exe::fn::network::BSP_SessionMessage67_Destroy, msg, {});
        e.local_release(mk);
        return;
    }
    const u32 cls = e.r32(item + 4);
    e.w32(key, cls);
    const u32 map = s + 12 * side + 0x14C;
    const u32 rec = call_i(e, ::game::exe::fn::mission::slotOfClass, map, {key});
    const float t = e.rf(G_TIME);
    const u32 vb = powerup_rec_time<R>(e, rec, 0x80, 0x10);
    if (fbits(vb) > t) {
        e.local_release(mk);
        return;
    }
    if (e.r32(cls + 8) == 1) {
        if (!unit || (call_x(e, ::game::exe::fn::powerupClass::scopeAcceptsUnit, unit, cls, {}) & 0xFF) == 0) {   // PowerupClass_ScopeAcceptsUnit
            e.local_release(mk);
            return;
        }
        const u32 lvl = e.r32(e.r32(e.r32(G_GAME) + 0x18CC + 4 * side) + 0x28);
        const u32 q = cls + 0x38 * lvl + 0xC;
        const u32 o = call_i(e, G_NEW, 0, {8});
        e.w32(o, cls);
        e.w32(o + 4, e.r32(item + 0xC));
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::strings::empty});
        call_v(e, ::game::exe::fn::other::powerup_spawn_request_0094bff0, e.r32(::game::exe::var::units::spawnManager), {side, e.r32(q + 0x20), unit, e.r32(q + 0x1C), 0, unit, S, ::game::exe::fn::planes::PowerUpManager_OnAirSupportFlightSpawned, o});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S, {});   // NativeString_DestroyStorage
    } else {
        if ((call_x(e, ::game::exe::fn::powerupClass::scopeAcceptsUnit, unit, cls, {}) & 0xFF) == 0) {
            e.local_release(mk);
            return;
        }
        const u8 is2 = e.r32(cls + 8) == 2 ? 1 : 0;
        // memreview: a timed item used again while its first effect still runs: the factors of both are counted, or the item goes with the first one
        // and the others keep its address (8E8C30)
        if (!is2 || (i32)e.r32(item) < 0) e.w32(item, 0);
        u8 used = 0;
        for (u32 k = 0; k < 16; ++k) {
            const u32 x = e.r32(cls + 0x8C + 4 * k);
            if (!(fbits(x) == 1.0f)) {
                call_v(e, ::game::exe::fn::other::BSP_PowerUpManager_InsertModifier, s, {k, fcopy(x), cls, item, side, unit});   // InsertModifier
                used = is2;
            }
        }
        if (!used) {
            e.local_release(mk);
            return;
        }
    }
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 1) {
        const u32 mm = call_i(e, ::game::exe::fn::mission::messagePowerup, msg, {side, item, 1, unit, 0});
        call_v(e, ::game::exe::fn::mission::sendToAll, e.r32(G_GAME) + 0x1EF0, {mm, 0});
        call_v(e, ::game::exe::fn::network::BSP_SessionMessage67_Destroy, msg, {});
    }
    const u32 mode = e.r32(e.r32(G_GAME) + 0x1FE4);
    if (mode == 0 || mode == 1) call_v(e, ::game::exe::fn::script::BSP_MissionScoring_GrantGaAeOnce, e.r32(e.r32(G_GAME) + 0x21A0), {side});   // GrantGaAeOnce
    call_v(e, ::game::exe::fn::other::BSP_PowerupSlotRecord_StartCooldown, Rr, {cls});   // PowerupSlotRecord_StartCooldown
    const u32 p = call_i(e, ::game::exe::fn::mission::slotOfClass, map, {key});
    for (u32 i = 0; i < 0x18; i += 4) e.w32(p + i, e.r32(Rr + i));
    const i32 cnt = (i32)e.r32(item + 0xC);
    if (cnt > 0) {
        e.w32(item + 0xC, (u32)(cnt - 1));
        if (cnt - 1 <= 0 && e.r32(cls + 8) != 2) call_v(e, ::game::exe::fn::other::BSP_PowerUpManager_RemoveItem, s, {item});   // RemoveItem
    }
    const u32 app = e.r32(G_APP);
    if (app) {
        const u32 sc = e.r32(app + 0xC0);
        if (e.r8(sc + 5)) call_v(e, ::game::exe::fn::powerups::refresh, sc, {});
    }
    e.local_release(mk);
}
template <class E>
void powerup_use_item_8eada0(E& e, u32 s, u32 item, u32 side, u32 unit) {
    if (pc_mode() == PC53) powerup_use_item_8eada0_t<double>(e, s, item, side, unit);
    else powerup_use_item_8eada0_t<float>(e, s, item, side, unit);
}

// 008E9AF0 PowerUpManager_CollectActive(vector<Item*>& passive, vector<Item*>& items, vector<int>& counts,
// vector<float>& cooldown, vector<float>& duration, bool all_sides, bool include_empty) ret 1Ch. Clears the 5 vectors
// (erase(begin, end)), then for every side whose relation matches the local one (or all): kind-3 items -> passive;
// own side (or all): one entry per charge (item, 1, cooldown end, duration end), or one entry with the count when
// empty (count < 0, or 0 with include_empty).
template <class R, class E>
void powerup_collect_active_8e9af0_t(E& e, u32 s, u32 v1, u32 v2, u32 v3, u32 v4, u32 v5, u32 all, u32 empty) {
    const u32 mk = e.local_mark();
    const u32 out = e.local(8), slot = e.local(4), slot2 = e.local(4), fs = e.local(4);
    static constexpr u32 clr[5][2] = {{0, 0x5A0BE0}, {1, ::game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0}, {2, ::game::exe::fn::other::STL_inst_00488bf0}, {3, ::game::exe::fn::other::STL_inst_00488bf0}, {4, 0x5A0BE0}};
    const u32 vs[5] = {v2, v3, v4, v5, v1};
    for (int i = 0; i < 5; ++i) {
        const u32 v = vs[clr[i][0]];
        call_v(e, clr[i][1], v, {out, v, e.r32(v + 4), v, e.r32(v + 8)});   // erase(begin, end)
    }
    if (e.r8(::game::exe::var::modifiersOn) == 0) {
        e.local_release(mk);
        return;
    }
    const u32 g = e.r32(G_GAME);
    const u32 ls = e.r32(g + 0x18EC);
    const u32 rs = e.r32(e.r32(g + 0x18CC + 4 * ls) + 0x28);
    for (u32 i = 0; i < 8; ++i) {
        const u32 p = e.r32(e.r32(G_GAME) + 0x18CC + 4 * i);
        if (rs != e.r32(p + 0x28) && (all & 0xFF) == 0) continue;
        const u32 L = s + 12 * i;
        for (u32 nd = e.r32(e.r32(L + 0x24)); nd != e.r32(L + 0x24); nd = e.r32(nd)) {
            const u32 it = nd + 8;
            const u32 pc = it + 4;
            if (e.r32(e.r32(pc) + 8) == 3) {
                vec_push4(e, v1, it, ::game::exe::fn::other::fn_5A6580, out, slot);
                continue;
            }
            if (i != ls && (all & 0xFF) == 0) continue;
            const i32 cnt = (i32)e.r32(it + 0xC);
            if (cnt > 0) {
                for (i32 k = 0;;) {
                    vec_push4(e, v2, it, ::game::exe::fn::other::fn_5A6580, out, slot);
                    vec_push4(e, v3, 1, ::game::exe::fn::other::fn_441F30, out, slot2);
                    const u32 rec = call_i(e, ::game::exe::fn::mission::slotOfClass, L + 0x14C, {pc});
                    vec_push4(e, v4, powerup_rec_time<R>(e, rec, 0x80, 0x10), ::game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, out, fs);
                    vec_push4(e, v5, powerup_rec_time<R>(e, rec, 0x7C, 0xC), ::game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, out, fs);
                    ++k;
                    if ((u32)k == e.r32(it + 0xC)) break;
                }
            } else if (cnt < 0 || (empty & 0xFF)) {
                e.w32(slot, it);
                call_v(e, 0x5A7960, v2, {slot});                    // push_back(const T&)
                e.w32(slot, e.r32(it + 0xC));
                call_v(e, ::game::exe::fn::other::fn_442190, v3, {slot});
                const u32 rec = call_i(e, ::game::exe::fn::mission::slotOfClass, L + 0x14C, {pc});
                e.w32(fs, powerup_rec_time<R>(e, rec, 0x80, 0x10));
                call_v(e, ::game::exe::fn::shared::fn_45AFD0, v4, {fs});
                e.w32(slot2, powerup_rec_time<R>(e, rec, 0x7C, 0xC));
                call_v(e, ::game::exe::fn::shared::fn_45AFD0, v5, {slot2});
            }
        }
    }
    e.local_release(mk);
}
template <class E>
void powerup_collect_active_8e9af0(E& e, u32 s, u32 v1, u32 v2, u32 v3, u32 v4, u32 v5, u32 all, u32 empty) {
    if (pc_mode() == PC53) powerup_collect_active_8e9af0_t<double>(e, s, v1, v2, v3, v4, v5, all, empty);
    else powerup_collect_active_8e9af0_t<float>(e, s, v1, v2, v3, v4, v5, all, empty);
}

// ================================================================== Recon slot lists (turn 3)
// ReconList = {count +0, head +4, tail +8}, node {prev +0, next +4, data +8} (operator new 0Ch / free).
template <class E>
void rl_unlink(E& e, u32 n, u32 head, u32 tail) {
    const u32 p = e.r32(n);
    if (p) e.w32(p + 4, e.r32(n + 4)); else e.w32(head, e.r32(n + 4));
    const u32 nx = e.r32(n + 4);
    if (nx) e.w32(nx, e.r32(n)); else e.w32(tail, e.r32(n));
}
// first node of list L whose data == d: unlinked, count--, freed
template <class E>
void rl_erase_data(E& e, u32 L, u32 d) {
    for (u32 n = e.r32(L + 4); n; n = e.r32(n + 4)) {
        if (e.r32(n + 8) != d) continue;
        rl_unlink(e, n, L + 4, L + 8);
        e.w32(L, e.r32(L) - 1);
        call_v(e, G_FREE, 0, {n});
        return;
    }
}
template <class E>
void recon_local_dirty(E& e, u32 s) {   // own side recon changed -> Game +193C = 0
    const u32 g = e.r32(G_GAME);
    const i32 ls = (i32)e.r32(g + 0x18EC);
    if (ls >= 0 && ls <= 7 && e.r32(s + 0x28) == e.r32(e.r32(g + 0x18CC + 4 * (u32)ls) + 0x28)) e.w8(g + 0x193C, 0);
}

// 00806F00 ReconSlot_OnUnitRemoved(Entity* x) ret 4: ent = x->vt4(); for every scanned class id the entity is of
// (vt5C(cid)), its node in the class lists A (+34+12cid), B (+4C0) or C (+94C) is removed with its entries in the
// summary lists (A: DD8, E08; B: DE4, DFC, E08; C: DF0, DFC, E08), the record deleted (vt0(1)) and the node freed.
// 806480 = Recon_ScanClassIds() (table: ids +10, count +14), called again at every loop test like the exe.
template <class E>
void recon_on_unit_removed_806f00(E& e, u32 s, u32 x) {
    if (e.r8(e.r32(e.r32(G_GAME) + 0x19CC) + 0x4AC) == 0) return;
    const u32 ent = call_i(e, vfn(e, x, 4), x, {});
    if ((i32)e.r32(call_i(e, ::game::exe::fn::other::BSP_Recon_ScanClassIds, 0, {}) + 0x14) <= 0) return;
    u32 i = 0;
    do {
        const u32 cid = e.r32(e.r32(call_i(e, ::game::exe::fn::other::BSP_Recon_ScanClassIds, 0, {}) + 0x10) + 4 * i);
        if (call_i(e, vfn(e, ent, 0x5C), ent, {cid}) & 0xFF) {
            const u32 base = s + 12 * cid;
            static const u32 lo[3] = {0x34, 0x4C0, 0x94C};
            int which = -1;
            u32 n = 0;
            for (int k = 0; k < 3 && which < 0; ++k)
                for (n = e.r32(base + lo[k] + 4); n; n = e.r32(n + 4))
                    if (e.r32(e.r32(n + 8) + 4) == ent) {
                        which = k;
                        break;
                    }
            if (which >= 0) {
                if (which == 0) {
                    rl_erase_data(e, s + 0xDD8, e.r32(n + 8));
                } else if (which == 1) {
                    rl_erase_data(e, s + 0xDE4, e.r32(n + 8));
                    rl_erase_data(e, s + 0xDFC, e.r32(n + 8));
                } else {
                    rl_erase_data(e, s + 0xDF0, e.r32(n + 8));
                    rl_erase_data(e, s + 0xDFC, e.r32(n + 8));
                }
                rl_erase_data(e, s + 0xE08, e.r32(n + 8));
                const u32 L = base + lo[which];
                rl_unlink(e, n, L + 4, L + 8);
                e.w32(L, e.r32(L) - 1);
                const u32 d = e.r32(n + 8);
                if (d) call_v(e, vfn(e, d, 0), d, {1});
                call_v(e, G_FREE, 0, {n});
                recon_local_dirty(e, s);
            }
        }
        ++i;
    } while ((i32)i < (i32)e.r32(call_i(e, ::game::exe::fn::other::BSP_Recon_ScanClassIds, 0, {}) + 0x14));
}

// 008073C0 Recon_RebuildSlotLists (ret 0): [+30] = now - [+2C] (x87), [+2C] = now; the 5 summary lists cleared,
// the 0x61 class lists of B/C spliced into the carry list (+E14), detection reset for the world units, the scanned
// classes re-added (8065B0) and retired (805430), then the summary lists rebuilt with the sensor passes and the group
// levels (squadron 805490 / convoy 805680 / publish 8069A0, 806A60); detected-but-unidentified (level 1) entries of
// DE4 / DF0 are copied to DFC and entries below level 2 dropped.
template <class E>
void rl_level_filter(E& e, u32 s, u32 L) {   // walk list L: level 1 -> append to DFC; level < 2 -> erase from L
    u32 n = e.r32(L + 4);
    while (n) {
        const u32 d = e.r32(n + 8);
        const i32 lv = (i32)e.r32(d + 0xC);
        if (lv >= 1 && lv < 2) {
            u32 o = call_i(e, G_NEW, 0, {0xC});
            if (o) {
                e.w32(o, 0);
                e.w32(o + 4, 0);
                e.w32(o + 8, 0);
            }
            e.w32(o + 8, d);
            e.w32(o, e.r32(s + 0xE04));
            if (e.r32(s + 0xDFC)) e.w32(e.r32(s + 0xE04) + 4, o); else e.w32(s + 0xE00, o);
            e.w32(s + 0xE04, o);
            e.w32(o + 4, 0);
            e.w32(s + 0xDFC, e.r32(s + 0xDFC) + 1);
        }
        if ((i32)e.r32(e.r32(n + 8) + 0xC) < 2) {
            const u32 p = e.r32(n);
            if (p) e.w32(p + 4, e.r32(n + 4)); else e.w32(L + 4, e.r32(n + 4));
            u32 nx = 0;   // exe: ebx = [n+4] read after the prev/head fix-up, before free
            if (e.r32(n + 4)) {
                nx = e.r32(n + 4);
                e.w32(nx, e.r32(n));
            } else {
                e.w32(L + 8, e.r32(n));
            }
            e.w32(L, e.r32(L) - 1);
            call_v(e, G_FREE, 0, {n});
            n = nx;
        } else {
            n = e.r32(n + 4);
        }
    }
}
template <class E>
void rl_groups(E& e, u32 s, std::initializer_list<u32> sq, u32 lvl, u32 cv, u32 cvlvl, bool copy_lvl) {
    for (u32 o : sq) call_v(e, ::game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron, s, {s + o, s + lvl});   // GroupMembersUnderSquadron
    call_v(e, ::game::exe::fn::other::BSP_Recon_PublishGroupLevelFromMembers, s, {s + lvl});                         // PublishGroupLevelFromMembers
    if (copy_lvl) call_v(e, ::game::exe::fn::scene::ReconList_CopyAppend, s + 0xDD8, {s + lvl});
    call_v(e, ::game::exe::fn::other::BSP_Recon_GroupMembersUnderConvoy, s, {s + cv, s + cvlvl});                // GroupMembersUnderConvoy
    call_v(e, ::game::exe::fn::other::BSP_Recon_PublishGroupLevelStored, s, {s + cvlvl});                       // PublishGroupLevelStored
}
template <class R, class E>
void recon_rebuild_slot_lists_8073c0_t(E& e, u32 s) {
    e.wf(s + 0x30, (float)xadd<R>((double)e.rf(G_TIME), -(double)e.rf(s + 0x2C)));
    e.w32(s + 0x2C, e.r32(G_TIME));
    e.w8(s + 0x24, 0);
    for (u32 o = 0xDD8; o <= 0xE08; o += 0xC) call_v(e, ::game::exe::fn::other::BSP_ReconList_Clear, s + o, {});   // ReconList_Clear
    for (u32 k = 0; k < 0x61; ++k) {
        const u32 dst = s + 0xE14 + 12 * k;
        call_v(e, ::game::exe::fn::other::BSP_ReconList_SpliceAll, dst, {s + 0x34 + 12 * k});   // ReconList_SpliceAll
        call_v(e, ::game::exe::fn::other::BSP_ReconList_SpliceAll, dst, {s + 0x4C0 + 12 * k});
        call_v(e, ::game::exe::fn::other::BSP_ReconList_SpliceAll, dst, {s + 0x94C + 12 * k});
    }
    for (u32 n = e.r32(e.r32(e.r32(G_GAME) + 0x19CC) + 0x13C); n; n = e.r32(n + 4))
        call_v(e, ::game::exe::fn::other::BSP_Recon_ResetDetection, e.r32(n + 8) + e.r32(s + 0x28) * 0x34 + 0x1E8, {});   // Recon_ResetDetection
    if ((i32)e.r32(call_i(e, ::game::exe::fn::other::BSP_Recon_ScanClassIds, 0, {}) + 8) > 0) {
        u32 i = 0;
        do {
            const u32 cid = e.r32(e.r32(call_i(e, ::game::exe::fn::other::BSP_Recon_ScanClassIds, 0, {}) + 4) + 4 * i);
            for (u32 n = e.r32(e.r32(e.r32(G_GAME) + 0x19CC) + 12 * cid + 0x1C); n; n = e.r32(n + 4)) {
                const u32 u = e.r32(n + 8);
                if (e.r8(u + 0x5C) != 0 && e.r8(u + 0x5D) == 0 && e.r8(u + 0x60) == 0 && e.r8(u + 0x5E) == 0 &&
                    (call_i(e, vfn(e, u, 0x5C), u, {2}) & 0xFF))
                    call_v(e, ::game::exe::fn::other::BSP_Recon_AddOrRefreshUnit, s, {cid, u});   // Recon_AddOrRefreshUnit
            }
            call_v(e, ::game::exe::fn::other::BSP_Recon_RetireCarryOverClass, s, {cid});              // Recon_RetireCarryOverClass
            ++i;
        } while ((i32)i < (i32)e.r32(call_i(e, ::game::exe::fn::other::BSP_Recon_ScanClassIds, 0, {}) + 8));
    }
    for (u32 k = 0; k < 0x61; ++k) call_v(e, ::game::exe::fn::scene::ReconList_CopyAppend, s + 0xDD8, {s + 0x34 + 12 * k});   // ReconList_CopyAppend
    for (u32 k = 0; k < 0x61; ++k) call_v(e, ::game::exe::fn::other::BSP_Recon_RunSensorPass, s, {s + 0x4C0 + 12 * k, s + 0xDD8});   // RunSensorPass
    for (u32 k = 0; k < 0x61; ++k) call_v(e, ::game::exe::fn::other::BSP_Recon_RunSensorPass, s, {s + 0x94C + 12 * k, s + 0xDD8});
    rl_groups(e, s, {0x580, 0x5A4, 0x598, 0x58C, 0x5C8, 0x5BC, 0x5D4}, 0x5E0, 0x5EC, 0x5F8, false);
    for (u32 k = 0; k < 0x61; ++k) call_v(e, ::game::exe::fn::scene::ReconList_CopyAppend, s + 0xDE4, {s + 0x4C0 + 12 * k});
    rl_level_filter(e, s, s + 0xDE4);
    rl_groups(e, s, {0xA0C, 0xA30, 0xA24, 0xA18, 0xA54, 0xA48, 0xA60}, 0xA6C, 0xA78, 0xA84, false);
    for (u32 k = 0; k < 0x61; ++k) call_v(e, ::game::exe::fn::scene::ReconList_CopyAppend, s + 0xDF0, {s + 0x94C + 12 * k});
    rl_level_filter(e, s, s + 0xDF0);
    rl_groups(e, s, {0xF4, 0x118, 0x10C, 0x100, 0x13C, 0x130, 0x148}, 0x154, 0x160, 0x16C, true);
    call_v(e, ::game::exe::fn::scene::ReconList_CopyAppend, s + 0xDD8, {s + 0x16C});
    call_v(e, ::game::exe::fn::other::BSP_Recon_RetireCarryOverClass, s, {0x18});
    call_v(e, ::game::exe::fn::other::BSP_Recon_RetireCarryOverClass, s, {0x1A});
    for (u32 o = 0xDD8; o <= 0xDFC; o += 0xC) call_v(e, ::game::exe::fn::scene::ReconList_CopyAppend, s + 0xE08, {s + o});
    if (e.r8(s + 0x24)) {
        recon_local_dirty(e, s);
        e.w8(s + 0x24, 0);
    }
}
template <class E>
void recon_rebuild_slot_lists_8073c0(E& e, u32 s) {
    if (pc_mode() == PC53) recon_rebuild_slot_lists_8073c0_t<double>(e, s);
    else recon_rebuild_slot_lists_8073c0_t<float>(e, s);
}

// ================================================================== Spawn (turn 3)
// 00941D30 SpawnRequest_MemberPlacementLegal: fastcall ecx = side, edx = vec3 world position, stack (bool skip_ground,
// Class* cls, a3 unused, const Limits* lim) ret 10h -> al. Illegal: outside the map (71C4F0); unless skip_ground: a
// ship class whose navigation group (82ADA0(0)) is closer than its +A0 clearance (41B680, x/z, slack 800), or any of
// the 5 probe offsets (E0CF78 + 12k) with ground (903860) above -10; any world obstacle (list [World+58]) too close:
// |dy| > lim+8 / +C (same / other side) skips it, else dx^2+dy^2+dz^2 < lim+14 / +18 -> illegal. x87 at the caller PC.
template <class R, class E>
u32 spawn_placement_legal_941d30_t(E& e, u32 side, u32 pos, u32 a1, u32 a2, u32 a4) {
    if (call_i(e, ::game::exe::fn::planes::isOutsideMap, e.r32(G_GAME), {pos}) & 0xFF) return 0;   // Game_PointOutsideMapBounds
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(16), h = e.local(4), M = e.local(0x40);
    if ((a1 & 0xFF) == 0) {
        if (a2 && (call_i(e, vfn(e, a2, 0x18), a2, {6}) & 0xFF)) {
            u32 d = ::game::exe::floatBits(1e+04f);   // 10000.0f
            const u32 g = call_i(e, ::game::exe::fn::ship::createBody, a2, {0});   // ShipClass_NavigationGroupAtDepth
            if (g) {
                e.w32(tmp, e.r32(pos));
                e.w32(tmp + 4, e.r32(pos + 8));
                d = bitsf((float)e.call(::game::exe::fn::ai::AvoidZoneGroup_DistanceWithinSlack, g, std::initializer_list<u32>{tmp, ::game::exe::floatBits(8e+02f)}.begin(), 2, RET_ST0).st0);
            }
            if (e.rf(a2 + 0xA0) > fbits(d)) {
                e.local_release(mk);
                return 0;
            }
        } else {
            e.w32(h, ::game::exe::floatBits(-1e+03f));   // -1000.0f
            for (u32 q = ::game::exe::var::data::data_E0CF80; q < ::game::exe::var::data::data_E0CFBC; q += 12) {
                e.wf(tmp, (float)xadd<R>((double)e.rf(q - 8), (double)e.rf(pos)));
                e.wf(tmp + 4, (float)xadd<R>((double)e.rf(q - 4), (double)e.rf(pos + 4)));
                e.wf(tmp + 8, (float)xadd<R>((double)e.rf(q), (double)e.rf(pos + 8)));
                if ((call_i(e, ::game::exe::fn::planes::groundHeight, e.r32(e.r32(G_GAME) + 0x19CC), {tmp, h}) & 0xFF) && e.rf(h) > -10.0f) {
                    e.local_release(mk);
                    return 0;
                }
            }
        }
    }
    for (u32 n = e.r32(e.r32(e.r32(G_GAME) + 0x19CC) + 0x58); n; n = e.r32(n + 4)) {
        const u32 o = e.r32(n + 8);
        if (e.r8(o + 0xC8) == 0) {
            if (e.r32(o + 0x3C)) call_v(e, ::game::exe::fn::entity::refreshWorld, e.r32(o + 0x3C), {});   // EntityPose_RefreshWorld
            u32 src;
            if (e.r32(o + 0x3C)) src = call_i(e, ::game::exe::fn::ship::multiplied, o + 0x74, {M, e.r32(o + 0x3C) + 0xCC});   // Matrix_Multiply4x4
            else src = o + 0x74;
            call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, o + 0xCC, {src});   // Matrix_Copy4x4X87
            e.w8(o + 0xC8, 1);
            e.w8(o + 0x10C, 0);
        }
        const double y = (double)fbits(fcopy(e.r32(pos + 4)));
        const double oy = (double)fbits(fcopy(e.r32(o + 0x100)));
        const float dy = (float)xadd<R>(y, -oy);
        u32 thr;
        if (e.r32(o + 0x54) == side) {
            if (fbits(bitsf(dy) & 0x7FFFFFFFu) > e.rf(a4 + 8)) continue;
            thr = e.r32(a4 + 0x14);
        } else {
            if (fbits(bitsf(dy) & 0x7FFFFFFFu) > e.rf(a4 + 0xC)) continue;
            thr = e.r32(a4 + 0x18);
        }
        const double dx = (double)(float)xadd<R>((double)e.rf(o + 0xFC), -(double)e.rf(pos));
        const double ddy = (double)(float)xadd<R>(oy, -y);
        const double dz = (double)(float)xadd<R>((double)e.rf(o + 0x104), -(double)e.rf(pos + 8));
        const double s2 = xadd<R>(xmul<R>(dx, dx), xmul<R>(ddy, ddy));
        const float d2 = (float)xadd<R>(s2, xmul<R>(dz, dz));
        if (fbits(thr) > d2) {
            e.local_release(mk);
            return 0;
        }
    }
    e.local_release(mk);
    return 1;
}
template <class E>
u32 spawn_placement_legal_941d30(E& e, u32 side, u32 pos, u32 a1, u32 a2, u32 a4) {
    if (pc_mode() == PC53) return spawn_placement_legal_941d30_t<double>(e, side, pos, a1, a2, a4);
    return spawn_placement_legal_941d30_t<float>(e, side, pos, a1, a2, a4);
}

}  // namespace mr
#include "mr_rules4.h"
