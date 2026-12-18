// port_ai_1211 lượt 4B (claude3, 11/12/2026): AI cluster ports, batch 12 (AvoidZone).
// Translated from bsp_vanilla.exe machine code (work/asm11/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b11.h"

namespace aip {

// next node of an AvoidZone segment list (+1Ch flag byte, +10h child, +18h sibling)
template <class M> inline uint32_t az_next(M& m, uint32_t s) {
    if (m.u8(s + 0x1C) == 0) {
        uint32_t c = m.u32(s + 0x10);
        if (c) return c;
    }
    return m.u32(s + 0x18);
}

// 00419FC0 BSP_AvoidZoneSegmentList_PointDistance: thiscall(list, float2* pt), RET 4 -> ST0 = min over the segments of
// Segment2f_PointDistance 00419AB0 (fastcall ecx = node, edx = node+8, push pt; ST0), start K D7A248.
template <class M> uint32_t az_ptdist_419fc0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t best = m.u32(::game::exe::var::rdata::rdata_D7A248);
    for (uint32_t s = m.u32(t); s; s = az_next(m, s)) {
        uint32_t d = a3::x87_pass(a3::fbits(m.callrf(::game::exe::fn::other::BSP_Segment2f_PointDistance, s, s + 8, {a[0]})));
        if (a3::bitsf(best) > a3::bitsf(d)) best = d;
    }
    return a3::x87_pass(best);
}

// 004158E0 BSP_AvoidZoneSegmentList_NearestHit: thiscall(list, ctx, float2* to, float2* io), RET 0Ch -> EAX = last
// node whose SegmentCrossing2D 004F3730 (fastcall ecx = ctx, edx = io, push node, node+8, hit*; AL) hit; io = hit.
template <class M> uint32_t az_nearesthit_4158e0(M& m, uint32_t t, const uint32_t* a) {
    if (m.u32(t) == 0) return 0;
    uint32_t pt = a[1], io = a[2];
    m.w32(io, a3::x87_pass(m.u32(pt)));
    m.w32(io + 4, a3::x87_pass(m.u32(pt + 4)));
    uint32_t hit = 0, L = m.local(8);
    for (uint32_t s = m.u32(t); s; s = az_next(m, s)) {
        if ((uint8_t)m.callr(::game::exe::fn::other::BSP_Math_SegmentCrossing2D, a[0], io, {s, s + 8, L})) {
            m.w32(io, m.u32(L));
            m.w32(io + 4, m.u32(L + 4));
            hit = s;
        }
    }
    return hit;
}

// 004171F0 BSP_AvoidZone_MinSegmentBoundaryDistance: thiscall(ring {float2** first, count}, float2* A, float2* B), RET 8
// -> ST0 = min over ring edges (prev, cur) of Segment2f_SegmentDistance 004F49F0 (ecx = {prev, cur}, edx = &cur copy,
// push &A copy, &B copy; ST0), start K D7A248.
template <class M> uint32_t az_minsegdist_4171f0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t best = m.u32(::game::exe::var::rdata::rdata_D7A248);
    uint32_t A = m.local(8), B = m.local(8), S = m.local(16);
    m.w32(A, m.u32(a[0]));
    m.w32(A + 4, m.u32(a[0] + 4));
    m.w32(B, m.u32(a[1]));
    m.w32(B + 4, m.u32(a[1] + 4));
    uint32_t it = m.u32(t);
    uint32_t pp = m.u32(it + m.u32(t + 4) * 4 - 4);
    uint32_t px = m.u32(pp), py = m.u32(pp + 4);
    for (; it != m.u32(t) + m.u32(t + 4) * 4; it += 4) {
        uint32_t e = m.u32(it);
        uint32_t cx = m.u32(e), cy = m.u32(e + 4);
        m.w32(S, px); m.w32(S + 4, py); m.w32(S + 8, cx); m.w32(S + 12, cy);
        uint32_t d = a3::x87_pass(a3::fbits(m.callrf(::game::exe::fn::other::BSP_Segment2f_SegmentDistance, S, S + 8, {A, B})));
        if (a3::bitsf(best) > a3::bitsf(d)) best = d;
        px = cx; py = cy;
    }
    return a3::x87_pass(best);
}

// 00417D60 BSP_AvoidZoneManager_PreviousLayerOrFirst: thiscall(mgr, int key), RET 4 -> EAX = +10h of the layer at the
// first index i with layer[i]+10h >= key (layers at +8, count +58h; i < 1 -> layer 0; i = count -> last).
template <class M> uint32_t az_prevlayer_417d60(M& m, uint32_t t, const uint32_t* a) {
    int32_t n = (int32_t)m.u32(t + 0x58);
    if (n <= 0) return 0;
    int32_t key = (int32_t)a[0], i = 0;
    for (;;) {
        if ((int32_t)m.u32(m.u32(t + 8 + 4 * (uint32_t)i) + 0x10) >= key) break;
        ++i;
        if (!(i < n)) break;
    }
    if (i < 1) return m.u32(m.u32(t + 8) + 0x10);
    if (i > n) i = n;
    return m.u32(m.u32(t + 4 + 4 * (uint32_t)i) + 0x10);
}

// 0041E000 BSP_AvoidZoneRegistry_EndLoad: thiscall(registry), RET 0. +10h = K CE38B8; when the registry is not empty,
// +10h = max over the n x n byte grid of the first layer (node +8 of the list +8) of byte * layer+10h.
// Out-of-range index: CRT invalid parameter 00BF6713 (ecx as the exe leaves it: column, or the grid size), as the exe.
template <class M> uint32_t az_endload_41e000(M& m, uint32_t t, const uint32_t*) {
    m.w32(t + 0x10, m.u32(::game::exe::var::rdata::rdata_CE38B8));
    if (m.u32(t + 0xC) == 0) return 0;
    uint32_t h = m.u32(t + 8), s = m.u32(h);
    if (s == h) m.call(::game::exe::fn::crt::invalidParameter, t);
    uint32_t e = m.u32(s + 8);
    int32_t n = (int32_t)m.u32(e + 8);
    if (n <= 0) return 0;
    for (int32_t r = 0; r < n; ++r) {
        for (int32_t c = 0; c < n; ++c) {
            int32_t w = (int32_t)m.u32(e + 8), lim = w - 1;
            int32_t x = r > lim ? lim : r;
            int32_t y = c < 0 ? 0 : (c > lim ? lim : c);
            uint32_t idx = (uint32_t)w * (uint32_t)y + (uint32_t)x;
            uint32_t base = m.u32(e + 0x1C);
            if (!base) m.call(::game::exe::fn::crt::invalidParameter, (uint32_t)y);                         // ecx = clamped column
            else if (!(idx < m.u32(e + 0x20) - base)) m.call(::game::exe::fn::crt::invalidParameter, m.u32(e + 0x20) - base);   // ecx = size
            uint32_t b = m.u8(m.u32(e + 0x1C) + idx);
            float v = (float)xm_mul(m, (double)b, m.f32(e + 0x10));
            float cur = q(m.u32(t + 0x10));
            m.w32(t + 0x10, a3::fbits(cur > v ? cur : v));
        }
    }
    return 0;
}

// 0041AEA0 BSP_AvoidZone_DistanceAndBoundaryDirection: thiscall(zone, float2* p, float margin, float2* dir), RET 0Ch
// -> ST0. Outside the bbox (+14h..+20h grown by margin): K D7A248, dir = 0. Inside the zone (ContainsPoint 00416B50):
// dir = normalised(closest offset boundary point 00416F30 - p), ST0 = 0. Otherwise min edge distance (00419AB0) with
// dir = normalised(p - clamped closest point 004F4B50) of the best edge.
template <class M> uint32_t az_distdir_41aea0(M& m, uint32_t z, const uint32_t* a) {
    uint32_t P = a[0], O = a[2];
    float b0 = q(m.u32(z + 0x14)), b1 = q(m.u32(z + 0x18)), b2 = q(m.u32(z + 0x1C)), b3 = q(m.u32(z + 0x20));
    m.w32(O, 0);
    m.w32(O + 4, 0);
    double mg = dq(a[1]);
    float lo0 = (float)xr_sub(m, (double)b0, mg);
    float hi0 = (float)xr_add(m, (double)b2, mg);
    float lo1 = (float)xr_sub(m, (double)b1, mg);
    float hi1 = (float)xm_add(m, mg, b3);
    float x = q(m.u32(P));
    if (!(x >= lo0) || !(hi0 > x)) return a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A248));
    float y = q(m.u32(P + 4));
    if (!(y >= lo1) || !(hi1 > y)) return a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A248));
    if ((uint8_t)m.call(::game::exe::fn::ai::BSP_AvoidZone_ContainsPoint, z, {P})) {
        uint32_t L18 = m.local(8), L58 = m.local(16), slot = m.local(4);
        m.w32(slot, a3::fbits(y));
        m.call(::game::exe::fn::ai::BSP_AvoidZone_ClosestOffsetBoundaryPoint, z, {P, L18, L58, slot, 0x3F800000u});
        uint32_t cx = m.u32(L18), cy = m.u32(L18 + 4);
        m.w32(O, cx);
        m.w32(O + 4, cy);
        float dx = (float)xm_sub(m, dq(cx), m.f32(P));
        m.w32(O, a3::fbits(dx));
        float dy = (float)xm_sub(m, dq(cy), m.f32(P + 4));
        m.w32(O + 4, a3::fbits(dy));
        double r = (double)q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, O)));
        float nx = (float)xr_mul(m, (double)dx, r);
        float ny = (float)xm_mul(m, r, dy);
        m.w32(O, a3::fbits(nx));
        m.w32(O + 4, a3::fbits(ny));
        return 0;
    }
    uint32_t best = m.u32(::game::exe::var::rdata::rdata_D7A248);
    uint32_t S = m.local(16), Lc = m.local(8);
    uint32_t it = m.u32(z);
    uint32_t pp = m.u32(it + m.u32(z + 4) * 4 - 4);
    uint32_t px = m.u32(pp), py = m.u32(pp + 4);
    for (; it != m.u32(z) + m.u32(z + 4) * 4; it += 4) {
        uint32_t e = m.u32(it);
        uint32_t cx = m.u32(e), cy = m.u32(e + 4);
        m.w32(S, px); m.w32(S + 4, py); m.w32(S + 8, cx); m.w32(S + 12, cy);
        uint32_t d = a3::x87_pass(a3::fbits(m.callrf(::game::exe::fn::other::BSP_Segment2f_PointDistance, S, S + 8, {P})));
        if (a3::bitsf(best) > a3::bitsf(d)) {
            best = d;
            uint32_t ep = m.call(::game::exe::fn::other::BSP_Segment2f_ClampedClosestPoint, S, {Lc, P});
            float dx = (float)xm_sub(m, dq(m.u32(P)), m.f32(ep));
            float dy = (float)xm_sub(m, dq(m.u32(P + 4)), m.f32(ep + 4));
            m.w32(O, a3::fbits(dx));
            m.w32(O + 4, a3::fbits(dy));
            double r = (double)q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, O)));
            m.w32(O, a3::fbits((float)xm_mul(m, r, dx)));
            m.w32(O + 4, a3::fbits((float)xm_mul(m, r, dy)));
        }
        px = cx; py = cy;
    }
    return a3::x87_pass(best);
}

// 00416F30 BSP_AvoidZone_ClosestOffsetBoundaryPoint: thiscall(ring {rec** first, count}, float2* p, float2* outC,
// float4* outEdge, uint8* outClamped, float s), RET 14h, void (all x87 inline, no calls). Ring record: +0 point,
// +8 edge dir, +10h normal, +18h length. For each edge (prev, cur): t = clamp(((p-prev).dir) / len) (<=0 -> prev,
// >= K D7A24C -> cur, else lerp), C = closest point; the nearest C (squared distance < best, start K D7A248) is moved
// along lerp(prev.n, cur.n, t) * s (when s != 0) and written out with the edge and the clamp flag.
template <class M> uint32_t az_closestoff_416f30(M& m, uint32_t t, const uint32_t* a) {
    uint32_t best = m.u32(::game::exe::var::rdata::rdata_D7A248);
    uint32_t pv = m.u32(t) + m.u32(t + 4) * 4 - 4;       // ebp: slot of the previous record
    uint32_t it = m.u32(t);
    if (it == m.u32(t) + m.u32(t + 4) * 4) return 0;
    double s = dq(a[4]);
    uint32_t sraw = a[4];
    const double one = 1.0;
    uint32_t K = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    for (;;) {
        uint32_t P = a[0];
        double px = dq(m.u32(P));
        uint32_t pr = m.u32(pv);
        float dxp = (float)xm_sub(m, px, m.f32(pr));
        double py = dq(m.u32(P + 4));
        float dyp = (float)xm_sub(m, py, m.f32(pr + 4));
        double A = xm_mul(m, dq(m.u32(pr + 0xC)), dyp);
        double B = xm_mul(m, (double)dxp, m.f32(pr + 8));
        float t1 = (float)xr_add(m, A, B);
        float u = (float)xm_div(m, (double)t1, m.f32(pr + 0x18));
        double tr;
        uint32_t cx, cy;
        uint8_t bl;
        uint32_t cr = m.u32(it);
        if (!(0.0f < u) && u == u) {                      // fcompi 0, u; jb not taken: u <= 0
            cx = m.u32(pr); cy = m.u32(pr + 4);
            tr = 0.0; bl = 1;
        } else if (!(u < a3::bitsf(K)) && u == u && a3::bitsf(K) == a3::bitsf(K)) {   // comiss; jb not taken
            cx = m.u32(cr); cy = m.u32(cr + 4);
            tr = dq(K); bl = 1;
        } else {
            tr = (double)u;
            float ex = (float)xm_sub(m, dq(m.u32(cr)), m.f32(pr));
            float ey = (float)xm_sub(m, dq(m.u32(cr + 4)), m.f32(pr + 4));
            float a0 = (float)xr_mul(m, (double)ex, tr);
            float a1 = (float)xr_mul(m, (double)ey, tr);
            cx = a3::fbits((float)xm_add(m, dq(m.u32(pr)), a0));
            cy = a3::fbits((float)xm_add(m, dq(m.u32(pr + 4)), a1));
            bl = 0;
        }
        double cxr = dq(cx), cyr = dq(cy);
        float dX = (float)xr_sub(m, cxr, px);
        float dY = (float)xr_sub(m, cyr, py);
        double xx = xr_mul(m, (double)dX, (double)dX);
        double yy = xr_mul(m, (double)dY, (double)dY);
        float d2 = (float)xr_add(m, yy, xx);
        if (a3::bitsf(best) > d2) {
            if (!(a3::bitsf(sraw) == 0.0f)) {
                float A0 = (float)xm_mul(m, tr, m.f32(cr + 0x10));
                float A1 = (float)xr_mul(m, dq(m.u32(cr + 0x14)), tr);
                float omt = (float)xr_sub(m, one, tr);
                float B0 = (float)xr_mul(m, dq(m.u32(pr + 0x10)), (double)omt);
                float B1 = (float)xm_mul(m, (double)omt, m.f32(pr + 0x14));
                float N0 = (float)xm_add(m, (double)B0, A0);
                float N1 = (float)xm_add(m, (double)B1, A1);
                float N0s = (float)xr_mul(m, (double)N0, s);
                float N1s = (float)xr_mul(m, (double)N1, s);
                cx = a3::fbits((float)xr_add(m, cxr, (double)N0s));
                cy = a3::fbits((float)xm_add(m, cyr, N1s));
            }
            best = a3::fbits(d2);
            m.w32(a[1], cx);
            m.w32(a[1] + 4, cy);
            m.w8(a[3], bl);
            uint32_t e = a[2];
            m.w32(e, a3::x87_pass(m.u32(m.u32(pv))));
            m.w32(e + 4, a3::x87_pass(m.u32(m.u32(pv) + 4)));
            m.w32(e + 8, a3::x87_pass(m.u32(m.u32(it))));
            m.w32(e + 12, a3::x87_pass(m.u32(m.u32(it) + 4)));
        }
        pv = it;
        it += 4;
        if (it == m.u32(t) + m.u32(t + 4) * 4) break;
    }
    return 0;
}

// st op st division at the thread precision (x87 NaN-pair rule, register operands)
template <class M> inline double xr_div2(M& m, double a, double b) {
    float r; if (a3::x87_nan2((float)a, (float)b, r, false)) return r; return x87_reg(m, a / b);
}

// 0041B290 BSP_AvoidZone_SlackTangent: thiscall(zone, out {float x, float y, uint8 ok +8}, float2* p, float margin),
// RET 0Ch, void. Outside the bbox (+14h..+20h grown by margin): ok = 0. Else n = (p - the
// closest boundary point 00416F30 (s = 0)) / |..| (|..| = 0 when |..|^2 <= K CE3820), negated (x K D7A250, len too) when p is
// inside (ContainsPoint 00416B50). len > margin: ok = 0; else g = margin - len, out = {g * n.y, K D7A208 - n.x * g
// (SSE subss)}, ok = 1. _CIsqrt 00BF7030 is a harness order marker (the port computes sqrt), as in A1CB80.
template <class M> uint32_t az_slacktan_41b290(M& m, uint32_t z, const uint32_t* a) {
    uint32_t O = a[0], P = a[1];
    float b0 = q(m.u32(z + 0x14)), b1 = q(m.u32(z + 0x18)), b2 = q(m.u32(z + 0x1C)), b3 = q(m.u32(z + 0x20));
    double mg = dq(a[2]);
    float lo0 = (float)xr_sub(m, (double)b0, mg);
    float hi0 = (float)xr_add(m, (double)b2, mg);
    float lo1 = (float)xr_sub(m, (double)b1, mg);
    float hi1 = (float)xm_add(m, mg, b3);
    float x = q(m.u32(P));
    if (!(x >= lo0) || !(hi0 > x)) { m.w8(O + 8, 0); return 0; }
    float y = q(m.u32(P + 4));
    if (!(y >= lo1) || !(hi1 > y)) { m.w8(O + 8, 0); return 0; }
    uint8_t in = (uint8_t)m.call(::game::exe::fn::ai::BSP_AvoidZone_ContainsPoint, z, {P});
    uint32_t C = m.local(8), E = m.local(16), slot = m.local(4);
    m.w32(slot, a3::fbits(y));
    m.call(::game::exe::fn::ai::BSP_AvoidZone_ClosestOffsetBoundaryPoint, z, {P, C, E, slot, 0});
    float dx = (float)xm_sub(m, dq(m.u32(P)), m.f32(C));
    float dy = (float)xm_sub(m, dq(m.u32(P + 4)), m.f32(C + 4));
    double xx = xr_mul(m, (double)dx, (double)dx);
    double yy = xr_mul(m, (double)dy, (double)dy);
    float d2 = (float)xr_add(m, yy, xx);
    float len = 0.0f;
    if ((double)d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
        m.call(::game::exe::fn::libcrt::sqrt, 0);
        len = (float)std::sqrt((double)d2);
    }
    float nx = (float)xr_div2(m, (double)dx, (double)len);
    float ny = (float)xr_div2(m, (double)dy, (double)len);
    if (in) {
        double k = m.f64(::game::exe::var::rdata::rdata_D7A250);
        nx = (float)xr_mul(m, (double)nx, k);
        ny = (float)xr_mul(m, (double)ny, k);
        len = q(a3::fbits((float)xr_mul(m, (double)len, k)));
    }
    double mv = dq(a[2]);
    if (!((double)len <= mv)) {                            // fcomi len, margin; jbe not taken (len > margin)
        if (len == len && mv == mv) { m.w8(O + 8, 0); return 0; }
    }
    m.w8(O + 8, 1);
    float g = (float)xr_sub(m, mv, (double)len);
    float nxg = (float)xr_mul(m, (double)nx, (double)g);
    float K = m.f32(::game::exe::var::rdata::rdata_D7A208);
    // subss NaN rule: first operand's NaN wins, then the second's (quieted)
    uint32_t o4 = (K != K) ? (m.u32(::game::exe::var::rdata::rdata_D7A208) | 0x400000u)
                : (nxg != nxg) ? (a3::fbits(nxg) | 0x400000u) : a3::fbits(K - nxg);
    m.w32(O + 4, o4);
    m.w32(O, a3::fbits((float)xm_mul(m, (double)g, ny)));
    return 0;
}

// grow a vector of pointers {data, count +4, cap +8} to cap c (exe inline: cap first, new[] (overflow -> -1),
// copy count entries, free the old block)
template <class M> inline void az_vgrow(M& m, uint32_t t, uint32_t c) {
    m.w32(t + 8, c);
    uint64_t by = (uint64_t)c * 4;
    uint32_t nb = m.call(::game::exe::fn::memory::takeBytes, 0, {by > 0xFFFFFFFFull ? 0xFFFFFFFFu : (uint32_t)by});
    if (m.u32(t)) {
        for (uint32_t i = 0; i < m.u32(t + 4); ++i) m.w32(nb + 4 * i, m.u32(m.u32(t) + 4 * i));
        m.call(::game::exe::fn::crt::free, 0, {m.u32(t)});
    }
    m.w32(t, nb);
}

// 0041A030 BSP_AvoidZone_CopyConstructWithOpaquePrefix: thiscall(zone, const zone* src), RET 4 -> EAX = zone.
// Copies +0Ch/+10h and the bbox +14h..+20h, reserves src.count, sets count = src.count (as the exe does, before
// the loop) and then appends a new 24h-byte copy (operator new 00BF681B) of every src record.
template <class M> uint32_t az_copyctor_41a030(M& m, uint32_t t, const uint32_t* a) {
    uint32_t s = a[0];
    m.w32(t, 0); m.w32(t + 4, 0); m.w32(t + 8, 0);
    m.w32(t + 0x10, m.u32(s + 0x10));
    m.w32(t + 0xC, m.u32(s + 0xC));
    for (uint32_t o = 0x14; o <= 0x20; o += 4) m.w32(t + o, a3::x87_pass(m.u32(s + o)));
    uint32_t n = m.u32(s + 4);
    if (n > m.u32(t + 8)) az_vgrow(m, t, n);
    m.w32(t + 4, n);
    for (uint32_t it = m.u32(s); it != m.u32(s) + m.u32(s + 4) * 4; it += 4) {
        uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x24});
        if (p) {
            uint32_t c = m.u32(it);
            for (uint32_t k = 0; k < 9; ++k) m.w32(p + 4 * k, a3::x87_pass(m.u32(c + 4 * k)));
        }
        uint32_t cap = m.u32(t + 8);
        if (m.u32(t + 4) == cap && 2 * cap + 2 > m.u32(t + 8)) az_vgrow(m, t, 2 * cap + 2);
        m.w32(m.u32(t) + m.u32(t + 4) * 4, p);
        m.w32(t + 4, m.u32(t + 4) + 1);
    }
    return t;
}

}  // namespace aip
