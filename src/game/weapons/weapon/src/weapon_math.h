// weapon_math.h - la toan (ma tran 4x4 float, sin/cos) dich tu exe bsp_vanilla (capstone, 11/12).
// Chay tren Env cua guns (MOD\migrate\guns\include\guns_env.h): doc/ghi theo dia chi 32-bit cua exe.
// 64-bit: phep float SSE; sin/cos tinh bang double roi lam tron float (x87 fsin/fcos + fstp dword).
// Kiem bang NGUONG (khong bit-exact), xem harness/run_weapon.py.
#pragma once
#include "guns_env.h"

namespace weapon {
using namespace guns;

// x87 fsin/fcos tren gia tri float, ket qua FSTP dword.
inline float x87_sin(float x) { return (float)std::sin((double)x); }
inline float x87_cos(float x) { return (float)std::cos((double)x); }

struct M44 { float m[16]; };

template <class E> inline void m44_load(E& e, u32 a, M44& o) { for (int i = 0; i < 16; ++i) o.m[i] = e.rf(a + 4 * i); }
template <class E> inline void m44_store(E& e, u32 a, const M44& o) { for (int i = 0; i < 16; ++i) e.wf(a + 4 * i, o.m[i]); }

// 0xB646E0 BSP_Matrix_BuildRotationY (ecx = out, edx = &angle). s = sin a, c = cos a.
// [c 0 -s 0][0 1 0 0][s 0 c 0][0 0 0 1]
inline M44 rot_y_b646e0(float a) {
    const float s = x87_sin(a), c = x87_cos(a);
    const float ns = -0.0f - s;
    return M44{{c, 0.f, ns, 0.f, 0.f, 1.f, 0.f, 0.f, s, 0.f, c, 0.f, 0.f, 0.f, 0.f, 1.f}};
}
// 0xB64640 BSP_Matrix_BuildRotationX (ecx = out, edx = &angle).
// [1 0 0 0][0 c s 0][0 -s c 0][0 0 0 1]
inline M44 rot_x_b64640(float a) {
    const float s = x87_sin(a), c = x87_cos(a);
    const float ns = -0.0f - s;
    return M44{{1.f, 0.f, 0.f, 0.f, 0.f, c, s, 0.f, 0.f, ns, c, 0.f, 0.f, 0.f, 0.f, 1.f}};
}
// 0x413920 BSP_Matrix_Multiply4x4 (thiscall ecx = A, [esp+4] = out, [esp+8] = B; ret 8): out = A * B (hang).
inline M44 mul_413920(const M44& A, const M44& B) {
    M44 o;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            float s = A.m[4 * i + 0] * B.m[j];
            s += A.m[4 * i + 1] * B.m[4 + j];
            s += A.m[4 * i + 2] * B.m[8 + j];
            s += A.m[4 * i + 3] * B.m[12 + j];
            o.m[4 * i + j] = s;
        }
    return o;
}
// 0x4134F0 BSP_Matrix_Copy4x4X87 = gan M44 (khong can ham rieng).

// ------------------------------------------------------------------ vector 3 (CRT sqrt/atan/atan2 x87 -> double roi lam tron float)
struct V3 { float x, y, z; };
// The x87 rounds EVERY result to 24 bits on the game thread and to 53 bits on the job threads; only a store to a float rounds there.
// Read from the control word itself, not from pc_mode(): many thunks have no PcScope (weapon_nopc.h). Proven by entry_weapon_ports32.
inline bool x87_is_double() { return guns::pc_bits_now() != 0; }
// a*b + c*d + e*f (+ g), summed in this order in the register
inline float sum3(float a, float b, float c, float d, float e, float f) {
    return x87_is_double() ? (float)(((double)a * b + (double)c * d) + (double)e * f) : (a * b + c * d) + e * f;
}
inline float sum3(float a, float b, float c, float d, float e, float f, float g) {
    return x87_is_double() ? (float)((((double)a * b + (double)c * d) + (double)e * f) + g) : ((a * b + c * d) + e * f) + g;
}
template <class E> inline V3 v3_load(E& e, u32 a) { return V3{e.rf(a), e.rf(a + 4), e.rf(a + 8)}; }
template <class E> inline void v3_store(E& e, u32 a, const V3& v) { e.wf(a, v.x); e.wf(a + 4, v.y); e.wf(a + 8, v.z); }
inline float crt_sqrt(float x) { return (float)std::sqrt((double)x); }
inline float crt_atan(float x) { return (float)std::atan((double)x); }
inline float crt_atan2(float y, float x) { return (float)std::atan2((double)y, (double)x); }

// 0x419440 BSP_Vector3f_Length (thiscall v): sqrt((x*x + y*y) + z*z), luu float tung buoc.
inline float length_419440(const V3& v) {
    const float xx = v.x * v.x, yy = v.y * v.y, zz = v.z * v.z;
    return crt_sqrt(x87_is_double() ? (float)(((double)xx + yy) + zz) : (xx + yy) + zz);
}
// 0x419510 BSP_Vector3f_Normalize (ecx = out, edx = in): len > 0 ? in * (1/len) : 0.
inline V3 normalize_419510(const V3& v) {
    const float len = length_419440(v);
    const float inv = (len > 0.0f) ? 1.0f / len : 0.0f;
    return V3{v.x * inv, v.y * inv, v.z * inv};
}
// 0x42B260 BSP_Geometry_NormalizeVectorWithFloor (ecx = v, tai cho): |v|^2 > 1e-10 ? v/|v| : v/1e-5.
inline V3 normalize_floor_42b260(const V3& v) {
    const float s = sum3(v.x, v.x, v.y, v.y, v.z, v.z);
    const float len = ((double)s > 1e-10) ? crt_sqrt(s) : (float)1e-05;
    return V3{v.x / len, v.y / len, v.z / len};
}
// 0x4B4D80 BSP_Lighting_DirectionFromAngles (ecx = out, pitch, yaw; ret 8): (sin y cos p, sin p, cos y cos p).
inline V3 dir_from_angles_4b4d80(float pitch, float yaw) {
    const float cp = x87_cos(pitch), cy = x87_cos(yaw), sp = x87_sin(pitch), sy = x87_sin(yaw);
    return V3{sy * cp, sp, cy * cp};
}
// 0x42D0D0 BSP_Vector3f_TransformDirectionOptionalNormalize (ecx = out, edx = v, M, bool norm; ret 8): v * M3x3 (hang).
template <class E>
inline V3 transform_dir_42d0d0(E& e, const V3& v, u32 M, bool norm) {
    V3 o{sum3(v.x, e.rf(M), v.y, e.rf(M + 0x10), v.z, e.rf(M + 0x20)),
         sum3(v.x, e.rf(M + 4), v.y, e.rf(M + 0x14), v.z, e.rf(M + 0x24)),
         sum3(v.x, e.rf(M + 8), v.y, e.rf(M + 0x18), v.z, e.rf(M + 0x28))};
    return norm ? normalize_419510(o) : o;
}
// 0x42CF10 BSP_Geometry_AsinClamped (stdcall x; ret 4, tra ST0): 2*atan(x / (1 + sqrt(1 - x*x))), kep +-1.
inline float asin_clamped_42cf10(float x) {
    if (x > 1.0f) return 1.57079637f;
    if (-1.0f > x) return -1.57079637f;
    const float x2 = x * x;
    const float t = 1.0f - x2;
    const float s = crt_sqrt(t);
    const float q = x87_is_double() ? (float)((double)x / ((double)s + 1.0)) : x / (s + 1.0f);   // 0x42CF71: the sum is rounded, too (until 14/12/2026 it was not: last bit of the elevation)
    const float a = crt_atan(q);
    return a + a;
}
// 0x521370 BSP_Direction_ToPitchYaw (ecx = dir, edx = &pitch, [esp+4] = &yaw; ret 4).
template <class E>
inline void to_pitch_yaw_521370(E& e, const V3& d, u32 pitch_out, u32 yaw_out) {
    float y = d.y;
    if (-1.0f > y) y = -1.0f;
    else if (y > 1.0f) y = 1.0f;
    e.wf(pitch_out, asin_clamped_42cf10(y));
    e.wf(yaw_out, crt_atan2(d.x, d.z));
}

// 0x4193E0 BSP_Vector3f_LengthSquared (thiscall v): (x*x + y*y) + z*z.
inline float length_sq_4193e0(const V3& v) {
    const float xx = v.x * v.x, yy = v.y * v.y, zz = v.z * v.z;
    return (xx + yy) + zz;
}
// 0x4F9B30 BSP_Vector3f_Cross (ecx = out, edx = a, [esp+4] = b; ret 4): a x b.
inline V3 cross_4f9b30(const V3& a, const V3& b) {
    return V3{a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
// 0x85C3F0 BSP_Vector3f_RotateAboutAxis (ecx = out, edx = v, axis*, angle; ret 8). Rodrigues:
//   p = a (a.v), q = v - p; |q|^2 < 1e-4 -> out = v; nguoc lai out = (p + q cos) + (a x q) sin.
inline V3 rotate_about_axis_85c3f0(const V3& v, const V3& a, float ang) {
    const float dot = (a.x * v.x + a.y * v.y) + a.z * v.z;
    const V3 p{a.x * dot, a.y * dot, a.z * dot};
    const V3 q{v.x - p.x, v.y - p.y, v.z - p.z};
    const float l = (q.x * q.x + q.y * q.y) + q.z * q.z;
    if ((double)l < 9.9999997473787516e-05) return v;      // qword 0xD7A268; NaN -> xoay
    const V3 w = cross_4f9b30(a, q);
    const float s = x87_sin(ang);
    const V3 ws{w.x * s, w.y * s, w.z * s};
    const float c = x87_cos(ang);
    const V3 qc{q.x * c, q.y * c, q.z * c};
    const V3 r{qc.x + p.x, qc.y + p.y, qc.z + p.z};
    return V3{r.x + ws.x, r.y + ws.y, r.z + ws.z};
}
// 0x85DC80 BSP_Matrix_OrthonormalizeBasisRows (ecx = M): hang 0/1/2 o +0/+10h/+20h (3 float).
template <class E>
inline void orthonormalize_rows_85dc80(E& e, u32 M) {
    const u32 r0 = M, r1 = M + 0x10, r2 = M + 0x20;
    V3 c = v3_load(e, r2);
    const float len = length_419440(c);
    const float inv = (len > 0.0f) ? 1.0f / len : 0.0f;
    v3_store(e, r2, V3{c.x * inv, c.y * inv, c.z * inv});
    const V3 b2 = v3_load(e, r2);
    V3 b1 = v3_load(e, r1);
    const float d = (b1.y * b2.y + b1.x * b2.x) + b1.z * b2.z;
    if (fabs_bits(d) > 0.999000013f) {
        V3 b0 = v3_load(e, r0);
        const float k = (b2.y * b0.y + b2.x * b0.x) + b2.z * b0.z;
        v3_store(e, r0, V3{b0.x - b2.x * k, b0.y - b2.y * k, b0.z - b2.z * k});
        v3_store(e, r0, normalize_419510(v3_load(e, r0)));
        const V3 x = cross_4f9b30(v3_load(e, r0), v3_load(e, r2));
        v3_store(e, r1, V3{-0.0f - x.x, -0.0f - x.y, -0.0f - x.z});
        v3_store(e, r1, normalize_419510(v3_load(e, r1)));
    } else {
        v3_store(e, r1, V3{b1.x - b2.x * d, b1.y - b2.y * d, b1.z - b2.z * d});
        v3_store(e, r1, normalize_419510(v3_load(e, r1)));
        v3_store(e, r0, cross_4f9b30(v3_load(e, r1), v3_load(e, r2)));
        v3_store(e, r0, normalize_419510(v3_load(e, r0)));
    }
}
// 0x85E880 BSP_Matrix_RotateBasisAboutAxis (ecx = M out, edx = M nguon, axis*, angle; ret 8):
// xoay hang 2 roi hang 1 quanh truc, roi orthonormalize M. (Axis doc lai moi lan: co the nam trong M.)
template <class E>
inline void rotate_basis_85e880(E& e, u32 M, u32 src, u32 axis, float ang) {
    v3_store(e, M + 0x20, rotate_about_axis_85c3f0(v3_load(e, src + 0x20), v3_load(e, axis), ang));
    v3_store(e, M + 0x10, rotate_about_axis_85c3f0(v3_load(e, src + 0x10), v3_load(e, axis), ang));
    orthonormalize_rows_85dc80(e, M);
}

// 0x4142E0 BSP_Vector3f_TransformAffinePoint (ecx = p, out, M; ret 8): p * M3x3 + M.row3.
template <class E>
inline V3 transform_point_4142e0(E& e, const V3& v, u32 M) {
    return V3{sum3(v.y, e.rf(M + 0x10), v.x, e.rf(M), v.z, e.rf(M + 0x20), e.rf(M + 0x30)),
              sum3(v.y, e.rf(M + 0x14), v.x, e.rf(M + 4), v.z, e.rf(M + 0x24), e.rf(M + 0x34)),
              sum3(v.y, e.rf(M + 0x18), v.x, e.rf(M + 8), v.z, e.rf(M + 0x28), e.rf(M + 0x38))};
}

}  // namespace weapon
