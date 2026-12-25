// mr_rules2.h - mission_rules port, turn 2 (port_mission_rules_1211 luot 2, claude3 11/12/2026). CHUA THU trong game.
// Same rules as mr_rules.h: translated instruction by instruction from the capstone listings in ../asm (bsp_vanilla.exe,
// bytes identical in bsp_hybrid.exe); template<class E> over mr_env.h; children stay in the exe (e.call, exe order,
// exe arguments). Exe locals -> e.local(); x87 compares -> R template (PC24 float / PC53 double) where a result of a
// child ST0 is combined with game data. Checked-iterator traps that compare a node with a value it is already known
// to differ from are dropped (same policy as turn 1).
#pragma once
#include "mr_spawn_ending.h"

namespace mr {

// 004254B0 = debug printf whose body is a single `ret` (capstone, 1 insn): calls to it are dropped (no effect).

// ================================================================== WarningManager events
// 009763E0 WarningManager_Report(w) ret 4. Two active lists (+E0 vt1C window, +EC vt20 window): an active warning whose
// window is still open (lastTime > now - window) may absorb w (vt14 -> al): refresh lastTime, delete w, done. Expired
// entries are deleted and unlinked (list +E0 inline, list +EC through list::erase 96C220). Otherwise w is activated
// (vt0C), pushed into +E0 (9730C0) and applied if it has a voice line that can play; unknown message id -> log+delete.
template <class R, class E>
void warn_report_9763e0_t(E& e, u32 m, u32 w) {
    const u32 cs = e.r32(m + 0x24);
    if (cs) {
        call_v(e, e.r32(IAT_ENTER_CS), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    const u32 mk = e.local_mark();
    if (e.r32(w + 4) == 0) {
        goto unlock;   // exe: 4254B0("...") no-op log
    }
    {
        const u32 la = m + 0xE0;   // std::list {?, head +4, size +8}
        u32 n = e.r32(e.r32(la + 4));
        while (n != e.r32(la + 4)) {
            const u32 nx = e.r32(n);
            const u32 x = e.r32(n + 8);
            const float a = e.rf(x + 0x10);
            const float t = e.rf(G_TIME);
            const double r = e.call(vfn(e, x, 0x1C), x, nullptr, 0, RET_ST0).st0;
            const double d = xadd<R>((double)t, -r);
            if ((double)a > d) {
                if (call_i(e, vfn(e, x, 0x14), x, {w}) & 0xFF) {
                    e.w32(x + 0x10, e.r32(G_TIME));
                    call_v(e, vfn(e, w, 0), w, {1});
                    goto unlock;
                }
            } else {
                call_v(e, vfn(e, x, 0), x, {1});
                e.w32(e.r32(n + 4), e.r32(n));
                e.w32(e.r32(n) + 4, e.r32(n + 4));
                call_v(e, G_FREE, 0, {n});
                e.w32(la + 8, e.r32(la + 8) - 1);
            }
            n = nx;
        }
    }
    {
        const u32 lb = m + 0xEC;
        const u32 it = e.local(8);   // erase result iterator (one stack slot in the exe)
        u32 n = e.r32(e.r32(m + 0xF0));
        while (n != e.r32(m + 0xF0)) {
            const u32 nx = e.r32(n);
            const u32 x = e.r32(n + 8);
            const float a = e.rf(x + 0x10);
            const float t = e.rf(G_TIME);
            const double r = e.call(vfn(e, x, 0x20), x, nullptr, 0, RET_ST0).st0;
            const double d = xadd<R>((double)t, -r);
            if ((double)a > d) {
                if (call_i(e, vfn(e, x, 0x14), x, {w}) & 0xFF) {
                    e.w32(x + 0x10, e.r32(G_TIME));
                    call_v(e, vfn(e, w, 0), w, {1});
                    goto unlock;
                }
            } else {
                call_v(e, vfn(e, x, 0), x, {1});
                call_v(e, ::game::exe::fn::scene::function_96C220, lb, {it, lb, n});   // list::erase(out, {cont, node})
            }
            n = nx;
        }
    }
    if (call_i(e, ::game::exe::fn::other::BSP_WarningManager_IsMessageIdKnown, m, {w + 4}) & 0xFF) {   // IsMessageIdKnown
        call_v(e, vfn(e, w, 0xC), w, {});
        const u32 slot = e.local(4);
        e.w32(slot, w);
        call_v(e, ::game::exe::fn::mission::function_9730C0, m + 0xE0, {slot});      // list push_back(const T&)
        if (e.r32(w + 0x50) != 0 && (call_i(e, ::game::exe::fn::sound::VoiceManager_CanPlay, e.r32(e.r32(G_APP) + 0xA4), {w + 0x14}) & 0xFF))
            call_v(e, ::game::exe::fn::other::BSP_WarningManager_ApplyWarning, m, {w});              // ApplyWarning
    } else {
        // exe: 4254B0(fmt D1B51C, [w+8] or F8A0C8) no-op log
        call_v(e, vfn(e, w, 0), w, {1});
    }
unlock:
    e.local_release(mk);
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        call_v(e, e.r32(IAT_LEAVE_CS), 0, {cs});
    }
}
template <class E>
void warn_report_9763e0(E& e, u32 m, u32 w) {
    if (pc_mode() == PC53) warn_report_9763e0_t<double>(e, m, w); else warn_report_9763e0_t<float>(e, m, w);
}

// 00977CD0 WarningManager_ReportNewUnit(side) ret 4
template <class E>
void warn_report_new_unit_977cd0(E& e, u32 m, u32 side) {
    const u32 cs = e.r32(m + 0x24);
    if (cs) {
        call_v(e, e.r32(IAT_ENTER_CS), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    if (e.r8(m + 0xD0) == 0) {
        const i32 ls = (i32)e.r32(e.r32(G_GAME) + 0x18EC);
        if (ls >= 0 && ls <= 7 && e.rf(G_TIME) > 4.0f && side == (u32)ls) {   // comiss [CE3D34] = 4.0f
            const u32 o = call_i(e, G_NEW, 0, {0x6C});
            const u32 w = o ? call_i(e, ::game::exe::fn::other::BSP_Warning_ConstructNewUnit, o, {}) : 0u;   // Warning_ConstructNewUnit
            call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});                          // Report
        }
    }
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        call_v(e, e.r32(IAT_LEAVE_CS), 0, {cs});
    }
}

// 0096EF60 WarningManager_ReportHitFeedback(bool friendly, bool ff_text) ret 8
template <class R, class E>
void warn_report_hit_feedback_96ef60_t(E& e, u32 m, u32 a1, u32 a2) {
    e.wf(m + 0x174, st<R>((R)e.rf(G_TIME) + (R)0.25));
    const u32 k = (a1 & 0xFF) ? 1u : 2u;
    e.w32(m + 0x178, k);
    if (a2 & 0xFF) {
        call_v(e, ::game::exe::fn::menu::WarningManager_PostFriendlyFireText, m, {});   // PostFriendlyFireText
        return;
    }
    if (e.r32(m + 0x180) != 0 || k != 2) return;
    e.w32(m + 0x180, 1);
    e.wf(m + 0x17C, st<R>((R)0.25 + (R)e.rf(G_TIME)));
    const u32 mk = e.local_mark();
    const u32 str = e.local(8), col = e.local(16);
    const u32 r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::ingame_warning_ineffective});   // NativeString_Assign(const char*)
    e.w32(col, ::game::exe::floatBits(0.9f));                                // {0.9, 0.9, 0.9, 1.0} ([CE3860], [D7A24C])
    e.w32(col + 4, ::game::exe::floatBits(0.9f));
    e.w32(col + 8, ::game::exe::floatBits(0.9f));
    e.w32(col + 12, 0x3F800000);
    call_v(e, ::game::exe::fn::hud::BSP_HudWarningScreen_ShowSecondText, e.r32(e.r32(G_APP) + 0xC4), {r, col, 1});   // HudWarningScreen_ShowSecondText
    const u32 p = e.r32(str + 4);
    if (p) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {p, e.r32(str) + 1, 1});
    }
    e.local_release(mk);
}
template <class E>
void warn_report_hit_feedback_96ef60(E& e, u32 m, u32 a1, u32 a2) {
    if (pc_mode() == PC53) warn_report_hit_feedback_96ef60_t<double>(e, m, a1, a2);
    else warn_report_hit_feedback_96ef60_t<float>(e, m, a1, a2);
}

// 0097F970 KillWarning_Activate (entity +6C, suppressed when the local side identifies it as relation 2)
// 0097FBB0 ExitZoneWarning_Activate (entity +80). Same body as 97FF90 plus Warning_ResolveEntitySoundKeys.
template <class E>
void warning_activate_ent_97f970(E& e, u32 s, u32 entoff, bool kill) {
    e.w32(s + 0xC, 1);
    e.w32(s + 0x10, e.r32(G_TIME));
    const u32 wm = e.r32(G_WARNMGR);
    const u32 key = call_i(e, ::game::exe::fn::mission::variantsOf, wm + 0x108, {s + 4});
    const u32 v = call_i(e, ::game::exe::fn::mission::pickVariant, wm, {key});
    const u32 mk = e.local_mark();
    const u32 str = e.local(8);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    if (str != v) {
        call_v(e, G_STR_RESIZE, str, {e.r32(v), 1});
        if (e.r32(v)) call_v(e, G_MEMCPY, 0, {e.r32(str + 4), e.r32(v + 4), e.r32(str)});
    }
    call_v(e, ::game::exe::fn::mission::nameOfUnitVoice, e.r32(G_WARNMGR), {str, e.r32(s + entoff)});   // Warning_ResolveEntitySoundKeys
    bool add = true;
    if (kill) {
        const u32 ent = e.r32(s + 0x6C);
        if (ent) {
            const u32 g = e.r32(G_GAME);
            const u32 pl = e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC));
            if (call_x(e, ::game::exe::fn::side::relation, e.r32(pl + 0x28), ent, {}) == 2) add = false;   // Recon_RelationIfIdentified
        }
    }
    if (add) call_v(e, ::game::exe::fn::mission::addClip, s, {str});   // Warning_AddMessage
    if (e.r32(str + 4)) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {e.r32(str + 4), e.r32(str) + 1, 1});
    }
    e.local_release(mk);
}

// 00975AC0 MessageWarning_ConstructWithId(const NativeString*) ret 4 -> eax = self
template <class E>
u32 message_warning_ctor_975ac0(E& e, u32 s, u32 src) {
    call_v(e, ::game::exe::fn::other::BSP_Warning_ConstructBase, s, {});   // Warning_ConstructBase
    e.w32(s, ::game::exe::var::rdata::rdata_D1B4D4);
    const u32 d = s + 4;
    if (d != src) {
        call_v(e, G_STR_RESIZE, d, {e.r32(src), 1});
        if (e.r32(src)) call_v(e, G_MEMCPY, 0, {e.r32(d + 4), e.r32(src + 4), e.r32(d)});
    }
    return s;
}

// ================================================================== Recon
// 00806840 Recon_RunSensorPass(targets, sensors) ret 8. Singly linked lists {+4 first}, node {+4 next, +8 data},
// data {+4 unit, +C published count}. Slot of a unit for this side = unit + side*34h + 1E8h.
template <class E>
void recon_sensor_pass_806840(E& e, u32 s, u32 la, u32 lb) {
    const u32 mk = e.local_mark();
    const u32 out = e.local(4);   // exe: one stack float reused for every EvaluateSensors call
    for (u32 nd = e.r32(la + 4); nd; nd = e.r32(nd + 4)) {
        if (e.r32(e.r32(G_GAME) + 0x1FE4) != 2) {
            const u32 u = e.r32(e.r32(nd + 8) + 4);
            if (e.r8(e.r32(s + 0x28) * 0x34 + u + 0x1F8) == 0) {
                u32 best = 0, best_ent = 0;
                u32 any = 0;
                for (u32 n2 = e.r32(lb + 4); n2; n2 = e.r32(n2 + 4)) {
                    const u32 obj = e.r32(e.r32(n2 + 8) + 4);
                    if (call_i(e, vfn(e, obj, 0x5C), obj, {5}) & 0xFF) {   // IsKindOf(5)
                        const u32 o2 = e.r32(e.r32(n2 + 8) + 4);
                        any |= call_x(e, ::game::exe::fn::planes::Recon_EvaluateSensors, o2, u, {0xFF, fcopy(e.r32(s + 0x30)), out}) & 0xFF;
                        if (e.rf(out) > fbits(best)) {
                            best = e.r32(out);
                            best_ent = o2;
                        }
                    }
                }
                if (any) {
                    const u32 u2 = e.r32(e.r32(nd + 8) + 4);
                    call_v(e, ::game::exe::fn::ship::seeUnit, e.r32(s + 0x28) * 0x34 + u2 + 0x1E8, {fcopy(best), 1, best_ent});
                } else {
                    call_v(e, ::game::exe::fn::other::BSP_Recon_ResetDetection, e.r32(s + 0x28) * 0x34 + e.r32(e.r32(nd + 8) + 4) + 0x1E8, {});
                }
            }
        }
        const u32 d = e.r32(nd + 8);
        const u32 sl = e.r32(s + 0x28) * 0x34 + e.r32(d + 4) + 0x1E8;
        e.w32(d + 0xC, e.r8(sl + 0x10) ? e.r32(sl + 8) : e.r32(sl + 4));
    }
    e.local_release(mk);
}

// 00806B10 Recon_PublishSlotTable(LuaInstance*) ret 4. 0A673E0 = lua_settop (fastcall ecx = lua_State, edx = -2).
template <class E>
void recon_publish_slot_table_806b10(E& e, u32 s, u32 L) {
    const u32 mk = e.local_mark();
    const u32 A = e.local(8), B = e.local(8);
    call_v(e, ::game::exe::fn::script::BSP_LuaInstance_PushGlobalTableIfNil, L, {::game::exe::var::text::recon});                 // PushGlobalTableIfNil
    call_v(e, ::game::exe::fn::other::BSP_ReconTableScope_ConstructIndexed, A, {L, e.r32(s + 0x28)});      // ReconTableScope_ConstructIndexed
    static constexpr u32 names[4] = {::game::exe::var::text::enemy_D08E64, ::game::exe::var::text::own_D08E60, ::game::exe::var::text::neutral, ::game::exe::var::text::unknown};
    static const u32 offs[4] = {0xDE4, 0xDD8, 0xDF0, 0xDFC};
    static const u32 flags[4] = {1, 0, 1, 1};
    for (int i = 0; i < 4; ++i) call_v(e, ::game::exe::fn::script::LuaInstance_SetFieldNil, L, {names[i]});   // SetFieldNil
    call_x(e, ::game::exe::fn::other::fn_A673E0, e.r32(e.r32(A + 4) + 4), uint32_t(-2), {}, RET_VOID);
    call_v(e, ::game::exe::fn::script::BSP_LuaInstance_PopTable, L, {});                         // PopTable
    call_v(e, ::game::exe::fn::script::BSP_LuaInstance_PushGlobalTableIfNil, L, {::game::exe::var::text::recon});
    call_v(e, ::game::exe::fn::other::BSP_ReconTableScope_ConstructIndexed, B, {L, e.r32(s + 0x28)});
    for (int i = 0; i < 4; ++i) {
        call_v(e, ::game::exe::fn::other::BSP_ReconTableScope_ConstructNamed, A, {L, names[i]});          // ReconTableScope_ConstructNamed
        call_v(e, ::game::exe::fn::other::BSP_Recon_PublishRelationCategories, s, {L, s + offs[i], flags[i]});   // PublishRelationCategories
        call_x(e, ::game::exe::fn::other::fn_A673E0, e.r32(e.r32(A + 4) + 4), uint32_t(-2), {}, RET_VOID);
    }
    call_x(e, ::game::exe::fn::other::fn_A673E0, e.r32(e.r32(B + 4) + 4), uint32_t(-2), {}, RET_VOID);
    call_v(e, ::game::exe::fn::script::BSP_LuaInstance_PopTable, L, {});
    e.local_release(mk);
}

// ================================================================== PowerUp item ops
// 008EAB00 PowerUpManager_BuildAvailableNamesTable(side, LuaState*) ret 8
template <class E>
void powerup_names_table_8eab00(E& e, u32 s, u32 a1, u32 L) {
    const u32 mk = e.local_mark();
    const u32 vec = e.local(16), obj = e.local(0x14);   // std::vector {?, first +4, last +8, end +C}, LuaObject
    e.w32(vec + 4, 0);
    e.w32(vec + 8, 0);
    e.w32(vec + 12, 0);
    call_v(e, ::game::exe::fn::powerUpManager::listReadyItems, s, {a1, vec});   // ListReadyItems
    call_v(e, ::game::exe::fn::luaObject::newTable, L, {obj});       // LuaObject_NewTable
    for (u32 i = 0;; ++i) {
        const u32 f = e.r32(vec + 4);
        if (!f || i >= (u32)((i32)(e.r32(vec + 8) - f) >> 2)) break;
        const u32 it = e.r32(f + 4 * i);
        call_v(e, ::game::exe::fn::luaObject::setLStringAtIndex, obj, {i + 1, e.r32(it + 4)});   // SetLStringAtIndex
    }
    call_v(e, ::game::exe::fn::lua::end, obj, {});        // LuaObject_Destruct
    const u32 f = e.r32(vec + 4);
    if (f) call_v(e, G_FREE, 0, {f});
    e.local_release(mk);
}

// 008E8A30 PowerUpManager_RemoveItemsBoundTo(key) ret 4: first item (8 lists +20 + 12i, node +8 item, item +8 key)
// bound to key is released, announced (net session), unhooked from the 16 timed lists (type 2) and erased.
template <class E>
void powerup_remove_bound_8e8a30(E& e, u32 s, u32 key) {
    for (u32 i = 0; i < 8; ++i) {
        const u32 L = s + 0x20 + 12 * i;
        for (u32 n = e.r32(e.r32(L + 4)); n != e.r32(L + 4); n = e.r32(n)) {
            if (e.r32(n + 0x10) != key) continue;
            const u32 it = n + 8;
            call_v(e, ::game::exe::fn::units::endModifiers, it, {});   // PowerupItem_ReleaseModifiers
            if (e.r32(e.r32(G_GAME) + 0x1FE4) == 1) {
                const u32 mk = e.local_mark();
                const u32 msg = e.local(0x30);
                const u32 mm = call_i(e, ::game::exe::fn::mission::messagePowerup, msg, {i, it, 2, e.r32(e.r32(it + 8) + 4), 0});   // SessionMessage67
                call_v(e, ::game::exe::fn::mission::sendToAll, e.r32(G_GAME) + 0x1EF0, {mm, 0});
                e.w32(msg, ::game::exe::vtable::MessagePowerup);
                const u32 sp = e.r32(msg + 0x20);
                if (sp) {
                    const u32 pool = call_i(e, G_POOL_GET, 0, {});
                    call_v(e, G_POOL_RET, pool, {sp, e.r32(msg + 0x1C) + 1, 1});
                }
                e.w32(msg, ::game::exe::vtable::Message);
                e.local_release(mk);
            }
            if (e.r32(e.r32(it + 4) + 8) == 2) {
                for (u32 k = 0; k < 16; ++k) {
                    const u32 hp = s + 0x84 + 12 * k;
                    for (u32 m2 = e.r32(e.r32(hp)); m2 != e.r32(hp); m2 = e.r32(m2))
                        if (e.r32(m2 + 8) == it) e.w32(m2 + 8, 0);
                }
            }
            e.w32(e.r32(n + 4), e.r32(n));
            e.w32(e.r32(n) + 4, e.r32(n + 4));
            const u32 h = e.r32(n + 0x1C);
            u32 a = e.r32(h);
            e.w32(h, h);
            e.w32(e.r32(n + 0x1C) + 4, e.r32(n + 0x1C));
            e.w32(n + 0x20, 0);
            while (a != e.r32(n + 0x1C)) {
                const u32 nx = e.r32(a);
                call_v(e, G_FREE, 0, {a});
                a = nx;
            }
            call_v(e, G_FREE, 0, {e.r32(n + 0x1C)});
            e.w32(n + 0x1C, 0);
            call_v(e, G_FREE, 0, {n});
            e.w32(L + 8, e.r32(L + 8) - 1);
            const u32 app = e.r32(G_APP);
            if (app) {
                const u32 sc = e.r32(app + 0xC0);
                if (e.r8(sc + 5)) call_v(e, ::game::exe::fn::powerups::refresh, sc, {});   // HudPowerupManagerScreen_RebuildLists
            }
            return;
        }
    }
}

// ================================================================== WarningManager channel dispatch (shared steps)
// Every Dispatch*Channel: lock, clear flags +104/+105, NativeString name (Resize + memcpy from .rdata), ChannelIndex
// (980150, map<string,Channel> find-or-insert, stays in the exe), and when the channel has listeners ([ch+8]):
// condition objects (new 8 / new record) pushed into a local vector V (975EA0), WarningChannel_Evaluate(ch, V, R)
// (97B8C0) -> R = vector<NativeString> of Lua handler names; conditions deleted (vt0(1)); if R is not empty a
// LuaVariantVector of arguments is built (884Axx + 6EDF00) and MissionLuaHost_CallNamedThreadSafe (887E50) runs every
// name; flag +105 = 1. Then R strings / storage and V storage are freed and the lock released.
struct WmDisp {
    u32 S, V, R, tmp, var;
};
template <class E>
u32 wm_lock(E& e, u32 m) {
    const u32 cs = e.r32(m + 0x24);
    if (cs) {
        call_v(e, e.r32(IAT_ENTER_CS), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    return cs;
}
template <class E>
void wm_unlock(E& e, u32 cs) {
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        call_v(e, e.r32(IAT_LEAVE_CS), 0, {cs});
    }
}
template <class E>
WmDisp wm_disp_locals(E& e) {
    WmDisp d;
    d.S = e.local(8);
    d.V = e.local(16);   // std::vector {?, first +4, last +8, end +C}
    d.R = e.local(16);
    d.tmp = e.local(4);
    d.var = e.local(0x20);
    return d;
}
// name string -> channel (980150); the temp string is returned to the pool from the registers saved before the call
template <class E>
u32 wm_channel(E& e, u32 m, const WmDisp& d, u32 name, u32 nlen) {
    e.w32(d.S, 0);
    e.w32(d.S + 4, 0);
    call_v(e, G_STR_RESIZE, d.S, {nlen, 1});
    const u32 p = e.r32(d.S + 4), n = e.r32(d.S);
    if (p) call_v(e, G_MEMCPY, 0, {p, name, n + 1});
    const u32 ch = call_i(e, ::game::exe::fn::mission::listenersOf, m + 0xF8, {d.S});   // ChannelIndex
    if (p) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {p, n + 1, 1});
    }
    return ch;
}
template <class E>
void wm_vec_zero(E& e, u32 v) {
    e.w32(v + 4, 0);
    e.w32(v + 8, 0);
    e.w32(v + 12, 0);
}
template <class E>
void wm_cond_push(E& e, const WmDisp& d, u32 obj) {
    e.w32(d.tmp, obj);
    call_v(e, ::game::exe::fn::other::fn_975EA0, d.V, {d.tmp});   // vector<Condition*>::push_back
}
// new(8) {vt, u32 value}
template <class E>
void wm_cond_u32(E& e, const WmDisp& d, u32 vt, u32 v) {
    const u32 o = call_i(e, G_NEW, 0, {8});
    if (o) {
        e.w32(o, vt);
        e.w32(o + 4, v);
    }
    wm_cond_push(e, d, o);
}
// new(8) {D1AF24, u16 unit id = ent ? [ent+174] : 0} (only the low word of +4 is written)
template <class E>
void wm_cond_unit(E& e, const WmDisp& d, u32 ent) {
    const u32 o = call_i(e, G_NEW, 0, {8});
    if (o) {
        e.w32(o, ::game::exe::var::rdata::rdata_D1AF24);
        e.w16(o + 4, ent ? e.r16(ent + 0x174) : (u16)0);
    }
    wm_cond_push(e, d, o);
}
template <class E>
void wm_eval_and_free_conds(E& e, u32 m, u32 ch, const WmDisp& d) {
    wm_vec_zero(e, d.R);
    call_v(e, ::game::exe::fn::script::BSP_WarningChannel_Evaluate, m, {ch, d.V, d.R});   // WarningChannel_Evaluate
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
template <class E>
bool wm_results(E& e, const WmDisp& d) {
    const u32 f = e.r32(d.R + 4);
    return f && ((i32)(e.r32(d.R + 8) - f) >> 3) != 0;
}
template <class E>
u32 wm_args_new(E& e) {
    const u32 av = call_i(e, G_NEW, 0, {0xC});
    if (av) {
        e.w32(av, 0);
        e.w32(av + 4, 0);
        e.w32(av + 8, 0);
    }
    return av;
}
// variant constructor ctor (884A90 entity, 884A00 int, 884A30 bool, 884FC0 string) + push_back + destruct
template <class E>
void wm_arg(E& e, const WmDisp& d, u32 av, u32 ctor, u32 v) {
    call_v(e, ctor, d.var, {v});
    call_v(e, ::game::exe::fn::luaVariantVector::pushBack, av, {d.var});   // LuaVariantVector_PushBack
    call_v(e, ::game::exe::fn::other::variant_destruct_00884af0, d.var, {});     // variant_destruct
}
template <class E>
void wm_call_lua(E& e, u32 m, const WmDisp& d, u32 av) {
    for (u32 i = 0;; ++i) {
        const u32 f = e.r32(d.R + 4);
        if (!f || i >= (u32)((i32)(e.r32(d.R + 8) - f) >> 3)) break;
        call_v(e, ::game::exe::fn::menu::callLua, e.r32(e.r32(G_GAME) + 0x1A08), {0, f + 8 * i, av, 0, 0xFFFFFFFFu});
    }
    if (av) {
        call_v(e, ::game::exe::fn::script::BSP_LuaVariantVector_Resize, av, {0});            // LuaVariantVector_Resize(0)
        call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(av)});    // free (cdecl)
        call_v(e, G_FREE, 0, {av});
    }
    e.w8(m + 0x105, 1);
}
template <class E>
void wm_disp_cleanup(E& e, const WmDisp& d) {
    const u32 f = e.r32(d.R + 4);
    if (f) {
        const u32 l = e.r32(d.R + 8);
        for (u32 p = f; p != l; p += 8) {
            const u32 sp = e.r32(p + 4);
            if (sp) {
                const u32 pool = call_i(e, G_POOL_GET, 0, {});
                call_v(e, G_POOL_RET, pool, {sp, e.r32(p) + 1, 1});
            }
        }
        call_v(e, G_FREE, 0, {e.r32(d.R + 4)});
    }
    wm_vec_zero(e, d.R);
    const u32 v = e.r32(d.V + 4);
    if (v) call_v(e, G_FREE, 0, {v});
}

// 00984EB0 WarningManager_DispatchStockChannel(unit, int a2, int a3) ret 0Ch ("stock" name at CF86B8, len 5)
template <class E>
void wm_disp_stock_984eb0(E& e, u32 m, u32 a1, u32 a2, u32 a3) {
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel(e, m, d, ::game::exe::var::text::stock, 5);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        wm_cond_unit(e, d, a1);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, a2);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, a3);
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, a1);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, a2);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, a3);
            wm_call_lua(e, m, d, av);
        }
        wm_disp_cleanup(e, d);
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// 00983F50 WarningManager_DispatchZoneChannel(unit, const NativeString* zone, bool a3) ret 0Ch (name D1B884, len 4).
// Condition 2 = WarningEventRecord (new 0Ch, 96DC00 takes a NativeString BY VALUE: 426060 copy-constructs it in the
// argument slots; here in a local whose 2 dwords are then passed, the callee owns / frees it like in the exe).
template <class E>
void wm_disp_zone_983f50(E& e, u32 m, u32 a1, u32 a2, u32 a3) {
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    const u32 sv = e.local(8);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel(e, m, d, ::game::exe::var::text::zone, 4);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        wm_cond_unit(e, d, a1);
        const u32 o = call_i(e, G_NEW, 0, {0xC});
        u32 rec = 0;
        if (o) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_CopyConstruct, sv, {a2});                                   // NativeString_CopyConstruct
            rec = call_i(e, ::game::exe::fn::other::BSP_WarningEventRecord_Construct, o, {e.r32(sv), e.r32(sv + 4)});        // WarningEventRecord_Construct(str)
        }
        wm_cond_push(e, d, rec);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF34, a3 & 0xFF);
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, a1);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_string_00884fc0, a2);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_bool_00884a30, a3);
            wm_call_lua(e, m, d, av);
        }
        wm_disp_cleanup(e, d);
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// 00982120 WarningManager_DispatchExitZoneChannel(unit, bool a2) ret 8 (name D19074, len 8). ent = unit->vt140()
// (the exe overwrites arg 1 with it). After the channel: local-side ExitZoneWarning (975340) reported when the unit
// is live/eligible, not yet warned (byte map +D4, 77EDF0) and belongs to the local player.
template <class E>
void wm_disp_exit_zone_982120(E& e, u32 m, u32 a1, u32 a2) {
    const u32 cs = wm_lock(e, m);
    const u32 ent = call_i(e, vfn(e, a1, 0x140), a1, {});
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel(e, m, d, ::game::exe::var::text::exitzone, 8);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        wm_cond_unit(e, d, ent);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF34, a2 & 0xFF);
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, ent);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_bool_00884a30, a2);
            wm_call_lua(e, m, d, av);
        }
        wm_disp_cleanup(e, d);
    }
    if (e.r8(m + 0x104) == 0 && e.r8(m + 0xD0) == 0) {
        const i32 ls = (i32)e.r32(e.r32(G_GAME) + 0x18EC);
        if (ls >= 0 && ls <= 7 && e.rf(G_TIME) > 4.0f && e.r8(ent + 0x5C) != 0 && e.r8(ent + 0x5D) == 0 &&
            e.r8(ent + 0x60) == 0 && e.r8(ent + 0x5E) == 0) {
            const u32 slot = e.local(4);
            e.w32(slot, ent);
            const u32 p = call_i(e, ::game::exe::fn::role::toBeShown, m + 0xD4, {slot});   // map<Unit*, u8>::operator[]
            if (e.r8(p) == 0) {
                const u32 g = e.r32(G_GAME);
                const u32 pl = e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC));
                if (e.r32(ent + 0x54) == e.r32(pl + 0x28) && (a2 & 0xFF) == 0) {
                    const u32 o = call_i(e, G_NEW, 0, {0x84});
                    const u32 w = o ? call_i(e, ::game::exe::fn::other::BSP_ExitZoneWarning_Construct, o, {ent, 0}) : 0u;   // ExitZoneWarning_Construct
                    call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});                                 // Report
                }
            }
        }
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// 00983780 WarningManager_DispatchFireChannel(unit, float amount) ret 8 (name CE6798 "fire", len 4)
// 009832F0 WarningManager_DispatchLeakChannel(unit, float amount) ret 8 (name D0054C, len 4) - same code.
// Tail: EntityWarning (974150, id = channel name) reported for the local player's own unit (vt5C(0F) -> [unit+9D4]
// == [E188D8], else unit == [E188D8]).
template <class E>
void wm_disp_fire_983780(E& e, u32 m, u32 a1, u32 a2, u32 name) {
    const u32 cs = wm_lock(e, m);
    const u32 mk = e.local_mark();
    const WmDisp d = wm_disp_locals(e);
    e.w8(m + 0x104, 0);
    e.w8(m + 0x105, 0);
    const u32 ch = wm_channel(e, m, d, name, 4);
    if (e.r32(ch + 8)) {
        wm_vec_zero(e, d.V);
        wm_cond_unit(e, d, a1);
        wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF3C, a2);   // movss copy: exact bits
        wm_eval_and_free_conds(e, m, ch, d);
        if (wm_results(e, d)) {
            const u32 av = wm_args_new(e);
            wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, a1);
            wm_arg(e, d, av, ::game::exe::fn::mixed::variant_construct_number, fcopy(a2));   // FLD/FSTP dword: sNaN quiet
            wm_call_lua(e, m, d, av);
        }
        wm_disp_cleanup(e, d);
    }
    if (e.r8(m + 0x104) == 0 && e.r8(m + 0xD0) == 0) {
        const i32 ls = (i32)e.r32(e.r32(G_GAME) + 0x18EC);
        if (ls >= 0 && ls <= 7 && e.rf(G_TIME) > 4.0f && e.r8(a1 + 0x5C) != 0 && e.r8(a1 + 0x5D) == 0 &&
            e.r8(a1 + 0x60) == 0 && e.r8(a1 + 0x5E) == 0) {
            const u32 slot = e.local(4);
            e.w32(slot, a1);
            const u32 p = call_i(e, ::game::exe::fn::role::toBeShown, m + 0xD4, {slot});
            if (e.r8(p) == 0) {
                bool mine;
                if (call_i(e, vfn(e, a1, 0x5C), a1, {0xF}) & 0xFF) mine = e.r32(a1 + 0x9D4) == e.r32(::game::exe::var::playerObject);
                else mine = a1 == e.r32(::game::exe::var::playerObject);
                if (mine) {
                    const u32 o = call_i(e, G_NEW, 0, {0x84});
                    u32 w = 0;
                    const u32 str = e.local(8);
                    if (o) {
                        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {name});              // NativeString_Assign
                        w = call_i(e, ::game::exe::fn::other::BSP_EntityWarning_ConstructWithId, o, {a1, str});         // EntityWarning_ConstructWithId
                    }
                    call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});
                    if (o && e.r32(str + 4)) {
                        const u32 pool = call_i(e, G_POOL_GET, 0, {});
                        call_v(e, G_POOL_RET, pool, {e.r32(str + 4), e.r32(str) + 1, 1});
                    }
                }
            }
        }
    }
    e.local_release(mk);
    wm_unlock(e, cs);
}

// ================================================================== Spawn
// 0094C490 SpawnManager_DrainOneRequest (ret 0; called every frame by 94C8F0). Throttle: return while
// GlobalConfig[+2DC] + mgr[+C] > now. Pick the first queued request whose side is an active, non-pending participant
// (else the head), erase it (9439B0), solve placement (94A140); unsolved -> requeue (9478B0); solved -> net spawn
// message (session host, game mode <= 3), scoring (90EB80 / 913AB0 awards for kinds 0F / 6 when the side is a remote
// human or the request is named CF6B78), member callback [+C4](ecx = side, edx = member, [+C8]), destroy + free.
template <class R, class E>
void spawn_drain_94c490_t(E& e, u32 s) {
    if (e.r32(s + 8) == 0) return;
    if (e.r32(G_GAME) == 0) return;
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 2) return;
    const float t = fbits(fcopy(e.r32(G_TIME)));
    const u32 cfg = call_i(e, ::game::exe::fn::score::settings, 0, {});   // GlobalConfig_GetSingleton
    const double sum = xadd<R>((double)e.rf(cfg + 0x2DC), (double)e.rf(s + 0xC));
    if (sum > (double)t) return;
    const u32 mk = e.local_mark();
    const u32 rslot = e.local(16), it2 = e.local(16), out = e.local(8), msg = e.local(0x60);
    u32 node = 0;
    if (e.r32(s + 8) > 1) {
        for (u32 n = e.r32(e.r32(s + 4)); n != e.r32(s + 4); n = e.r32(n)) {
            const i32 side = (i32)e.r32(e.r32(n + 8) + 0x80);
            if (side < 0) continue;
            const u32 p = e.r32(e.r32(G_GAME) + 0x18CC + 4 * (u32)side);
            if (e.r8(p + 8) != 0 && e.r8(p + 9) == 0) {
                node = n;
                break;
            }
        }
    }
    if (!node) node = e.r32(e.r32(s + 4));
    const u32 r = e.r32(node + 8);
    e.w32(rslot, r);
    call_v(e, ::game::exe::fn::scene::fn_9439B0, s, {out, s, node});   // list::erase(out, {cont, node})
    e.w32(s + 0xC, e.r32(G_TIME));
    call_v(e, ::game::exe::fn::other::BSP_SpawnRequest_SolvePlacement, r, {});                // SpawnRequest_SolvePlacement
    if (e.r8(r + 0xC0) == 0 && !spawn_ending::lookFurther(e, r)) {        // ours: the game waited for ever
        call_v(e, ::game::exe::fn::mission::SpawnManager_RequeueRequest, s, {rslot});       // RequeueRequest(&r)
        e.local_release(mk);
        return;
    }
    {
        const u32 g = e.r32(G_GAME);
        if (e.r32(g + 0x1FE4) == 1 && e.r8(g + 0x218C) == 0 && call_i(e, ::game::exe::fn::session::gameMode, g, {}) <= 3) {
            const u32 va = rslot, vb = it2;   // two std::vector locals {?, first, last, end}
            wm_vec_zero(e, va);
            wm_vec_zero(e, vb);
            call_v(e, ::game::exe::fn::other::spawn_message_construct_00947bc0, msg, {e.r32(r + 0x80), va, 0, 0, vb, vb, 0});   // spawn_message_construct
            e.w32(msg + 0x58, e.r32(r + 0x7C));
            call_v(e, ::game::exe::fn::mission::sendToAll, e.r32(G_GAME) + 0x1EF0, {msg, 0});
            call_v(e, ::game::exe::fn::network::BSP_SessionMessage66_Destroy, msg, {});   // SessionMessage66_Destroy
            call_v(e, ::game::exe::fn::other::fn_41CB90, vb, {});
            call_v(e, 0x944370, va, {});
        }
    }
    u32 human = 0;
    {
        const u32 g = e.r32(G_GAME);
        const i32 side = (i32)e.r32(r + 0x80);
        if (side >= 0 && side <= 7 && e.r32(g + 0x18EC) != (u32)side &&
            (call_i(e, ::game::exe::fn::mission::ParticipantSlot_IsOccupiedHuman, e.r32(g + 0x18CC + 4 * (u32)side), {}) & 0xFF))
            human = 1;
    }
    const u32 list = r + 0xCC;
    if ((call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, r + 0x84, {::game::exe::var::text::supportmanager}) & 0xFF) == 0 && !human) {
        const u32 p = call_i(e, ::game::exe::fn::menu::fn_644290, list, {0});
        const u32 c = e.r32(p);
        const u32 side = e.r32(r + 0x80);
        call_v(e, ::game::exe::fn::script::BSP_MissionScoring_CountUnitEvent, e.r32(e.r32(G_GAME) + 0x21A0), {side, c, 1});   // MissionScoring_CountUnitEvent
    } else {
        u32 c = e.r32(call_i(e, ::game::exe::fn::mission::function_941370, r, {0}));
        if (call_i(e, vfn(e, c, 0x18), c, {0xF}) & 0xFF) {
            const u32 side = e.r32(r + 0x80);
            call_v(e, ::game::exe::fn::script::BSP_MissionScoring_SpawnAwards, e.r32(e.r32(G_GAME) + 0x21A0), {side, 0xF});   // SpawnAwards
        } else {
            c = e.r32(call_i(e, ::game::exe::fn::mission::function_941370, r, {0}));
            if (call_i(e, vfn(e, c, 0x18), c, {6}) & 0xFF) {
                const u32 side = e.r32(r + 0x80);
                call_v(e, ::game::exe::fn::script::BSP_MissionScoring_SpawnAwards, e.r32(e.r32(G_GAME) + 0x21A0), {side, 6});
            }
        }
        const u32 p = call_i(e, ::game::exe::fn::menu::fn_644290, list, {0});
        const u32 cc = e.r32(p);
        const u32 side = e.r32(r + 0x80);
        call_v(e, ::game::exe::fn::script::BSP_MissionScoring_CountUnitEvent, e.r32(e.r32(G_GAME) + 0x21A0), {side, cc, 0});
    }
    if (e.r32(r + 0xC4) != 0) {
        call_v(e, ::game::exe::fn::mission::function_645C40, list, {rslot});   // begin -> checked iterator {cont, ptr}
        call_v(e, ::game::exe::fn::mission::function_645C70, list, {it2});     // end
        const u32 endp = e.r32(it2 + 4);
        for (u32 q = e.r32(rslot + 4); q != endp; q += 4) {
            const u32 a[1] = {e.r32(r + 0xC8)};
            const u32 cb = e.r32(r + 0xC4);
            e.call(cb, e.r32(r + 0x80), a, 1, RET_VOID, e.r32(q));   // fastcall(side, member, ctx), callee pops 4
        }
    }
    call_v(e, ::game::exe::fn::other::spawn_request_destroy_00948bb0, r, {});   // spawn_request_destroy
    call_v(e, G_FREE, 0, {r});
    e.local_release(mk);
}
template <class E>
void spawn_drain_94c490(E& e, u32 s) {
    if (pc_mode() == PC53) spawn_drain_94c490_t<double>(e, s); else spawn_drain_94c490_t<float>(e, s);
}

// 009420A0 SpawnMember_SeedPropertyBag(bool a1) ret 4: ScenePropertyBag_AddIntProperty (8F3710) on [s+C]
template <class E>
void spawn_seed_bag_9420a0(E& e, u32 s, u32 a1) {
    call_v(e, ::game::exe::fn::bag::addInt, e.r32(s + 0xC), {::game::exe::var::planes::nameParty, a1});
    call_v(e, ::game::exe::fn::bag::addInt, e.r32(s + 0xC), {::game::exe::var::planes::nameRace, a1 ? 1u : 2u});
    const u32 v = e.r32(e.r32(G_GAME) + 0x1FE4) != 0 ? 3u : 1u;
    call_v(e, ::game::exe::fn::bag::addInt, e.r32(s + 0xC), {::game::exe::var::planes::nameSkill, v});
    call_v(e, ::game::exe::fn::bag::addInt, e.r32(s + 0xC), {::game::exe::var::planes::nameOwnerPlayer, 9});
    call_v(e, ::game::exe::fn::bag::addInt, e.r32(s + 0xC), {::game::exe::var::text::Behaviour, 1});
    const u32 o = e.r32(s);
    if (o) {
        const u32 x = e.r32(o + 0x70);
        call_v(e, ::game::exe::fn::bag::addInt, e.r32(s + 0xC), {::game::exe::var::planes::nameType, x});
    }
}

// 0097BBC0 WarningEscapeSection_Construct -> eax = self: {0, 0, std::map (head from 485F50, red/black sentinel)}
template <class E>
u32 escape_section_ctor_97bbc0(E& e, u32 s) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    const u32 h = call_i(e, ::game::exe::fn::other::STL_TrafficStringTree_Allocate_00485f50, s + 8, {});   // tree _Buynode (head)
    e.w32(s + 0xC, h);
    e.w8(h + 0x1D, 1);                               // _Isnil
    e.w32(e.r32(s + 0xC) + 4, e.r32(s + 0xC));
    e.w32(e.r32(s + 0xC), e.r32(s + 0xC));
    e.w32(e.r32(s + 0xC) + 8, e.r32(s + 0xC));
    e.w32(s + 0x10, 0);
    return s;
}

}  // namespace mr

#include "mr_rules3.h"
