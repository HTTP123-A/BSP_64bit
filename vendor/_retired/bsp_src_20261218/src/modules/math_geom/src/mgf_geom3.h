// mgf_geom3.h - clean C++ of 0085E4D0 BSP_Matrix_RotateByAngularVelocity (+ its child 00B63F10 BSP_Matrix_BuildLookAt)
// and the value cores split from three ENV functions of the former rest_lift (fxlift) list: 00480A90, 006058A0, 0092D000.
// Job stage11_wire_1412, agent D, 14/12/2026. CHUA THU trong game (not tried in game).
// Same rules as mgf_mat.h / mgf_geom2.h: template<class Rin> (float = x87 PC24, double = PC53), one rounded op per x87
// op, F() at every `fstp dword`, x87 NaN rule where an output can come from an op with two NaN operands (FastOps first,
// X87Ops rerun only when that output is a NaN). No Env, no exe addresses, no globals: the exe globals are parameters.
// Env adapters (exe ABI, memory, child calls): mg_geom3.h.
#pragma once
#include "mg_fast.h"
#include "mgf_vec.h"
#include "mgf_mat.h"

namespace mgf {

namespace geom3_detail {
// fld dword / fchs / fstp dword of a stored float: the sign flips, a NaN too (the stored value is already quiet)
inline float x87_negate(float v) { return float_of(bits_of(v) ^ 0x80000000u); }
// `x > 0 ? x : -0 - x` (SSE) and `fabs` (x87) - only ever compared with `>` (a NaN fails every compare either way)
inline float magnitude(float v) { return float_of(bits_of(v) & 0x7FFFFFFFu); }
// v * s as the exe writes it after a 1/|v|: (x s, y s, s z); s is never a NaN (0 or a finite reciprocal), so every
// product has at most one NaN operand (plain ops)
template <class R> inline Vec3f scaled_by_inverse(const Vec3f& v, float s) {
    return Vec3f{F(static_cast<R>(v.x) * static_cast<R>(s)), F(static_cast<R>(v.y) * static_cast<R>(s)),
                 F(static_cast<R>(s) * static_cast<R>(v.z))};
}
inline Mat44f transposed(const Mat44f& a) {   // movss shuffle in place: raw bits
    Mat44f t;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) t.m[4 * i + j] = a.m[4 * j + i];
    return t;
}
}  // namespace geom3_detail

// ------------------------------------------------------------------ 00B63F10 BSP_Matrix_BuildLookAt
// View matrix of `eye` looking at `target`: f = norm(target - eye), up = norm(up); when |up.f| > 0.999 one component of
// up is bent by 0.1 * the largest |f| component (x largest: up.z += 0.1 f.x; y: up.x += 0.1 f.y; z: up.x += 0.1 f.z;
// ties: no bend); r = norm(up x f), u = norm(f x r). Columns 0..2 = r, u, f; row 3 = (-r.eye, -u.eye, -f.eye, 1).
// The eye is read through fld/fstp first (a signalling NaN comes out quiet). Normalisation as the exe: 1/|v| when
// |v| > 0, else 0. (b8_ported.cpp fB63F10 / camera64 LookAt are earlier hand ports of the same function.)
template <class Rin> inline Mat44f look_at(const Vec3f& eye_in, const Vec3f& target, const Vec3f& up_in) {
    using R = ::mgf::reg_t<Rin>;
    using namespace geom3_detail;
    Vec3f up = scaled_by_inverse<R>(up_in, vec3_inverse_length<R>(up_in));
    const Vec3f eye{float_of(x87_copy_bits(bits_of(eye_in.x))), float_of(x87_copy_bits(bits_of(eye_in.y))),
                    float_of(x87_copy_bits(bits_of(eye_in.z)))};
    const Vec3f d{x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(R(target.x), R(eye.x))); }),
                  x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(R(target.y), R(eye.y))); }),
                  x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(R(target.z), R(eye.z))); })};
    const Vec3f f = scaled_by_inverse<R>(d, vec3_inverse_length<R>(d));
    // up.f: ((up.x f.x + up.y f.y) + up.z f.z), stored; only compared (a NaN never bends)
    const R dot_xy = R(up.x) * R(f.x) + R(up.y) * R(f.y);
    const float dot = F(R(up.z) * R(f.z) + dot_xy);
    if (static_cast<double>(magnitude(dot)) > 0.999) {
        const float ax = magnitude(f.x), ay = magnitude(f.y), az = magnitude(f.z);
        const R k = static_cast<R>(0.10000000149011612);   // qword 0.1f
        if (ax > ay && ax > az)
            up.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(up.z), O::mul(R(f.x), k))); });
        else if (ay > ax && ay > az)
            up.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(O::mul(R(f.y), k), R(up.x))); });
        else if (az > ax && az > ay)
            up.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(O::mul(R(f.z), k), R(up.x))); });
    }
    Vec3f r;
    vec3_cross_to<R>(r, up, f);
    r = scaled_by_inverse<R>(r, vec3_inverse_length<R>(r));
    Vec3f u;
    vec3_cross_to<R>(u, f, r);
    u = scaled_by_inverse<R>(u, vec3_inverse_length<R>(u));
    Mat44f m{{r.x, u.x, f.x, 0.0f, r.y, u.y, f.y, 0.0f, r.z, u.z, f.z, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
    m.m[12] = x87_negate(x87_exact<R>([&](auto o) {
        using O = decltype(o);
        return F(O::add(O::mul(R(r.z), R(eye.z)), O::add(O::mul(R(r.x), R(eye.x)), O::mul(R(r.y), R(eye.y)))));
    }));
    m.m[13] = x87_negate(x87_exact<R>([&](auto o) {
        using O = decltype(o);
        return F(O::add(O::add(O::mul(R(u.x), R(eye.x)), O::mul(R(u.y), R(eye.y))), O::mul(R(u.z), R(eye.z))));
    }));
    m.m[14] = x87_negate(x87_exact<R>([&](auto o) {
        using O = decltype(o);
        return F(O::add(O::add(O::mul(R(eye.y), R(f.y)), O::mul(R(eye.x), R(f.x))), O::mul(R(eye.z), R(f.z))));
    }));
    return m;
}

// ------------------------------------------------------------------ 0085E4D0 BSP_Matrix_RotateByAngularVelocity
// Turns `in` by the angular velocity w over dt about the axis n = w / |w|, angle |w| dt:
//   |w|^2 <= 1e-10 or |w| < 1e-8 (or NaN): returns false, `out` is not written (the exe returns at once);
//   up = the axis of the largest |n| component's successor ((0,1,0) when |n.x| wins, (0,0,1) when |n.y| wins, else
//   (1,0,0)); L = look_at(eye, n, up); R = RotationZ(-|w| dt);
//   out = orthonormalize_from_row_x( (in * L) * R * L^T ), translation (row 3, x/y/z) = in's (raw copy), out[15] from
//   the product. out may alias in.
// `eye` is the exe global vec3 0xF87574: zero (in .bss, never stored to by the exe: every reference is a load / an
// address) - pass {0, 0, 0}.
template <class Rin> inline bool rotate_by_angular_velocity(Mat44f& out, const Mat44f& in, const Vec3f& w, float dt,
                                                           const Vec3f& eye) {
    using R = ::mgf::reg_t<Rin>;
    using namespace geom3_detail;
    // ((w.x^2 + w.y^2) + w.z^2) stored; only compared (a NaN returns)
    const float len_sq = F((R(w.x) * R(w.x) + R(w.y) * R(w.y)) + R(w.z) * R(w.z));
    const float len = static_cast<double>(len_sq) > 1e-10 ? crt_sqrt_float(len_sq) : 0.0f;
    if (1e-08 > static_cast<double>(len)) return false;
    const Vec3f n{F(R(w.x) / R(len)), F(R(w.y) / R(len)), F(R(w.z) / R(len))};   // len finite > 0 or inf: 1 NaN max
    const float ax = magnitude(n.x), ay = magnitude(n.y), az = magnitude(n.z);
    Vec3f up{1.0f, 0.0f, 0.0f};
    if (ax > ay && ax > az) up = Vec3f{0.0f, 1.0f, 0.0f};
    else if (ay > ax && ay > az) up = Vec3f{0.0f, 0.0f, 1.0f};
    Mat44f look;
    copy_matrix_x87(look, look_at<R>(eye, n, up));
    Mat44f back;
    copy_matrix_x87(back, look);
    back = transposed(back);
    const float angle = x87_negate(F(R(len) * R(dt)));   // len is never a NaN: one NaN operand at most
    Mat44f turn;
    copy_matrix_x87(turn, rotation_z(angle));
    const float tx = in.m[12], ty = in.m[13], tz = in.m[14];   // rep movsd copy of `in` before the products
    const Mat44f p = multiply<R>(multiply<R>(multiply<R>(in, look), turn), back);
    copy_matrix_x87(out, p);
    out.m[12] = tx;
    out.m[13] = ty;
    out.m[14] = tz;
    orthonormalize_from_row_x<R>(out);
    return true;
}

// ------------------------------------------------------------------ 00480A90 BSP_WeightedIndex_PickBySeed (value core)
// u = ((seed * 0x7B913 + 0x67933) mod 2^32) mod 0x5A1C9, t = F(u / 369097); the first i whose running sum
// F(w[i] + sum) is > t, else 0 (also for an empty list). The running sum is only compared: a NaN never picks.
// weight(i) -> float: the i-th weight as stored (an accessor, so the Env adapter can read exe memory)
template <class Rin, class Weight> inline u32 weighted_index_pick(u32 seed, u32 count, Weight&& weight) {
    using R = ::mgf::reg_t<Rin>;
    const u32 u = (seed * 0x7B913u + 0x67933u) % 0x5A1C9u;
    const float t = F(R(static_cast<double>(u)) / R(369097.0));
    float sum = 0.0f;
    for (u32 i = 0; i < count; ++i) {
        sum = F(R(static_cast<float>(weight(i))) + R(sum));
        if (sum > t) return i;
    }
    return 0;
}
template <class Rin> inline u32 weighted_index_pick(u32 seed, const float* weights, u32 count) {
    return weighted_index_pick<Rin>(seed, count, [weights](u32 i) { return weights[i]; });
}

// ------------------------------------------------------------------ 006058A0 Owner168_ComputeWeightedScore (value core)
// The exe gathers the inputs through 5 virtual calls on the owner (+0x168) and its first matching child (ENV, in the
// adapter); the score is (Interp = 00419010 BSP_Math_InterpolateClamped(x0, y0, x1, y1, x) = mgf::interpolate_clamped):
//   s = 0;  child found:  s = F(Interp(0.9, 0, 1, 1, F(num / den)) + 0.0)          (-0 becomes +0)
//   0 > b54:              s = F(Interp(-1 deg, 0, 5 deg, 1, b54) + s)
//   speed > 1:            v' = v * (|v| > 0 ? F(1 / |v|) : 0) (00419440 order, stored), d = F((row.y v'.y + row.x v'.x)
//                         + row.z v'.z), s = F(Interp(0.01, 0, 0.05, 1, d) + s)
// speed is the ST0 of a virtual call (a register value: double at PC53), compared with 1 only.
struct WeightedScoreIn {
    bool has_child;        // owner+0x168 -> +0x48 chain: first child with vcall +5C(0x25) && vcall +210(0x2B, 0)
    float num, den;        // owner168 +0x100, (child vcall +220(0)) +0xE0
    float b54;             // owner168 +0xB54
    double speed;          // owner168 vcall +0x38 (ST0)
    Vec3f velocity;        // owner168 vcall +0x34 (returns a vec3 pointer)
    Vec3f row;             // owner168 +0xDC, +0xE0, +0xE4 (pose row 1, after RefreshWorld)
};
template <class Rin> inline float weighted_score(const WeightedScoreIn& a) {
    using R = ::mgf::reg_t<Rin>;
    float s = 0.0f;
    if (a.has_child) {
        const float ratio = F(R(a.num) / R(a.den));
        s = F(R(interpolate_clamped<R>(0.899999976f, 0.0f, 1.0f, 1.0f, ratio)) + R(0.0));
    }
    if (0.0f > a.b54) {
        const float t = interpolate_clamped<R>(-0.0174532924f, 0.0f, 0.0872664675f, 1.0f, a.b54);
        s = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(t), R(s))); });
    }
    if (a.speed > 1.0) {
        const Vec3f u = geom3_detail::scaled_by_inverse<R>(a.velocity, vec3_inverse_length<R>(a.velocity));
        const float d = x87_exact<R>([&](auto o) {
            using O = decltype(o);
            return F(O::add(O::add(O::mul(R(a.row.y), R(u.y)), O::mul(R(a.row.x), R(u.x))), O::mul(R(a.row.z), R(u.z))));
        });
        const float t = interpolate_clamped<R>(0.00999999978f, 0.0f, 0.0500000007f, 1.0f, d);
        s = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(t), R(s))); });
    }
    return s;
}

// ------------------------------------------------------------------ 0092D000 BSP_GroundRayMarch (value core)
// Walks out = start + step, + step, ... while the ground query hits with height h and out.y <= h (prev = the last such
// point), then 5 halvings: mid = 0.5 (out + prev); the query is made at `out` (as the exe does, not at mid): it hits
// and mid.y <= h -> prev = mid, else out = mid. Finally out = prev.
// The query (00903860 World_GroundHeightAt on [[this+1C]+30]: reads the point at the out address, may write h,
// returns al) is the callback `bool ground(const Vec3f& out_now, float& h)`, called with every intermediate `out` in
// the exe's order. `h` starts as the bits of start.x (the exe reuses that argument slot for h).
template <class Rin, class Ground>
inline void ground_ray_march(Vec3f& out, const Vec3f& step, const Vec3f& start, Ground&& ground) {
    using R = ::mgf::reg_t<Rin>;
    float h = start.x;
    Vec3f prev = start;
    out.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(step.x), R(start.x))); });
    out.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(step.y), R(start.y))); });
    out.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(start.z), R(step.z))); });
    if (ground(static_cast<const Vec3f&>(out), h)) {
        while (!(out.y > h)) {
            prev = Vec3f{out.x, float_of(x87_copy_bits(bits_of(out.y))), out.z};
            out.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(step.x), R(prev.x))); });
            out.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(prev.y), R(step.y))); });
            out.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(prev.z), R(step.z))); });
            if (!ground(static_cast<const Vec3f&>(out), h)) break;
        }
    }
    const R half = static_cast<R>(0.5);
    for (int i = 0; i < 5; ++i) {
        const float sx = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(out.x), R(prev.x))); });
        const float sy = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(out.y), R(prev.y))); });
        const float sz = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(R(out.z), R(prev.z))); });
        const Vec3f mid{F(R(sx) * half), F(R(sy) * half), F(half * R(sz))};
        if (ground(static_cast<const Vec3f&>(out), h) && !(mid.y > h)) prev = mid;
        else out = mid;
    }
    out = prev;
}

}  // namespace mgf
