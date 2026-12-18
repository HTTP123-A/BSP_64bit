// mr_rules4_hit.h - mission_rules port, turn 4 part "hit" (port_mission_rules_1211 luot 4, 11/12/2026). CHUA THU trong game.
// 00988510 WarningManager_DispatchHitChannel, translated from the capstone listing asm/00988510_*.asm (bsp_vanilla.exe ==
// bsp_hybrid.exe bytes). Same rules as mr_rules.h..3.h: template<class E>, children stay in the exe (e.call in exe order
// with exe arguments), x87 -> template R (PC24 float / PC53 double) chosen from pc_mode().
// Exe stack frame (E = esp after the 4 register pushes): +10 m+F8 / cond tmp 2, +17 attacker-side-is-local, +18 cond tmp
// 1, +1C m, +20 kind / float, +24 NativeString S, +2C attacker, +30 ordnance (a2+4 vt108), +34 ent, +38 cs, +3C / +4C
// vectors V,R (roles swapped in channel 2), +5C variant / session message, +78 +84 floats / keys, +7C dead arg of
// 432050, +80 kind, +88 shooter, +8C shooter side, +90 guard {CE37FC, cs}, +98 friendly-fire byte, +9C O
// (ObserverMember9348, 1Ah bytes), +B8 relation.
#pragma once
#include "mr_rules.h"

namespace mr {

struct HitCtx {
    u32 m, a1, a2, ent, shooter, ord, att, kind, side, rel;
    u32 f78, f84, f20;   // float bits [a2+48], [a2+4C], [a2+50]
    u32 O, S, sv;        // locals
    u8 ff, loc;          // [E+98] (low byte only, upper bytes are stack garbage in the exe), [E+17]
};

template <class E>
inline bool hit_kind(E& e, u32 o, u32 k) {   // o->vt5C(k) -> al
    return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0;
}

// new(8) {D1AF3C, float bits} (movss copy, exact)
template <class E>
void hit_cond_f(E& e, const WmDisp& d, u32 bits) { wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF3C, bits); }

// new(8) HitChannelShipKey(ent) (968060, returns this)
template <class E>
void hit_cond_key(E& e, const WmDisp& d, u32 ent) {
    const u32 o = call_i(e, G_NEW, 0, {8});
    wm_cond_push(e, d, o ? call_i(e, ::game::exe::fn::ships::HitChannelShipKey_Construct, o, {ent}) : 0u);
}

// One "hit" channel body (twice in 988510: 988AF4 and 9890C9). Conditions: ShipKey(ent), ShipKey(shooter), unit id
// word of O, WarningEventRecord(kind name), {D1AF2C side}, 3 floats; Lua args (ent, shooter, attacker, string kind
// name, int side, 3 numbers). Cleanup: 432050(ecx = R.first, edx = R.last, &R, dead) + free, R zeroed, S to the pool,
// V storage freed. Dead stack arg of 432050 = [E+7C]: channel 1 = the copy-construct slot (stack) when the record was
// allocated (else stack garbage), channel 2 = the record allocation itself.
template <class E>
void hit_channel_body(E& e, const HitCtx& c, u32 ch, const WmDisp& d, bool second) {
    wm_vec_zero(e, d.V);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, c.S, {e.r32(::game::exe::var::shotKindNames + 4 * c.kind)});   // S = ordnance kind name
    hit_cond_key(e, d, c.ent);
    hit_cond_key(e, d, c.shooter);
    {
        const u32 o = call_i(e, G_NEW, 0, {8});
        if (o) {
            e.w32(o, ::game::exe::var::rdata::rdata_D1AF24);
            e.w16(o + 4, e.r16(c.O + 0x18));
        }
        wm_cond_push(e, d, o);
    }
    u32 dead = 0;
    {
        const u32 o = call_i(e, G_NEW, 0, {0xC});
        u32 rec = 0;
        if (second) dead = o;
        if (o) {
            if (!second) dead = c.sv;
            call_v(e, ::game::exe::fn::other::BSP_NativeString_CopyConstruct, c.sv, {c.S});                               // NativeString_CopyConstruct (by value)
            rec = call_i(e, ::game::exe::fn::other::BSP_WarningEventRecord_Construct, o, {e.r32(c.sv), e.r32(c.sv + 4)});    // WarningEventRecord_Construct
        }
        wm_cond_push(e, d, rec);
    }
    wm_cond_u32(e, d, ::game::exe::var::rdata::rdata_D1AF2C, c.side);
    hit_cond_f(e, d, c.f78);
    hit_cond_f(e, d, c.f84);
    hit_cond_f(e, d, c.f20);
    wm_eval_and_free_conds(e, c.m, ch, d);
    if (wm_results(e, d)) {
        const u32 av = wm_args_new(e);
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, c.ent);
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, c.shooter);
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_entity_00884a90, c.att);
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_string_00884fc0, c.S);
        wm_arg(e, d, av, ::game::exe::fn::other::variant_construct_int_00884a00, c.side);
        wm_arg(e, d, av, ::game::exe::fn::mixed::variant_construct_number, fcopy(c.f78));   // FLD/FSTP dword copy
        wm_arg(e, d, av, ::game::exe::fn::mixed::variant_construct_number, fcopy(c.f84));
        wm_arg(e, d, av, ::game::exe::fn::mixed::variant_construct_number, fcopy(c.f20));
        wm_call_lua(e, c.m, d, av);                 // + byte [m+105] = 1
    }
    const u32 f = e.r32(d.R + 4);
    if (f) {
        call_x(e, ::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, f, e.r32(d.R + 8), {d.R, dead}, RET_VOID);   // NativeStringRange_Destroy
        call_v(e, G_FREE, 0, {e.r32(d.R + 4)});
    }
    wm_vec_zero(e, d.R);
    str_free(e, c.S);
    const u32 v = e.r32(d.V + 4);
    if (v) call_v(e, G_FREE, 0, {v});
}

// S = "hit" (D1B438), flags +104/+105 cleared, channel index, S back to the pool (not reset: the body constructs it again)
template <class E>
u32 hit_channel(E& e, const HitCtx& c) {
    e.w8(c.m + 0x104, 0);
    e.w8(c.m + 0x105, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, c.S, {::game::exe::var::text::hit});
    const u32 ch = call_i(e, ::game::exe::fn::mission::listenersOf, c.m + 0xF8, {c.S});   // ChannelIndex
    str_free(e, c.S);
    return ch;
}

// 988891..98890A: own-hit throttle (x87 [m+4+4*side] + 0.5 < t) then SessionMessageE5 to the side's peer
template <class R, class E>
void hit_net_feedback(E& e, const HitCtx& c, u32 msg) {
    const u32 g = e.r32(G_GAME);
    const u32 slot = e.r32(g + 0x18CC + 4 * c.side);
    if ((call_i(e, ::game::exe::fn::other::BSP_ParticipantSlot_IsActive, slot, {}) & 0xFF) == 0 || e.r32(slot + 0x50) == 0) return;
    const double lim = xadd<R>((double)e.rf(c.m + 4 * c.side + 4), 0.5);
    if (!((double)e.rf(G_TIME) > lim)) return;
    const u32 b = e.rf(c.a2 + 0x48) > 0.0f ? 1u : 0u;
    const u32 sm = call_i(e, ::game::exe::fn::network::SessionMessageE5_Construct, msg, {b, c.ff});   // SessionMessageE5_Construct
    const u32 g2 = e.r32(G_GAME);
    call_v(e, ::game::exe::fn::mission::sendToPeer, g2 + 0x1EF0, {e.r32(e.r32(g2 + 0x18CC + 4 * c.side) + 0x50), sm});
    e.w32(c.m + 4 * c.side + 4, e.r32(G_TIME));   // movss copy
}

// 988778..98890A: hit feedback for the local side (96EF60) or a net message to the shooter's side
template <class R, class E>
void hit_feedback(E& e, const HitCtx& c, u32 msg) {
    if (c.side > 7 || c.att == 0 || e.r32(c.att + 0x1AC) > 7) return;
    if (e.r32(c.a2 + 0x34) == 0xFFFFFFFFu && !(e.rf(c.a2 + 0x48) > 0.0f)) return;
    const u32 g = e.r32(G_GAME);
    const bool local = (e.r32(g + 0x1FE4) == 0 && c.att == e.r32(::game::exe::var::playerObject)) || c.side == e.r32(g + 0x18EC);
    if (local) {
        const u32 w = e.r32(c.a2 + 4);
        if (hit_kind(e, w, 0x32) && e.rf(c.a2 + 0x24) == 0.0f) return;   // ucomiss/lahf/jnp: ordered equal
        call_v(e, ::game::exe::fn::other::BSP_WarningManager_ReportHitFeedback, c.m, {e.rf(c.a2 + 0x48) > 0.0f ? 1u : 0u, c.ff});   // ReportHitFeedback
        return;
    }
    const u32 cat = call_i(e, ::game::exe::fn::mission::weaponSlot, e.r32(c.ord + 4), {});   // OrdnanceKind_ToCategory
    if (e.r32(c.att + 4 * cat + 0x1AC) != c.side) {
        if (!hit_kind(e, c.att, 0xF)) return;
        if (e.r32(e.r32(c.ord + 4) + 8) != 2) return;
    }
    hit_net_feedback<R>(e, c, msg);
}

// 989604..989992 tail: local HitWarning (974C70, new 88h) reported when the hit unit is live, the local side detects it
// (level >= 2), the per-unit throttle (975C40 map +15C, t + 2.0 written back) allows it and the relation / owner tests
// pass; for a unit of another (active, single-unit) side a SessionMessageE6 is sent first. Returns true = guard exit.
template <class R, class E>
bool hit_tail(E& e, const HitCtx& c, u32 msg) {
    const u32 m = c.m, a1 = c.a1;
    if (e.r8(m + 0xD0) != 0) return false;
    {
        const u32 g = e.r32(G_GAME);
        const i32 ls = (i32)e.r32(g + 0x18EC);
        if (ls < 0 || ls > 7) return false;
    }
    if (!(e.rf(G_TIME) > 4.0f)) return false;
    if (e.r8(a1 + 0x5C) == 0 || e.r8(a1 + 0x5D) != 0 || e.r8(a1 + 0x60) != 0 || e.r8(a1 + 0x5E) != 0) return false;
    const u32 key = e.local(4);
    e.w32(key, a1);
    if (!c.ff) {
        const u32 p = call_i(e, ::game::exe::fn::role::toBeShown, m + 0xD4, {key});   // map<Unit*, u8>::operator[]
        if (e.r8(p) != 0) return false;
    }
    {
        const u32 g = e.r32(G_GAME);
        const u32 rs = e.r32(e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC)) + 0x28);
        const u32 sl = rs * 0x34 + a1 + 0x1E8;
        const i32 lvl = (i32)(e.r8(sl + 0x10) ? e.r32(sl + 8) : e.r32(sl + 4));
        if (lvl < 2) return false;
    }
    {
        const u32 pc = call_i(e, ::game::exe::fn::mission::quietUntil, m + 0x15C, {key});   // map<Unit*, float>::operator[]
        const float t = e.rf(G_TIME);
        const bool hold = e.rf(pc) > t && c.loc == 0;
        e.wf(pc, (float)xadd<R>((double)t, 2.0));
        if (hold) return false;
    }
    bool own = false;   // attacker is a local-side unit of kind 18h (ordnance owner vt5C(2Ah))
    if (c.ord && hit_kind(e, e.r32(c.ord + 0xCC), 0x2A))
        own = c.att && hit_kind(e, c.att, 0x18) && (call_i(e, ::game::exe::fn::scene::Entity_IsLocalSide, c.att, {}) & 0xFF);   // Entity_IsLocalSide
    u32 X = a1;
    if (c.rel == 0) {
        if (c.loc == 0) {
            if (c.att) {
                const u32 g = e.r32(G_GAME);
                if (e.r32(c.att + 0x54) == e.r32(e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC)) + 0x28)) return true;
            }
            if (hit_kind(e, a1, 0xF) && (i32)e.r32(e.r32(a1 + 0x9D4) + 0x3CC) < 2) return true;
        } else {
            if (call_i(e, ::game::exe::fn::other::BSP_Unit_IsCurrentPlayerUnit, a1, {}) & 0xFF) return true;   // Unit_IsCurrentPlayerUnit
        }
        X = c.ent;
    } else if (c.rel == 1) {
        if (!own) return true;
    } else if (c.rel == 2) {
        return true;
    }
    if (!c.ff) {
        if ((call_i(e, ::game::exe::fn::scene::WarningManager_IsEntityReportable, m, {X}) & 0xFF) == 0) return true;   // WarningManager_IsEntityReportable
    } else {
        if ((call_i(e, ::game::exe::fn::mission::Unit_IsActiveForHitChannel, m, {X}) & 0xFF) == 0) return true;   // Unit_IsActiveForHitChannel
    }
    {
        const u32 ls = e.r32(e.r32(G_GAME) + 0x18EC);
        const u32 us = e.r32(X + 0x180);
        if (hit_kind(e, X, 0x1C) && us != ls) {
            if (us > 7) return true;
            const u32 gb = e.r32(G_GAME);
            u32 code = 0;
            bool send = true;
            if (e.r32(X + 0x78C) == 0) {
                code = 2;
            } else if (e.r32(X + 0x180) == ls) {
                code = 0;
            } else {
                u32 n = e.r32(e.r32(gb + 0x19CC) + 0x16C), cnt = 0;
                if (n == 0) send = false;
                for (; n; n = e.r32(n + 4))
                    if (e.r32(e.r32(n + 8) + 0x180) == us) ++cnt;
                if (cnt != 1) send = false;
                code = 1;
            }
            if (send) {
                const u32 slot = e.r32(gb + 0x18CC + 4 * us);
                if ((call_i(e, ::game::exe::fn::other::BSP_ParticipantSlot_IsActive, slot, {}) & 0xFF) && e.r32(slot + 0x50)) {
                    const u32 sm = call_i(e, ::game::exe::fn::network::SessionMessageE6_Construct, msg, {code});   // SessionMessageE6_Construct
                    const u32 g2 = e.r32(G_GAME);
                    call_v(e, ::game::exe::fn::mission::sendToPeer, g2 + 0x1EF0, {e.r32(e.r32(g2 + 0x18CC + 4 * us) + 0x50), sm});
                }
            }
        }
    }
    const u32 o = call_i(e, G_NEW, 0, {0x88});
    const u32 w = o ? call_i(e, ::game::exe::fn::other::BSP_HitWarning_Construct, o, {X, c.a2, c.ff}) : 0u;   // HitWarning_Construct
    call_v(e, ::game::exe::fn::mission::reportWarning, m, {w});                                      // WarningManager_Report
    return true;
}

// 00988510 WarningManager_DispatchHitChannel(Unit* unit, HitInfo* hit) ret 8.
// ent = unit->vt140() (none -> return). Locked: shooter ([hit], vt5C(1Eh)), ordnance ([hit+4] vt108), attacker /
// kind (0x11 for an aircraft with fuel/ammo or vt5C(17h), else ordnance class +8 and its owner +AC), observer O on the
// ordnance attribution (+98), relation (803CE0) and the friendly-fire byte; hit feedback / net message; the
// (ent, attacker, kind) cooldown (9882F0 / 97EFA0 / 499030 nested maps, x87 t + 2.0 or 1e-4 for kinds 8..F, 12h, 13h,
// +1e-4 when ent is in the set +1A4); channel "hit" for the hit, then (unless +104/+105) for O's target repointed to
// its vt140; tail = local HitWarning. Exits: inline unlock (EXIT_A) or the guard object dtor 411EE0 (EXIT_B).
template <class R, class E>
void wm_disp_hit_988510_t(E& e, u32 m, u32 a1, u32 a2) {
    HitCtx c{};
    c.m = m;
    c.a1 = a1;
    c.a2 = a2;
    c.ent = call_i(e, vfn(e, a1, 0x140), a1, {});
    if (c.ent == 0) return;
    const u32 mk = e.local_mark();
    const u32 guard = e.local(8);
    const u32 cs = wm_lock(e, m);
    e.w32(guard, ::game::exe::var::rdata::rdata_CE37FC);
    e.w32(guard + 4, cs);
    if (!hit_kind(e, c.ent, 2)) c.ent = 0;   // neg al / sbb / and
    call_i(e, vfn(e, c.ent, 0x5C), c.ent, {0x18});   // result unused by the exe (null ent faults there too)
    {
        const u32 s = e.r32(a2);
        if (s && s != c.ent && hit_kind(e, s, 0x1E)) c.shooter = e.r32(a2);
    }
    {
        const u32 w = e.r32(a2 + 4);
        c.ord = w ? call_i(e, vfn(e, w, 0x108), w, {}) : 0u;
    }
    bool bl = false;
    {
        const u32 w = e.r32(a2 + 4);
        if (w && hit_kind(e, w, 6)) {
            const u32 p = e.r32(w + 0x538);
            if (e.rf(p + 0x510) > 0.0f || e.rf(p + 0x514) > 0.0f) {
                c.att = e.r32(a2 + 4);
                c.kind = 0x11;
                bl = true;
            }
        }
    }
    {
        const u32 w = e.r32(a2 + 4);
        if (w && hit_kind(e, w, 0x17)) {
            c.att = e.r32(a2 + 4);
            c.kind = 0x11;
        } else if (!bl) {
            if (c.ord == 0) {
                c.kind = 0;
                c.att = 0;
            } else {
                c.kind = e.r32(e.r32(c.ord + 4) + 8);
                const u32 s = e.r32(c.ord + 0xAC);
                c.att = (s && hit_kind(e, s, 2)) ? s : 0u;
            }
        }
    }
    const WmDisp d = wm_disp_locals(e);
    c.S = d.S;
    c.O = e.local(0x20);
    c.sv = e.local(8);
    const u32 msg = d.var;   // exe: the session message and the variants share E+5C
    e.w32(c.O + 4, 0);
    e.w32(c.O + 8, 0);
    e.w32(c.O + 0xC, 0);
    e.w32(c.O + 0x14, 0);
    e.w8(c.O + 0x10, 1);
    e.w32(c.O, ::game::exe::vtable::TargetWatcher);
    e.w16(c.O + 0x18, 0);
    if (c.ord) {
        call_v(e, ::game::exe::fn::ships::AttributionRef_Assign, c.O, {c.ord + 0x98});   // AttributionRef_Assign
        c.side = e.r32(c.ord + 0x1C);
    } else {
        c.side = 0xFFFFFFFFu;
    }
    {
        const u32 g = e.r32(G_GAME);
        c.loc = c.ord ? (e.r32(c.ord + 0x1C) == e.r32(g + 0x18EC) ? 1 : 0) : 0;
        c.rel = call_x(e, ::game::exe::fn::side::relation, e.r32(e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC)) + 0x28), a1, {});
        c.ff = (c.loc && c.rel == 0) ? 1 : 0;
    }
    hit_feedback<R>(e, c, msg);
    bool exitB = false;
    // cooldown map [m+168][ent][attacker][kind] (float* -> next allowed time)
    {
        const u32 k20 = e.local(4), k78 = e.local(4), k84 = e.local(4), kent = e.local(4);
        e.w32(k20, c.kind);
        e.w32(k78, c.ent);
        e.w32(k84, c.att);
        e.w32(kent, c.ent);
        const u32 p1 = call_i(e, ::game::exe::fn::mission::fn_9882F0, m + 0x168, {k78});
        const u32 p2 = call_i(e, ::game::exe::fn::mission::fn_97EFA0, p1, {k84});
        const u32 pf = call_i(e, ::game::exe::fn::shared::fn_499030, p2, {k20});
        const float t = e.rf(G_TIME);
        if (e.rf(pf) > t) goto exit_a;
        u32 db = 0x40000000u;   // 2.0f (CE3958)
        if (c.ord) {
            const u32 k = e.r32(e.r32(c.ord + 4) + 8);
            if ((k >= 8 && k <= 0xF) || k == 0x12 || k == 0x13) db = ::game::exe::floatBits(0.0001f);   // 1e-4f (CE3C68)
        }
        e.wf(pf, (float)xadd<R>((double)t, (double)fbits(db)));
        if (e.r32(m + 0x1AC)) {
            const u32 head = e.r32(m + 0x1A8);
            const u32 it = call_i(e, ::game::exe::fn::script::removeFromArrowsCall, m + 0x1A4, {c.S, kent});   // set<Unit*>::find -> iterator (in S)
            const u32 ic = e.r32(it);
            if (ic == 0 || ic != m + 0x1A4) invalid_param(e);
            if (e.r32(it + 4) != head)
                e.wf(pf, (float)xadd<R>((double)e.rf(G_TIME), (double)fbits(::game::exe::floatBits(0.0001f))));   // qword D7A268
        }
    }
    c.f78 = e.r32(a2 + 0x48);
    c.f84 = e.r32(a2 + 0x4C);
    c.f20 = e.r32(a2 + 0x50);
    {
        const u32 ch = hit_channel(e, c);
        if (e.r32(ch + 8)) hit_channel_body(e, c, ch, d, false);
    }
    if (e.r8(m + 0x104) != 0) goto exit_a;
    if (e.r8(m + 0x105) == 0 && e.r32(c.O + 0x14) != 0) {
        const u32 t = e.r32(c.O + 0x14);
        if (hit_kind(e, t, 0xF)) {
            const u32 t2 = e.r32(c.O + 0x14);
            const u32 att = call_i(e, vfn(e, t2, 0x140), t2, {});
            call_v(e, ::game::exe::fn::mission::AttackerHandle_Repoint, c.O, {att});   // AttackerHandle_Repoint
            const u32 ch2 = hit_channel(e, c);
            if (e.r32(ch2 + 8)) hit_channel_body(e, c, ch2, d, true);
            if (e.r8(m + 0x104) != 0) goto exit_a;
        }
    }
    exitB = hit_tail<R>(e, c, msg);
    if (exitB) {
        call_v(e, ::game::exe::fn::director::destructTargetWatcher, c.O, {});    // ObserverMember9348_Destruct
        call_v(e, ::game::exe::fn::app::BSP_SystemSingletonGuard_Destroy, guard, {});  // SystemSingletonGuard_Destroy (unlock)
        e.local_release(mk);
        return;
    }
exit_a:
    call_v(e, ::game::exe::fn::director::destructTargetWatcher, c.O, {});
    wm_unlock(e, cs);
    e.local_release(mk);
}
template <class E>
void wm_disp_hit_988510(E& e, u32 m, u32 a1, u32 a2) {
    if (pc_mode() == PC53) wm_disp_hit_988510_t<double>(e, m, a1, a2); else wm_disp_hit_988510_t<float>(e, m, a1, a2);
}

// ================================================================== 00974C70 HitWarning_Construct
// HitWarning_Construct(Unit* X, HitInfo* hit, bool ff) ret 0Ch -> eax = this. EntityWarning base (973BA0), vtables
// D1B308 / +6C D1B2F0, id string this+4 = "hit" (Resize(3, 0) + memcpy) then suffixes: "playermistake" (own side hit
// it), "friendlyfire" + ship/plane/other, "weareunderattack" + ship/planesquadron/navalsupply/commandbuilding*/other
// [+ "player"], or "payloadhit" [+ "player" | "plane" "ambient" + observer +3C on the attacker]. Prolog 55 8B EC 83 E4
// F8 (esp aligned to 8, no effect on the port). Temp strings A (exe esp+18h, also the attacker slot) / B (esp+20h).
template <class E>
void hw_append_free(E& e, u32 dst, u32 s, u32 name) {   // 41E870 + NativeString_Append + storage to the pool
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, s, {name});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Append, dst, {s});
    str_free(e, s);
}
template <class E>
void hw_append_destroy(E& e, u32 dst, u32 s, u32 name) {   // ... + NativeString_DestroyStorage 41DD20
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, s, {name});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Append, dst, {s});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, s, {});
}
template <class E>
void hw_append_inline(E& e, u32 dst, u32 s, u32 name) {   // append written inline: Resize(old + n, 1) + memcpy
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, s, {name});
    const u32 n = e.r32(s);
    if (n) {
        const u32 old = e.r32(dst);
        call_v(e, G_STR_RESIZE, dst, {n + old, 1});
        call_v(e, G_MEMCPY, 0, {e.r32(dst + 4) + old, e.r32(s + 4), n});
    }
    const u32 p = e.r32(s + 4);
    if (p) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {p, n + 1, 1});
    }
}
template <class E>
u32 hit_warning_ctor_974c70(E& e, u32 self, u32 X, u32 a2, u32 ff) {
    const u32 mk = e.local_mark();
    const u32 A = e.local(8), B = e.local(8), S = self + 4;
    call_v(e, ::game::exe::fn::mission::makeUnitWarning, self, {X, ff});   // EntityWarning_ConstructBase
    e.w32(self, ::game::exe::var::rdata::rdata_D1B308);
    e.w32(self + 0x6C, ::game::exe::var::rdata::rdata_D1B2F0);
    call_v(e, G_STR_RESIZE, S, {3, 0});
    {
        const u32 p = e.r32(self + 8);
        if (p) call_v(e, G_MEMCPY, 0, {p, ::game::exe::var::text::hit, e.r32(S)});   // "hit"
    }
    e.w8(self + 0x84, 0);
    u32 ord = 0, att = 0;
    {
        const u32 w = e.r32(a2 + 4);
        if (w) {
            ord = call_i(e, vfn(e, w, 0x108), w, {});
            if (ord) {
                const u32 o = e.r32(ord + 0xAC);
                if (o && hit_kind(e, o, 2)) att = o;
            }
        }
    }
    const bool loc = ord && e.r32(ord + 0x1C) == e.r32(e.r32(G_GAME) + 0x18EC);
    bool mine = false;
    if (X) mine = hit_kind(e, X, 0xF) ? e.r32(X + 0x9D4) == e.r32(::game::exe::var::playerObject) : X == e.r32(::game::exe::var::playerObject);
    bool own = false;
    if (ord && hit_kind(e, e.r32(ord + 0xCC), 0x2A) && att && hit_kind(e, att, 0x18))
        own = (call_i(e, ::game::exe::fn::scene::Entity_IsLocalSide, att, {}) & 0xFF) != 0;   // Entity_IsLocalSide
    enum { P_MISTAKE, P_ATTACKED, P_PAYLOAD } path;
    u32 esi;
    if (X) {
        const u32 g = e.r32(G_GAME);
        esi = call_x(e, ::game::exe::fn::side::relation, e.r32(e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC)) + 0x28), X, {});
        if (esi == 0) path = loc ? P_MISTAKE : P_ATTACKED;
        else path = (loc && esi != 1) ? P_MISTAKE : P_PAYLOAD;
    } else {
        esi = 3;
        path = loc ? P_MISTAKE : P_PAYLOAD;
    }
    if (path == P_MISTAKE) {
        hw_append_free(e, S, A, ::game::exe::var::text::playermistake);   // "playermistake"
        if (esi == 0) {
            hw_append_free(e, S, A, ::game::exe::var::text::friendlyfire);   // "friendlyfire"
            u32 name;
            if (hit_kind(e, X, 6)) name = ::game::exe::var::text::ship_D186D4;          // "ship"
            else name = hit_kind(e, X, 0xF) ? ::game::exe::var::text::plane_D186CC : ::game::exe::var::text::other;   // "plane" / "other"
            hw_append_destroy(e, S, B, name);
            call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x54, {X});   // ObserverSlot_Set
        }
    } else if (path == P_ATTACKED) {
        hw_append_inline(e, S, A, ::game::exe::var::text::weareunderattack);   // "weareunderattack"
        if (hit_kind(e, X, 6)) {
            hw_append_free(e, S, A, ::game::exe::var::text::ship_D186D4);
        } else if (hit_kind(e, X, 0x18)) {
            hw_append_free(e, S, A, ::game::exe::var::text::planesquadron);   // "planesquadron"
        } else if (hit_kind(e, X, 0x1C)) {
            const u32 g = e.r32(G_GAME);
            const u32 ls = e.r32(g + 0x18EC);
            u32 name = 0;
            if (e.r32(X + 0x78C) == 0) {
                name = ::game::exe::var::text::navalsupply;   // "navalsupply"
            } else if (e.r32(X + 0x180) == ls) {
                name = ::game::exe::var::text::commandbuildingplayer;   // "commandbuildingplayer"
            } else {
                u32 cnt = 0;
                for (u32 n = e.r32(e.r32(g + 0x19CC) + 0x16C); n; n = e.r32(n + 4))
                    if (e.r32(e.r32(n + 8) + 0x180) == ls) ++cnt;
                if (cnt == 1) name = ::game::exe::var::text::commandbuildinglast;   // "commandbuildinglast"
            }
            if (name) hw_append_destroy(e, S, B, name);
        } else {
            hw_append_destroy(e, S, B, ::game::exe::var::text::other);
        }
        if (mine) {
            hw_append_free(e, S, A, ::game::exe::var::text::player);   // "player"
        } else {
            call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x54, {X});
            call_v(e, ::game::exe::fn::mission::ObserverHandle_Assign, self + 0x24, {self + 0x54});   // ObserverHandle_Assign
        }
        e.w8(self + 0x84, 1);
    } else if (own) {
        hw_append_inline(e, S, B, ::game::exe::var::text::payloadhit);   // "payloadhit"
        if (loc) {
            hw_append_free(e, S, B, ::game::exe::var::text::player);
        } else {
            hw_append_free(e, S, B, ::game::exe::var::text::plane_D186CC);
            hw_append_free(e, S, B, ::game::exe::var::text::ambient);   // "ambient"
            call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x3C, {att});
        }
    }
    e.local_release(mk);
    return self;
}

}  // namespace mr
