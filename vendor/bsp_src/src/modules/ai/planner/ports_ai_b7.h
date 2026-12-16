// port_ai_1211 lượt 2 (claude3, 11/12/2026): AI cluster ports, batch 7 (capture scoring).
// Translated from bsp_vanilla.exe machine code (work\asm\<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b6.h"
#include <cmath>

namespace aip {

// float copy through the x87 (fld dword / fstp dword): quiets an sNaN on the CPU
inline uint32_t fcopy(uint32_t bits) { return x87_pass(bits); }
inline uint32_t dlo(double d) { uint64_t u; memcpy(&u, &d, 8); return (uint32_t)u; }
inline uint32_t dhi(double d) { uint64_t u; memcpy(&u, &d, 8); return (uint32_t)(u >> 32); }
// st(1) - st(0) of two x87 registers (fsubp), x87 NaN-pair rule; one NaN: that operand (sign kept)
template <class M> inline double rr_sub(M& m, double a, double b) {
    if (a != a && b != b) { float r; a3::x87_nan2((float)a, (float)b, r, false); return r; }
    return x87_reg(m, a - b);
}

// inlined pose refresh of an entity (+C8h clear): 414DB0 on the parent (+3Ch), world matrix = local (+74h) times the
// parent's world (+CCh) through 413920 (returns the result pointer), 16 floats copied to +CCh, +C8h = 1, +10Ch = 0.
template <class M> inline void pose_refresh_inline(M& m, uint32_t e, uint32_t tmp) {
    if (m.u8(e + 0xC8)) return;
    uint32_t par = m.u32(e + 0x3C);
    if (par) m.call(::game::exe::fn::entity::refreshWorld, par);
    par = m.u32(e + 0x3C);
    uint32_t src = par ? m.call(::game::exe::fn::ship::multiplied, e + 0x74, {tmp, par + 0xCC}) : e + 0x74;
    for (uint32_t i = 0; i < 16; ++i) m.w32(e + 0xCC + 4 * i, fcopy(m.u32(src + 4 * i)));
    m.w8(e + 0xC8, 1);
    m.w8(e + 0x10C, 0);
}

// 00A1E250 BSP_AiPlanner_CaptureTargetScore: ECX = side, EDX = entity, stack (float out[6] or 0, string* dbg or 0),
// RET 8 -> ST0. own/opp = sums of CaptureUnitArrivalValue (A03760) over the four unit lists of the session
// (+19CCh -> +64h, +13Ch, +358h, +364h) for units of the side / of the other side (side == 0 ? 1 : 0).
// d[s] = nearest XZ distance from the entity to a capture point (list +16Ch) owned by s (start 1e10).
// R(s) = (K2 / max(d[s], K2-floor)) / tuning+19Ch * AvailableResources(s) (946FC0); score = (own - opp*K) +
// max(R(side) - R(opp)*K, 0), floored at tuning+1B8h, plus the entity's Lua field D22CF8 (default 0).
// out: {score, own, opp, R(side), R(opp), lua}; dbg: FormatString256(D22CC8, the six as double) copied into *dbg.
template <class M> uint32_t aip_capscore_a1e250(M& m, uint32_t side, const uint32_t* a) {
    uint32_t ent = a[2];                                     // EDX (register input after the 2 stack args)
    uint32_t opp = side == 0 ? 1u : 0u;
    float own = 0.0f, oth = 0.0f;
    static const uint32_t LISTS[4] = {0x64, 0x13C, 0x358, 0x364};
    for (uint32_t li : LISTS) {
        for (uint32_t n = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + li); n; n = m.u32(n + 4)) {
            uint32_t u = m.u32(n + 8);
            uint32_t ow = m.u32(u + 0x54);
            float v = q(qb(m.callrf(::game::exe::fn::other::BSP_AiCapture_UnitArrivalValue, u, ent, {})));
            if (ow == side) own = x_add(v, own, true);
            else if (ow == opp) oth = x_add(v, oth, true);
        }
    }
    double K = m.f64(::game::exe::var::rdata::rdata_D7A280);
    float score = q(qb((float)rr_sub(m, (double)own, m.r((double)oth * K))));
    uint32_t d[3] = {0x501502F9u, 0x501502F9u, 0x501502F9u};
    uint32_t tmp1 = m.local(64), tmp2 = m.local(64);
    for (uint32_t n = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + 0x16C); n; n = m.u32(n + 4)) {
        uint32_t cp = m.u32(n + 8);
        uint32_t ow = m.u32(cp + 0x54);
        pose_refresh_inline(m, ent, tmp1);
        pose_refresh_inline(m, cp, tmp2);
        float dx = x_sub(m.f32(cp + 0xFC), m.f32(ent + 0xFC), true);
        float dz = x_sub(m.f32(cp + 0x104), m.f32(ent + 0x104), true);
        float d2 = q(qb((float)rr_add(m, rr_mul(m, dz, dz), rr_mul(m, dx, dx))));
        uint32_t dist = 0;
        if (d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
            m.call(::game::exe::fn::libcrt::sqrt, 0);                             // _CIsqrt (marker; ECX not compared)
            dist = qb((float)std::sqrt((double)d2));
        }
        if (ow < 3) {                                        // the exe indexes a 3-float stack array (sides 0..2)
            if (q(d[ow]) > q(dist)) d[ow] = fcopy(dist);
            else d[ow] = fcopy(d[ow]);
        }
    }
    uint32_t c3804 = m.u32(::game::exe::var::rdata::rdata_CE3804);
    double K2 = m.f64(::game::exe::var::rdata::rdata_CE47A0);
    uint32_t da = side < 3 ? fcopy(d[side]) : 0, db = opp < 3 ? fcopy(d[opp]) : 0;
    uint32_t a1 = (K2 > (double)q(da)) ? c3804 : da;
    uint32_t b1 = (K2 > (double)q(db)) ? c3804 : db;
    float q1 = q(qb((float)x87_reg(m, K2 / (double)q(a1))));
    float q2 = q(qb((float)x87_reg(m, K2 / (double)q(b1))));
    double inv1 = m.r(1.0 / (double)m.f32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x19C));
    double t1 = rr_mul(m, inv1, (double)q1);
    float res1 = m.callf(::game::exe::fn::ai::AiParty_AvailableResources, side);
    float R1 = q(qb((float)rr_mul(m, (double)res1, t1)));
    double inv2 = m.r(1.0 / (double)m.f32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x19C));
    double t2 = rr_mul(m, inv2, (double)q2);
    float res2 = m.callf(::game::exe::fn::ai::AiParty_AvailableResources, opp);
    float R2 = q(qb((float)rr_mul(m, (double)res2, t2)));
    double r2k = m.r((double)R2 * K);
    float e = q(qb((float)rr_sub(m, (double)R1, r2k)));
    if (0.0f > e) e = 0.0f;
    score = x_add(e, score, true);
    uint32_t cap = fcopy(m.u32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x1B8));
    if (!(score > q(cap))) score = q(cap);
    // Lua field of the entity, under the mission-entity lock
    uint32_t cs = m.u32(m.call(::game::exe::fn::unitLife::unitsLock, 0) + 4);
    if (cs) { m.call(m.u32(IAT_ENTERCS), 0, {cs}); m.w32(cs + 0x18, m.u32(cs + 0x18) + 1); }
    uint32_t l48 = m.local(0x14), l34 = m.local(0x14);
    uint32_t self = m.call(::game::exe::fn::scriptArgs::thisTableOf, ent, {l48});
    uint32_t ref = m.call(::game::exe::fn::lua::byName, self, {l34, ::game::exe::var::text::StrategicGain});
    float lua = q(qb(m.callf(::game::exe::fn::luaReference::getFloatOrDefault, ref, {0})));
    m.call(::game::exe::fn::lua::end, l34);
    m.call(::game::exe::fn::lua::end, l48);
    if (cs) { m.w32(cs + 0x18, m.u32(cs + 0x18) - 1); m.call(m.u32(IAT_LEAVECS), 0, {cs}); }
    float sc2 = x_add(lua, score, true);
    uint32_t sc2b = qb(sc2);
    uint32_t out = a[0];
    if (out) {
        m.w32(out, sc2b); m.wf(out + 4, own); m.wf(out + 8, oth);
        m.wf(out + 0xC, R1); m.wf(out + 0x10, R2); m.wf(out + 0x14, lua);
    }
    uint32_t str = a[1];
    if (str) {
        uint32_t buf = m.local(0x100);
        double v[6] = {(double)q(sc2b), (double)own, (double)oth, (double)R1, (double)R2, (double)lua};
        m.call(::game::exe::fn::other::BSP_FormatString256, 0, {buf, ::game::exe::var::rdata::rdata_D22CC8, dlo(v[0]), dhi(v[0]), dlo(v[1]), dhi(v[1]), dlo(v[2]), dhi(v[2]),
                             dlo(v[3]), dhi(v[3]), dlo(v[4]), dhi(v[4]), dlo(v[5]), dhi(v[5])});
        uint32_t len = 0;
        while (m.u8(buf + len)) ++len;
        uint32_t cur = m.u32(str);
        if (len != cur) {
            if (len == 0) {
                uint32_t p = m.u32(str + 4);
                if (p) { uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, p); m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, cur + 1, 1}); }
                m.w32(str + 4, 0); m.w32(str, 0);
            } else {
                uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
                uint32_t blk = m.call(::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, pool, {len + 1, 1});
                uint32_t p = m.u32(str + 4);
                if (p) {
                    uint32_t c1 = m.u32(str) + 1;
                    uint32_t pool2 = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, c1);
                    m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool2, {p, c1, 1});
                }
                m.w32(str + 4, blk); m.w32(str, len); m.w8(blk + len, 0);
            }
        }
        uint32_t p = m.u32(str + 4);
        if (p) m.call(::game::exe::fn::other::memcpy, 0, {p, buf, m.u32(str)});
    }
    return sc2b;
}

}  // namespace aip
