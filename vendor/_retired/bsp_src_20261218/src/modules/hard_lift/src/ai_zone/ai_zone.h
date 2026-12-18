// ai_zone.h - hard_lift group ai_zone (namespace hl::ai_zone). CHUA THU trong game.
// claude3 lift_hard_1211, 11/12/2026. Hand port of:
//   0041CCD0 BSP_AvoidZone_ConstructFromScenePath     thiscall, ret 8, returns this
//   00421CE0 BSP_AvoidZone_TraceGridContours          stdcall 3 args (ECX not read), ret 0xC, returns zone or 0
//   00424D00 BSP_AvoidZoneManager_RebuildFromScene    thiscall, ret 0
//   004F3EF0 BSP_Geometry_BarycentricCoordinates2D    ECX/EDX = out pointers + 9 stack args, ret 0x24
//   0080C060 BSP_TurnPathCircleToCircleCandidates     thiscall, 8 stack args (2 circles by value), ret 0x20
// x87 math: R = float (PC24) / double (PC53), one rounding per x87 op, F() = fstp dword.
// CRT sqrt / atan2 are computed inline (the exe runs the real CRT in the harness, inputs kept finite).
#pragma once
#include "hl_core.h"
namespace hl {
namespace ai_zone {

// cvttss2si: NaN / out of range -> 0x80000000
inline u32 cvtt_ss(float f) {
    if (!(f >= -2147483648.0f && f < 2147483648.0f)) return 0x80000000u;
    return (u32)(i32)f;
}

// ---------------------------------------------------------------------------------------------- 004F3EF0
// P0=(A0,A1) P1=(A2,A3) P2=(A4,A5) P=(A6,A7); A8 = out v; EDX = out u; ECX = out w = 1 - u - v.
template <class R, class E>
void bary_4f3ef0(E& e, u32 ecx, u32 edx, const u32* A) {
    auto L = [&](int i) { return (R)fb(A[i]); };
    const float t0 = F<R>(L(2) - L(0));
    const float t1 = F<R>(L(3) - L(1));
    const float t2 = F<R>(L(4) - L(0));
    const float t3 = F<R>(L(5) - L(1));
    const float t4 = F<R>(L(6) - L(0));
    const float t5 = F<R>(L(7) - L(1));
    R q0 = (R)t0, q1 = (R)t1, q2 = (R)t2, q3 = (R)t3, q4 = (R)t4, q5 = (R)t5;
    R a, b;
    a = q0 * q0; b = q1 * q1; const float d00 = F<R>(a + b);
    a = q3 * q1; b = q2 * q0; const float d01 = F<R>(a + b);
    a = q2 * q2; b = q3 * q3; const float d11 = F<R>(a + b);
    a = q1 * q5; b = q0 * q4; const float d02 = F<R>(a + b);
    a = q2 * q4; b = q3 * q5; const float d12 = F<R>(a + b);
    R D00 = (R)d00, D01 = (R)d01, D11 = (R)d11, D02 = (R)d02, D12 = (R)d12;
    a = D11 * D00; b = D01 * D01; const float den = F<R>(a - b);
    R DEN = (R)den;
    a = D11 * D02; b = D12 * D01; R un = a - b;
    R u = un / DEN;
    e.wf(edx, F<R>(u));
    a = D00 * D12; b = D01 * D02; R vn = a - b;
    const float v = F<R>(vn / DEN);
    e.wf(A[8], v);
    R uf = (R)e.rf(edx);
    R w = ((R)1.0 - uf) - (R)v;
    e.wf(ecx, F<R>(w));
}

// ---------------------------------------------------------------------------------------------- 0080C060
// circle c1 = A0..A3 (x, y, r, byte dir), c2 = A4..A7. Clears the candidate list (0x80BD40), returns early when the
// circles overlap with different turn directions, swaps so r1 <= r2, computes theta = atan2 of the centre line and
// the tangent offset phi (AsinClamped 0x42CF10), then TurnPathTangentPoints (0x80BA00, two 0x14-byte circle+angle
// structs by value, out 0x18 bytes) and CandidateListPush (0x80BEA0, the 0x18 bytes by value).
template <class R, class E>
void turn_c2c_80c060(E& e, u32 self, const u32* A) {
    call_v(e, 0x80BD40, self, {});
    u32 a[8];
    for (int i = 0; i < 8; ++i) a[i] = A[i];
    const float dx = F<R>((R)fb(a[0]) - (R)fb(a[4]));
    const float dy = F<R>((R)fb(a[1]) - (R)fb(a[5]));
    R p = (R)dy * (R)dy, q = (R)dx * (R)dx;
    const float d2 = F<R>(q + p);
    float D = 0.0f;
    if ((double)d2 > 1e-10) D = (float)std::sqrt((double)d2);      // _CIsqrt; fstp
    u8 bl = (u8)a[7];
    const R sum = (R)fb(a[6]) + (R)fb(a[2]);
    if ((double)sum > (double)D && (u8)a[3] != bl) return;
    bool sw = false;
    if (fb(a[2]) > fb(a[6])) {
        for (int i = 0; i < 3; ++i) { u32 t = a[i]; a[i] = a[4 + i]; a[4 + i] = t; }
        const u8 al = (u8)a[3];
        a[3] = (a[3] & 0xFFFFFF00u) | bl;
        bl = al;
        sw = true;
    }
    const float ddy = F<R>((R)fb(a[5]) - (R)fb(a[1]));
    const float ddx = F<R>((R)fb(a[4]) - (R)fb(a[0]));
    const float th = (float)std::atan2((double)ddy, (double)ddx);   // _CIatan2(ST1=dy, ST0=dx); fstp
    const u8 cl = (u8)a[3];
    const R ratio = (R)fb(a[6]) / (R)fb(a[2]);
    float ph;
    bool have = false;
    float x = 0.0f;
    if (cl == bl) {
        const float k = F<R>(ratio - (R)1.0);
        if ((double)k > 0.0) {
            const float t = F<R>((R)D / (R)k);
            x = F<R>((R)fb(a[2]) / (R)t);
        } else {
            ph = fb(0x3FC90FDBu);     // movss [0xCE3C64] = 1.5707964f
            have = true;
        }
    } else {
        const float k = F<R>(ratio + (R)1.0);
        const float t = F<R>((R)D / (R)k);
        x = F<R>((R)fb(a[2]) / (R)t);
    }
    if (!have) {
        const double as = call_d(e, 0x42CF10, 0, {bf(x)});
        const float asf = (float)as;
        ph = F<R>((R)1.5707963705062866 - (R)asf);
    }
    const R TH = (R)th, PH = (R)ph;
    const float tB = F<R>((R)3.1415927410125732 + TH);
    const R TB = (R)tB;
    // S1 = first struct pushed (memory args 5..9), S2 = second (args 0..4)
    u32 g[10];
    auto put = [&](int base, int c, u32 dir, float ang) {
        g[base] = a[c]; g[base + 1] = a[c + 1]; g[base + 2] = a[c + 2]; g[base + 3] = dir; g[base + 4] = bf(ang);
    };
    if (cl != 0) {
        if (bl != 0) {
            if (!sw) { const float f = F<R>(TH - PH); put(5, 4, bl, f); put(0, 0, cl, f); }
            else { const float f = F<R>(TH + PH); put(5, 0, cl, f); put(0, 4, bl, f); }
        } else {
            if (!sw) { put(5, 4, 0, F<R>(TB - PH)); put(0, 0, cl, F<R>(TH - PH)); }
            else { put(5, 0, cl, F<R>(TH + PH)); put(0, 4, 0, F<R>(PH + TB)); }
        }
    } else {
        if (bl == 0) {
            if (!sw) { const float f = F<R>(TH + PH); put(5, 4, 0, f); put(0, 0, 0, f); }
            else { const float f = F<R>(TH - PH); put(5, 0, 0, f); put(0, 4, 0, f); }
        } else {
            if (!sw) { put(5, 4, bl, F<R>(TB + PH)); put(0, 0, 0, F<R>(TH + PH)); }
            else { put(5, 0, 0, F<R>(TH - PH)); put(0, 4, bl, F<R>(TB - PH)); }
        }
    }
    const u32 m = e.local_mark();
    const u32 out = e.local(0x18);
    e.call(0x80BA00, out, g, 10, RET_VOID);
    u32 o[6];
    for (int i = 0; i < 6; ++i) o[i] = e.r32(out + 4 * i);
    e.call(0x80BEA0, self, o, 6, RET_VOID);
    e.local_release(m);
}

// ---------------------------------------------------------------------------------------------- 0041CCD0
// this = { u32* corners; u32 size; u32 cap; u32 a1; u32 entity; float minx, minz, maxx, maxz; ... }
template <class E>
void ptrvec_push_41ccd0(E& e, u32 self, u32 val) {
    const u32 cap = e.r32(self + 8), sz = e.r32(self + 4);
    if (sz == cap) {
        const u32 nc = cap * 2u + 2u;
        if (nc > e.r32(self + 8)) {
            e.w32(self + 8, nc);
            const u64 by = (u64)nc * 4u;
            const u32 req = (by >> 32) ? 0xFFFFFFFFu : (u32)by;
            const u32 nb = call_i(e, 0xBF55BE, 0, {req});
            if (e.r32(self) != 0) {
                for (u32 i = 0; i < e.r32(self + 4); ++i) e.w32(nb + 4 * i, e.r32(e.r32(self) + 4 * i));
                call_v(e, 0xBF6989, 0, {e.r32(self)});
            }
            e.w32(self, nb);
        }
    }
    e.w32(e.r32(self) + 4 * e.r32(self + 4), val);
    e.w32(self + 4, e.r32(self + 4) + 1);
}

template <class E>
u32 corner_new_41ccd0(E& e, u32 x, u32 z) {
    const u32 c = call_i(e, 0xBF681B, 0, {0x24});
    if (c == 0) return 0;
    e.w32(c, x);
    e.w32(c + 4, z);
    e.w32(c + 0x14, 0);
    e.w32(c + 0x10, 0);
    e.w32(c + 8, 0);
    e.w32(c + 0xc, 0);
    e.w32(c + 0x18, 0);
    e.w32(c + 0x1c, 0);
    e.w32(c + 0x20, 0xBF800000u);
    return c;
}

template <class R, class E>
u32 ctor_41ccd0(E& e, u32 self, u32 path, u32 a1) {
    e.w32(self, 0);
    e.w32(self + 4, 0);
    e.w32(self + 8, 0);
    e.w32(self + 0xc, a1);
    e.w32(self + 0x10, 0);
    const u32 m = e.local_mark();
    const u32 L = e.local(0x80);
    const u32 b0 = e.r32(path + 8);
    if (b0 != 0 && ((i32)(e.r32(path + 0xc) - b0) >> 2) != 0) {
        const u32 p0 = L + 0x00, pi = L + 0x10, pt = L + 0x20;
        call_i(e, 0x7AF800, path, {p0, 0});
        u32 px = e.r32(p0), pz = e.r32(p0 + 8);
        e.w32(self + 0x14, px);
        e.w32(self + 0x18, pz);
        e.w32(self + 0x1c, px);
        e.w32(self + 0x20, pz);
        ptrvec_push_41ccd0(e, self, corner_new_41ccd0(e, px, pz));
        const u32 b = e.r32(path + 8);
        const i32 cnt = b == 0 ? 0 : (i32)(e.r32(path + 0xc) - b) >> 2;
        for (i32 i = 1; i < cnt; ++i) {
            const u32 r = call_i(e, 0x7AF800, path, {pi, (u32)i});
            const u32 x = e.r32(r), z = e.r32(r + 8);
            (void)e.r32(r + 4);
            const float dx = F<R>((R)fb(x) - (R)fb(px));
            const float dz = F<R>((R)fb(z) - (R)fb(pz));
            R s1 = (R)dx * (R)dx, s2 = (R)dz * (R)dz;
            const float d2 = F<R>(s1 + s2);
            if ((double)d2 > 25.0) {
                ptrvec_push_41ccd0(e, self, corner_new_41ccd0(e, x, z));
                e.w32(pt, x);
                e.w32(pt + 4, z);
                call_v(e, 0x415010, self + 0x14, {pt});
                px = x;
                pz = z;
            }
        }
    }
    const u32 g = e.r32(0xE188A8);
    const u32 v0 = L + 0x40, v1 = L + 0x50;
    e.w32(v0, e.r32(g + 0x711c));
    e.w32(v0 + 4, e.r32(g + 0x7120));
    e.w32(v0 + 8, e.r32(g + 0x7130));
    e.w32(v1, e.r32(g + 0x7128));
    e.w32(v1 + 4, e.r32(g + 0x712c));
    e.w32(v1 + 8, e.r32(g + 0x7124));
    call_v(e, 0x41A540, self, {v0, v1});
    if (e.r32(self + 4) != 0) {
        call_v(e, 0x41A200, self, {1});
        if (call_i(e, 0x923810, e.r32(path + 0x14), {1}) != 0) {
            const u32 an = call_i(e, 0x923810, e.r32(path + 0x14), {1});
            const u32 arg = 0x44;
            if ((u8)e.call(vfn(e, an, 0x5c), an, &arg, 1, RET_EAX).eax != 0)
                e.w32(self + 0x10, call_i(e, 0x923810, e.r32(path + 0x14), {1}));
        }
    }
    e.local_release(m);
    return self;
}

// ---------------------------------------------------------------------------------------------- 00421CE0
// A0 = landscape (vtable object at +0x3D0, world matrix cache +0x74/+0xCC/+0x110), A1 = u8* columns[W], A2 = step.
// Finds the first non-zero cell, Moore-traces its contour (cell = (dir+8)*8 then += dir), pushes a world point on
// each direction change, erases the traced region scanline by scanline, keeps the zone if >= 3 points.
static const i32 kDX[8] = {0, 1, 1, 1, 0, -1, -1, -1};
static const i32 kDY[8] = {-1, -1, 0, 1, 1, 1, 0, -1};

// The native frame owns the allocation only while the zone constructor runs.
template <class E>
u32 construct_trace_zone(E& e, u32 allocation) {
#if defined(_MSC_VER) && defined(_M_IX86)
    u32 zone;
    bool constructed = false;
    __try {
        zone = call_i(e, 0x421C10, allocation, {});
        constructed = true;
    } __finally {
        if (!constructed) call_v(e, 0xBF65AC, 0, {allocation});
    }
    return zone;
#else
    try {
        return call_i(e, 0x421C10, allocation, {});
    } catch (...) {
        call_v(e, 0xBF65AC, 0, {allocation});
        throw;
    }
#endif
}

template <class R, class E>
u32 trace_421ce0(E& e, u32 ld, u32 cols, u32 step) {
    u32 o = e.r32(ld + 0x3d0);
    const i32 w = (i32)e.call(vfn(e, o, 0x10), o, nullptr, 0, RET_EAX).eax;
    const i32 W = (w - 1) / (i32)step + 1;
    o = e.r32(ld + 0x3d0);
    const i32 h = (i32)e.call(vfn(e, o, 0x14), o, nullptr, 0, RET_EAX).eax;
    const i32 H = (h - 1) / (i32)step + 1;
    u32 zone = call_i(e, 0xBF681B, 0, {0x1c});
    if (zone != 0) zone = construct_trace_zone(e, zone);
    e.w32(zone, ld);
    const u32 m = e.local_mark();
    const u32 L = e.local(0x50);   // 413920 writes a 40h matrix at L + 10h
    auto col = [&](i32 x) { return e.r32(cols + 4u * (u32)x); };
    if (H > 0) {
        i32 x = 0, y = 0;
        bool found = false;
        for (y = 0;;) {
            x = 0;
            if (W > 0)
                for (x = 0; x < W; ++x)
                    if (e.r8(col(x) + (u32)y) != 0) { found = true; break; }
            if (found) break;
            if (++y >= H) break;
        }
        if (found) {
            const i32 sx = x, sy = y;
            i32 dir = 1, prev = 1, cnt = 0;
            i32 maxX = x, minX = x, maxY = y, minY = y;
            bool cont = true;
            while (cont) {
                const u32 c0 = col(x);
                const u8 dl = (u8)(((u8)dir + 8u) * 8u);
                i32 nb = dir + 5;
                if (nb > 7) nb -= 8;
                e.w8(c0 + (u32)y, dl);
                u8 last = 0;
                for (i32 tries = 0;;) {
                    if (nb > 6) nb -= 7; else nb += 1;
                    i32 nx = x, ny = y;
                    last = 0;
                    if ((u32)nb <= 7) { nx = x + kDX[nb]; ny = y + kDY[nb]; }
                    if (nx >= 0 && ny >= 0 && nx < W && ny < H) {
                        const u8 c = e.r8(col(nx) + (u32)ny);
                        last = c;
                        if ((int8_t)c > 0) break;
                    }
                    if (++tries >= 8) break;
                }
                if (nb != prev) {
                    const i32 gx = (i32)((u32)x * step), gy = (i32)((u32)y * step);
                    const u32 r = call_i(e, 0x87FC30, ld, {L, bf((float)gx), bf((float)gy)});
                    const float px = e.rf(r), pz = e.rf(r + 4);
                    if (e.r8(ld + 0x10c) == 0) {
                        if (e.r8(ld + 0xc8) == 0) {
                            if (e.r32(ld + 0x3c) != 0) call_v(e, 0x414DB0, e.r32(ld + 0x3c), {});
                            const u32 p2 = e.r32(ld + 0x3c);
                            u32 src = ld + 0x74;
                            if (p2 != 0) src = call_i(e, 0x413920, ld + 0x74, {L + 0x10, p2 + 0xcc});
                            for (u32 i = 0; i < 16; ++i) e.w32(ld + 0xcc + 4 * i, xcopy(e.r32(src + 4 * i)));
                            e.w8(ld + 0xc8, 1);
                            e.w8(ld + 0x10c, 0);
                        }
                        e.w8(ld + 0x10c, 1);
                        call_edx(e, 0xB63D50, ld + 0x110, ld + 0xcc, {}, RET_VOID);
                    }
                    const u32 M = ld + 0x110;
                    const R PX = (R)px, PZ = (R)pz, Z0 = (R)0.0f;
                    R s = (R)e.rf(M + 0x10) * Z0;
                    R t = (R)e.rf(M) * PX;
                    s = s + t;
                    t = (R)e.rf(M + 0x20) * PZ;
                    s = s + t;
                    s = s + (R)e.rf(M + 0x30);
                    const float X = F<R>(s);
                    R u = PX * (R)e.rf(M + 8);
                    R v = Z0 * (R)e.rf(M + 0x18);
                    u = v + u;
                    v = PZ * (R)e.rf(M + 0x28);
                    u = u + v;
                    u = u + (R)e.rf(M + 0x38);
                    const float Z = F<R>(u);
                    const u32 vec = L + 0x20;
                    e.wf(vec, X);
                    e.w32(vec + 4, 0);
                    e.wf(vec + 8, Z);
                    call_v(e, 0x4215D0, zone + 0xc, {vec});
                    ++cnt;
                    prev = nb;
                }
                const u32 c1 = col(x);
                e.w8(c1 + (u32)y, (u8)(e.r8(c1 + (u32)y) + (u8)nb));
                if ((u32)nb <= 7) { x += kDX[nb]; y += kDY[nb]; }
                if (((int8_t)last > 1 && x == sx && y == sy) || cnt > 25000) cont = false;
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
                dir = nb;
            }
            // scanline erase of the traced region
            for (i32 yv = minY; yv <= maxY; ++yv) {
                bool any = false;
                u8 st = 0;
                if (minX > maxX) break;
                for (i32 xi = minX; xi <= maxX; ++xi) {
                    const u32 cell = col(xi) + (u32)yv;
                    const u8 dl = e.r8(cell);
                    u8 al = 0, blv = 0;
                    if ((int8_t)dl >= 0x40) {
                        const int8_t aa = (int8_t)((((int8_t)dl >> 3) - 4) & 7);
                        const int8_t cc = (int8_t)(dl & 7);
                        if (aa < 6) blv = (cc == 7 || cc < aa) ? 1 : 0;
                        if (aa < 2) al = (cc >= 3 || cc == 0) ? 1 : 0;
                        else al = (aa >= 4 && cc >= 3 && cc < aa) ? 1 : 0;
                    }
                    u8 clv = st;
                    if (clv == 0) {
                        clv = blv;
                        st = blv;
                        if (blv == 0) continue;
                    }
                    if ((int8_t)dl > 0) { e.w8(cell, 0); any = true; }
                    if (clv != 0 && al != 0) st = 0;
                }
                if (!any) break;
            }
        }
    }
    e.local_release(m);
    const u32 vb = e.r32(zone + 0x10);
    if (vb != 0) {
        const i32 n = (i32)(e.r32(zone + 0x14) - vb) / 12;
        if ((u32)n >= 3) return zone;
    }
    if (e.r32(zone + 0x10) != 0) call_v(e, 0xBF65AC, 0, {e.r32(zone + 0x10)});
    e.w32(zone + 0x10, 0);
    e.w32(zone + 0x14, 0);
    e.w32(zone + 0x18, 0);
    const u32 blk = e.r32(zone + 8);
    if (blk != 0) {
        const u32 n = e.r32(zone + 4) + 1;
        const u32 pool = call_i(e, 0x419CC0, blk, {});
        call_v(e, 0xBD1510, pool, {blk, n, 1});
    }
    call_v(e, 0xBF65AC, 0, {zone});
    return 0;
}

// ---------------------------------------------------------------------------------------------- 00424D00
// Groups the scene entities whose name starts with "avoidzone" by layer, then collects the distinct ship tuning
// draft values (vector<pair<float key, u32 flags>> on the stack, checked iterators -> 0xBF6713 calls kept) and builds
// draft physics for each (0x423C50).
template <class E>
void rebuild_424d00(E& e, u32 self) {
    call_v(e, 0x41F600, self, {});
    const u32 m = e.local_mark();
    const u32 L = e.local(0x40);
    const u32 lay = L + 0x10, EL = L + 0x18, V = L + 0x20;
    for (u32 node = e.r32(e.r32(e.r32(0xE188A8) + 0x19cc) + 0x370); node != 0; node = e.r32(node + 4)) {
        const u32 ent = e.r32(node + 8);
        u32 s;
        if (e.r32(ent + 0x154) != 0) {
            s = e.r32(ent + 0x158);
            if (s == 0) s = 0xE17654;
        } else {
            s = 0xCE3870;
        }
        if (call_i(e, 0xBF75B3, 0, {s, 0xCE38AC, 9}) != 0) continue;
        e.w32(lay, 0);
        if (call_i(e, 0xBF75B3, 0, {s, 0xCE38A0, 10}) == 0) call_i(e, 0xBF7533, 0, {s, 0xCE3998, lay, EL});
        const u32 grp = call_i(e, 0x417CA0, self, {e.r32(lay)});
        call_v(e, 0x41D1E0, grp, {ent});
    }
    call_i(e, 0x417CA0, self, {0});
    const u32 gs = call_i(e, 0x424C40, 0, {});
    e.w32(V + 4, 0);
    e.w32(V + 8, 0);
    e.w32(V + 0xc, 0);
    const u32 tb = call_i(e, 0x837DE0, gs, {});
    e.wf(EL, (float)(i32)e.r32(tb + 0x28));
    e.w32(EL + 4, 0x10);
    call_v(e, 0x4223B0, V, {EL});
    static const u32 kOff[8] = {0x00, 0x08, 0x10, 0x20, 0x30, 0x38, 0x40, 0x5c};
    static const u32 kFlag[8] = {0x20, 0x40, 0x80, 0x200, 0x400, 0x800, 0x1000, 0x2000};
    for (int k = 0; k < 8; ++k) {
        u32 en = e.r32(V + 8), be = e.r32(V + 4);
        u32 edi = en;
        if (be > en) { call_v(e, 0xBF6713, 0, {}); en = e.r32(V + 8); be = e.r32(V + 4); }
        if (be > en) { call_v(e, 0xBF6713, 0, {}); en = e.r32(V + 8); be = e.r32(V + 4); }
        u32 it = be;
        if (it != edi) {
            const float val = (float)(i32)e.r32(tb + kOff[k]);
            for (;;) {
                if (e.rf(it) == val) break;
                it += 8;
                if (it == edi) break;
            }
        }
        if (be > en) call_v(e, 0xBF6713, 0, {});
        edi = en;
        if (it == edi) {
            e.wf(EL, (float)(i32)e.r32(tb + kOff[k]));
            e.w32(EL + 4, kFlag[k]);
            call_v(e, 0x4223B0, V, {EL});
        } else {
            if (it >= e.r32(V + 8)) call_v(e, 0xBF6713, 0, {});
            e.w32(it + 4, e.r32(it + 4) | kFlag[k]);
        }
    }
    for (u32 i = 0;; ++i) {
        u32 be = e.r32(V + 4);
        if (be == 0) break;
        const u32 en = e.r32(V + 8);
        if (i >= (u32)((i32)(en - be) >> 3)) {
            call_v(e, 0xBF65AC, 0, {be});
            break;
        }
        const u32 p = be + i * 8;
        if (!(i < (u32)((i32)(en - be) >> 3))) { call_v(e, 0xBF6713, 0, {}); be = e.r32(V + 4); }
        const u32 fl = e.r32(p + 4);
        const u32 key = cvtt_ss(e.rf(be + i * 8));
        call_v(e, 0x423C50, self, {key, fl});
    }
    e.local_release(m);
}

}  // namespace ai_zone
}  // namespace hl
