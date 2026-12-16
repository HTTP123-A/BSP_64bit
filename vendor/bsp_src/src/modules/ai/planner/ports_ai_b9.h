// port_ai_1211 lượt 3 (claude3, 11/12/2026): AI cluster ports, batch 9: BSP_AiGroup_ComposeAttackValue (00A0C650).
// Translated from bsp_vanilla.exe machine code (work\asm\A0C650.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b8.h"

namespace aip {

// x87 st0 op dword [mem] / st op st at the thread precision (x87_reg: PC24 keeps the 80-bit exponent range),
// with the x87 NaN-pair rule. Results stay in "register" precision; (float) = fstp dword.
template <class M> inline double xm_add(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, a + (double)b);
}
template <class M> inline double xm_sub(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, a - (double)b);
}
template <class M> inline double xm_mul(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, a * (double)b);
}
template <class M> inline double xm_div(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, a / (double)b);
}
template <class M> inline double xr_add(M& m, double a, double b) {
    float r; if (a3::x87_nan2((float)a, (float)b, r, false)) return r; return x87_reg(m, a + b);
}
template <class M> inline double xr_sub(M& m, double a, double b) {
    float r; if (a3::x87_nan2((float)a, (float)b, r, false)) return r; return x87_reg(m, a - b);
}
template <class M> inline double xr_mul(M& m, double a, double b) {
    float r; if (a3::x87_nan2((float)a, (float)b, r, false)) return r; return x87_reg(m, a * b);
}
// fld dword + fstp qword of a memory float, as 64 bits (an sNaN keeps its signal only when a3::g_keep_snan, i.e. the
// Unicorn replay; on the CPU fld quiets it). Bits, not a double: on x86 a double return would pass through ST0.
inline uint64_t f2d_bits(uint32_t b) {
    if (a3::x87_isnan(b) && !(b & 0x400000u) && a3::g_keep_snan)
        return ((uint64_t)(b >> 31) << 63) | (0x7FFull << 52) | ((uint64_t)(b & 0x7FFFFFu) << 29);
    double d = (double)a3::bitsf(a3::x87_quiet(b));
    uint64_t u; memcpy(&u, &d, 8); return u;
}
inline uint32_t fst(double v) { return a3::fbits((float)v); }        // fstp dword of a register value
inline double dq(uint32_t bits) { return (double)q(bits); }          // fld dword
inline uint32_t cvtt(float f) {                                       // cvttss2si
    if (f != f || f >= 2147483648.0f || f < -2147483648.0f) return 0x80000000u;
    return (uint32_t)(int32_t)f;
}
// strcat(dst, src) as the exe inlines it (strlen of src incl. NUL, scan dst to its NUL, copy)
template <class M> inline void strcat_inl(M& m, uint32_t dst, uint32_t src) {
    uint32_t n = 0;
    while (m.u8(src + n)) ++n;
    ++n;
    uint32_t d = dst;
    while (m.u8(d)) ++d;
    for (uint32_t k = 0; k < n; ++k) m.w8(d + k, m.u8(src + k));
}
template <class M> inline void memcpy_exe(M& m, uint32_t dst, uint32_t src, uint32_t n) {
    for (uint32_t k = 0; k < n; ++k) m.w8(dst + k, m.u8(src + k));
}
// count of a vector {alloc, first +4, last +8} of 2^sh-byte records (sar: signed)
template <class M> inline int32_t vcount(M& m, uint32_t v, int sh) {
    uint32_t f = m.u32(v + 4);
    return f ? (int32_t)(m.u32(v + 8) - f) >> sh : 0;
}
// bounds check of the checked STL operator[]: index < count (unsigned), else _invalid_parameter (BF6713)
template <class M> inline void vcheck(M& m, uint32_t v, uint32_t i, int sh) {
    uint32_t f = m.u32(v + 4);
    if (!f || i >= (uint32_t)((int32_t)(m.u32(v + 8) - f) >> sh)) m.call(CRT_INVPARAM, 0);
}

static const uint32_t SPRINTF = ::game::exe::fn::other::sprintf, CHKSTK = 0xBF9410, CRT_NEW_ = ::game::exe::fn::crt::newMemory;

// 00A0C650 BSP_AiGroup_ComposeAttackValue: ECX = attacker records A, EDX = enemy records B (vectors of 20h-byte
// records {entity, x +4, z +8, has-pos +0Ch}), stack (a0 flag dword, a1 float, a2 char* dbg or 0, a3 flag byte,
// a4 float), RET 14h -> ST0. a[5] = EDX.
// v = PairAttackValue(A[i], B[j]) (A0C3C0) for every pair, scaled by max(a4, 0.001) unless (a3 == 0 or i is the
// last attacker); sum of v; best[i] / bestB[j] = max over the pairs (local float vectors, start 0).
// s1 = sum best, c1 / c2 = number of best <= 0, pairs = attackers sharing an entity; tuning +214h..+22Ch:
// base = (T218*sum + s1) / T214, speed = min(T22C * MinSpeed(A), T228 * base), penalties T21C*c1 + T220*c2 + T224*pairs
// (0 when a0 byte == 0). result = max((speed + base) - penalties, 0). dbg: the exe's report text appended to *a2.
template <class M> uint32_t aig_compose_a0c650(M& m, uint32_t A, const uint32_t* a) {
    const uint32_t B = a[5], buf = a[2];
    // _chkstk BF9410 (stack probe for the 1074h-byte frame) is not a call of the port
    uint32_t vA = m.local(16), vB = m.local(16), s = m.local(0x1000);
    for (uint32_t o = 4; o < 16; o += 4) { m.w32(vA + o, 0); m.w32(vB + o, 0); }
    float sum = 0.0f;
    m.call(::game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, vA, {(uint32_t)vcount(m, A, 5), 0});
    m.call(::game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, vB, {(uint32_t)vcount(m, B, 5), 0});
    if (buf) { memcpy_exe(m, buf, ::game::exe::var::rdata::rdata_D223D4, 55); memcpy_exe(m, buf, ::game::exe::var::rdata::rdata_D22390, 66); }
    int32_t nA = vcount(m, A, 5), nB = vcount(m, B, 5);
    for (int32_t i = 0; i < nA; ++i) {
        if (nB <= 0) continue;
        for (int32_t j = 0; j < nB; ++j) {
            uint32_t nb = buf ? m.call(CRT_NEW_, 0, {0x10}) : 0;
            uint32_t bl = (!(uint8_t)a[3] || i == nA - 1) ? 1u : 0u;
            vcheck(m, B, (uint32_t)j, 5);
            uint32_t rb = m.u32(B + 4) + (uint32_t)j * 32;
            vcheck(m, A, (uint32_t)i, 5);
            uint32_t ra = m.u32(A + 4) + (uint32_t)i * 32;
            float v = q(a3::fbits(m.callrf(::game::exe::fn::ai::BSP_AiEntityRecord_PairAttackValue, ra, rb, {a[0], x87_pass(a[1]), nb, bl})));
            if (!bl) {
                float a4 = q(a[4]);
                float k = m.f64(::game::exe::var::rdata::rdata_D7A318) > (double)a4 ? q(m.u32(::game::exe::var::rdata::rdata_D7A23C)) : a4;
                v = (float)xm_mul(m, (double)k, v);
            }
            sum = (float)xm_add(m, (double)v, sum);
            vcheck(m, vA, (uint32_t)i, 2);
            float o = q(m.u32(m.u32(vA + 4) + 4 * i));
            float nv = v > o ? v : o;
            vcheck(m, vA, (uint32_t)i, 2);
            m.wf(m.u32(vA + 4) + 4 * i, nv);
            vcheck(m, vB, (uint32_t)j, 2);
            o = q(m.u32(m.u32(vB + 4) + 4 * j));
            nv = v > o ? v : o;
            vcheck(m, vB, (uint32_t)j, 2);
            m.wf(m.u32(vB + 4) + 4 * j, nv);
            if (!buf) continue;
            uint32_t dist;
            if (a3::bitsf(a[1]) >= m.f32(::game::exe::var::rdata::rdata_D7A218)) {
                dist = a[1];
            } else {
                vcheck(m, A, (uint32_t)i, 5);
                dist = m.u32(::game::exe::var::rdata::rdata_CE3D08);
                if (m.u8(m.u32(A + 4) + 32 * i + 0xC)) {
                    vcheck(m, B, (uint32_t)j, 5);
                    if (m.u8(m.u32(B + 4) + 32 * j + 0xC)) {
                        vcheck(m, B, (uint32_t)j, 5);
                        uint32_t pb = m.u32(B + 4) + 32 * j;
                        vcheck(m, A, (uint32_t)i, 5);
                        uint32_t pa = m.u32(A + 4) + 32 * i;
                        float dx = (float)xm_sub(m, dq(m.u32(pa + 4)), m.f32(pb + 4));
                        float dz = (float)xm_sub(m, dq(m.u32(pa + 8)), m.f32(pb + 8));
                        float d2 = (float)xr_add(m, xr_mul(m, dx, dx), xr_mul(m, dz, dz));
                        if ((double)d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
                            m.call(::game::exe::fn::libcrt::sqrt, 0);
                            dist = a3::fbits((float)std::sqrt((double)d2));
                        } else {
                            dist = 0;
                        }
                    }
                }
            }
            if (j == 0) {
                vcheck(m, A, (uint32_t)i, 5);
                uint32_t nm = m.u32(m.u32(m.u32(A + 4) + 32 * i) + 0x5C);
                m.call(SPRINTF, 0, {s, ::game::exe::var::rdata::rdata_D2236C, nm ? nm : ::game::exe::var::data::data_F8A728});
                strcat_inl(m, buf, s);
            }
            vcheck(m, B, (uint32_t)j, 5);
            uint32_t nm = m.u32(m.u32(m.u32(B + 4) + 32 * j) + 0x5C);
            m.call(SPRINTF, 0, {s, ::game::exe::var::rdata::rdata_D22350, nm ? nm : ::game::exe::var::data::data_F8A728, cvtt(a3::bitsf(dist))});
            strcat_inl(m, buf, s);
            uint64_t d0 = f2d_bits(a3::fbits(v)), d1 = f2d_bits(m.u32(nb)), d2 = f2d_bits(m.u32(nb + 4)),
                     d3 = f2d_bits(m.u32(nb + 8)), d4 = f2d_bits(m.u32(nb + 0xC));
            m.call(SPRINTF, 0, {s, ::game::exe::var::rdata::rdata_D222F8, (uint32_t)d0, (uint32_t)(d0 >> 32), (uint32_t)d1, (uint32_t)(d1 >> 32),
                                (uint32_t)d2, (uint32_t)(d2 >> 32), (uint32_t)d3, (uint32_t)(d3 >> 32), (uint32_t)d4,
                                (uint32_t)(d4 >> 32)});
            strcat_inl(m, buf, s);
            m.call(CRT_FREE_, 0, {nb});
        }
    }
    // per-attacker / per-enemy best values
    float s1 = 0.0f;
    uint32_t c1 = 0, c2 = 0, pairs = 0;
    for (uint32_t k = 0; k < m.call(::game::exe::fn::other::STL_Vector_Size_0043ec30, vA); ++k) {
        vcheck(m, vA, k, 2);
        float v = a3::bitsf(m.u32(m.u32(vA + 4) + 4 * k));
        if (!(0.0f < v || v != v)) ++c1;
        s1 = (float)xm_add(m, (double)q(a3::fbits(v)), s1);
    }
    for (uint32_t k = 0; k < m.call(::game::exe::fn::other::STL_Vector_Size_0043ec30, vB); ++k) {
        vcheck(m, vB, k, 2);
        float v = a3::bitsf(m.u32(m.u32(vB + 4) + 4 * k));
        if (!(0.0f < v || v != v)) ++c2;
    }
    for (uint32_t i = 0; i < m.call(::game::exe::fn::shared::function_9FE860, A); ++i) {
        for (uint32_t j = i + 1; j < m.call(::game::exe::fn::shared::function_9FE860, A); ++j) {
            vcheck(m, A, i, 5);
            vcheck(m, A, j, 5);
            if (m.u32(m.u32(A + 4) + 32 * i) == m.u32(m.u32(A + 4) + 32 * j)) ++pairs;
        }
    }
    float t214 = q(m.u32(m.call(TUNING, 0) + 0x214));
    float base = (float)xm_div(m, xm_add(m, xm_mul(m, dq(m.u32(m.call(TUNING, 0) + 0x218)), sum), s1), t214);
    float p1 = (float)xr_mul(m, dq(m.u32(m.call(TUNING, 0) + 0x21C)), (double)(int32_t)c1);
    float p2 = (float)xr_mul(m, dq(m.u32(m.call(TUNING, 0) + 0x220)), (double)(int32_t)c2);
    float p3 = (float)xr_mul(m, dq(m.u32(m.call(TUNING, 0) + 0x224)), (double)(int32_t)pairs);
    float msp = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_AiGroupRecords_MinSpeed, A)));
    float v38 = (float)xm_mul(m, dq(m.u32(m.call(TUNING, 0) + 0x22C)), msp);
    float v18 = (float)xm_mul(m, dq(m.u32(m.call(TUNING, 0) + 0x228)), base);
    float spd = v38 > v18 ? v18 : v38;
    if (!(uint8_t)a[0]) { p3 = 0.0f; p2 = 0.0f; p1 = 0.0f; }
    if (buf) {
        const uint32_t fm[6] = {::game::exe::var::rdata::rdata_D22298, ::game::exe::var::rdata::rdata_D22228, ::game::exe::var::rdata::rdata_D221E4, ::game::exe::var::rdata::rdata_D22140, ::game::exe::var::rdata::rdata_D22098, ::game::exe::var::rdata::rdata_D21FE8};
        const float vv[6] = {sum, s1, spd, p1, p2, p3};
        for (int k = 0; k < 6; ++k) {
            double d = (double)vv[k];
            m.call(SPRINTF, 0, {s, fm[k], dlo(d), dhi(d)});
            strcat_inl(m, buf, s);
        }
    }
    float tot = (float)xm_add(m, (double)spd, base);
    double s2 = xr_add(m, xr_add(m, (double)p2, (double)p1), (double)p3);
    float res = (float)xr_sub(m, (double)tot, s2);
    if (0.0f > res) res = 0.0f;
    if (buf) {
        double d[11] = {(double)res, 0, (double)sum, (double)s1, (double)t214, (double)spd, (double)p1, (double)p2,
                        (double)p3};
        uint64_t t218 = f2d_bits(m.u32(m.call(TUNING, 0) + 0x218));
        m.call(SPRINTF, 0, {s, ::game::exe::var::rdata::rdata_D21F00, dlo(d[0]), dhi(d[0]), (uint32_t)t218, (uint32_t)(t218 >> 32), dlo(d[2]), dhi(d[2]), dlo(d[3]),
                            dhi(d[3]), dlo(d[4]), dhi(d[4]), dlo(d[5]), dhi(d[5]), dlo(d[6]), dhi(d[6]), dlo(d[7]),
                            dhi(d[7]), dlo(d[8]), dhi(d[8])});
        strcat_inl(m, buf, s);
    }
    if (m.u32(vB + 4)) m.call(CRT_FREE_, 0, {m.u32(vB + 4)});
    if (m.u32(vA + 4)) m.call(CRT_FREE_, 0, {m.u32(vA + 4)});
    return a3::fbits(res);
}


// x87 XZ distance of a point to an entity (+FCh / +104h) as the exe inlines it: fsub, fstp; dz*dz + dx*dx;
// sqrt (call _CIsqrt, a harness order mark) when > K CE3820, else 0
template <class M> inline uint32_t xz_dist_pt(M& m, uint32_t p, uint32_t e) {
    float dx = (float)xm_sub(m, dq(m.u32(p)), m.f32(e + 0xFC));
    float dz = (float)xm_sub(m, dq(m.u32(p + 8)), m.f32(e + 0x104));
    float d2 = (float)xr_add(m, xr_mul(m, dz, dz), xr_mul(m, dx, dx));
    if ((double)d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
        m.call(::game::exe::fn::libcrt::sqrt, 0);
        return a3::fbits((float)std::sqrt((double)d2));
    }
    return 0;
}

// 00A23980 BSP_AiPlanner_ChooseSpawnComposition: thiscall(planner), stack (float* pos or 0, vector<site*>* sites,
// float a2, a3 (EDX of MatchFinalWeight), a4 (spawn request), a5), RET 18h -> AL (1 = spawn request sent).
// For every support site: its supply classes (84D560 list -> 964790 vehicle classes, local vector), weight
// W = MatchFinalWeight(A0D1D0); game mode > 3: own team records (A07D40) before/after, the new tail moved to the
// front and resized (A06260). Score = InterpolateClamped(T100, T10C, T104, T108, dist(pos, site) / MinSpeed) * W
// (dist term = T100 without pos; score = K D7A24C with <= 1 site or no record). Best site (> CE4ADC start) keeps
// a copy of the records (A21D90). Best site: per record class / count / kind (1, 3 = class flag 0Fh and not 14h)
// and SquadSizeForClass (84CF80) -> SpawnManager request (94C830).
template <class M> uint32_t aip_spawncomp_a23980(M& m, uint32_t P, const uint32_t* a) {
    const uint32_t pos = a[0], sites = a[1];
    uint32_t res = 0, best = 0;
    uint32_t C = m.local(16), R = m.local(16), V = m.local(16), L = m.local(12), tmp = m.local(64);
    for (uint32_t o = 4; o < 16; o += 4) m.w32(C + o, 0);
    float bestv = q(m.u32(::game::exe::var::rdata::rdata_CE4ADC));
    int32_t ns = vcount(m, sites, 2);
    if (ns <= 0) return 0;
    for (int32_t i = 0; i < ns; ++i) {
        vcheck(m, sites, (uint32_t)i, 2);
        uint32_t site = m.u32(m.u32(sites + 4) + 4 * i);
        for (uint32_t o = 4; o < 16; o += 4) m.w32(R + o, 0);
        m.call(::game::exe::fn::supportSite::buildSupplyClassList, site, {L, m.u32(m.u32(P + 0x1C) + 0x24), 0});
        for (uint32_t o = 4; o < 16; o += 4) m.w32(V + o, 0);
        uint32_t head = m.u32(L + 4);
        for (uint32_t nd = m.u32(head); nd != m.u32(L + 4);) {
            uint32_t cls = m.callr(::game::exe::fn::unitClass::byNumber, m.u32(nd + 8), 1);
            uint32_t f = m.u32(V + 4), l = m.u32(V + 8);
            if (f && (uint32_t)((int32_t)(l - f) >> 2) < (uint32_t)((int32_t)(m.u32(V + 0xC) - f) >> 2)) {
                m.w32(l, cls);
                m.w32(V + 8, l + 4);
            } else {
                if (f > l) m.call(CRT_INVPARAM, 0);
                uint32_t val = m.local(4), rit = m.local(8);
                m.w32(val, cls);
                m.call(::game::exe::fn::other::fn_947940, V, {rit, V, l, val});
            }
            if (nd == m.u32(L + 4)) m.call(CRT_INVPARAM, 0);
            nd = m.u32(nd);
        }
        uint32_t cap = qb(m.callf(::game::exe::fn::units::highestPoints, m.u32(m.u32(P + 0x1C) + 0x20)));
        uint32_t mode = m.call(::game::exe::fn::session::gameMode, m.u32(::game::exe::var::theGame));
        float W;
        if (mode <= 3) {
            pose_refresh_inline(m, site, tmp);
            W = q(a3::fbits(m.callrf(::game::exe::fn::other::BSP_AiGroup_MatchFinalWeight, R, a[3], {V, cap, x87_pass(a[2]), site + 0xFC, 0, a[5],
                                                         x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A260))})));
        } else {
            m.callr(::game::exe::fn::ai::BSP_Ai_CollectTeamEntityRecords, m.u32(P + 0x30), R, {0, 1});
            int32_t n0 = vcount(m, R, 5);
            pose_refresh_inline(m, site, tmp);
            W = q(a3::fbits(m.callrf(::game::exe::fn::other::BSP_AiGroup_MatchFinalWeight, R, a[3], {V, cap, x87_pass(a[2]), site + 0xFC, 1, a[5],
                                                         x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A260))})));
            int32_t n1 = vcount(m, R, 5) - n0;
            for (int32_t k = 0; k < n1; ++k) {
                vcheck(m, R, (uint32_t)(n0 + k), 5);
                vcheck(m, R, (uint32_t)k, 5);
                uint32_t src = m.u32(R + 4) + 32 * (uint32_t)(n0 + k), dst = m.u32(R + 4) + 32 * (uint32_t)k;
                m.w32(dst, m.u32(src));
                m.w32(dst + 4, fcopy(m.u32(src + 4)));
                m.w32(dst + 8, fcopy(m.u32(src + 8)));
                m.w8(dst + 0xC, m.u8(src + 0xC));
                m.w32(dst + 0x10, m.u32(src + 0x10));
                m.w32(dst + 0x14, fcopy(m.u32(src + 0x14)));
                m.w32(dst + 0x18, fcopy(m.u32(src + 0x18)));
                m.w32(dst + 0x1C, m.u32(src + 0x1C));
            }
            // default record {0, ?, ?, 0, -1, K D7A260, K D7A24C, 0} by value (+4, +8, +0Dh.. are stack garbage)
            m.call(::game::exe::fn::AI::fn_A06260, R, {(uint32_t)n1, 0, 0, 0, 0, 0xFFFFFFFFu, m.u32(::game::exe::var::rdata::rdata_D7A260), m.u32(::game::exe::var::rdata::rdata_D7A24C), 0});
        }
        if (m.u32(R + 4) && vcount(m, R, 5)) {
            float sc = a3::bitsf(m.u32(::game::exe::var::rdata::rdata_D7A24C));
            if (ns > 1) {
                float ms = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_AiGroupRecords_MinSpeed, R)));
                double v;
                if (pos) {
                    pose_refresh_inline(m, site, tmp);
                    float d = q(xz_dist_pt(m, pos, site));
                    v = xm_div(m, (double)d, ms);
                } else {
                    v = dq(m.u32(m.call(TUNING, 0) + 0x100));
                }
                uint32_t vb = fst(v);
                uint32_t t108 = x87_pass(m.u32(m.call(TUNING, 0) + 0x108));
                uint32_t t104 = x87_pass(m.u32(m.call(TUNING, 0) + 0x104));
                uint32_t t10c = x87_pass(m.u32(m.call(TUNING, 0) + 0x10C));
                uint32_t t100 = x87_pass(m.u32(m.call(TUNING, 0) + 0x100));
                float it = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {t100, t10c, t104, t108, x87_pass(vb)});
                sc = (float)xm_mul(m, (double)it, W);
            }
            if (q(a3::fbits(sc)) > bestv) {
                best = site;
                m.call(::game::exe::fn::AI::fn_A21D90, C, {R});
                bestv = q(a3::fbits(sc));
            }
        }
        uint32_t f = m.u32(V + 4);
        if (f) m.call(CRT_FREE_, 0, {f});
        uint32_t hd = m.u32(L + 4);
        uint32_t nd = m.u32(hd);
        m.w32(hd, hd);
        m.w32(hd + 4, hd);
        while (nd != hd) {
            uint32_t nx = m.u32(nd);
            m.call(CRT_FREE_, 0, {nd});
            nd = nx;
        }
        m.call(CRT_FREE_, 0, {hd});
        if (m.u32(R + 4)) m.call(CRT_FREE_, 0, {m.u32(R + 4)});
    }
    if (best) {
        uint32_t nC = (uint32_t)vcount(m, C, 5);
        uint32_t D = m.local(16), E = m.local(16), F = m.local(16);
        for (uint32_t o = 4; o < 16; o += 4) m.w32(D + o, 0);
        m.call(::game::exe::fn::other::fn_A22290, D, {nC, 0});
        for (uint32_t o = 4; o < 16; o += 4) m.w32(E + o, 0);
        m.call(::game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, E, {nC, 0});
        for (uint32_t o = 4; o < 16; o += 4) m.w32(F + o, 0);
        m.call(::game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, F, {nC, 0});
        for (uint32_t k = 0; m.u32(C + 4) && k < (uint32_t)((int32_t)(m.u32(C + 8) - m.u32(C + 4)) >> 5); ++k) {
            uint32_t rec = m.u32(C + 4) + 32 * k;
            vcheck(m, D, k, 2);
            m.w32(m.u32(D + 4) + 4 * k, m.u32(rec));
            vcheck(m, E, k, 2);
            m.w32(m.u32(E + 4) + 4 * k, m.u32(rec + 0x10));
            uint32_t c = m.u32(rec);
            uint32_t kind = 1;
            if ((uint8_t)m.call(m.u32(m.u32(c) + 0x18), c, {0xF}))
                kind = (uint8_t)m.call(m.u32(m.u32(m.u32(rec)) + 0x18), m.u32(rec), {0x14}) ? 1u : 3u;
            vcheck(m, F, k, 2);
            m.w32(m.u32(F + 4) + 4 * k, kind);
            vcheck(m, F, k, 2);
            uint32_t slot = m.u32(F + 4) + 4 * k;
            m.w32(slot, m.call(::game::exe::fn::other::BSP_SupportSite_SquadSizeForClass, best, {m.u32(rec)}));
        }
        uint32_t team = m.u32(m.u32(P + 0x1C) + 0x20);
        uint32_t x = m.u32(m.u32(::game::exe::var::theGame) + team * 4 + 0x18CC);
        m.call(::game::exe::fn::other::spawn_manager_send_spawn_request_0094c830, m.u32(::game::exe::var::units::spawnManager), {team, D, best, m.u32(x + 0x2C), E, F, 0, a[4]});
        res = 1;
        if (m.u32(F + 4)) m.call(CRT_FREE_, 0, {m.u32(F + 4)});
        if (m.u32(E + 4)) m.call(CRT_FREE_, 0, {m.u32(E + 4)});
        if (m.u32(D + 4)) m.call(CRT_FREE_, 0, {m.u32(D + 4)});
    }
    if (m.u32(C + 4)) m.call(CRT_FREE_, 0, {m.u32(C + 4)});
    return res;
}


// std::list<entity*> push_back through the exe helpers (4C2220 node, 4CEE30 size += 1), list object {alloc, head, size}
template <class M> inline void list_push_back(M& m, uint32_t L, uint32_t pval) {
    uint32_t head = m.u32(L + 4);
    uint32_t nd = m.call(::game::exe::fn::shared::makeUnitNode, L, {head, m.u32(head + 4), pval});
    m.call(::game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount, L, {1});
    m.w32(head + 4, nd);
    m.w32(m.u32(nd + 4), nd);
}
// destroy a local std::list (inline in the exe): unlink, free every node, free the head
template <class M> inline void list_destroy(M& m, uint32_t L) {
    uint32_t hd = m.u32(L + 4);
    uint32_t nd = m.u32(hd);
    m.w32(hd, hd);
    m.w32(hd + 4, hd);
    while (nd != hd) {
        uint32_t nx = m.u32(nd);
        m.call(CRT_FREE_, 0, {nd});
        nd = nx;
    }
    m.call(CRT_FREE_, 0, {hd});
}
// squared XZ distance a - b (fsub mem, fstp; register order of the caller: sq_first squared first)
template <class M> inline float xz_d2(M& m, uint32_t ax, uint32_t az, uint32_t bx, uint32_t bz) {
    float dx = (float)xm_sub(m, dq(m.u32(ax)), m.f32(bx));
    float dz = (float)xm_sub(m, dq(m.u32(az)), m.f32(bz));
    return (float)xr_add(m, xr_mul(m, dz, dz), xr_mul(m, dx, dx));
}

// 00A13B60 BSP_AiCommand_CloseAttackTargetPass: thiscall(command; +4 = group), stack (float scale, float* pos,
// group* filter or 0, unused), RET 10h -> AL (1 = some member got an attack order).
// r = tuning+1F4h * scale. Candidates (local list): enemy units of the five session lists (+64h, +13Ch, +358h,
// +364h, +160h; flags +5Ch set, +5Dh/+5Eh/+60h clear; the first two lists: side == other side, the last three:
// side == other side or != own side) within r of pos (XZ). Per member (group list +563Ch): skip squadrons that
// cannot act (vt+5Ch(18h) / carrier +3D0h / SendEmptySquadronHome; or not vt+5Ch(6) / +538h vt+2Ch); its current
// target (vt+114h -> 71EB60 descriptor, resolved through the entity tables) joins the list when r <= d < 2r.
// Best = max over the list of CandidateTargetWeight(A0F810) * Interpolate(T1F8, 1, T1FC, 0, dist) * (in filter
// group ? T204 : 1) * (current target ? T200 : 1), only for weight > 0 or members of the filter group.
// Best found: IssueCommand(vt+5Ch(6) ? E08F78 : E08EF8, {1, 0, id +174h, best, F87574.., 0}, 1).
// Else when farther than min(160 * group size, 400) from pos: IssueMoveToMember(0.4 * own + 0.6 * pos).
template <class M> uint32_t aic_closepass_a13b60(M& m, uint32_t cmd, const uint32_t* a) {
    const uint32_t pos = a[1], filt = a[2];
    uint32_t res = 0;
    uint32_t tmp = m.local(64), slot = m.local(4), slot2 = m.local(4), S = m.local(0x18), tgtv = m.local(12);
    uint32_t T = m.call(TUNING, 0);
    float r = (float)xm_mul(m, dq(m.u32(T + 0x1F4)), a3::bitsf(a[0]));
    uint32_t side = m.u32(m.u32(cmd + 4) + 0x5638);
    uint32_t other = side == 0 ? 1u : 0u;
    float r2 = (float)xr_mul(m, r, r);
    uint32_t L = m.local(12);
    uint32_t hd = m.call(::game::exe::fn::other::fn_4C1630, L);
    m.w32(L + 4, hd);
    m.w32(L + 8, 0);
    static const uint32_t LISTS[5] = {0x64, 0x13C, 0x358, 0x364, 0x160};
    for (int li = 0; li < 5; ++li) {
        for (uint32_t n = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + LISTS[li]); n; n = m.u32(n + 4)) {
            uint32_t u = m.u32(n + 8);
            m.w32(slot, u);
            if (!m.u8(u + 0x5C) || m.u8(u + 0x5D) || m.u8(u + 0x60) || m.u8(u + 0x5E)) continue;
            uint32_t us = m.u32(u + 0x54);
            if (li < 2 ? us != other : (us != other && us == side)) continue;
            if (li == 0) { if (!m.u8(u + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, u); }
            else pose_refresh_inline(m, u, tmp);
            float d2 = xz_d2(m, u + 0xFC, u + 0x104, pos, pos + 8);
            if (r2 > d2) list_push_back(m, L, slot);
        }
    }
    uint32_t g = m.u32(cmd + 4);
    const uint32_t cont = g + 0x563C;
    uint32_t node = m.u32(m.u32(g + 0x5640));
    for (;;) {
        uint32_t gg = m.u32(cmd + 4);
        uint32_t head = m.u32(gg + 0x5640);
        if (cont != gg + 0x563C) m.call(CRT_INVPARAM, 0);
        if (node == head) break;
        if (node == m.u32(cont + 4)) m.call(CRT_INVPARAM, 0);
        uint32_t mb = m.u32(node + 8);
        do {   // one member; `break` = next member
            uint8_t al;
            if ((uint8_t)m.call(m.u32(m.u32(mb) + 0x5C), mb, {0x18})) {
                uint32_t cv = m.u32(mb + 0x3D0);
                if ((uint8_t)m.call(m.u32(m.u32(cv) + 0x5C), cv, {0x17}) && !m.u8(cv + 0xC24)) break;
                al = (uint8_t)m.call(::game::exe::fn::ai::BSP_AiCommand_SendEmptySquadronHome, mb);
            } else {
                if (!(uint8_t)m.call(m.u32(m.u32(mb) + 0x5C), mb, {6})) break;
                uint32_t x = m.u32(mb + 0x538);
                al = (uint8_t)m.call(m.u32(m.u32(x) + 0x2C), x);
            }
            if (al) break;
            uint32_t best = 0;
            float bestv = q(m.u32(::game::exe::var::rdata::rdata_CE4ADC));
            uint32_t tgt = 0;
            uint32_t c = m.call(m.u32(m.u32(mb) + 0x114), mb);
            if (c) {
                uint32_t d = m.call(::game::exe::fn::planes::orderedTarget, c);
                if (m.u8(d)) {
                    if (m.u32(d + 4) == 0) {
                        uint32_t idx = m.u16(d + 2);
                        if ((int32_t)idx < (int32_t)m.u32(::game::exe::var::data::endOfFirstUnits))
                            m.w32(d + 4, m.u32(m.u32(::game::exe::var::data::firstUnitTable) + ((idx - m.u32(::game::exe::var::planes::lowNumbers)) << 4) + 0xC));
                        else
                            m.w32(d + 4, m.u32(m.u32(::game::exe::var::data::secondUnitTable) + ((idx - m.u32(::game::exe::var::planes::highNumbers)) << 4) + 0xC));
                    }
                    tgt = m.u32(d + 4);
                }
            }
            if (tgt && !(uint8_t)m.call(m.u32(m.u32(tgt) + 0x5C), tgt, {2})) tgt = 0;
            m.w32(slot2, tgt);
            if (tgt && m.u32(tgt + 0x54) == other) {
                pose_refresh_inline(m, tgt, tmp);
                float d2 = xz_d2(m, tgt + 0xFC, tgt + 0x104, pos, pos + 8);
                if (!(d2 < r2 || d2 != d2 || r2 != r2) && xr_add(m, r2, r2) > (double)d2) list_push_back(m, L, slot2);
            }
            uint32_t lh = m.u32(L + 4);
            for (uint32_t ln = m.u32(lh); ln != m.u32(L + 4);) {
                if (ln == m.u32(L + 4)) m.call(CRT_INVPARAM, 0);
                uint32_t u = m.u32(ln + 8);
                uint8_t bl = filt ? (uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_ContainsEntity, filt, {u}) : 0;
                float w = q(a3::fbits(m.callrf(::game::exe::fn::ai::BSP_AiCommand_CandidateTargetWeight, mb, u, {})));
                if (!(0.0f >= w) || bl) {   // fcompi 0, w; jb: 0 < w or unordered
                    pose_refresh_inline(m, u, tmp);
                    pose_refresh_inline(m, mb, tmp);
                    float dx = (float)xm_sub(m, dq(m.u32(mb + 0xFC)), m.f32(u + 0xFC));
                    float dz = (float)xm_sub(m, dq(m.u32(mb + 0x104)), m.f32(u + 0x104));
                    float d2 = (float)xr_add(m, xr_mul(m, dz, dz), xr_mul(m, dx, dx));
                    uint32_t dist = 0;
                    if ((double)d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
                        m.call(::game::exe::fn::libcrt::sqrt, 0);
                        dist = a3::fbits((float)std::sqrt((double)d2));
                    }
                    uint32_t t1f8 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1F8));
                    uint32_t t1fc = x87_pass(m.u32(m.call(TUNING, 0) + 0x1FC));
                    float it = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {t1f8, 0x3F800000u, t1fc, 0, x87_pass(dist)});
                    w = (float)xm_mul(m, (double)it, w);
                    uint32_t f14 = bl ? m.u32(m.call(TUNING, 0) + 0x204) : m.u32(::game::exe::var::rdata::rdata_D7A24C);
                    uint32_t f5c = m.u32(::game::exe::var::rdata::rdata_D7A24C);
                    if (u == tgt) f5c = m.u32(m.call(TUNING, 0) + 0x200);
                    w = (float)xm_mul(m, xm_mul(m, dq(f5c), a3::bitsf(f14)), w);
                    if (w > bestv) { best = u; bestv = w; }
                }
                if (ln == m.u32(L + 4)) m.call(CRT_INVPARAM, 0);
                ln = m.u32(ln);
            }
            if (best) {
                res = 1;
                uint32_t kind = (uint8_t)m.call(m.u32(m.u32(mb) + 0x5C), mb, {6}) ? ::game::exe::var::attackMoveOrder : ::game::exe::var::orders;
                m.w8(S, 1); m.w8(S + 1, 0);
                w16(m, S + 2, m.u16(best + 0x174));
                m.w32(S + 4, best);
                m.w32(S + 8, m.u32(::game::exe::var::nowhere)); m.w32(S + 0xC, m.u32(::game::exe::var::data::data_F87578)); m.w32(S + 0x10, m.u32(::game::exe::var::data::data_F8757C));
                m.w32(S + 0x14, 0);
                m.call(::game::exe::fn::unit::orderGiven, mb, {kind, S, 1});
                break;
            }
            uint32_t gs = m.u32(m.u32(cmd + 4) + 0x5644);
            float n160 = (float)x87_reg(m, (double)(int32_t)gs * m.f64(::game::exe::var::rdata::rdata_D22C90));
            float R = m.f64(::game::exe::var::rdata::rdata_CE3D90) > (double)n160 ? m.f32(::game::exe::var::rdata::rdata_CFD710) : n160;
            float R2 = (float)xr_mul(m, q(a3::fbits(R)), q(a3::fbits(R)));
            pose_refresh_inline(m, mb, tmp);
            float d2 = xz_d2(m, mb + 0xFC, mb + 0x104, pos, pos + 8);
            if (!(d2 > R2)) break;
            pose_refresh_inline(m, mb, tmp);
            const double k4 = m.f64(::game::exe::var::rdata::rdata_CE65D0), k6 = m.f64(::game::exe::var::rdata::rdata_CEFF98);
            float ax = (float)x87_reg(m, dq(m.u32(mb + 0xFC)) * k4);
            float ay = (float)x87_reg(m, dq(m.u32(mb + 0x100)) * k4);
            float az = (float)xm_mul(m, k4, m.f32(mb + 0x104));
            float bx = (float)x87_reg(m, dq(m.u32(pos)) * k6);
            float by = (float)x87_reg(m, dq(m.u32(pos + 4)) * k6);
            float bz = (float)xm_mul(m, k6, m.f32(pos + 8));
            m.wf(tgtv, (float)xm_add(m, (double)bx, ax));
            m.wf(tgtv + 4, (float)xm_add(m, (double)by, ay));
            m.wf(tgtv + 8, (float)xm_add(m, (double)bz, az));
            m.callr(::game::exe::fn::other::BSP_AiCommand_IssueMoveToMember, mb, tgtv, {});
        } while (false);
        if (node == m.u32(cont + 4)) m.call(CRT_INVPARAM, 0);
        node = m.u32(node);
    }
    list_destroy(m, L);
    return res;
}

}  // namespace aip
