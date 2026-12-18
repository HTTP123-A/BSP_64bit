// port_ai_1211 (claude3, 11/12/2026): AI cluster ports, batch 4 (attack command applicability).
// Translated from bsp_vanilla.exe machine code (work\asm\<VA>.asm). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b3.h"

namespace aip {

// 007EE8F0 BSP_Unit_AttackCommandApplies: thiscall(unit, cmd, target, allowWeapons, loadout), RET 10h -> AL.
// cmd is one of the command descriptors E08F18..E08F78 (see unit_chooseatk_7eec50).
template <class M> uint32_t unit_atkapplies_7ee8f0(M& m, uint32_t u, const uint32_t* a) {
    uint32_t cmd = a[0], g = a[1], lo = a[3];
    bool b = (uint8_t)a[2] != 0;
    auto vq = [&](uint32_t o, uint32_t k) { return (uint8_t)m.call(m.u32(m.u32(o) + 0x5C), o, {k}) != 0; };
    if (!g || m.u32(u + 0x3D0) == 0) return 0;
    bool hostile = vq(g, 0x1C);
    uint32_t side = m.u32(g + 0x54);
    if (hostile) { if (side == m.u32(u + 0x54)) return 0; }
    else if (m.u32(u + 0x54) == side || side == 2) return 0;
    auto notArmoured = [&]() { return !vq(g, 0xE); };       // tail 7EE9FA / 7EEA0D
    switch (cmd) {
    case ::game::exe::var::attackMoveOrder: return 1;
    case ::game::exe::var::ai::cmdBombDive: {
        bool bomber = vq(m.u32(u + 0x3D0), 0x10);
        if ((uint8_t)m.call(::game::exe::fn::weapons::BSP_Unit_HasLevelBombOrdnance, u, {lo})) return (b && bomber && vq(g, 0x1C)) ? 1 : 0;
        if (b && bomber && (uint8_t)m.call(::game::exe::fn::planes::hasBombs, u, {lo}) && !vq(g, 0xE)) return 1;
        return 0;
    }
    case ::game::exe::var::ai::cmdBomb:
        if (!b) return 0;
        if (vq(m.u32(u + 0x3D0), 0x10)) return 0;
        if (!(uint8_t)m.call(::game::exe::fn::planes::hasBombs, u, {lo})) return 0;
        return notArmoured() ? 1 : 0;
    case ::game::exe::var::ai::withValue3:
        if (!b) return 0;
        if (!(uint8_t)m.call(::game::exe::fn::weapons::BSP_Unit_HasRocketOrdnance, u, {lo})) return 0;
        return notArmoured() ? 1 : 0;
    case ::game::exe::var::ai::withValue: {
        if (!(uint8_t)m.call(::game::exe::fn::planes::hasTorpedoes, u, {lo})) return 0;
        bool ok = true;
        uint32_t d = m.call(::game::exe::fn::weapons::BSP_WeaponController_FirstSlotDescriptor, m.u32(u + 0x3D0));
        if (d && m.u32(d + 8) == 0xA) {
            float x1 = m.f32(d + 0xF0), c = m.f32(::game::exe::var::rdata::rdata_D7A23C), x2 = m.f32(d + 0xF4);
            if (x1 > c) ok = false;
            else if (!(c >= x2)) ok = false;                // comiss c, x2; jb (CF: less or unordered)
        }
        if (!b && ok) return 0;
        return (uint8_t)m.call(::game::exe::fn::vehicleClass::isTorpedoProofSmallCraft, m.u32(g + 0x538)) ? 0 : 1;
    }
    case ::game::exe::var::ai::captureAttack:
        if (!vq(g, 8)) return 0;
        return (uint8_t)m.call(::game::exe::fn::unit::hasDepthChargeOrdnance, u, {lo}) ? 1 : 0;
    case ::game::exe::var::ai::land: {
        if (!(uint8_t)m.call(::game::exe::fn::planes::isFlyingTarget, g)) return 0;
        uint32_t c = m.u32(u + 0x3D0);
        if (m.u8(c + 0xC24) == 0) return 0;
        if (vq(c, 0x16)) return 0;
        return (uint8_t)m.call(::game::exe::fn::planes::isParkBomber, m.u32(u + 0x3D0)) ? 0 : 1;
    }
    case ::game::exe::var::ai::withValue2:
        if (!b) return 0;
        if (!vq(m.u32(u + 0x3D0), 0x17)) return 0;
        if (vq(g, 6) && (uint8_t)m.call(::game::exe::fn::mission::isSmallBoat, m.u32(g + 0x538)) && !(uint8_t)m.call(::game::exe::fn::models::BSP_Entity_IsKind17AndReady, m.u32(u + 0x3D0)))
            return 0;
        return 1;
    case ::game::exe::var::script::setTurnsValue: {
        if (!b && !vq(g, 0x41)) return 0;
        uint32_t c = m.u32(u + 0x3D0);
        if (m.u8(c + 0xC24) == 0) return 0;
        return (uint8_t)m.call(::game::exe::fn::planes::isParkBomber, c) ? 0 : 1;
    }
    case ::game::exe::var::ai::cmdBombKamikaze:
        if (!b) return 0;
        return (uint8_t)m.call(::game::exe::fn::unit::hasDropKamikazeOrdnance, u, {lo}) ? 1 : 0;
    default: return 0;
    }
}
// 00A26210 BSP_AiPlanner_EscortThink: thiscall(planner), RET 0.
// No group: QuickSpawn("…" D23008, 0, 1, -1). Else scan the side's escort tree (session+21A4h[side]+18h, nodes +0Ch =
// entity) for the entity nearest (XZ) to the group's first member; own side -> patrol to (entity + enemy centroid) * K
// (D7A280); enemy side -> attack its group (+16Ch) or patrol to it; empty tree -> ChooseAttackTarget(group, 1, 0).
template <class M> uint32_t aip_escort_a26210(M& m, uint32_t t, const uint32_t*) {
    if (m.u32(t + 0x28) == 0) {
        uint32_t str = m.local(8);
        m.call(::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::escort});
        m.call(::game::exe::fn::ai::BSP_AiPlanner_QuickSpawn, t, {str, 0, 1, 0xFFFFFFFFu});
        uint32_t buf = m.u32(str + 4);
        if (buf) {
            uint32_t len1 = m.u32(str) + 1;
            uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, len1);
            m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {buf, len1, 1});
        }
        m.call(::game::exe::fn::other::BSP_AiParty_ScheduleThinkWithin, m.u32(::game::exe::var::ai::whoseValue), {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3800))});
        return 0;
    }
    uint32_t head = m.u32(t + 0x24);
    uint32_t first = m.u32(head);
    uint32_t c = head;                                     // ECX as the exe has it at each call site
    if (first == head) { m.call(CRT_INVPARAM, c); c = 0; }
    uint32_t side = m.u32(t + 0x30);
    uint32_t g = m.u32(first + 8);
    uint32_t cont = m.u32(m.u32(::game::exe::var::theGame) + side * 4 + 0x21A4) + 0x18;
    if (m.u32(cont + 8) == 0) {
        m.call(::game::exe::fn::aiPlanner::chooseAttackTarget, t, {g, 0x3F800000u, 0});
        return 0;
    }
    c = m.u32(cont + 4);
    uint32_t best = 0;
    uint32_t bestd = m.u32(::game::exe::var::rdata::rdata_CE4970);
    uint32_t it = m.local(8);
    m.w32(it, cont);
    m.w32(it + 4, m.u32(m.u32(cont + 4)));
    uint32_t node = m.u32(it + 4), ic = cont;
    for (;;) {
        uint32_t end = m.u32(cont + 4);
        if (ic == 0 || ic != cont) { m.call(CRT_INVPARAM, c); c = 0; }
        if (node == end) break;
        if (ic == 0) { m.call(CRT_INVPARAM, c); c = 0; }
        if (node == m.u32(ic + 4)) { m.call(CRT_INVPARAM, c); c = 0; }
        uint32_t e = m.u32(node + 0xC);
        uint32_t pos;
        if (m.u32(g + 0x5644) == 0) {
            pos = ::game::exe::var::nowhere;
        } else {
            uint32_t mh = m.u32(g + 0x5640);
            uint32_t mn = m.u32(mh);
            if (mn == mh) { m.call(CRT_INVPARAM, c); c = 0; }
            uint32_t le = m.u32(mn + 8);
            if (m.u8(le + 0xC8) == 0) { m.call(::game::exe::fn::entity::refreshWorld, le); c = 0; }
            pos = le + 0xFC;
        }
        if (m.u8(e + 0xC8) == 0) { m.call(::game::exe::fn::entity::refreshWorld, e); c = 0; }
        float dx = q(qb(x_sub(q(m.u32(e + 0xFC)), m.f32(pos), true)));
        float dz = q(qb(x_sub(q(m.u32(e + 0x104)), m.f32(pos + 8), true)));
        double xx = m.r((double)dx * dx), zz = m.r((double)dz * dz);
        float d2;
        float nn;
        if (a3::x87_nan2((float)zz, (float)xx, nn, false) && xx != xx && zz != zz) d2 = nn;
        else d2 = (float)m.r(zz + xx);
        d2 = q(qb(d2));
        if (q(bestd) > d2) { bestd = a3::fbits(d2); best = e; }
        m.call(::game::exe::fn::other::fn_8DA530, it);
        c = 0;
        node = m.u32(it + 4);
        ic = m.u32(it);
    }
    uint32_t bs = m.u32(best + 0x54);
    if (bs == m.u32(t + 0x30)) {
        uint32_t cc = m.local(12), r = m.local(12);
        m.callr(::game::exe::fn::ai::BSP_AiPlanner_TeamWeightedCentroid, cc, m.u32(t + 0x34), {0});
        if (m.u8(best + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, best);
        float s[3];
        for (int i = 0; i < 3; ++i) s[i] = q(qb(x_add(q(m.u32(best + 0xFC + 4 * i)), m.f32(cc + 4 * i), true)));
        double k = m.f64(::game::exe::var::rdata::rdata_D7A280);
        for (int i = 0; i < 3; ++i) {
            float v = s[i] != s[i] ? s[i] : (float)m.r((double)s[i] * k);
            m.w32(r + 4 * i, qb(v));
        }
        m.call(::game::exe::fn::other::BSP_AiGroup_OrderPatrolTo, g, {r});
    } else if (bs == m.u32(t + 0x34)) {
        uint32_t eg = m.u32(best + 0x16C);
        if (eg) {
            m.call(::game::exe::fn::aiGroup::orderAttackOnGroup, g, {eg, 0x3F800000u});
        } else {
            if (m.u8(best + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, best);
            m.call(::game::exe::fn::other::BSP_AiGroup_OrderPatrolTo, g, {best + 0xFC});
        }
    }
    return 0;
}
// 00A31DB0 BSP_Ai_ForcedTargetWeightLookup: fastcall(ecx = attacker, edx = ctx, target, flag, float* out), RET 0Ch -> AL.
// a[0] = target, a[1] = flag, a[2] = out, a[3] = edx. Rule tables of 32-byte entries {+0 classA, +4 classB, +8 needFlag,
// +0Ch add, +10h useWeight, +1Dh A is id, +1Eh B is id}: the global table (F8AB5C, count F8AB60) first, then the
// game-mode table (F8AB08/F8AB0C + mode*12). The best-matching rule (score 2 for an id match, 1 for a class match,
// sum must beat the previous best, 4 stops) writes out = add (+ TargetWeight A08460 when useWeight).
template <class M> uint32_t ai_forcedweight_a31db0(M& m, uint32_t att, const uint32_t* a) {
    uint32_t tgt = a[0], flag = a[1], out = a[2], ctx = a[3];
    uint32_t mode = m.call(::game::exe::fn::ai::BSP_Ai_EffectiveGameModeIndex, att);
    if (m.u32(::game::exe::var::data::data_F8AB60) == 0 && m.u32(::game::exe::var::data::data_F8AB0C + mode * 12) == 0) return 0;
    int32_t best = 0;
    auto match = [&](uint32_t e, uint32_t obj, uint32_t idoff, uint32_t isid) -> int32_t {
        if (m.u8(e + isid)) return m.u32(e + idoff) == m.u32(obj + 0x70) ? 2 : 0;
        return (uint8_t)m.call(m.u32(m.u32(obj) + 0x18), obj, {m.u32(e + idoff)}) ? 1 : 0;
    };
    // returns true when a score-4 rule stopped the scan
    auto scan = [&](uint32_t baseAddr, uint32_t cntAddr) {
        uint32_t e = m.u32(baseAddr);
        if (e == e + (m.u32(cntAddr) << 5)) return false;
        do {
            bool need = m.u8(e + 8) != 0;
            if (need ? flag != 0 : flag == 0) {
                int32_t sa = match(e, att, 0, 0x1D);
                if (sa) {
                    int32_t sb = match(e, tgt, 4, 0x1E);
                    if (sb) {
                        int32_t s = sa + sb;
                        if (s > best) {
                            m.w32(out, 0);
                            if (m.u8(e + 0x10)) {
                                float w = m.callrf(::game::exe::fn::ai::targetWeight, att, ctx, {tgt, flag});
                                m.w32(out, qb(w));
                            }
                            best = s;
                            m.w32(out, qb(x_add(q(m.u32(e + 0xC)), m.f32(out), true)));
                            if (s == 4) return true;
                        }
                    }
                }
            }
            e += 0x20;
        } while (e != m.u32(baseAddr) + (m.u32(cntAddr) << 5));
        return false;
    };
    scan(::game::exe::var::data::data_F8AB5C, ::game::exe::var::data::data_F8AB60);
    if (best != 0) return 1;
    scan(::game::exe::var::data::data_F8AB08 + mode * 12, ::game::exe::var::data::data_F8AB0C + mode * 12);
    return best != 0 ? 1 : 0;
}
// 009FDF30 BSP_Ai_ClassWeightForClassId: fastcall(ecx = class id) -> ST0. Ids 6..28 map to a float of the active
// mode tuning (A371A0); ids 20, 24..26 and anything else -> 1.0. Table decoded from the jump table at 009FDFF0.
template <class M> uint32_t ai_classweight_9fdf30(M& m, uint32_t id, const uint32_t*) {
    static const int16_t OFF[23] = {0x44, 0x14, 0x18, 0x00, 0x10, 0x20, 0x1C, 0x04, 0x24, 0x48, 0x28, 0x30,
                                    0x34, 0x38, -1, 0x3C, 0x40, 0x2C, -1, -1, -1, 0x0C, 0x08};
    uint32_t k = id - 6;
    if (k > 0x16 || OFF[k] < 0) return 0x3F800000u;
    uint32_t tu = m.call(::game::exe::fn::ai::activeModeTuning, id);
    return x87_pass(m.u32(tu + (uint32_t)OFF[k]));
}

// 00A03510 BSP_Ai_UnitCaptureWeight: thiscall(unit) -> ST0. Switch on unit kind +C4h (7..70, byte map A03720,
// table A036F8). Kind 28 asks the unit's Lua class (927B40 -> B67800 field "…" D21CF0 -> B66330 default 1.0).
template <class M> uint32_t ai_capweight_a03510(M& m, uint32_t u, const uint32_t*) {
    static const uint8_t MAP[64] = {0, 1, 2, 3, 4, 5, 6, 1, 9, 9, 9, 9, 9, 9, 9, 9, 9, 1, 9, 9, 9, 7, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
                                    9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8};
    uint32_t k = m.u32(u + 0xC4) - 7;
    if (k > 0x3F) return 0;
    switch (MAP[k]) {
    case 0: return x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3958));
    case 1: return 0x3F800000u;
    case 2: return x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3854));
    case 3: return x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3D34));
    case 4: {
        uint32_t c = m.u32(u + 0x538);
        return (uint8_t)m.call(m.u32(m.u32(c) + 0x2C), c) ? x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3854)) : 0u;
    }
    case 5:
        return (uint8_t)m.call(::game::exe::fn::mission::isSmallBoat, m.u32(u + 0x538)) ? x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A2F0)) : x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A24C));
    case 6: return x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3850));
    case 7: {
        uint32_t r = m.call(::game::exe::fn::unitLife::unitsLock, u);
        uint32_t s1 = m.local(8), s2 = m.local(20), s3 = m.local(20);
        m.call(::game::exe::fn::mixed::ScopedCriticalSection_Construct, s1, {m.u32(r + 4)});
        uint32_t o = m.call(::game::exe::fn::scriptArgs::thisTableOf, u, {s2});
        uint32_t o2 = m.call(::game::exe::fn::lua::byName, o, {s3, ::game::exe::var::text::CaptureWeight});
        float v = m.callf(::game::exe::fn::luaReference::getFloatOrDefault, o2, {0x3F800000u});
        m.call(::game::exe::fn::lua::end, s3);
        m.call(::game::exe::fn::lua::end, s2);
        m.call(::game::exe::fn::app::BSP_SystemSingletonGuard_Destroy, s1);
        return qb(v);
    }
    default: return 0;
    }
}
}  // namespace aip
