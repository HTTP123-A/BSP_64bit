// port_ai_1211 lượt 5 (claude3, 11/12/2026): AI cluster ports, batch 14 (AvoidZone).
// Translated from bsp_vanilla.exe machine code (work/asm5/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b13.h"
#include "ports_ai_b10.h"   // b10_xm_subr

namespace aip {

// CRT markers (the harness stubs them; the game hook skips the call and the port computes the value itself)
static const uint32_t CRT_SQRT = ::game::exe::fn::libcrt::sqrt, CRT_ATAN2 = ::game::exe::fn::libcrt::atan2;

// _CIatan2 00BF701A: st0 = atan2(st1, st0) of two floats loaded by fld dword; the result is stored as a float.
// The harness stub runs fpatan (Unicorn: host atan2 in double), the CPU's fpatan rounds once at the thread precision:
// <= 1 ULP apart after the fstp dword (threshold rule).
inline float b14_atan2f(float y, float x) { return (float)std::atan2((double)y, (double)x); }

// 00415970 BSP_AvoidZone_ClipSelectedArc: thiscall(segment list, float2* c, float r, float base, float* io), RET 10h
// -> EAX = last segment that moved *io (0 if none). For every segment {a +0, b +8} of the list (az_next order) that
// leaves the circle (|b-c|^2 >= r^2 or |a-c|^2 >= r^2) and whose closest point Q to c is within r (|Q-c| <= r):
// n = CircleSegmentIntersections 004F3BA0 (fastcall ecx = c, edx = a, push r, &b, hits[2]); span =
// SubtractWrappedAngle 00438B10(*io, base); for every hit h: ang = K CE3830 - atan2(h-c) (+ K CE3828 when < 0),
// d = SubtractWrappedAngle(ang, base); when d lies strictly between 0 and span (same sign), *io =
// AddWrappedAngle 00438AA0(base, d). sqrt (_CIsqrt 00BF7030) and atan2 (_CIatan2 00BF701A) are harness markers.
template <class M> uint32_t az_cliparc_415970(M& m, uint32_t t, const uint32_t* a) {
    uint32_t C = a[0], io = a[3];
    double rr = dq(a[1]);
    float r2 = (float)xr_mul(m, rr, rr);
    double eps = m.f64(::game::exe::var::rdata::rdata_CE3820);
    uint32_t res = 0;
    uint32_t hits = m.local(16);
    for (uint32_t s = m.u32(t); s; s = az_next(m, s)) {
        uint32_t b = s + 8;
        double cx = dq(m.u32(C));
        float d1x = (float)xr_sub(m, dq(m.u32(b)), cx);
        double cy = dq(m.u32(C + 4));
        float d1y = (float)xr_sub(m, dq(m.u32(b + 4)), cy);
        double ax = dq(m.u32(s));
        float d0x = (float)xr_sub(m, ax, cx);
        double ay = dq(m.u32(s + 4));
        float d0y = (float)xr_sub(m, ay, cy);
        float dist1 = (float)xr_add(m, xr_mul(m, d1y, d1y), xr_mul(m, d1x, d1x));
        if (!(dist1 >= r2)) {
            float dist0 = (float)xr_add(m, xr_mul(m, d0y, d0y), xr_mul(m, d0x, d0x));
            if (!(dist0 >= r2)) continue;                 // both ends inside (or NaN): next segment
        }
        float ex = (float)xr_sub(m, dq(m.u32(b)), ax);
        float ey = (float)xr_sub(m, dq(m.u32(b + 4)), ay);
        float len2 = (float)xr_add(m, xr_mul(m, ey, ey), xr_mul(m, ex, ex));
        float len = 0.0f;
        if ((double)len2 > eps) { m.call(CRT_SQRT, 0); len = (float)std::sqrt((double)len2); }
        float ux = (float)xr_div2(m, ex, len);
        float uy = (float)xr_div2(m, ey, len);
        float wx = (float)xr_sub(m, cx, ax);
        float wy = (float)xr_sub(m, cy, ay);
        float proj = (float)xr_add(m, xr_mul(m, wy, uy), xm_mul(m, wx, ux));
        uint32_t qx, qy;
        if (0.0f > proj) {                                 // before a: Q = a
            qx = a3::fbits((float)ax); qy = a3::fbits((float)ay);
        } else if (!(len > proj)) {                        // past b (or NaN): Q = b (movss, raw bits)
            qx = m.u32(b); qy = m.u32(b + 4);
        } else {
            float px = (float)xr_mul(m, ux, proj);
            float py = (float)xr_mul(m, proj, uy);
            qx = a3::fbits((float)xr_add(m, ax, px));
            qy = a3::fbits((float)xm_add(m, ay, py));
        }
        float vx = (float)b10_xm_subr(m, cx, a3::bitsf(qx));
        float vy = (float)xm_sub(m, dq(qy), (float)cy);
        float d2 = (float)xr_add(m, xr_mul(m, vy, vy), xr_mul(m, vx, vx));
        float dist = 0.0f;
        if ((double)d2 > eps) { m.call(CRT_SQRT, 0); dist = (float)std::sqrt((double)d2); }
        if (!((float)rr >= dist)) continue;                // fcomi r, dist; jb
        int32_t n = (int32_t)m.callr(::game::exe::fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0, C, s, {a3::x87_pass(a[1]), b, hits});
        if (n <= 0) continue;
        float span = q(a3::fbits(m.callf(::game::exe::fn::math::turnBetween, io, {a3::x87_pass(m.u32(io)), a3::x87_pass(a[2])})));
        for (int32_t i = 0; i < n; ++i) {
            float hx = (float)xm_sub(m, dq(m.u32(hits + 8 * (uint32_t)i)), m.f32(C));
            float hy = (float)xm_sub(m, dq(m.u32(hits + 8 * (uint32_t)i + 4)), m.f32(C + 4));
            m.call(CRT_ATAN2, 0);
            float at = b14_atan2f(hy, hx);
            float ang = at != at ? at : (float)x87_reg(m, m.f64(::game::exe::var::rdata::rdata_CE3830) - (double)at);
            if (0.0f > ang) ang = (float)x87_reg(m, (double)ang + m.f64(::game::exe::var::rdata::rdata_CE3828));
            float d = q(a3::fbits(m.callf(::game::exe::fn::math::turnBetween, 0, {a3::fbits(ang), a3::x87_pass(a[2])})));
            bool hit = span > 0.0f ? (d > 0.0f && span > d) : (0.0f > d && d > span);
            if (hit) {
                res = s;
                m.w32(io, a3::x87_pass(a3::fbits(m.callf(::game::exe::fn::math::addWrappedAngle, 0, {a3::x87_pass(a[2]), a3::fbits(d)}))));
            }
        }
    }
    return res;
}

// push_back of a pointer into {data, count +4, cap +8} as the exe inlines it (full: grow to 2*cap+2, az_vgrow)
template <class M> inline void az_vpush(M& m, uint32_t t, uint32_t p) {
    uint32_t cap = m.u32(t + 8);
    if (m.u32(t + 4) == cap && 2 * cap + 2 > m.u32(t + 8)) az_vgrow(m, t, 2 * cap + 2);
    m.w32(m.u32(t) + m.u32(t + 4) * 4, p);
    m.w32(t + 4, m.u32(t + 4) + 1);
}

// new 24h-byte corner record {x, z, 0 x6 (+0Ch via fld/fstp of +14h), +20h = K D7A260} (operator new 00BF681B)
template <class M> inline uint32_t az_newcorner(M& m, uint32_t x, uint32_t z) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x24});
    if (p) {
        m.w32(p, x);
        m.w32(p + 4, z);
        m.w32(p + 0x14, 0);
        m.w32(p + 0x10, 0);
        m.w32(p + 8, 0);
        m.w32(p + 0xC, a3::x87_pass(m.u32(p + 0x14)));
        m.w32(p + 0x18, 0);
        m.w32(p + 0x1C, 0);
        m.w32(p + 0x20, m.u32(::game::exe::var::rdata::rdata_D7A260));
    }
    return p;
}

// 0041CCD0 BSP_AvoidZone_ConstructFromScenePath: thiscall(zone, ScenePath* sc, dword key), RET 8 (SEH) -> EAX = zone.
// zone = {corner* data, count, cap, key +0Ch, entity +10h, bbox +14h..+20h}. Point i of the path (TransformPointToWorld
// 007AF800 (ecx = sc, out vec3, i) -> (x, z)); point 0 starts the bbox and the ring; point i >= 1 is appended (and fed to
// IncludePoint 00415010, ecx = bbox) when |p - last kept|^2 > K CE3880 (25). Then ClipWorldBoundsAndRebuildCorners
// 0041A540(&{E188A8+711Ch, +7120h, +7130h}, &{+7128h, +712Ch, +7124h}); a non-empty zone runs
// DeriveCornerGeometryAndWinding 0041A200(1) and keeps EntityAncestor 00923810(sc+14h, 1) when vt+5Ch(44h) holds.
template <class M> uint32_t az_fromscene_41ccd0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t sc = a[0];
    m.w32(t, 0);
    m.w32(t + 4, 0);
    m.w32(t + 8, 0);
    m.w32(t + 0xC, a[1]);
    m.w32(t + 0x10, 0);
    uint32_t f = m.u32(sc + 8);
    if (f && ((int32_t)(m.u32(sc + 0xC) - f) >> 2) != 0) {
        uint32_t L = m.local(12);
        m.call(::game::exe::fn::planes::pointOfPath, sc, {L, 0});
        uint32_t px = m.u32(L), pz = m.u32(L + 8);
        m.w32(t + 0x14, px);
        m.w32(t + 0x18, pz);
        m.w32(t + 0x1C, px);
        m.w32(t + 0x20, pz);
        az_vpush(m, t, az_newcorner(m, px, pz));
        f = m.u32(sc + 8);
        int32_t n = f ? (int32_t)(m.u32(sc + 0xC) - f) >> 2 : 0;
        uint32_t L2 = m.local(12), Pc = m.local(8);
        double K = m.f64(::game::exe::var::rdata::rdata_CE3880);
        for (int32_t i = 1; i < n; ++i) {
            uint32_t p = m.call(::game::exe::fn::planes::pointOfPath, sc, {L2, (uint32_t)i});
            uint32_t cx = m.u32(p), cz = m.u32(p + 8);
            float dx = (float)xm_sub(m, dq(cx), a3::bitsf(px));
            float dz = (float)xm_sub(m, dq(cz), a3::bitsf(pz));
            float d2 = (float)xr_add(m, xr_mul(m, dz, dz), xr_mul(m, dx, dx));
            if (!((double)d2 > K)) continue;
            az_vpush(m, t, az_newcorner(m, cx, cz));
            m.w32(Pc, cx);
            m.w32(Pc + 4, cz);
            m.call(::game::exe::fn::other::BSP_Geometry_IncludePoint, t + 0x14, {Pc});
            px = m.u32(Pc);
            pz = m.u32(Pc + 4);
        }
    }
    uint32_t G = m.u32(::game::exe::var::theGame);
    uint32_t A = m.local(12), B = m.local(12);
    m.w32(A, m.u32(G + 0x711C));
    m.w32(A + 4, m.u32(G + 0x7120));
    m.w32(A + 8, m.u32(G + 0x7130));
    m.w32(B, m.u32(G + 0x7128));
    m.w32(B + 4, m.u32(G + 0x712C));
    m.w32(B + 8, m.u32(G + 0x7124));
    m.call(::game::exe::fn::ai::BSP_AvoidZone_ClipWorldBoundsAndRebuildCorners, t, {A, B});
    if (m.u32(t + 4) == 0) return t;
    m.call(::game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding, t, {1});
    if (m.call(::game::exe::fn::entity::ancestor, m.u32(sc + 0x14), {1}) == 0) return t;
    uint32_t e = m.call(::game::exe::fn::entity::ancestor, m.u32(sc + 0x14), {1});
    if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {0x44}) == 0) return t;
    m.w32(t + 0x10, m.call(::game::exe::fn::entity::ancestor, m.u32(sc + 0x14), {1}));
    return t;
}

// clip a segment (ax, ay)-(bx, by) to the half-plane band 0 <= d.(q - p) of one axis (exe x87 inline, 415D70):
// s0 = d.(a - p), s1 = d.(b - p); nothing to do (return false) unless s0 > 1 or s1 > K D7A24C (1.0); s0 < 0 moves a to
// b + (a - b) * s1 / (s1 - s0), else s1 < 0 moves b to a + (b - a) * s0 / (s0 - s1). Values are floats (fstp dword).
template <class M> inline bool b14_clipband(M& m, double px, double py, uint32_t D, float& ax, float& ay, float& bx,
                                            float& by) {
    double dy = dq(m.u32(D + 4)), dx = dq(m.u32(D));
    float u0x = (float)xr_sub(m, ax, px), u0y = (float)xr_sub(m, ay, py);
    float u1x = (float)xr_sub(m, bx, px), u1y = (float)xr_sub(m, by, py);
    float s0 = (float)xr_add(m, xm_mul(m, dy, u0y), xm_mul(m, dx, u0x));
    float s1 = (float)xr_add(m, xm_mul(m, dy, u1y), xm_mul(m, dx, u1x));
    if (!((double)s0 > 1.0) && !(s1 > m.f32(::game::exe::var::rdata::rdata_D7A24C))) return false;
    if (0.0f > s0) {
        float ex = (float)xr_sub(m, ax, bx), ey = (float)xr_sub(m, ay, by);
        float tt = (float)b10_xr_div(m, s1, xr_sub(m, s1, s0));
        float m0 = (float)xr_mul(m, ex, tt), m1 = (float)xm_mul(m, tt, ey);
        ax = (float)xr_add(m, m0, bx);
        ay = (float)xr_add(m, m1, by);
    } else if (0.0f > s1) {
        float fx = (float)xr_sub(m, bx, ax), fy = (float)xr_sub(m, by, ay);
        float tt = (float)b10_xr_div(m, s0, xr_sub(m, s0, s1));
        float n0 = (float)xr_mul(m, fx, tt), n1 = (float)xm_mul(m, tt, fy);
        bx = (float)xr_add(m, n0, ax);
        by = (float)xr_add(m, n1, ay);
    }
    return true;
}

// 00415D70 BSP_AvoidZone_SelectedEndpointClearance: thiscall(segment list, float2* p, float r, float2* d1, float2* d2,
// unused, unused), RET 18h -> ST0 = min over the segments (az_next order) of sqrt(min |end - p|^2) - r, start K D7A248.
// Each segment is clipped by the band of d1 then of d2 (b14_clipband, skipped segment when either test fails); it counts
// only when one clipped end is farther than r (|end - p|^2 > r^2). _CIsqrt 00BF7030 is a harness marker.
template <class M> uint32_t az_endclear_415d70(M& m, uint32_t t, const uint32_t* a) {
    double rr = dq(a[1]);
    float r2 = (float)xr_mul(m, rr, rr);
    uint32_t best = m.u32(::game::exe::var::rdata::rdata_D7A248);
    uint32_t P = a[0];
    for (uint32_t s = m.u32(t); s; s = az_next(m, s)) {
        double px = dq(m.u32(P));
        float ax = q(m.u32(s)), ay = q(m.u32(s + 4)), bx = q(m.u32(s + 8)), by = q(m.u32(s + 0xC));
        if (!b14_clipband(m, px, dq(m.u32(P + 4)), a[2], ax, ay, bx, by)) continue;
        if (!b14_clipband(m, px, dq(m.u32(P + 4)), a[3], ax, ay, bx, by)) continue;
        double py = dq(m.u32(P + 4));
        float w0x = (float)xr_sub(m, ax, px), w0y = (float)xr_sub(m, ay, py);
        float w1x = (float)xr_sub(m, bx, px), w1y = (float)xr_sub(m, by, py);
        float d0 = (float)xr_add(m, xr_mul(m, w0y, w0y), xr_mul(m, w0x, w0x));
        float d1 = (float)xr_add(m, xr_mul(m, w1y, w1y), xr_mul(m, w1x, w1x));
        if (!(d0 > r2) && !(d1 > r2)) continue;
        float mn = d1 > d0 ? d0 : d1;
        m.call(CRT_SQRT, 0);
        float dist = (float)std::sqrt((double)mn);
        float c = (float)xm_sub(m, dist, a3::bitsf(a[1]));
        if (a3::bitsf(best) > c) best = a3::fbits(c);
    }
    return a3::x87_pass(best);
}

// bounds check of the 12-byte point vector {data +10h, end +14h} of an AvoidZonePath (exe inline: size = (end - data)
// / 12 truncated (imul 2AAAAAABh), unsigned i < size, else CRT invalid parameter 00BF6713)
template <class M> inline void b14_chk12(M& m, uint32_t v, uint32_t i) {
    uint32_t d = m.u32(v + 0x10);
    if (!d || !(i < (uint32_t)((int32_t)(m.u32(v + 0x14) - d) / 12))) m.call(CRT_INVPARAM, 0);
}

// 0041EA30 BSP_AvoidZonePath_SimplifyRing: stdcall(path* v, float* tuning), RET 8, void. Ring of n = size >= 10 points
// {x, y, z} (12 bytes, vector +10h/+14h). Index buffer idx[0..n] = 0..n (operator new 00BF55BE, freed 00BF6989).
// Pass: tol = InterpolateClamped 00419010(K CE38B8, K CE3854, K CE38C8, tuning[1], (float)(n - removed)) (ecx = idx[0]);
// walk the kept indices: from start A = pt[i0], extend the end C = pt[idx[e]] (index n wraps to 0) while every point k
// in (i0, idx[e]) stays within tol of the line through C with the normal (A - C) rotated by the exe's add/sub swap
// (dz' = dz + dx, dx' = dx - dz', dz'' = dz' + dx', normalised; |.| = 0 when |.|^2 <= K CE3820), |d| via * K CE38C0.
// A deviation steps the end back once (if past base + 1). Skipped indices are removed from idx (shift down), counted.
// Passes repeat while something was removed and n - removed > 10. Then every point whose index left idx is erased
// from the vector (elements moved down by fld/fstp, end -= 12). _CIsqrt 00BF7030 is a harness marker.
template <class M> uint32_t az_simplify_41ea30(M& m, uint32_t, const uint32_t* a) {
    uint32_t v = a[0];
    if (!v) return 0;
    uint32_t d0 = m.u32(v + 0x10);
    if (!d0) return 0;
    int32_t n = (int32_t)(m.u32(v + 0x14) - d0) / 12;
    if (n < 10) return 0;
    uint32_t n1 = (uint32_t)n + 1;                       // mul 4; seto -> -1
    uint32_t buf = m.call(::game::exe::fn::memory::takeBytes, 0, {n1 > 0x3FFFFFFFu ? 0xFFFFFFFFu : n1 * 4});
    for (int32_t i = 0; i <= n; ++i) m.w32(buf + 4 * (uint32_t)i, (uint32_t)i);
    uint8_t changed = 0, done = 0;
    int32_t removed = 0;
    double eps = m.f64(::game::exe::var::rdata::rdata_CE3820);
    auto pt = [&](uint32_t i, uint32_t& x, uint32_t& z) {
        uint32_t e = m.u32(v + 0x10) + i * 12;
        x = m.u32(e);
        z = m.u32(e + 8);
    };
    do {
        uint32_t i0 = m.u32(buf), edi = m.u32(buf + 4);
        float cnt = (float)(n - removed);
        done = 1;
        float tol = q(a3::fbits(m.callf(::game::exe::fn::math::rampThroughTwo, i0, {a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE38B8)), a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3854)),
                                                        a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE38C8)), a3::x87_pass(m.u32(a[1] + 4)),
                                                        a3::fbits(cnt)})));
        int32_t base = 0, ebx = 1;
        uint32_t Ax, Az, Bx, Bz;
        b14_chk12(m, v, i0);
        pt(i0, Ax, Az);
        uint32_t j = (int32_t)edi >= n ? 0u : edi;
        b14_chk12(m, v, j);
        pt(j, Bx, Bz);
        if ((int32_t)edi < n) {
            uint32_t cur = buf + 4;
            for (;;) {
                for (;;) {                                       // 41EBDE: extend the end
                    edi = m.u32(buf + 4 * (uint32_t)(ebx + 1));
                    ++ebx;
                    uint32_t j2 = (int32_t)edi >= n ? 0u : edi;
                    b14_chk12(m, v, j2);
                    uint32_t Cx, Cz;
                    pt(j2, Cx, Cz);
                    Bx = Cx; Bz = Cz;
                    float dx = (float)xm_sub(m, dq(Ax), a3::bitsf(Cx));
                    float dz = (float)xm_sub(m, dq(Az), a3::bitsf(Cz));
                    float dz1 = (float)xr_add(m, dz, dx);
                    float dx1 = (float)xr_sub(m, dx, dz1);
                    float dz2 = (float)xr_add(m, dz1, dx1);
                    float len2 = (float)xr_add(m, xr_mul(m, dz2, dz2), xr_mul(m, dx1, dx1));
                    float len = 0.0f;
                    if ((double)len2 > eps) { m.call(CRT_SQRT, 0); len = (float)std::sqrt((double)len2); }
                    float nx = (float)b10_xr_div(m, dx1, len);
                    float nz = (float)b10_xm_divr(m, len, dz2);
                    bool dev = false;
                    for (int32_t k = (int32_t)i0 + 1; k < (int32_t)edi; ++k) {
                        b14_chk12(m, v, (uint32_t)k);
                        uint32_t Px, Pz;
                        pt((uint32_t)k, Px, Pz);
                        float px = (float)xm_sub(m, dq(Px), a3::bitsf(Cx));
                        float pz = (float)xm_sub(m, dq(Pz), a3::bitsf(Cz));
                        float dd = (float)xr_add(m, xm_mul(m, pz, nz), xm_mul(m, px, nx));
                        if (0.0f > dd) dd = (float)x87_reg(m, (double)dd * m.f64(::game::exe::var::rdata::rdata_CE38C0));
                        if (dd > tol) { dev = true; break; }
                    }
                    if (dev) {
                        if (ebx > base + 1) {                    // step the end back once
                            edi = m.u32(buf + 4 * (uint32_t)(ebx - 1));
                            --ebx;
                            uint32_t j3 = (int32_t)edi >= n ? 0u : edi;
                            b14_chk12(m, v, j3);
                            pt(j3, Bx, Bz);
                        }
                        break;
                    }
                    if ((int32_t)edi >= n) break;
                }
                int32_t nb = base + 1;                           // 41EE16
                if (ebx > nb) {
                    removed = removed + (ebx - base) - 1;
                    done = 0;
                    changed = 1;
                    uint32_t c = cur;
                    for (int32_t e = ebx; e <= n; ++e, c += 4) m.w32(c, m.u32(buf + 4 * (uint32_t)e));
                }
                Ax = Bx; Az = Bz;
                cur += 4;
                ebx = nb;
                base = ebx;
                i0 = edi;
                if (!((int32_t)edi < n)) break;
            }
        }
    } while (n - removed > 10 && !done);
    if (changed && n > 0) {
        int32_t del = 0, e = 0;
        uint32_t off = 0;
        do {
            if (e + del >= (int32_t)m.u32(buf + 4 * (uint32_t)e)) {
                ++e;
                off += 12;
            } else {
                uint32_t dat = m.u32(v + 0x10);
                if (dat > m.u32(v + 0x14)) m.call(CRT_INVPARAM, 0);
                uint32_t p = m.u32(v + 0x10) + off;
                if (p > m.u32(v + 0x14) || p < m.u32(v + 0x10)) m.call(CRT_INVPARAM, 0);
                uint32_t end = m.u32(v + 0x14);
                for (uint32_t src = p + 12; src != end; src += 12) {
                    m.w32(src - 12, a3::x87_pass(m.u32(src)));
                    m.w32(src - 8, a3::x87_pass(m.u32(src + 4)));
                    m.w32(src - 4, a3::x87_pass(m.u32(src + 8)));
                }
                ++del;
                m.w32(v + 0x14, end - 12);
            }
        } while (e + del < n);
    }
    m.call(::game::exe::fn::crt::free, 0, {buf});
    return 0;
}

// Moore-neighbour directions of the grid tracer (jump tables 00422274 / 00422294): d = 0..7 -> (dx, dy)
static const int32_t B14_DX[8] = {0, 1, 1, 1, 0, -1, -1, -1};
static const int32_t B14_DY[8] = {-1, -1, 0, 1, 1, 1, 0, -1};

// 00421CE0 BSP_AvoidZone_TraceGridContours: stdcall(Landscape* L, uint8** cols, int step), RET 0Ch (SEH) -> EAX = new
// AvoidZonePath or 0. cols = (vt[L+3D0h]+10h() - 1) / step + 1, rows = (vt+14h() - 1) / step + 1 (idiv). The path is
// operator new 00BF681B(1Ch) + ctor 00421C10, path+0 = L. The first non-zero cell (row-major scan, y outer) starts a
// Moore-neighbour trace: cell = (dir + 8) << 3; probe the 8 neighbours from dir + 6 (mod 8) on; a turn (new dir) emits
// the world point ForwardLocalGridToWorldXZ 0087FC30(ecx = L, out, x * step, y * step) transformed by the inverse pose
// L+110h (built once: pose L+0CCh refreshed from parent L+3Ch (RefreshWorld 00414DB0, Multiply4x4 00413920) and
// BuildOrthogonalScaledAffineInverse 00B63D50 (ecx = L+110h, edx = L+0CCh)) into the path vector (PushBack 004215D0,
// ecx = path+0Ch, {X, 0, Z}); cell += dir; step. Stops back at the start with a visited neighbour (> 1) or after 25000
// turns. Then the traced bbox is cleared row by row (cells >= 40h carry in/out flags; rows stop when nothing cleared).
// Fewer than 3 points: the path is destroyed (free 00BF65AC of +10h and the path, NativeString +4/+8 returned to the
// pool 00419CC0 / 00BD1510) and 0 returned. step = 0 (or INT_MIN / -1) faults (#DE) in the exe: the port returns 0.
template <class M> uint32_t az_tracegrid_421ce0(M& m, uint32_t, const uint32_t* a) {
    uint32_t L = a[0], G = a[1];
    int32_t step = (int32_t)a[2];
    uint32_t o = m.u32(L + 0x3D0);
    int32_t w1 = (int32_t)(m.call(m.u32(m.u32(o) + 0x10), o) - 1u);
    if (step == 0 || (step == -1 && w1 == INT32_MIN)) return 0;
    int32_t cols = w1 / step + 1;
    o = m.u32(L + 0x3D0);
    int32_t h1 = (int32_t)(m.call(m.u32(m.u32(o) + 0x14), o) - 1u);
    if (step == -1 && h1 == INT32_MIN) return 0;
    int32_t rows = h1 / step + 1;
    uint32_t p0 = m.call(::game::exe::fn::crt::newMemory, 0, {0x1C});
    uint32_t path = p0 ? m.call(::game::exe::fn::other::fn_421C10, p0) : 0;
    m.w32(path, L);
    auto cell = [&](int32_t x, int32_t y) { return m.u32(G + 4 * (uint32_t)x) + (uint32_t)y; };
    int32_t sx = -1, sy = -1;
    for (int32_t yy = 0; yy < rows && sx < 0; ++yy)
        for (int32_t xx = 0; xx < cols; ++xx)
            if (m.u8(cell(xx, yy))) { sx = xx; sy = yy; break; }
    if (sx >= 0) {
        int32_t x = sx, y = sy, count = 0, minx = x, maxx = x, miny = y, maxy = y;
        uint32_t dir = 1;
        uint8_t cont = 1, val = 0;
        uint32_t outL = m.local(8), mL = m.local(64), vecL = m.local(12);
        do {
            m.w8(cell(x, y), (uint8_t)((dir + 8) << 3));
            uint32_t eb = dir + 5;
            if ((int32_t)eb > 7) eb -= 8;
            for (int32_t tries = 0;;) {
                if ((int32_t)eb > 6) eb -= 7; else eb += 1;
                int32_t nx = x, ny = y;
                val = 0;
                if (eb <= 7) { nx += B14_DX[eb]; ny += B14_DY[eb]; }
                if (nx >= 0 && ny >= 0 && nx < cols && ny < rows) {
                    val = m.u8(cell(nx, ny));
                    if ((int8_t)val > 0) break;
                }
                if (++tries >= 8) break;
            }
            if (eb != dir) {
                uint32_t p = m.call(::game::exe::fn::scene::Landscape_ForwardLocalGridToWorldXZ, L, {outL, a3::fbits((float)(int32_t)((uint32_t)x * (uint32_t)step)),
                                                  a3::fbits((float)(int32_t)((uint32_t)y * (uint32_t)step))});
                uint32_t wx = m.u32(p), wz = m.u32(p + 4);
                if (!m.u8(L + 0x10C)) {
                    if (!m.u8(L + 0xC8)) {
                        uint32_t par = m.u32(L + 0x3C);
                        if (par) m.call(::game::exe::fn::entity::refreshWorld, par);
                        par = m.u32(L + 0x3C);
                        uint32_t src = par ? m.call(::game::exe::fn::ship::multiplied, L + 0x74, {mL, par + 0xCC}) : L + 0x74;
                        for (uint32_t k = 0; k < 16; ++k) m.w32(L + 0xCC + 4 * k, a3::x87_pass(m.u32(src + 4 * k)));
                        m.w8(L + 0xC8, 1);
                        m.w8(L + 0x10C, 0);
                    }
                    m.w8(L + 0x10C, 1);
                    m.callr(::game::exe::fn::math::invertAffine, L + 0x110, L + 0xCC, {});
                }
                double X0 = dq(wx), Z0 = dq(wz);
                double s1 = xr_add(m, xr_mul(m, dq(m.u32(L + 0x120)), 0.0), xr_mul(m, dq(m.u32(L + 0x110)), X0));
                double s2 = xr_add(m, xr_mul(m, dq(m.u32(L + 0x130)), Z0), s1);
                float X = (float)xm_add(m, s2, m.f32(L + 0x140));
                double t1 = xr_add(m, xr_mul(m, 0.0, dq(m.u32(L + 0x128))), xr_mul(m, X0, dq(m.u32(L + 0x118))));
                double t2 = xr_add(m, t1, xm_mul(m, Z0, m.f32(L + 0x138)));
                float Z = (float)xm_add(m, t2, m.f32(L + 0x148));
                m.w32(vecL, a3::fbits(X));
                m.w32(vecL + 4, 0);
                m.w32(vecL + 8, a3::fbits(Z));
                m.call(::game::exe::fn::effect::appendMuzzle, path + 0xC, {vecL});
                ++count;
                dir = eb;
            }
            uint32_t gp = cell(x, y);
            m.w8(gp, (uint8_t)(m.u8(gp) + (uint8_t)eb));
            if (eb <= 7) { x += B14_DX[eb]; y += B14_DY[eb]; }
            if (((int8_t)val > 1 && x == sx && y == sy) || count > 25000) cont = 0;
            if (x < minx) minx = x;
            if (x > maxx) maxx = x;
            if (y < miny) miny = y;
            if (y > maxy) maxy = y;
        } while (cont);
        for (int32_t yy = miny; yy <= maxy; ++yy) {             // clear the traced bbox row by row
            cont = 0;
            val = 0;
            if (minx > maxx) break;
            for (int32_t xx = minx; xx <= maxx; ++xx) {
                uint32_t gp = cell(xx, yy);
                int8_t dl = (int8_t)m.u8(gp);
                uint8_t al = 0, bl = 0;
                if (dl >= 0x40) {
                    int32_t aa = (((int32_t)dl >> 3) - 4) & 7, cc = dl & 7;
                    bl = (aa < 6 && (cc == 7 || cc < aa)) ? 1 : 0;
                    if (aa < 2) al = (cc >= 3 || cc == 0) ? 1 : 0;
                    else al = (aa >= 4 && cc >= 3 && cc < aa) ? 1 : 0;
                }
                uint8_t cl = val;
                if (cl == 0) {
                    cl = bl;
                    val = bl;
                    if (!bl) continue;
                }
                if (dl > 0) { m.w8(gp, 0); cont = 1; }
                if (cl && al) val = 0;
            }
            if (!cont) break;
        }
    }
    uint32_t d = m.u32(path + 0x10);
    if (d && (uint32_t)((int32_t)(m.u32(path + 0x14) - d) / 12) >= 3) return path;
    if (m.u32(path + 0x10)) m.call(::game::exe::fn::ship::deleteSlot, 0, {m.u32(path + 0x10)});
    m.w32(path + 0x10, 0);
    m.w32(path + 0x14, 0);
    m.w32(path + 0x18, 0);
    uint32_t buf = m.u32(path + 8);
    if (buf) {
        uint32_t len1 = m.u32(path + 4) + 1;
        uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, buf);
        m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {buf, len1, 1});
    }
    m.call(::game::exe::fn::ship::deleteSlot, 0, {path});
    return 0;
}

// 00424D00 BSP_AvoidZoneManager_RebuildFromScene: thiscall(manager), RET 0 (SEH), void. ClearGroups 0041F600; every
// scene entity of E188A8+19CCh -> list +370h (next +4, entity +8) whose name (+158h, or E17654 / CE3870 when unset)
// starts with CE38AC (strncmp 00BF75B3, 9) goes to GroupForLayerOrCreate 00417CA0(layer) -> AddSceneEntity 0041D1E0;
// layer = 0, or sscanf 00BF7533(name, CE3998, &layer, &tmp) when it also starts with CE38A0 (10). Then layer 0 is
// created, and the distinct (float)(int) values of the ship tuning block (GameSettings 00424C40 -> 00837DE0) at +28h,
// +0, +8, +10h, +20h, +30h, +38h, +40h, +5Ch collect bit masks 10h, 20h .. 2000h in a local vector<{float, bits}>
// (Pod8Vector_Append 004223B0, a found key ORs its bit); each record ends in BuildDraftPhysicsForExistingGroup
// 00423C50(cvttss2si key, bits); the storage is freed (00BF65AC). Checked-iterator tests call 00BF6713 as the exe.
template <class M> uint32_t az_rebuild_424d00(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::ai::BSP_AvoidZoneManager_ClearGroups, t);
    uint32_t lst = m.u32(m.u32(::game::exe::var::theGame) + 0x19CC);
    uint32_t layerL = m.local(4), tmpL = m.local(4);
    for (uint32_t nd = m.u32(lst + 0x370); nd; nd = m.u32(nd + 4)) {
        uint32_t e = m.u32(nd + 8);
        uint32_t str = ::game::exe::var::text::null_name;
        if (m.u32(e + 0x154)) str = m.u32(e + 0x158) ? m.u32(e + 0x158) : ::game::exe::var::data::data_E17654;
        uint32_t r1 = m.call(::game::exe::fn::other::fn_BF75B3, 0, {str, ::game::exe::var::text::AvoidZone, 9});
        if (r1) continue;
        m.w32(layerL, r1);
        if (m.call(::game::exe::fn::other::fn_BF75B3, 0, {str, ::game::exe::var::text::AvoidZoneG, 10}) == 0) m.call(::game::exe::fn::other::FID_conflict_sscanf, tmpL, {str, ::game::exe::var::text::AvoidZoneG_s_d_03d, layerL, tmpL});   // ecx = &tmp (lea)
        uint32_t g = m.call(::game::exe::fn::ai::BSP_AvoidZoneManager_GroupForLayerOrCreate, t, {m.u32(layerL)});
        m.call(::game::exe::fn::ai::BSP_AvoidZoneGroup_AddSceneEntity, g, {e});
    }
    m.call(::game::exe::fn::ai::BSP_AvoidZoneManager_GroupForLayerOrCreate, t, {0});
    uint32_t gs = m.call(::game::exe::fn::settings::get, 0);
    uint32_t vec = m.local(16), rec = m.local(8);
    m.w32(vec + 4, 0);
    m.w32(vec + 8, 0);
    m.w32(vec + 0xC, 0);
    uint32_t tb = m.call(::game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, gs);
    m.w32(rec, a3::fbits((float)(int32_t)m.u32(tb + 0x28)));
    m.w32(rec + 4, 0x10);
    m.call(::game::exe::fn::other::STL_Pod8Vector_Append_004223B0, vec, {rec});
    static const uint32_t OFF[8] = {0, 8, 0x10, 0x20, 0x30, 0x38, 0x40, 0x5C};
    static const uint32_t BIT[8] = {0x20, 0x40, 0x80, 0x200, 0x400, 0x800, 0x1000, 0x2000};
    for (int k = 0; k < 8; ++k) {
        uint32_t last = m.u32(vec + 8), first = m.u32(vec + 4);
        if (first > last) { m.call(CRT_INVPARAM, 0); last = m.u32(vec + 8); first = m.u32(vec + 4); }
        if (first > last) { m.call(CRT_INVPARAM, 0); last = m.u32(vec + 8); first = m.u32(vec + 4); }
        uint32_t it = first;
        if (it != last) {
            float key = (float)(int32_t)m.u32(tb + OFF[k]);
            while (!(q(m.u32(it)) == key)) {
                it += 8;
                if (it == last) break;
            }
        }
        if (first > last) m.call(CRT_INVPARAM, 0);
        if (it == last) {
            m.w32(rec, a3::fbits((float)(int32_t)m.u32(tb + OFF[k])));
            m.w32(rec + 4, BIT[k]);
            m.call(::game::exe::fn::other::STL_Pod8Vector_Append_004223B0, vec, {rec});
        } else {
            if (!(it < m.u32(vec + 8))) m.call(CRT_INVPARAM, 0);
            m.w32(it + 4, m.u32(it + 4) | BIT[k]);
        }
    }
    for (uint32_t i = 0;; ++i) {
        uint32_t f = m.u32(vec + 4);
        if (!f) return 0;
        uint32_t l = m.u32(vec + 8);
        if (!(i < (uint32_t)((int32_t)(l - f) >> 3))) { m.call(::game::exe::fn::ship::deleteSlot, 0, {f}); return 0; }
        uint32_t el = f + i * 8;
        if (!(i < (uint32_t)((int32_t)(m.u32(vec + 8) - f) >> 3))) { m.call(CRT_INVPARAM, 0); f = m.u32(vec + 4); }
        m.call(::game::exe::fn::ai::BSP_AvoidZoneManager_BuildDraftPhysicsForExistin, t, {cvtt(m.f32(f + i * 8)), m.u32(el + 4)});
    }
}

// angle of (dx, dy) as the exe inlines it (415970, 422500): d2 = dy^2 + dx^2 > 1 -> K CE3830 - atan2(dy, dx)
// (_CIatan2 00BF701A marker), + K CE3828 when < 0; else 0
template <class M> inline float b14_angle(M& m, float dx, float dy) {
    float d2 = (float)xr_add(m, xr_mul(m, dy, dy), xr_mul(m, dx, dx));
    if (!((double)d2 > 1.0)) return 0.0f;
    m.call(CRT_ATAN2, 0);
    float at = b14_atan2f(dy, dx);
    float v = at != at ? at : (float)x87_reg(m, m.f64(::game::exe::var::rdata::rdata_CE3830) - (double)at);
    if (0.0f > v) v = (float)x87_reg(m, (double)v + m.f64(::game::exe::var::rdata::rdata_CE3828));
    return v;
}
// angle of (p - c) for two float2 records (p - c via fld p / fsub dword c)
template <class M> inline float b14_angle_pc(M& m, uint32_t px, uint32_t py, uint32_t c) {
    float dx = (float)xm_sub(m, dq(px), m.f32(c));
    float dy = (float)xm_sub(m, dq(py), m.f32(c + 4));
    return b14_angle(m, dx, dy);
}
// ring slot {rec** data, count} neighbours with wrap (exe inline): next of the last (or of end) -> data; count 0 -> data
template <class M> inline uint32_t b14_slot_next(M& m, uint32_t t, uint32_t p) {
    if (m.u32(t + 4) == 0) return m.u32(t);
    if (p == m.u32(t) + m.u32(t + 4) * 4 - 4) return m.u32(t);
    if (p == m.u32(t) + m.u32(t + 4) * 4) return m.u32(t);
    return p + 4;
}
template <class M> inline uint32_t b14_slot_prev(M& m, uint32_t t, uint32_t p) {
    if (m.u32(t + 4) == 0) return m.u32(t);
    if (p == m.u32(t)) return m.u32(t) + m.u32(t + 4) * 4 - 4;
    return p - 4;
}
// SSE subss a - b: the first NaN operand wins (quieted)
inline uint32_t b14_subss(uint32_t a, uint32_t b) {
    float fa = a3::bitsf(a), fb = a3::bitsf(b);
    if (fa != fa) return a | 0x400000u;
    if (fb != fb) return b | 0x400000u;
    return a3::fbits(fa - fb);
}

// tangent corner of 00422500: u = c - o1, w = c - o2 normalised (ReciprocalLength 00419260, ecx = &vec) and summed;
// |u|^2 <= K D7A288: u = the perpendicular of (o2 - c) (fwd: (qy, K D7A208 - qx), back: (K - qy, qx)), normalised.
// Output p = c + u * margin (fwd: c.x + sx, back: sx + c.x), u' = u + c; *out = p; margin > K CE38B8:
// SegmentHitPoint 00417EF0(ecx = AvoidZoneManager 004218E0(), ring+0Ch, &u', &p, out).
template <class M> inline void b14_tancorner(M& m, uint32_t t, uint32_t C, uint32_t o1, uint32_t o2, bool fwd,
                                             uint32_t margin, uint32_t out) {
    uint32_t U = m.local(8), W = m.local(8);
    float uy = (float)xm_sub(m, dq(m.u32(C + 4)), m.f32(o1 + 4));
    float ux = (float)xm_sub(m, dq(m.u32(C)), m.f32(o1));
    m.w32(U, a3::fbits(ux));
    m.w32(U + 4, a3::fbits(uy));
    float wx = (float)xm_sub(m, dq(m.u32(C)), m.f32(o2));
    float wy = (float)xm_sub(m, dq(m.u32(C + 4)), m.f32(o2 + 4));
    m.w32(W, a3::fbits(wx));
    m.w32(W + 4, a3::fbits(wy));
    float r1 = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, U)));
    float nux = (float)xm_mul(m, r1, ux), nuy = (float)xm_mul(m, r1, uy);
    float r2 = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, W)));
    float nwx = (float)xm_mul(m, r2, wx), nwy = (float)xm_mul(m, r2, wy);
    ux = (float)xm_add(m, nwx, nux);
    uy = (float)xm_add(m, nwy, nuy);
    m.w32(U, a3::fbits(ux));
    m.w32(U + 4, a3::fbits(uy));
    float b2 = (float)xr_add(m, xr_mul(m, uy, uy), xr_mul(m, ux, ux));
    float tx, ty;
    if (b2 > m.f32(::game::exe::var::rdata::rdata_D7A288)) {
        float r3 = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, U)));
        tx = (float)xm_mul(m, r3, ux);
        ty = (float)xm_mul(m, r3, uy);
    } else {
        float qx = (float)xm_sub(m, dq(m.u32(o2)), m.f32(C));
        float qy = (float)xm_sub(m, dq(m.u32(o2 + 4)), m.f32(C + 4));
        uint32_t K = m.u32(::game::exe::var::rdata::rdata_D7A208);
        if (fwd) {
            uint32_t kq = b14_subss(K, a3::fbits(qx));
            m.w32(U, a3::fbits(qy));
            m.w32(U + 4, kq);
            float r4 = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, U)));
            tx = (float)xm_mul(m, r4, qy);
            ty = (float)xm_mul(m, r4, a3::bitsf(kq));
        } else {
            uint32_t kq = b14_subss(K, a3::fbits(qy));
            m.w32(U, kq);
            m.w32(U + 4, a3::fbits(qx));
            float r4 = q(a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, U)));
            tx = (float)xm_mul(m, r4, a3::bitsf(kq));
            ty = (float)xm_mul(m, r4, qx);
        }
    }
    float mg = q(margin);
    float sx = (float)xr_mul(m, tx, mg), sy = (float)xr_mul(m, mg, ty);
    float px = fwd ? (float)xm_add(m, dq(m.u32(C)), sx) : (float)xm_add(m, sx, m.f32(C));
    float py = (float)xm_add(m, dq(m.u32(C + 4)), sy);
    m.w32(W, a3::fbits(px));
    m.w32(W + 4, a3::fbits(py));
    m.w32(U, a3::fbits((float)xr_add(m, tx, dq(m.u32(C)))));
    m.w32(U + 4, a3::fbits((float)xm_add(m, ty, m.f32(C + 4))));
    m.w32(out, a3::fbits(px));
    m.w32(out + 4, a3::fbits(py));
    if (a3::bitsf(margin) > m.f32(::game::exe::var::rdata::rdata_CE38B8)) {
        uint32_t mgr = m.call(::game::exe::fn::zones::all, 0);
        m.call(::game::exe::fn::ai::BSP_AvoidZoneManager_SegmentHitPoint, mgr, {m.u32(t + 0xC), U, W, out});
    }
}

// 00422500 BSP_AvoidZone_TangentCorners: thiscall(ring {rec** data, count, -, +0Ch}, float x, float y, int start,
// int stop, int dir, float margin, float2* outBack, float2* outFwd, int* idxBack, int* idxFwd), RET 28h -> EAX.
// margin < K D7A24C (1) -> 1. rel = SubtractWrappedAngle 00438B10(angle(p - P0), angle(P1 - P0)) (P0 = start record,
// P1 its next). Forward (dir >= 0): walk the next records C (at most stop - start (wrapped) steps when stop >= 0,
// else n + 1): rel -= C+1Ch; once rel >= 0 with the flag (K D7A3A0 > rel at start, or rel went < 0) the corner whose
// SubtractWrappedAngle(angle(N - C), angle(p - C)) < 0 is the forward tangent: b14_tancorner(C, N, prev),
// *idxFwd = start + k (mod n), result 1. Backward (dir <= 0): same from the record after start towards the previous
// records (rel += C+1Ch, flag K CE3928 < rel), corner with SubtractWrappedAngle(angle(Pv - C), angle(p - C)) > 0:
// b14_tancorner(C, Pv, N), *idxBack = start - k (mod n), returns result - 1; no backward corner: returns result.
template <class M> uint32_t az_tangent_422500(M& m, uint32_t t, const uint32_t* a) {
    int32_t n = (int32_t)m.u32(t + 4);
    uint32_t margin = a[5];
    if (m.f32(::game::exe::var::rdata::rdata_D7A24C) > a3::bitsf(margin)) margin = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    uint32_t res = 0;
    int32_t lim = -1, k = 0;
    uint32_t ps = m.u32(t) + a[2] * 4;
    uint32_t nx = b14_slot_next(m, t, ps);
    uint32_t P0 = m.u32(ps);
    float ang0 = b14_angle_pc(m, a[0], a[1], P0);
    uint32_t P1 = m.u32(nx);
    float ang1 = b14_angle_pc(m, m.u32(P1), m.u32(P1 + 4), P0);
    float rel = q(a3::fbits(m.callf(::game::exe::fn::math::turnBetween, 0, {a3::fbits(ang0), a3::fbits(ang1)})));
    uint8_t flag = m.f64(::game::exe::var::rdata::rdata_D7A3A0) > (double)rel ? 1 : 0;
    if ((int32_t)a[3] >= 0) {
        lim = (int32_t)(a[3] - a[2]);
        if (lim < 0) lim += n;
    }
    if ((int32_t)a[4] >= 0 && n >= 0) {
        uint32_t ed = nx;
        for (;;) {
            ++k;
            if (lim > 0 && k > lim) break;
            uint32_t eb = ed;
            ed = b14_slot_next(m, t, ed);
            uint32_t C = m.u32(eb);
            rel = (float)xm_sub(m, rel, m.f32(C + 0x1C));
            if (rel >= 0.0f) {
                if (flag) {
                    uint32_t N = m.u32(ed);
                    float angA = b14_angle_pc(m, m.u32(N), m.u32(N + 4), C);
                    float angB = b14_angle_pc(m, a[0], a[1], C);
                    float d = q(a3::fbits(m.callf(::game::exe::fn::math::turnBetween, 0, {a3::fbits(angA), a3::fbits(angB)})));
                    if (0.0f > d) {
                        uint32_t Pv = m.u32(b14_slot_prev(m, t, eb));
                        b14_tancorner(m, t, C, m.u32(ed), Pv, true, margin, a[7]);
                        int32_t ix = k + (int32_t)a[2];
                        if (ix >= n) ix -= n;
                        m.w32(a[9], (uint32_t)ix);
                        res = 1;
                        break;
                    }
                } else if (0.0f > rel) {
                    flag = 1;
                }
            } else if (!flag && 0.0f > rel) {
                flag = 1;
            }
            if (!(k <= n)) break;
        }
    }
    k = 0;
    uint32_t bp = ps;
    uint32_t Nb = m.u32(b14_slot_next(m, t, ps));
    float b0 = b14_angle_pc(m, a[0], a[1], Nb);
    uint32_t P0b = m.u32(ps);
    float b1 = b14_angle_pc(m, m.u32(P0b), m.u32(P0b + 4), Nb);
    rel = q(a3::fbits(m.callf(::game::exe::fn::math::turnBetween, 0, {a3::fbits(b0), a3::fbits(b1)})));
    flag = (double)rel > m.f64(::game::exe::var::rdata::rdata_CE3928) ? 1 : 0;
    if ((int32_t)a[3] >= 0) {
        lim = (int32_t)(a[2] - a[3]);
        if (lim < 0) lim += n;
    }
    if ((int32_t)a[4] > 0 || n < 0) return res;
    for (;;) {
        ++k;
        if (lim > 0 && k > lim) break;
        uint32_t eb = bp;
        bp = b14_slot_prev(m, t, bp);
        uint32_t C = m.u32(eb);
        rel = (float)xm_add(m, dq(m.u32(C + 0x1C)), rel);
        if (0.0f >= rel) {
            if (flag) {
                uint32_t Pv = m.u32(bp);
                float angA = b14_angle_pc(m, m.u32(Pv), m.u32(Pv + 4), C);
                float angB = b14_angle_pc(m, a[0], a[1], C);
                float d = q(a3::fbits(m.callf(::game::exe::fn::math::turnBetween, 0, {a3::fbits(angA), a3::fbits(angB)})));
                if (d > 0.0f) {
                    b14_tancorner(m, t, C, m.u32(bp), m.u32(b14_slot_next(m, t, eb)), false, margin, a[6]);
                    int32_t ix = (int32_t)a[2] - k;
                    if (ix < 0) ix += n;
                    m.w32(a[8], (uint32_t)ix);
                    return res - 1;
                }
            } else if (rel > 0.0f) {
                flag = 1;
            }
        } else if (!flag && rel > 0.0f) {
            flag = 1;
        }
        if (!(k <= n)) break;
    }
    return res;
}

}  // namespace aip
