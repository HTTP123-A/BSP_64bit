// wgeo_geo.h - terrain ray / quad helpers of the world_geo cluster (port_world_geo_1211 luot 2, 11/12/2026).
// CHUA THU trong game. Reverse: capstone (asm\00adeb80_*.asm, 00adf1b0_*.asm); vanilla == hybrid bytes.
// Float rule as everywhere in wgeo: every x87 op = one op in R (float at PC24, double at PC53), FSTP dword = st<R>.
#pragma once
#include "wgeo_env.h"

namespace wgeo {

// 004F9B30 BSP_Vector3f_Cross (ECX out, EDX a, stack b; ret 4): out = a x b, each component one FSTP.
template <class R> inline void cross3(float* o, const float* a, const float* b) {
    o[0] = st<R>((R)a[1] * (R)b[2] - (R)a[2] * (R)b[1]);
    o[1] = st<R>((R)a[2] * (R)b[0] - (R)a[0] * (R)b[2]);
    o[2] = st<R>((R)a[0] * (R)b[1] - (R)a[1] * (R)b[0]);
}
// 00ADEB40 BSP_Vector3f_TripleProduct (3 vec3 by value, ret 0x24, ST0 = float): p1 . (p2 x p3),
// summed (y + x) + z, FSTP dword then FLD.
template <class R> inline float triple3(const float* p1, const float* p2, const float* p3) {
    float q[3];
    cross3<R>(q, p2, p3);
    R s = (R)q[1] * (R)p1[1] + (R)q[0] * (R)p1[0];
    s = s + (R)q[2] * (R)p1[2];
    return st<R>(s);
}

// ---------------------------------------------------------------- 00ADEB80 line_quad
// ECX = P (float3*), EDX = S (float3*), stack: A0, A1, A2, A3 (float3*), out (float3*); ret 0x14, al.
// Edges from A2: D = A3 - A2, B = A1 - A2, C = A0 - A2, W = S - A2; Q = W x D; det = B.Q.
// det >= 0: u = C.Q, nu = -u; reject 0 > nu; v = triple(D, C, B); reject 0 > v; inv = 1 / ((det + nu) + v);
//           out = (A1 * (nu inv) + A0 * (det inv)) + S * (v inv).
// det < 0 or NaN: F = P - A2; u = F.Q; reject 0 > u; v = triple(D, B, F); reject 0 > v; nd = -det;
//           inv = 1 / ((nd + u) + v); out = (A1 * (u inv) + P * (nd inv)) + S * (v inv).
// Every named quantity is an FSTP dword in the exe (float), products / sums in between at the caller PC.
template <class R, class E>
u32 line_quad_adeb80_t(E& e, u32 P, u32 Sp, u32 a0, u32 a1, u32 a2, u32 a3, u32 out) {
    float A0[3], A1[3], A2[3], A3[3], S[3], Pv[3];
    for (int k = 0; k < 3; ++k) {
        A0[k] = e.rf(a0 + 4 * k);
        A1[k] = e.rf(a1 + 4 * k);
        A2[k] = e.rf(a2 + 4 * k);
        A3[k] = e.rf(a3 + 4 * k);
        S[k] = e.rf(Sp + 4 * k);
    }
    float D[3], B[3], C[3], W[3], Q[3];
    for (int k = 0; k < 3; ++k) D[k] = st<R>((R)A3[k] - (R)A2[k]);
    for (int k = 0; k < 3; ++k) B[k] = st<R>((R)A1[k] - (R)A2[k]);
    for (int k = 0; k < 3; ++k) C[k] = st<R>((R)A0[k] - (R)A2[k]);
    for (int k = 0; k < 3; ++k) W[k] = st<R>((R)S[k] - (R)A2[k]);
    cross3<R>(Q, W, D);
    const float det = st<R>(((R)B[0] * (R)Q[0] + (R)Q[1] * (R)B[1]) + (R)Q[2] * (R)B[2]);
    float a, b, c;
    const float* mid;   // A0 (det >= 0) or P
    if (det >= 0.0f) {
        const float u = st<R>(((R)Q[0] * (R)C[0] + (R)Q[1] * (R)C[1]) + (R)Q[2] * (R)C[2]);
        const float nu = -u;
        if (0.0f > nu) return 0;
        const float v = triple3<R>(D, C, B);
        if (0.0f > v) return 0;
        const float inv = st<R>((R)1 / (((R)nu + (R)det) + (R)v));
        a = st<R>((R)nu * (R)inv);
        b = st<R>((R)det * (R)inv);
        c = st<R>((R)v * (R)inv);
        mid = A0;
    } else {
        // P - A2 (A2.x from the FSTP copy at the top: same float)
        float F[3];
        for (int k = 0; k < 3; ++k) {
            Pv[k] = e.rf(P + 4 * k);
            F[k] = st<R>((R)Pv[k] - (R)A2[k]);
        }
        const float u = st<R>(((R)Q[0] * (R)F[0] + (R)Q[1] * (R)F[1]) + (R)Q[2] * (R)F[2]);
        if (0.0f > u) return 0;
        const float v = triple3<R>(D, B, F);
        if (0.0f > v) return 0;
        const float nd = -det;
        const float inv = st<R>((R)1 / (((R)nd + (R)u) + (R)v));
        a = st<R>((R)u * (R)inv);
        b = st<R>((R)nd * (R)inv);
        c = st<R>((R)v * (R)inv);
        mid = Pv;
    }
    float T1[3], T2[3], T3[3];
    for (int k = 0; k < 3; ++k) {
        T1[k] = st<R>((R)S[k] * (R)c);
        T2[k] = st<R>((R)mid[k] * (R)b);
        T3[k] = st<R>((R)A1[k] * (R)a);
    }
    for (int k = 0; k < 3; ++k) {
        const float r1 = st<R>((R)T3[k] + (R)T2[k]);
        e.wf(out + 4 * k, st<R>((R)r1 + (R)T1[k]));
    }
    return 1;
}
template <class E>
u32 line_quad_adeb80(E& e, u32 P, u32 S, u32 a0, u32 a1, u32 a2, u32 a3, u32 out) {
    return pc_mode() == PC53 ? line_quad_adeb80_t<double>(e, P, S, a0, a1, a2, a3, out)
                             : line_quad_adeb80_t<float>(e, P, S, a0, a1, a2, a3, out);
}

// cvttss2si: truncation, out of range / NaN -> 0x80000000 (integer indefinite)
inline i32 cvtt_ss(float v) {
    if (!(v > -2147483904.0f && v < 2147483648.0f)) return (i32)0x80000000u;
    return (i32)v;
}
// 0xBF85B0 = CRT floor (double on the stack, ST0): the argument is always a float here, so the result is exact.
inline float floor_f(float v) { return (float)std::floor((double)v); }

// ---------------------------------------------------------------- 00ADF1B0 tile_walk
// thiscall(terrain tile {+0C i32 gx, +10 i32 gy, +1C heightmap*}) (float3* p0, float3* p1, float3* out) ret 0xC, al.
// Tile-local x/z (minus g*300), cells of 9.375: start cell from floor (cvttss2si), end cell from floor + _ftol2,
// DDA with t-to-next-boundary tx/tz (floats) and per-cell increments 9.375/|d|. In each cell [0,31]^2 the 4 corner
// heights come from heightmap vt+8 (thiscall(float* out, x, z) ret 0xC, order (x,z) (x+1,z) (x+1,z+1) (x,z+1)),
// then line_quad(V00, V10, V11, V01, p0, p1, out) (V = (Ox + i*9.375, h, Oz + j*9.375), Ox = (float)(gx*300)).
template <class R, class E>
u32 tile_walk_adf1b0_t(E& e, u32 self, u32 p0, u32 p1, u32 out) {
    const R k9 = (R)9.375;
    const i32 gx = (i32)e.r32(self + 0xC), gy = (i32)e.r32(self + 0x10);
    const R gx300 = mul_fi<R>((R)300, gx);
    const float L0x = st<R>((R)e.rf(p0) - gx300);
    const float L1x = st<R>((R)e.rf(p1) - gx300);
    const R gy300 = mul_fi<R>((R)300, gy);
    const float L0z = st<R>((R)e.rf(p0 + 8) - gy300);
    const float L1z = st<R>((R)e.rf(p1 + 8) - gy300);
    const float fx0 = floor_f(st<R>((R)L0x / k9));
    const i32 ix0 = cvtt_ss(fx0);
    const float fz0 = floor_f(st<R>((R)L0z / k9));
    const i32 iz0 = cvtt_ss(fz0);
    const i32 ix1 = ftol2((double)floor_f(st<R>((R)L1x / k9)));
    const i32 iz1 = ftol2((double)floor_f(st<R>((R)L1z / k9)));
    const i32 sx = (L1x > L0x) ? 1 : -1;
    const i32 sz = (L1z > L0z) ? 1 : -1;
    const float bx0 = st<R>((R)fx0 * k9);
    float tx;
    if (sx == -1) {
        tx = st<R>(((R)L0x - (R)bx0) / ((R)L0x - (R)L1x));
    } else {
        const float ex = st<R>((R)bx0 + k9);
        tx = st<R>(((R)ex - (R)L0x) / ((R)L1x - (R)L0x));
    }
    const float bz0 = st<R>((R)fz0 * k9);
    float tz;
    if (sz == -1) {
        tz = st<R>(((R)L0z - (R)bz0) / ((R)L0z - (R)L1z));
    } else {
        const float ez = st<R>((R)bz0 + k9);
        tz = st<R>(((R)ez - (R)L0z) / ((R)L1z - (R)L0z));
    }
    volatile float mz = -0.0f;   // movss [0xD7A208] = -0.0, subss
    const float dX = st<R>((R)L1x - (R)L0x);
    const float adX = (dX > 0.0f) ? dX : mz - dX;
    const float ddx = st<R>(k9 / (R)adX);
    const float dZ = st<R>((R)L1z - (R)L0z);
    const float adZ = (dZ > 0.0f) ? dZ : mz - dZ;
    const float ddz = st<R>(k9 / (R)adZ);
    const u32 m = e.local_mark();
    const u32 H = e.local(16);    // h00 h10 h11 h01
    const u32 V = e.local(48);    // V00 V10 V11 V01
    i32 ix = ix0, iz = iz0;
    for (;;) {
        if ((u32)ix <= 0x1F && (u32)iz <= 0x1F) {
            const i32 cx[4] = {ix, ix + 1, ix + 1, ix}, cz[4] = {iz, iz, iz + 1, iz + 1};
            for (int c = 0; c < 4; ++c) {
                const u32 hm = e.r32(self + 0x1C);
                call_v(e, vfn(e, hm, 8), hm, {H + 4u * (u32)c, (u32)cx[c], (u32)cz[c]});
            }
            const float Ox = (float)(i32)((u32)gx * 300u);
            const float X0 = st<R>((R)ix * k9 + (R)Ox);
            const float Oz = (float)(i32)((u32)gy * 300u);
            const float Z0 = st<R>((R)iz * k9 + (R)Oz);
            const float X1 = st<R>((R)(ix + 1) * k9 + (R)Ox);
            const float Z1 = st<R>(mul_fi<R>(k9, iz + 1) + (R)Oz);
            const float vx[4] = {X0, X1, X1, X0}, vz[4] = {Z0, Z0, Z1, Z1};
            for (int c = 0; c < 4; ++c) {
                e.wf(V + 12u * (u32)c, vx[c]);
                e.w32(V + 12u * (u32)c + 4, e.r32(H + 4u * (u32)c));   // movss: raw bits
                e.wf(V + 12u * (u32)c + 8, vz[c]);
            }
            if (line_quad_adeb80_t<R>(e, V, V + 12, V + 24, V + 36, p0, p1, out) & 0xFF) {
                e.local_release(m);
                return 1;
            }
        }
        if (tz >= tx) {
            if (ix == ix1) break;
            tx = st<R>((R)tx + (R)ddx);
            ix += sx;
        } else {
            if (iz == iz1) break;
            tz = st<R>((R)tz + (R)ddz);
            iz += sz;
        }
    }
    e.local_release(m);
    return 0;
}
template <class E>
u32 tile_walk_adf1b0(E& e, u32 self, u32 p0, u32 p1, u32 out) {
    return pc_mode() == PC53 ? tile_walk_adf1b0_t<double>(e, self, p0, p1, out)
                             : tile_walk_adf1b0_t<float>(e, self, p0, p1, out);
}

// FISTP dword (round to nearest; only integral values reach it here), invalid -> 0x80000000.
inline i32 fistp_i32(float v) {
    if (!(v >= -2147483648.0f && v < 2147483648.0f)) return (i32)0x80000000u;
    return (i32)std::nearbyint((double)v);
}

// ---------------------------------------------------------------- 00AEB1F0 vsub_iter_step_x
// thiscall(it) ret 0. t = +38; p = (+0 + +28*t, +4 + t*+2C) -> +50/+54; +50 = (float)_ftol2(px + 0.5);
// +60/+68 = (int)+50, +64 = floor(py) (FISTP), +6C = ceil as int (floor + 1 unless py is integral, also NaN);
// +70 = fmod(py, 1) (_CIfmod); +58 = min((int)+48, (int)+50); +5C = +64; +40++; +34 = t; +38 = +18 * +40 + +20.
template <class R, class E>
void vsub_iter_step_x_aeb1f0_t(E& e, u32 s) {
    const u32 tb = x87copy(e.r32(s + 0x38));
    const float t = fbits(tb);
    const float dx = st<R>((R)e.rf(s + 0x28) * (R)t);
    const float dy = st<R>((R)t * (R)e.rf(s + 0x2C));
    const float px = st<R>((R)e.rf(s) + (R)dx);
    const float py = st<R>((R)e.rf(s + 4) + (R)dy);
    e.wf(s + 0x50, px);
    e.wf(s + 0x54, py);
    const i32 n = ftol2((double)((R)e.rf(s + 0x50) + (R)0.5));
    e.wf(s + 0x50, (float)n);
    const float pyc = x87copy_f(e.r32(s + 0x54));
    const i32 ip = fistp_i32(floor_f(pyc));
    const i32 ic = ((double)ip == (double)pyc) ? ip : ip + 1;
    e.w32(s + 0x60, (u32)cvtt_ss(e.rf(s + 0x50)));
    e.w32(s + 0x64, (u32)ip);
    e.w32(s + 0x68, (u32)cvtt_ss(e.rf(s + 0x50)));
    e.w32(s + 0x6C, (u32)ic);
    const float fr = (float)std::fmod((double)e.rf(s + 0x54), 1.0);
    const i32 a = cvtt_ss(e.rf(s + 0x50)), b = cvtt_ss(e.rf(s + 0x48));
    e.wf(s + 0x70, fr);
    e.w32(s + 0x58, (u32)(b < a ? b : a));
    e.w32(s + 0x5C, e.r32(s + 0x64));
    const R k18 = (R)e.rf(s + 0x18);
    const i32 k = (i32)e.r32(s + 0x40) + 1;
    e.w32(s + 0x40, (u32)k);
    e.w32(s + 0x34, tb);
    e.wf(s + 0x38, st<R>(mul_fi<R>(k18, k) + (R)e.rf(s + 0x20)));
}
template <class E> void vsub_iter_step_x_aeb1f0(E& e, u32 s) {
    if (pc_mode() == PC53) vsub_iter_step_x_aeb1f0_t<double>(e, s);
    else vsub_iter_step_x_aeb1f0_t<float>(e, s);
}

// ---------------------------------------------------------------- 00AEBA00 vsub_clip
// thiscall(segment {p0 xyz, p1 xyz}) (float lo, int axis, unused) ret 0xC, al. Clip the segment to coordinate
// [axis] >= lo: both below -> 0; none below -> 1; |d[axis]| < 1e-8 -> 1 unchanged; else the endpoint below is moved
// along d = p1 - p0 (p0 += d*f, f = (lo - c0)/d; or p1 -= d*g, g = (p1 - lo)/d) and its [axis] = lo (raw bits).
template <class R, class E>
u32 vsub_clip_aeba00_t(E& e, u32 V, u32 lob, u32 ax) {
    const float lo = fbits(lob);
    const float c0 = x87copy_f(e.r32(V + 4 * ax));
    if (lo > c0 && lo > e.rf(V + 4 * ax + 0xC)) return 0;
    if (!(lo > c0) && !(lo > e.rf(V + 4 * ax + 0xC))) return 1;
    float p0[3], d[3];
    for (u32 k = 0; k < 3; ++k) {
        p0[k] = x87copy_f(e.r32(V + 4 * k));
        d[k] = st<R>((R)e.rf(V + 0xC + 4 * k) - (R)p0[k]);
    }
    volatile float mz = -0.0f;
    const float da = d[ax];
    const float ad = (da > 0.0f) ? da : mz - da;
    if (1e-8f > ad) return 1;
    if (lo > c0) {
        const float f = st<R>(((R)lo - (R)c0) / (R)da);
        const float o0 = st<R>((R)f * (R)d[0]), o1 = st<R>((R)d[1] * (R)f), o2 = st<R>((R)f * (R)d[2]);
        e.wf(V, st<R>((R)p0[0] + (R)o0));
        e.wf(V + 4, st<R>((R)p0[1] + (R)o1));
        e.wf(V + 8, st<R>((R)p0[2] + (R)o2));
        e.w32(V + 4 * ax, lob);
    } else {
        const float g = st<R>(((R)e.rf(V + 4 * ax + 0xC) - (R)lo) / (R)da);
        const float o0 = st<R>((R)g * (R)d[0]), o1 = st<R>((R)d[1] * (R)g), o2 = st<R>((R)g * (R)d[2]);
        e.wf(V + 0xC, st<R>((R)e.rf(V + 0xC) - (R)o0));
        e.wf(V + 0x10, st<R>((R)e.rf(V + 0x10) - (R)o1));
        e.wf(V + 0x14, st<R>((R)e.rf(V + 0x14) - (R)o2));
        e.w32(V + 4 * ax + 0xC, lob);
    }
    return 1;
}
template <class E> u32 vsub_clip_aeba00(E& e, u32 V, u32 lo, u32 ax, u32) {
    return pc_mode() == PC53 ? vsub_clip_aeba00_t<double>(e, V, lo, ax) : vsub_clip_aeba00_t<float>(e, V, lo, ax);
}

}  // namespace wgeo
