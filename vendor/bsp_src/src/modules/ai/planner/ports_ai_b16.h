// port_ai_1211 lượt 5 (claude3, 11/12/2026): AI cluster ports, batch 16 (bot B / robot config).
// Translated from bsp_vanilla.exe machine code (work/asm5/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b13.h"

namespace aip {

// 009F8160 BSP_Bot_RevalidateCurrentCommand: thiscall(bot), RET 0. Re-checks the weapon director's current command
// (+4 director, +8 unit) against the resolved target; sets +3Ch (drop command) / +3Dh (revalidated-bad) flags,
// ends a recon command when every recon point is outside the map, and re-picks a recon target.
template <class M> uint32_t bot_revalidate_9f8160(M& m, uint32_t b, const uint32_t*) {
    uint32_t cmd = m.call(::game::exe::fn::director::currentOrder, m.u32(b + 4));
    if (!cmd) return 0;
    uint32_t d = m.call(::game::exe::fn::planes::orderedTarget, m.u32(b + 4));
    uint32_t tg = m.call(::game::exe::fn::crew::orderedTarget, d);
    bool atk = cmd == ::game::exe::var::ai::cmdBombDive || cmd == ::game::exe::var::ai::cmdBombKamikaze || cmd == ::game::exe::var::ai::cmdBomb || cmd == ::game::exe::var::ai::withValue || cmd == ::game::exe::var::ai::withValue2 ||
               cmd == ::game::exe::var::ai::withValue3 || cmd == ::game::exe::var::ai::captureAttack;
    if (atk) {
        uint8_t any = (uint8_t)m.call(::game::exe::fn::planeSquadron::anyCanDropOrdnance, m.u32(b + 8), {0});
        uint32_t u = m.u32(b + 8);
        bool go = (m.u8(u + 0x369) && m.u8(::game::exe::var::ai::squadronsStayValue)) || any;
        if (!go) {
            uint32_t c = m.u32(u + 0x35C);
            if ((uint8_t)m.call(m.u32(m.u32(c) + 0x18), c, {0x13})) m.w8(b + 0x3D, 1);
            else m.w8(b + 0x3C, 1);
            return 0;
        }
        if (m.u8(b + 0x3D)) return 0;
        if (!tg) { m.w8(b + 0x3D, 1); return 0; }
        uint32_t alt = m.call(::game::exe::fn::pilotControl::altLoadoutActive, u);
        uint32_t surf = m.call(::game::exe::fn::entity::isSurfaceTargetThunk, tg);
        if (!(uint8_t)m.call(::game::exe::fn::unit::attackCommandApplies, u, {cmd, tg, surf, alt})) { m.w8(b + 0x3D, 1); return 0; }
        if (cmd != ::game::exe::var::ai::captureAttack) return 0;
        if (!(uint8_t)m.call(m.u32(m.u32(tg) + 0x5C), tg, {2})) return 0;
        uint32_t p = m.call(::game::exe::fn::other::BSP_Entity_CastIfKind02, tg);
        if (m.call(::game::exe::fn::unitPickRows::getValue, p ? p + 0x1E4 : 0, {m.u32(m.u32(b + 8) + 0x54)})) return 0;
        m.w8(b + 0x3D, 1);
        return 0;
    }
    if (cmd == ::game::exe::var::ship::moveCommand) {
        if (tg && !m.u8(tg + 0x5E) && !m.u8(tg + 0x5D)) {
            if (!(uint8_t)m.call(::game::exe::fn::planes::hasPlayer, m.u32(b + 8), {0})) return 0;
            if (m.u32(m.u32(b + 8) + 0x54) == m.u32(tg + 0x54)) return 0;
        }
        m.w8(b + 0x3C, 1);
        return 0;
    }
    uint32_t k = m.call(m.u32(m.u32(cmd) + 0xC), cmd);
    if (k == 1 || k == 2) {
        if (!tg) { m.w8(b + 0x3D, 1); return 0; }
        uint32_t alt = m.call(::game::exe::fn::pilotControl::altLoadoutActive, m.u32(b + 8));
        uint32_t surf = m.call(::game::exe::fn::entity::isSurfaceTargetThunk, tg);
        if (!(uint8_t)m.call(::game::exe::fn::unit::attackCommandApplies, m.u32(b + 8), {cmd, tg, surf, alt})) { m.w8(b + 0x3D, 1); return 0; }
    }
    if (cmd == ::game::exe::var::ai::land) {
        bool end = false;
        uint32_t s = m.call(::game::exe::fn::other::BSP_Entity_CastIfKind18, tg);
        if (s) {
            if (m.call(m.u32(m.u32(s) + 0x174), s) == ::game::exe::var::ai::returnToMap) {
                if ((int32_t)m.u32(s + 0x3CC) > 0) {
                    uint8_t inside = 0;
                    int32_t i = 0;
                    do {
                        uint32_t c = (uint32_t)i <= 4 ? m.u32(s + 0x3D0 + 4u * (uint32_t)i) : 0;
                        uint32_t pos = m.call(::game::exe::fn::entity::worldPosition, c);
                        if (!(uint8_t)m.call(::game::exe::fn::planes::isOutsideMap, m.u32(::game::exe::var::theGame), {pos})) inside = 1;
                        ++i;
                    } while (i < (int32_t)m.u32(s + 0x3CC));
                    end = inside == 0;
                } else {
                    end = true;
                }
            }
        } else {
            uint32_t s2 = m.call(::game::exe::fn::menu::Entity_AsKind0F, tg);
            if (s2) {
                uint32_t pos = m.call(::game::exe::fn::entity::worldPosition, s2);
                if ((uint8_t)m.call(::game::exe::fn::planes::isOutsideMap, m.u32(::game::exe::var::theGame), {pos})) {
                    uint32_t c = m.u32(s2 + 0x9D4);
                    if (c && m.call(m.u32(m.u32(c) + 0x174), c) == ::game::exe::var::ai::returnToMap) end = true;
                }
            }
        }
        if (end) m.call(::game::exe::fn::weaponDirector::endCommand, m.u32(b + 4), {cmd, 1});
    }
    k = m.call(m.u32(m.u32(cmd) + 0xC), cmd);
    if (k == 1 || k == 2) {
        uint32_t es = m.u32(b + 4);
        if (m.u32(es + 0x54) != cmd && !(uint8_t)m.call(::game::exe::fn::weaponDirector::allowsFireAndMove, es) &&
            !(uint8_t)m.call(::game::exe::fn::bot::withinGuardDistance, b, {es + 0x18C, x87_pass(m.u32(::game::exe::var::rdata::rdata_CF29A8))})) {
            m.call(::game::exe::fn::planes::raiseStage, m.u32(b + 4), {2});
            m.call(::game::exe::fn::autoTargetSelector::pickBestReconTarget, b + 0x2C, {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE4C04))});
        }
    }
    if (m.u8(b + 0x3E)) m.w8(b + 0x3D, 1);
    return 0;
}

// 009F65E0 BSP_AutoTarget_BuildPriorityList: stdcall(autotarget, entity) (ECX unused), RET 8. By the entity's kind
// (vt+5Ch IsKind): sets the base weight +10h and pushes the class priority entries {byte enabled, dword class}
// through 9F6520 (local 8-byte entry, bytes 1..3 never written) or PushPriorityEntry 9F65B0(enabled, class).
template <class M> uint32_t at_buildprio_9f65e0(M& m, uint32_t, const uint32_t* a) {
    uint32_t at = a[0], e = a[1];
    auto has = [&](uint32_t k) { return (uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {k}) != 0; };
    uint32_t E = m.local(8);
    auto push = [&](uint8_t f, uint32_t k) { m.w8(E, f); m.w32(E + 4, k); m.call(::game::exe::fn::other::fn_9F6520, at, {E}); };
    if (has(0xE)) {
        m.w32(at + 0x10, m.u32(::game::exe::var::rdata::rdata_D20278));
        static const uint32_t K[7] = {8, 0xE, 7, 0xB, 0xA, 9, 0xD};
        for (uint32_t k : K) push(1, k);
    } else if (has(7)) {
        m.w32(at + 0x10, m.u32(::game::exe::var::rdata::rdata_D04698));
        static const uint32_t K[7] = {9, 8, 0xD, 7, 0xA, 0xB, 0xE};
        for (uint32_t k : K) push(1, k);
    } else if (has(0xA)) {
        m.w32(at + 0x10, m.u32(::game::exe::var::rdata::rdata_CFA424));
        static const uint32_t K[7] = {7, 0xA, 9, 8, 0xD, 0xB, 0xE};
        for (uint32_t k : K) push(1, k);
    } else if (has(0xD)) {
        m.w32(at + 0x10, m.u32(::game::exe::var::rdata::rdata_D04698));
        static const uint32_t K[7][2] = {{1, 0xD}, {1, 9}, {1, 0xA}, {1, 7}, {0, 8}, {1, 0xB}, {0, 0xE}};
        for (auto& k : K) push((uint8_t)k[0], k[1]);
    } else if (has(8)) {
        m.w32(at + 0x10, m.u32(::game::exe::var::rdata::rdata_CFA424));
        static const uint32_t K[7][2] = {{1, 9}, {1, 0xB}, {1, 0xD}, {1, 0xA}, {1, 7}, {0, 8}, {0, 0xE}};
        for (auto& k : K) m.call(::game::exe::fn::ai::AutoTarget_PushPriorityEntry, at, {k[0], k[1]});
    } else if (has(0xB) || has(9) || has(0xC)) {
        m.w32(at + 0x10, 0);
    }
    return 0;
}

// 009A5000 BSP_BotTaskDepthCharge_ConstructApproachBlockFromStream: thiscall(block, owner, stream), RET 8 -> EAX = this.
// The 12-byte ArchiveReaderRef opened by BD4FE0 into a stack slot is passed by value to BotState_ConstructBase 9C2B80.
template <class M> uint32_t bot_dcap_ctor_9a5000(M& m, uint32_t s, const uint32_t* a) {
    uint32_t own = a[0], st = a[1];
    m.call(::game::exe::fn::files::BSP_BotApproachDepthCharge_ConstructFromStream, s, {m.u32(own + 0x50), st});
    uint32_t R = s + 0xFC;
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Construct, R);
    uint32_t A = m.local(12);
    m.w32(s, ::game::exe::var::rdata::rdata_D1F71C);
    m.w32(R, ::game::exe::var::rdata::rdata_D1F718);
    m.call(::game::exe::fn::files::BSP_ArchiveReaderRef_Open, st, {A, 0, ::game::exe::var::text::state_moveTo});
    m.call(::game::exe::fn::other::BSP_BotState_ConstructBase, s + 0x110, {s, m.u32(A), m.u32(A + 4), m.u32(A + 8)});
    m.call(::game::exe::fn::other::BSP_BotStateFollow_Construct, s + 0x14C, {s, x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3D08))});
    uint32_t e = s + 0x1E4;
    m.call(::game::exe::fn::other::BSP_BotStateFollow_Construct, e, {s, x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3D08))});
    m.w32(e, ::game::exe::var::rdata::rdata_D1F6FC);
    m.w32(e + 0x98, m.u32(::game::exe::var::rdata::rdata_D7A260));
    m.w32(e + 0x9C, 0);
    m.call(::game::exe::fn::ai::BSP_BotStateDepthChargeAttackRun_Construct, s + 0x284, {s});
    m.w32(s + 0x2AC, s);
    m.w32(s + 0x2B4, 0);
    m.w32(s + 0x2B8, 0);
    m.w32(s + 0x2BC, 0);
    m.w32(s + 0x2B0, 0);
    m.w32(s + 0x2A8, ::game::exe::var::rdata::rdata_D1F6A0);
    m.w32(s + 0x2D0, s);
    m.w32(s + 0x2D8, 0);
    m.w32(s + 0x2DC, 0);
    m.w32(s + 0x2E0, 0);
    m.w32(s + 0x2D4, 0);
    m.w32(s + 0x2CC, ::game::exe::var::rdata::rdata_D1F6D8);
    m.w8(s + 0x2E4, 0);
    m.w8(s + 0x2E5, 0);
    m.w32(s + 0x2E8, 0);
    e = s + 0x2EC;
    m.call(::game::exe::fn::other::BSP_BotStateFollow_Construct, e, {s, x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3D08))});
    m.w32(e, ::game::exe::var::rdata::rdata_D1F6FC);
    m.w32(e + 0x98, m.u32(::game::exe::var::rdata::rdata_D7A260));
    m.w32(e + 0x9C, 0);
    uint32_t c50 = m.u32(::game::exe::var::rdata::rdata_CE3850);
    m.w32(s + 0x390, s);
    m.w32(s + 0x398, 0);
    m.w32(s + 0x39C, 0);
    m.w32(s + 0x3A0, 0);
    m.w32(s + 0x394, 0);
    m.w32(s + 0x38C, ::game::exe::var::rdata::rdata_D1F668);
    m.w32(s + 0x3A4, c50);
    m.w32(s + 0x3AC, s);
    m.w32(s + 0x3B4, 0);
    m.w32(s + 0x3B8, 0);
    m.w32(s + 0x3BC, 0);
    m.w32(s + 0x3B0, 0);
    m.w32(s + 0x3A8, ::game::exe::var::rdata::rdata_D1F684);
    m.w32(s + 0x3C0, 0);
    m.call(::game::exe::fn::ai::BSP_BotTaskDepthCharge_RegisterStateNames, s);
    return s;
}

// 009C2DF0 BSP_BotTaskMoveTo_ConstructApproachBlock: thiscall(block, owner, target), RET 8 -> EAX = this.
template <class M> uint32_t bot_mvap_ctor_9c2df0(M& m, uint32_t s, const uint32_t* a) {
    uint32_t own = a[0], tg = a[1];
    m.call(::game::exe::fn::other::BSP_BotApproachMoveTo_Construct, s, {m.u32(own + 0x50), tg});
    uint32_t R = s + 0x70;
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Construct, R);
    uint32_t D = s + 0x84;
    m.w32(s, ::game::exe::var::rdata::rdata_D20B48);
    m.w32(R, ::game::exe::var::rdata::rdata_D20B44);
    m.w32(D + 4, s);
    m.w32(D + 0xC, 0);
    m.w32(D + 0x10, 0);
    m.w32(D + 0x14, 0);
    m.w32(D + 8, 0);
    m.w32(D, ::game::exe::var::rdata::rdata_D20A80);
    uint32_t F = s + 0x9C;
    m.call(::game::exe::fn::other::BSP_BotStateFollow_Construct, F, {s, x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3D08))});
    m.call(::game::exe::fn::other::BSP_BotStateMoveToCircle_Construct, s + 0x134, {s});
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Add, R, {::game::exe::var::text::moveto_moveto, D});
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Add, R, {::game::exe::var::text::follow_moveto, F});
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Add, R, {::game::exe::var::text::circle_moveto, s + 0x134});
    return s;
}

// MSVC std::string on the stack {+4 buffer / pointer, +14h size, +18h capacity}: free the heap buffer (cap >= 10h)
template <class M> inline void b16_str_free(M& m, uint32_t L) {
    if (m.u32(L + 0x18) >= 0x10) m.call(::game::exe::fn::ship::deleteSlot, 0, {m.u32(L + 4)});
}

// 007B7E70 BSP_BotTask_BuildDebugString: cdecl(std::string* out, const std::string* prefix, const char* name), RET 0
// -> EAX = out. out = prefix + name through a local string (AssignSubstring 408120, AppendPtrCount 7B7CC0).
template <class M> uint32_t bot_dbgstring_7b7e70(M& m, uint32_t, const uint32_t* a) {
    uint32_t out = a[0], pre = a[1], name = a[2];
    uint32_t L = m.local(0x1C);
    m.w32(L + 0x18, 0xF);
    m.w32(L + 0x14, 0);
    m.w8(L + 4, 0);
    m.call(::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L, {pre, 0, 0xFFFFFFFFu});
    uint32_t n = 0;
    while (m.u8(name + n)) ++n;
    uint32_t r = m.call(::game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, L, {name, n});
    m.w32(out + 0x18, 0xF);
    m.w32(out + 0x14, 0);
    m.w8(out + 4, 0);
    m.call(::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, out, {r, 0, 0xFFFFFFFFu});
    b16_str_free(m, L);
    return out;
}

// common part of the task Describe/DebugName functions: out = BuildDebugString(avoid flags, state name)
template <class M> inline void b16_describe(M& m, uint32_t t, uint32_t out, uint32_t reg, uint32_t L) {
    uint32_t s1 = m.call(::game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, t, {L});
    uint32_t nm = m.call(::game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, t + reg, {m.u32(t + 0x310)});
    m.call(::game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {out, s1, nm});
    b16_str_free(m, L);
}

// 009BDB00 BSP_BotTaskMoveOnPath_DebugName: thiscall(task, std::string* out), RET 4 -> EAX = out.
template <class M> uint32_t mop_debugname_9bdb00(M& m, uint32_t t, const uint32_t* a) {
    b16_describe(m, t, a[0], 0x438, m.local(0x1C));
    return a[0];
}

// 009B3FF0 BSP_BotTaskLand_Describe: thiscall(task, std::string* out), RET 4 -> EAX = out. Adds the land target
// value (+3FCh)->vt+38h() formatted by FormatString256 4B8490 (cdecl, double by value) into a 256-byte buffer.
template <class M> uint32_t bot_land_describe_9b3ff0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t out = a[0];
    uint32_t L = m.local(0x1C);
    b16_describe(m, t, out, 0x4B0, L);
    m.w32(L + 0x18, 0xF);
    m.w32(L + 0x14, 0);
    m.w8(L + 4, 0);
    uint32_t c = m.u32(t + 0x3FC);
    float v = m.callf(m.u32(m.u32(c) + 0x38), c);
    uint64_t d = f2d_bits(a3::fbits(v));             // fstp dword, fld dword, fstp qword
    uint32_t B = m.local(0x100);
    m.call(::game::exe::fn::other::BSP_FormatString256, B, {B, ::game::exe::var::text::spd_f, (uint32_t)d, (uint32_t)(d >> 32)});
    uint32_t n = 0;
    while (m.u8(B + n)) ++n;
    m.call(::game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, out, {B, n});
    return out;
}

// apply part of 9BD6E0: flight profile P = [+404h] + 37Ch; when not locked (+11h), descending (+4 < 0) and not yet
// pending (+2Dh): altitude +18h = tuning value (+ the random climb L), +31h = 1; +2Dh cleared.
template <class M> inline void b16_cruise_set(M& m, uint32_t t, uint32_t off, bool add, uint32_t L) {
    uint32_t tu = m.call(::game::exe::fn::settings::tuning, 0);
    uint32_t P = m.u32(t + 0x404) + 0x37C;
    if (m.u8(P + 0x11)) return;
    if (0.0f > m.f32(P + 4) && !m.u8(P + 0x2D)) {
        uint32_t v = add ? fst(xm_add(m, dq(m.u32(tu + off)), a3::bitsf(L))) : x87_pass(m.u32(tu + off));
        m.w32(P + 0x18, v);
        m.w8(P + 0x31, 1);
    }
    m.w8(P + 0x2D, 0);
}
// ucomiss tuning+off, [D7A218]; lahf; test ah, 44h; jnp -> ordered-equal (the ordnance profile is not set)
template <class M> inline bool b16_tun_eq(M& m, uint32_t off) {
    uint32_t tu = m.call(::game::exe::fn::settings::tuning, 0);
    return m.f32(tu + off) == m.f32(::game::exe::var::rdata::rdata_D7A218);
}

// 009BD6E0 BSP_BotTaskMoveOnPath_UpdateCruiseProfile: thiscall(task), RET 0. +428h = Random(0, tuning+364h);
// flight leaders pick the climb by ordnance (torpedo / depth charge / bomb: park or general) else the default.
template <class M> uint32_t bot_mop_cruise_9bd6e0(M& m, uint32_t t, const uint32_t*) {
    uint32_t tu = m.call(::game::exe::fn::settings::tuning, t);
    float r = m.callf(::game::exe::fn::random::between, 1, {0, x87_pass(m.u32(tu + 0x364))});
    m.w32(t + 0x428, qb(r));
    if (!(uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC))) return 0;
    tu = m.call(::game::exe::fn::settings::tuning, 0);
    uint32_t L = fst(x87_reg(m, (double)q(m.u32(tu + 0x364)) * m.f64(::game::exe::var::rdata::rdata_CEFF98)));
    if ((uint8_t)m.call(::game::exe::fn::armedPlane::carriesTorpedo, m.u32(t + 0x3FC), {0})) {
        if (!b16_tun_eq(m, 0x43C)) { b16_cruise_set(m, t, 0x430, true, L); return 0; }
    } else if ((uint8_t)m.call(::game::exe::fn::armedPlane::carriesDepthCharge, m.u32(t + 0x3FC), {0})) {
        if (!b16_tun_eq(m, 0x4B4)) { b16_cruise_set(m, t, 0x4A4, true, L); return 0; }
    } else if ((uint8_t)m.call(::game::exe::fn::armedPlane::carriesBombs, m.u32(t + 0x3FC), {0})) {
        if ((uint8_t)m.call(::game::exe::fn::planes::isParkBomber, m.u32(t + 0x3FC))) {
            if (!b16_tun_eq(m, 0x454)) { b16_cruise_set(m, t, 0x444, true, L); return 0; }
        } else {
            if (!b16_tun_eq(m, 0x4D4)) { b16_cruise_set(m, t, 0x4C0, true, L); return 0; }
        }
    }
    if ((uint8_t)m.call(::game::exe::fn::planes::turnsWell, m.u32(t + 0x3FC))) b16_cruise_set(m, t, 0x35C, false, 0);
    else b16_cruise_set(m, t, 0x360, false, 0);
    return 0;
}

// 009B9FD0 BSP_BotTaskTightTurn_Save: thiscall(task, stream), RET 4. PullUp save, then
// stream->vt+0Ch(key {0, D20368}, value {3, byte +408h}) by value (bytes 1..3 of the value's 2nd dword: stack).
template <class M> uint32_t tightturn_save_9b9fd0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t s = a[0];
    m.call(::game::exe::fn::ai::BSP_BotTaskPullUp_Save, t, {s});
    uint8_t c = m.u8(t + 0x408);
    m.call(m.u32(m.u32(s) + 0xC), s, {0, ::game::exe::var::text::left, 3, c});
    return 0;
}

// 009CBE90 BSP_BotTaskStrafe_DestructApproachBlock: thiscall(block), RET 0.
template <class M> uint32_t strafe_dtor_ap_9cbe90(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x2E0);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x298);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x278);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x254);
    m.call(::game::exe::fn::followObserverMember::destroy, t + 0x1BC + 0x18);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x1BC);
    m.call(::game::exe::fn::followObserverMember::destroy, t + 0x124 + 0x18);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x124);
    m.call(::game::exe::fn::other::BSP_LandMoveToState_Destroy, t + 0xE8);
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Destroy, t ? t + 0xD4 : 0);
    m.call(::game::exe::fn::observer::end, t + 0x58);
    return 0;
}

// 009FB200 BSP_BotApproachTargetRef_Construct: thiscall(ref, entity), RET 4 -> EAX = this.
template <class M> uint32_t tgtref_ctor_9fb200(M& m, uint32_t s, const uint32_t* a) {
    uint32_t e = a[0];
    m.w32(s + 4, 0);
    m.w32(s + 8, 0);
    m.w32(s + 0xC, 0);
    m.w8(s + 0x10, 0);
    m.w32(s, ::game::exe::var::rdata::rdata_D21CB4);
    uint32_t tg = 0;
    if (e && (uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {5})) tg = e;
    m.w32(s + 0x44, 0);
    uint32_t c00 = m.u32(::game::exe::var::rdata::rdata_CE3800), c60 = m.u32(::game::exe::var::rdata::rdata_CE3860);
    m.w32(s + 0x14, tg);
    m.w32(s + 0x18, 0);
    m.w8(s + 0x41, 1);
    m.w32(s + 0x48, c60);
    m.w32(s + 0x4C, c00);
    m.w32(s + 0x50, c60);
    m.w32(s + 0x28, m.u32(::game::exe::var::nowhere));
    uint32_t v28 = x87_pass(m.u32(s + 0x28));
    m.w32(s + 0x2C, m.u32(::game::exe::var::data::data_F87578));
    m.w32(s + 0x30, m.u32(::game::exe::var::data::data_F8757C));
    m.w32(s + 0x34, v28);
    m.w32(s + 0x38, x87_pass(m.u32(s + 0x2C)));
    m.w32(s + 0x3C, x87_pass(m.u32(s + 0x30)));
    m.w32(s + 0x54, x87_pass(m.u32(s + 0x34)));
    m.w32(s + 0x58, x87_pass(m.u32(s + 0x38)));
    m.w32(s + 0x5C, x87_pass(m.u32(s + 0x3C)));
    float r = m.callf(::game::exe::fn::random::between, 1, {0, x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3958))});
    m.w32(s + 0x60, qb(r));
    m.w32(s + 0x64, m.u32(::game::exe::var::rdata::rdata_D7A260));
    uint32_t one = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    m.w32(s + 0x68, one);
    m.w32(s + 0x6C, one);
    m.w32(s + 0x70, one);
    if (!e) {
        m.w32(s + 0x28, m.u32(::game::exe::var::nowhere));
        uint32_t w = x87_pass(m.u32(s + 0x28));
        m.w32(s + 0x2C, m.u32(::game::exe::var::data::data_F87578));
        m.w32(s + 0x30, m.u32(::game::exe::var::data::data_F8757C));
        m.w32(s + 0x1C, w);
        m.w32(s + 0x20, x87_pass(m.u32(s + 0x2C)));
        m.w32(s + 0x24, x87_pass(m.u32(s + 0x30)));
        m.w8(s + 0x40, 0);
        return s;
    }
    m.w8(s + 0x40, 1);
    if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
    m.w32(s + 0x1C, x87_pass(m.u32(e + 0xFC)));
    m.w32(s + 0x20, x87_pass(m.u32(e + 0x100)));
    m.w32(s + 0x24, x87_pass(m.u32(e + 0x104)));
    if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {2})) {
        m.call(::game::exe::fn::ai::BSP_BotApproachTargetRef_BindTarget, s, {e});
        m.call(::game::exe::fn::ai::BSP_BotApproachTargetRef_Update, s, {0});
    }
    return s;
}

// 009AF610 BSP_BotTaskKamikaze_DestructBody: thiscall(task), RET 0.
template <class M> uint32_t kamikaze_dtor_9af610(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::ai::BSP_BotTaskKamikaze_DestructApproachBlock, t ? t + 0x3F8 : 0);
    m.call(::game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, t);
    return 0;
}

// 009ACE50 BSP_BotTaskKamikaze_DestructApproachBlock: thiscall(block), RET 0.
template <class M> uint32_t kamikaze_dtor_ap_9ace50(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x280);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x25C);
    m.call(::game::exe::fn::followObserverMember::destroy, t + 0x1C4 + 0x18);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x1C4);
    m.call(::game::exe::fn::followObserverMember::destroy, t + 0x12C + 0x18);
    m.call(::game::exe::fn::other::BSP_LandSharedState_Destroy, t + 0x12C);
    m.call(::game::exe::fn::other::BSP_LandMoveToState_Destroy, t + 0xF0);
    m.call(::game::exe::fn::other::BSP_BotStateRegistry_Destroy, t ? t + 0xDC : 0);
    m.call(::game::exe::fn::observer::end, t + 0x68);
    return 0;
}

// 009A69E0 BSP_BotTask_LoadDepthCharge: (ECX unused), stack (stream, a2), RET 8 -> EAX = new 7BCh-byte DepthCharge
// task constructed from the stream (9A6820) or 0.
template <class M> uint32_t bot_loaddc_9a69e0(M& m, uint32_t, const uint32_t* a) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x7BC});
    if (!p) return 0;
    return m.call(::game::exe::fn::ai::BSP_BotTaskDepthCharge_ConstructFromStream, p, {a[0], a[1]});
}

// 009B3770 BSP_BotTaskLand_StateRuleParkEdge: thiscall(task), RET 0 -> EAX (state / callee result, as the exe).
// From the park states (+5B8h / +598h) switch to the cruise state picked by 9AFA50 (old->vt+8 exit, new->vt+4 enter,
// tail jump); from other states (not +4C4h / +500h) with +18h set: SwitchState(+64Ch).
template <class M> uint32_t bot_land_parkedge_9b3770(M& m, uint32_t t, const uint32_t*) {
    uint32_t s = m.u32(t + 0x310);
    if (s == t + 0x4C4 || s == t + 0x500) return s;
    if (s != t + 0x5B8 && s != t + 0x598) {
        if (m.u8(s + 0x18) == 0) return s;
        return m.call(::game::exe::fn::ai::BSP_BotTaskLand_SwitchState, t, {t + 0x64C});
    }
    if (m.u8(s + 0x18) == 0) return s;
    uint32_t n = m.call(::game::exe::fn::ai::BSP_BotTaskLand_PickCruiseState, t);
    uint32_t c = m.u32(t + 0x310);
    if (n == c) return n;
    if (c) m.call(m.u32(m.u32(c) + 8), c);
    m.w32(t + 0x310, n);
    return m.tail(m.u32(m.u32(n) + 4), n);
}

// 009A8020 BSP_BotStateDogfightAvoidTurn_Enter: thiscall(state), RET 0. Random turn time / direction / pitch.
template <class M> uint32_t dfavoid_enter_9a8020(M& m, uint32_t s, const uint32_t*) {
    uint32_t hi = x87_pass(m.u32(::game::exe::var::rdata::rdata_CE380C));
    uint32_t P = m.u32(s + 4);
    m.w8(s + 0x24, 0);
    uint32_t lo = x87_pass(m.u32(::game::exe::var::rdata::rdata_CEE07C));
    uint32_t D = m.u32(P + 0x14);
    float r = m.callf(::game::exe::fn::random::between, 1, {lo, hi});
    m.w32(s + 0x18, fst(xm_mul(m, (double)q(a3::fbits(r)), m.f32(D + 0x214))));
    m.w32(s + 0x20, 0);
    m.w32(s + 0x1C, 0);
    float r2 = m.callf(::game::exe::fn::random::between, 1, {x87_pass(m.u32(::game::exe::var::rdata::rdata_CEE07C)), 0x3F800000u});
    m.w32(s + 0x20, qb(r2));
    uint32_t E = m.u32(m.u32(s + 4) + 4);
    float r3;
    if (m.f32(E + 0xC68) > m.f32(::game::exe::var::rdata::rdata_D7A218))
        r3 = m.callf(::game::exe::fn::random::between, 1, {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3988)), x87_pass(m.u32(::game::exe::var::rdata::rdata_CEDD00))});
    else
        r3 = m.callf(::game::exe::fn::random::between, 1, {x87_pass(m.u32(::game::exe::var::rdata::rdata_D1F958)), x87_pass(m.u32(::game::exe::var::rdata::rdata_D1F95C))});
    m.w32(s + 0x1C, qb(r3));
    return 0;
}

// 009DBFE0 create_navigator_robot_config: static, RET 0 -> EAX = new E4h-byte config (name NativeString_Duplicate of
// D2145C, vtable D217DC) also stored in [F8A688], or 0.
template <class M> uint32_t robot_navcfg_9dbfe0(M& m, uint32_t, const uint32_t*) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0xE4});
    if (!p) { m.w32(::game::exe::var::data::data_F8A688, 0); return 0; }
    m.w32(p, ::game::exe::var::rdata::rdata_D17DC0);
    m.w32(p + 8, m.call(::game::exe::fn::other::BSP_NativeString_Duplicate, ::game::exe::var::text::NavigatorBot));
    m.w32(p, ::game::exe::var::rdata::rdata_D217DC);
    m.w32(::game::exe::var::data::data_F8A688, p);
    return p;
}

// 00900A30 robot_registry_find: thiscall(map, iterator* out, const char* key), RET 8 -> EAX = out.
// out = {map, node} for lower_bound when the key matches (casefold compare 43A610: ECX = key, EDX = node+0Ch,
// AL != 0 = key < node), else {map, end}.
template <class M> uint32_t robot_regfind_900a30(M& m, uint32_t t, const uint32_t* a) {
    uint32_t out = a[0], key = a[1];
    uint32_t it = m.call(::game::exe::fn::ai::STL_robot_registry_lower_bound_008fe420, t, {key});
    if (!t) m.call(::game::exe::fn::crt::invalidParameter, 0);
    uint32_t node = it;
    if (it == m.u32(t + 4) || (uint8_t)m.callr(::game::exe::fn::other::compare_cstring_key_casefold_0043a610, key, it + 0xC, {})) node = m.u32(t + 4);
    m.w32(out, t);
    m.w32(out + 4, node);
    return out;
}

// 008FCF30 read_ArtillerySubDirectorBot_parameters: thiscall(cfg, LuaObject* table, int idx), RET 8.
// Row cfg + idx*28h: +0Ch..+30h = table[name].GetNumber() for the 10 parameter names.
template <class M> uint32_t asd_readparams_8fcf30(M& m, uint32_t t, const uint32_t* a) {
    static constexpr uint32_t NM[10] = {::game::exe::var::text::MaxErrorRadius, ::game::exe::var::text::ErrorRangeMul, ::game::exe::var::text::MinErrorMul, ::game::exe::var::text::ApproachMulMin, ::game::exe::var::text::ApproachMulMax,
                                    ::game::exe::var::text::DeviationMul, ::game::exe::var::text::AngleChange, ::game::exe::var::text::ErrorDistIncStartTime, ::game::exe::var::text::ErrorDistIncFullTime, ::game::exe::var::text::BulletThrowMul};
    uint32_t lua = a[0];
    uint32_t L1 = m.local(0x14), L2 = m.local(0x14);
    uint32_t s = t + a[1] * 40u;
    for (uint32_t i = 0; i < 10; ++i) {
        uint32_t L = i == 9 ? L2 : L1;
        uint32_t o = m.call(::game::exe::fn::lua::byName, lua, {L, NM[i]});
        float v = m.callf(::game::exe::fn::scriptArgs::toNumber, o);
        m.w32(s + 0xC + 4 * i, qb(v));
        m.call(::game::exe::fn::lua::end, L);
    }
    return 0;
}

// 009013D0 register_robot_config: custom conv ECX = config, EDX = LuaObject* (robot table), RET 0. a[0] = EDX.
// Reads the config's table (name +8, default D17DCC): +4 = speed (default [D7A248]); six vt+4(obj, slot) loads,
// vt+8() finish, then inserts {key name, config} into the registry map F89994 (insert_unique 901210).
template <class M> uint32_t robot_register_9013d0(M& m, uint32_t c, const uint32_t* a) {
    uint32_t lua = a[0];
    uint32_t LA = m.local(0x14), LB = m.local(0x14), LC = m.local(0x14), K1 = m.local(8), K2 = m.local(12);
    uint32_t nm = m.u32(c + 8);
    if (!nm) nm = ::game::exe::var::text::unnamed_MBotClass;
    m.call(::game::exe::fn::lua::byName, lua, {LA, nm});
    m.w32(c + 4, m.u32(::game::exe::var::rdata::rdata_D7A248));
    m.call(::game::exe::fn::lua::byName, LA, {LB, ::game::exe::var::text::NoTargetTimeUntilRest});
    if (!(uint8_t)m.call(::game::exe::fn::planes::luaIsNil, LB)) m.w32(c + 4, qb(m.callf(::game::exe::fn::scriptArgs::toNumber, LB)));
    static constexpr uint32_t K[6][2] = {{::game::exe::var::text::SPNormal, 1}, {::game::exe::var::text::MPNormal, 3}, {::game::exe::var::text::SPVeteran, 2}, {::game::exe::var::text::MPVeteran, 4}, {::game::exe::var::text::Elite, 5}, {::game::exe::var::text::Stun, 0}};
    for (auto& k : K) {
        uint32_t o = m.call(::game::exe::fn::lua::byName, LA, {LC, k[0]});
        m.call(m.u32(m.u32(c) + 4), c, {o, k[1]});
        m.call(::game::exe::fn::lua::end, LC);
    }
    m.call(m.u32(m.u32(c) + 8), c);
    nm = m.u32(c + 8);
    if (!nm) nm = ::game::exe::var::text::unnamed_MBotClass;
    m.call(::game::exe::fn::other::construct_borrowed_cstring_key_00438f80, K1, {nm});
    m.call(::game::exe::fn::other::transfer_cstring_key_00438fe0, K2, {K1});
    m.w32(K2 + 8, c);                                   // pair {key (8 bytes), config}
    m.call(::game::exe::fn::ai::STL_robot_registry_insert_unique_00901210, ::game::exe::var::data::data_F89994, {LC, K2});               // result {iterator, bool} reuses the LC slot
    m.call(::game::exe::fn::other::destroy_cstring_key_00439000, K2);
    m.call(::game::exe::fn::other::destroy_cstring_key_00439000, K1);
    m.call(::game::exe::fn::lua::end, LB);
    m.call(::game::exe::fn::lua::end, LA);
    return 0;
}

// 00901610 load_robot_config: static, RET 0 -> AL = 1. Opens a Lua state, runs the two robot config scripts
// (names CE7CBC, D183F8 copied into NativeStrings), creates the 8 robot configs + the navigator config, registers
// each with the "robots" table (9013D0, EDX = table), then caches 8 configs by name (900AF0) in globals.
template <class M> uint32_t robot_load_901610(M& m, uint32_t, const uint32_t*) {
    // LuaStateOwner = 4C8h bytes (B66BD0 writes +4C4h = ref high-water mark, read/written by the LuaObject registry)
    uint32_t S = m.local(0x4C8), G0 = m.local(0x14), G = m.local(0x14), N1 = m.local(8), N2 = m.local(8);
    m.call(::game::exe::fn::mission::constructScripts, S);
    m.call(::game::exe::fn::mission::openScripts, S, {0x41});
    static constexpr uint32_t SCR[2] = {::game::exe::var::text::Scripts_global_luaMW_init_lua, ::game::exe::var::text::Scripts_datatables_Robots_lua};
    for (int i = 0; i < 2; ++i) {
        uint32_t N = i ? N2 : N1;
        m.w32(N, 0);
        m.w32(N + 4, 0);
        m.call(::game::exe::fn::other::BSP_NativeString_Resize, N, {0x1D, 1});
        uint32_t d = m.u32(N + 4);
        if (d) m.call(::game::exe::fn::other::memcpy, 0, {d, SCR[i], m.u32(N) + 1});
        m.call(::game::exe::fn::mission::runFile, S, {N, 0});
        d = m.u32(N + 4);
        if (d) {
            uint32_t len1 = m.u32(N) + 1;
            uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, d);
            m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {d, len1, 1});
        }
    }
    m.call(::game::exe::fn::lua::globals, S, {G0});
    m.call(::game::exe::fn::lua::byName, G0, {G, ::game::exe::var::text::Robots});
    static constexpr uint32_t CF[8][3] = {{0xCC, ::game::exe::var::text::AAFlakBot, ::game::exe::var::rdata::rdata_D17DEC}, {0xE4, ::game::exe::var::text::TailGunnerBot, ::game::exe::var::rdata::rdata_D17E50}, {0x6C, ::game::exe::var::text::AAGunnerBot, ::game::exe::var::rdata::rdata_D17EDC},
                                      {0xDBC, ::game::exe::var::text::PilotBot, ::game::exe::var::rdata::rdata_D17DE0}, {0xFC, ::game::exe::var::text::ArtillerySubDirectorBot, ::game::exe::var::rdata::rdata_D17F20}, {0xB4, ::game::exe::var::text::ArtilleryGunnerBot, ::game::exe::var::rdata::rdata_D17FC4},
                                      {0x84, ::game::exe::var::text::TorpedoBot, ::game::exe::var::rdata::rdata_D17FF8}, {0x84, ::game::exe::var::text::DepthChargeBot, ::game::exe::var::rdata::rdata_D18038}};
    for (auto& c : CF) {
        uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {c[0]});
        if (p) {
            m.w32(p, ::game::exe::var::rdata::rdata_D17DC0);
            m.w32(p + 8, m.call(::game::exe::fn::other::BSP_NativeString_Duplicate, c[1]));
            m.w32(p, c[2]);
        }
        m.callr(::game::exe::fn::ai::register_robot_config_009013d0, p, G, {});
    }
    uint32_t nv = m.call(::game::exe::fn::ai::create_navigator_robot_config_009dbfe0, 0);
    m.callr(::game::exe::fn::ai::register_robot_config_009013d0, nv, G, {});
    static constexpr uint32_t FN[8][2] = {{::game::exe::var::text::PilotBot, ::game::exe::var::data::data_F8A30C}, {::game::exe::var::text::TailGunnerBot, ::game::exe::var::skills::spot}, {::game::exe::var::text::AAFlakBot, ::game::exe::var::data::data_E1999C}, {::game::exe::var::text::AAGunnerBot, ::game::exe::var::skills::bullet},
                                      {::game::exe::var::text::ArtillerySubDirectorBot, ::game::exe::var::skills::aimErrors}, {::game::exe::var::text::ArtilleryGunnerBot, ::game::exe::var::data::data_E19990}, {::game::exe::var::text::TorpedoBot, ::game::exe::var::skills::torpedo}, {::game::exe::var::text::DepthChargeBot, ::game::exe::var::skills::depthCharge}};
    for (auto& f : FN) m.w32(f[1], m.call(::game::exe::fn::ai::find_robot_config_00900af0, f[0]));
    m.call(::game::exe::fn::lua::end, G);
    m.call(::game::exe::fn::lua::end, G0);
    m.call(::game::exe::fn::mission::endScripts, S);
    return 1;
}

}  // namespace aip
