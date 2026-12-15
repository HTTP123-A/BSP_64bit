// mgf_vec.h - scalar / vector3 / angle / colour leaves of math_geom as plain C++ values (namespace mgf).
// CHUA THU trong game. 14/12/2026, job stage11_math_1412 (agent vec).
//
// The Env templates of mg_vec.h are now thin adapters over these functions (load, call, store).
// Rules (see mg_fast.h): R = float <=> x87 PC24, R = double <=> PC53; one rounded op per x87 op; F() = `fstp dword`;
// /fp:precise, no FMA. A value that can come from an op with TWO NaN operands is computed with x87_exact (FastOps, and
// once more with X87Ops only when the value is a NaN). CRT / x87 transcendentals go through crt_* / x87_* of mg_fast.h.
// No Env, no exe addresses, no globals: arguments are values or references. Functions whose exe body writes an output
// before it has read all inputs take references and keep the exe read/write order (out may alias an input).
#pragma once
#include "mg_fast.h"

namespace mgf {

using i32 = int32_t;

// rectangle as the exe stores it: {min x, min y, max x, max y}
struct Rect2f {
    float min_x, min_y, max_x, max_y;
};
static_assert(sizeof(Rect2f) == 16, "Rect2f layout");

// fld dword + fstp dword of one float: same bits, a signalling NaN comes out quiet
MGF_INLINE void copy_x87(float& dst, const float& src) {
    const u32 v = x87_copy_bits(bits_of(src));
    std::memcpy(&dst, &v, 4);
}
MGF_INLINE float abs_bits(float x) { return float_of(bits_of(x) & 0x7FFFFFFFu); }   // `and 7FFFFFFFh` on the dword

// ------------------------------------------------------------------ 00401170 BSP_Math_AbsFloat: |x| (fld, fabs, fstp)
inline float abs_float(float x) { return float_of(x87_copy_bits(bits_of(x)) & 0x7FFFFFFFu); }

// ------------------------------------------------------------------ 00411FF0 BSP_Float_Equals: a == b (NaN -> false)
inline bool float_equals(const float& a, float b) { return a == b; }

// ------------------------------------------------------------------ 00412E20 BSP_Math_TangentX87Float: fsincos; sin/cos
// |x| >= 2^63: fsincos leaves x and pushes nothing, the exe then divides by an empty register -> indefinite NaN.
template <class Rin> inline float tan_x87(float x) { using R = ::mgf::reg_t<Rin>;
    const double a = x;
    if (a == a && std::fabs(a) >= 9223372036854775808.0) return static_cast<float>(default_nan());
    return F(static_cast<R>(x87_fsin(a) / x87_fcos(a)));
}

// ------------------------------------------------------------------ 00414F50 BSP_Geometry_ContainsPoint
// min x <= p.x < max x and min y <= p.y < max y (NaN -> false)
inline bool rect_contains_point(const Rect2f& rect, const Vec2f& p) {
    const float px = p.x;
    if (!(px >= rect.min_x)) return false;
    if (!(rect.max_x > px)) return false;
    const float py = p.y;
    if (!(py >= rect.min_y)) return false;
    if (!(rect.max_y > py)) return false;
    return true;
}

// ------------------------------------------------------------------ 00419260 BSP_Vector2f_ReciprocalLength
// l = sqrt(F(F(x*x) + F(y*y))); l == 0 -> 0 else 1/l
template <class Rin> inline float vec2_reciprocal_length(const Vec2f& v) { using R = ::mgf::reg_t<Rin>;
    const float xx = F(static_cast<R>(v.x) * static_cast<R>(v.x));
    const float yy = F(static_cast<R>(v.y) * static_cast<R>(v.y));
    const float sum = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(xx, yy)); });
    const float length = crt_sqrt_float(sum);
    if (length == 0.0f) return 0.0f;
    return F(static_cast<R>(1) / static_cast<R>(length));
}

// ------------------------------------------------------------------ 00419440 BSP_Vector3f_Length: sqrt of 004193E0
template <class Rin> inline float vec3_length(const Vec3f& v) { using R = ::mgf::reg_t<Rin>; return crt_sqrt_float(length_squared_stored<R>(v)); }

// 1 / |v| as 00419510 and 0046FDD0 compute it: |v| > 0 ? F(1 / |v|) : 0 (never a NaN)
template <class Rin> inline float vec3_inverse_length(const Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    const float length = vec3_length<R>(v);
    return (length > 0.0f) ? F(static_cast<R>(1) / static_cast<R>(length)) : 0.0f;
}

// ------------------------------------------------------------------ 00419510 BSP_Vector3f_Normalize: out = in / |in|
// |in| == 0 or NaN -> scale 0. out.x is written before in.y is read (out may alias in). The scale is never a NaN, so
// every product has at most one NaN operand (plain ops).
template <class Rin> inline void vec3_normalize_to(Vec3f& out, const Vec3f& in) { using R = ::mgf::reg_t<Rin>;
    const R inv = vec3_inverse_length<R>(in);
    out.x = F(static_cast<R>(in.x) * inv);
    out.y = F(static_cast<R>(in.y) * inv);
    out.z = F(inv * static_cast<R>(in.z));
}

// ------------------------------------------------------------------ 00427C90 BSP_Vector3f_SubtractTo: out = a - b
// component by component, each written before the next is read (out may alias a or b)
template <class Rin> inline void vec3_subtract_to(Vec3f& out, const Vec3f& a, const Vec3f& b) { using R = ::mgf::reg_t<Rin>;
    out.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(a.x, b.x)); });
    out.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(a.y, b.y)); });
    out.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(a.z, b.z)); });
}

// ------------------------------------------------------------------ 0042AC60 BSP_Math_StepTowards
// |current - target| < step -> current = target (raw bits); else current moves by step towards target
template <class Rin> inline void step_towards(float& current, float target, float step) { using R = ::mgf::reg_t<Rin>;
    const float c = current;
    const float d = F(static_cast<R>(c) - static_cast<R>(target));
    if (step > abs_bits(d)) {
        std::memcpy(&current, &target, 4);
        return;
    }
    if (target > c) current = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(c, step)); });
    else current = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(c, step)); });
}

// ------------------------------------------------------------------ 0042AEB0 BSP_Vector3f_AddInPlace: a += b (b + a)
template <class Rin> inline void vec3_add_in_place(Vec3f& a, const Vec3f& b) { using R = ::mgf::reg_t<Rin>;
    a.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.x, a.x)); });
    a.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.y, a.y)); });
    a.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.z, a.z)); });
}

// ------------------------------------------------------------------ 0042B2F0 BSP_Vector3_LengthFloatThreshold
// q = |v|^2 (no float spills, y x z read order); q > 1e-10 ? sqrt(q) : 0. A NaN q gives 0 (plain ops).
template <class Rin> inline float vec3_length_or_zero(const Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    const R y = v.y, x = v.x, z = v.z;
    const float q = F((x * x + y * y) + z * z);
    return (static_cast<double>(q) > 1e-10) ? crt_sqrt_float(q) : 0.0f;
}

// ------------------------------------------------------------------ 0042CF10 BSP_Geometry_AsinClamped
// x > 1 -> pi/2, x < -1 -> -pi/2, else 2 atan(x / (1 + sqrt(1 - x^2))) with the exe's float spills
template <class Rin> inline float asin_clamped(float x) { using R = ::mgf::reg_t<Rin>;
    if (x > 1.0f) return 1.57079637f;
    if (-1.0f > x) return -1.57079637f;
    return x87_exact<R>([&](auto o) {
        using O = decltype(o);
        const float x2 = F(O::mul(x, x));
        const float t = F(O::sub(static_cast<R>(1), x2));
        const float s = crt_sqrt_float(t);
        const float q = F(O::div(x, O::add(s, static_cast<R>(1))));
        const float a = static_cast<float>(crt_atan(static_cast<double>(q)));
        return F(O::add(a, a));
    });
}

// ------------------------------------------------------------------ 00438AA0 BSP_Math_AddWrappedAngle
// s = a + b, then +-2pi steps until s is in (-pi, pi]. Same as the exe: +-inf, or |s| so large that s +- 2pi == s,
// never ends.
template <class Rin> inline float add_wrapped_angle(float a, float b) { using R = ::mgf::reg_t<Rin>;
    float s = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(a, b)); });
    const R two_pi = static_cast<R>(kTwoPi);
    if (-kPi >= static_cast<double>(s)) {
        do s = F(static_cast<R>(s) + two_pi); while (-kPi >= static_cast<double>(s));
    } else if (static_cast<double>(s) > kPi) {
        do s = F(static_cast<R>(s) - two_pi); while (static_cast<double>(s) > kPi);
    }
    return s;
}

// ------------------------------------------------------------------ 00453F40 BSP_Vector3_ExactEquals (NaN -> false)
inline bool vec3_equals(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// ------------------------------------------------------------------ 00475DF0 BSP_Vector4_ExactEquals (NaN -> false)
inline bool vec4_equals(const Vec4f& a, const Vec4f& b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }

// ------------------------------------------------------------------ 00481D40 BSP_Vector3_ComponentMax
// a[i] > b[i] ? a[i] : b[i] as x87 copies (NaN in a -> b[i]); all inputs are read before anything is written
inline Vec3f vec3_component_max(const Vec3f& a, const Vec3f& b) {
    auto pick = [](const float& p, const float& q) {
        float x, y;
        copy_x87(x, p);
        copy_x87(y, q);
        return x > y ? x : y;
    };
    Vec3f r;
    r.z = pick(a.z, b.z);
    r.y = pick(a.y, b.y);
    r.x = pick(a.x, b.x);
    return r;
}

// ------------------------------------------------------------------ 004E5D20 BSP_Color_ScaleRgbaByScalar: c *= s
template <class Rin> inline void color_scale(Vec4f& c, float s) { using R = ::mgf::reg_t<Rin>;
    c.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(c.x, s)); });
    c.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(c.y, s)); });
    c.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(c.z, s)); });
    c.w = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(c.w, s)); });
}

// ------------------------------------------------------------------ 004FA230 (value form) a x b, one rounded op per x87 op
template <class Rin> inline Vec3f vec3_cross(const Vec3f& a, const Vec3f& b) { using R = ::mgf::reg_t<Rin>;
    Vec3f r;
    r.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(O::mul(a.y, b.z), O::mul(a.z, b.y))); });
    r.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(O::mul(a.z, b.x), O::mul(a.x, b.z))); });
    r.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(O::mul(a.x, b.y), O::mul(a.y, b.x))); });
    return r;
}

// ------------------------------------------------------------------ 004F9B30 BSP_Vector3f_Cross: out = a x b
// exe order: reads a.y b.z a.z b.y, writes out.x, then reads b.x a.x (out may alias a or b)
template <class Rin> inline void vec3_cross_to(Vec3f& out, const Vec3f& a, const Vec3f& b) { using R = ::mgf::reg_t<Rin>;
    const R ay = a.y, bz = b.z, az = a.z, by = b.y;
    out.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(O::mul(ay, bz), O::mul(az, by))); });
    const R bx = b.x, ax = a.x;
    out.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(O::mul(az, bx), O::mul(ax, bz))); });
    out.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(O::mul(ax, by), O::mul(ay, bx))); });
}

// ------------------------------------------------------------------ 004F9D80 / 0059ADC0 BSP_Color_StaticGrey / White
// the colours the exe keeps in a static (the once-only init stays in the adapter: exe globals)
constexpr Vec4f kColorGrey{0.25f, 0.25f, 0.25f, 1.0f};
constexpr Vec4f kColorWhite{1.0f, 1.0f, 1.0f, 1.0f};

// ------------------------------------------------------------------ 00569E40 BSP_Math_RemapLinear
// t = F((a - x) / (y - x)); result = (c - b) * t + b   (x..y mapped onto b..c)
template <class Rin> inline float remap_linear(float x, float y, float a, float b, float c) { using R = ::mgf::reg_t<Rin>;
    return x87_exact<R>([&](auto o) {
        using O = decltype(o);
        const float t = F(O::div(O::sub(a, x), O::sub(y, x)));
        return F(O::add(O::mul(O::sub(c, b), t), b));
    });
}

// ------------------------------------------------------------------ 005803E0 BSP_Float3_LerpRounded
// a + F(F(b - a) * t) per component; every input is read before the output is written
template <class Rin> inline Vec3f vec3_lerp_rounded(const Vec3f& a, const Vec3f& b, float t) { using R = ::mgf::reg_t<Rin>;
    auto lerp = [&](float p, float q) {
        return x87_exact<R>([&](auto o) {
            using O = decltype(o);
            const float d = F(O::sub(q, p));
            const float m = F(O::mul(d, t));
            return F(O::add(p, m));
        });
    };
    return Vec3f{lerp(a.x, b.x), lerp(a.y, b.y), lerp(a.z, b.z)};
}

// ------------------------------------------------------------------ 006BC0C0 (first half) heading -> math angle
// a = pi/2 - heading, plus 2pi when negative (constant operands: plain ops)
template <class Rin> inline float heading_to_angle(float heading) { using R = ::mgf::reg_t<Rin>;
    float a = F(static_cast<R>(kHalfPi) - static_cast<R>(heading));
    if (0.0f > a) a = F(static_cast<R>(a) + static_cast<R>(kTwoPi));
    return a;
}

// ------------------------------------------------------------------ 006BC0C0 BSP_Geometry_HeadingToDirection: (cos a, sin a)
template <class Rin> inline Vec2f heading_to_direction(float heading) { using R = ::mgf::reg_t<Rin>;
    const double a = heading_to_angle<R>(heading);
    return Vec2f{static_cast<float>(x87_fcos(a)), static_cast<float>(x87_fsin(a))};
}

// ------------------------------------------------------------------ 007BA2E0 BSP_Math_HeadingToDirectionXZ: (cos a, 0, sin a)
template <class Rin> inline Vec3f heading_to_direction_xz(float heading) { using R = ::mgf::reg_t<Rin>;
    const double a = heading_to_angle<R>(heading);
    return Vec3f{static_cast<float>(x87_fcos(a)), 0.0f, static_cast<float>(x87_fsin(a))};
}

// ------------------------------------------------------------------ 00709AC0 BSP_Vector3f_Sub: a - b (via a temporary)
template <class Rin> inline Vec3f vec3_difference(const Vec3f& a, const Vec3f& b) { using R = ::mgf::reg_t<Rin>;
    Vec3f r;
    r.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(a.x, b.x)); });
    r.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(a.y, b.y)); });
    r.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::sub(a.z, b.z)); });
    return r;
}

// ------------------------------------------------------------------ 00722C20 BSP_Vector3f_AccumulateAbsScaled
// v += (|s|, |x|, |y|) * k   (k is the 4th argument; the z product is k * |y|)
template <class Rin> inline void accumulate_abs_scaled(Vec3f& v, float s, float x, float y, float k) { using R = ::mgf::reg_t<Rin>;
    const float as = abs_bits(s), ax = abs_bits(x), ay = abs_bits(y);
    v.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(O::mul(as, k), v.x)); });
    v.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(O::mul(ax, k), v.y)); });
    v.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(O::mul(k, ay), v.z)); });
}

// ------------------------------------------------------------------ 00722B20 BSP_Vector3f_MinMax
// per component: b > a -> (lo, hi) = (a, b) else (b, a); the larger one is read again after lo is written (lo may
// alias a or b), all values as x87 copies
inline void vec3_min_max(const Vec3f& a, const Vec3f& b, Vec3f& lo, Vec3f& hi) {
    auto one = [](const float& p, const float& q, float& low, float& high) {
        float x, y;
        copy_x87(x, p);
        copy_x87(y, q);
        if (y > x) {
            low = x;
            copy_x87(high, q);
        } else {
            low = y;
            copy_x87(high, p);
        }
    };
    one(a.x, b.x, lo.x, hi.x);
    one(a.y, b.y, lo.y, hi.y);
    one(a.z, b.z, lo.z, hi.z);
}

// ------------------------------------------------------------------ 007B8F20 BSP_Aabb_Center: F(hi + lo) * 0.5
template <class Rin> inline Vec3f aabb_center(const Aabb3f& box) { using R = ::mgf::reg_t<Rin>;
    const float sx = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(box.hi.x, box.lo.x)); });
    const float sy = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(box.hi.y, box.lo.y)); });
    const float sz = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(box.hi.z, box.lo.z)); });
    const R half = static_cast<R>(0.5);
    return Vec3f{F(static_cast<R>(sx) * half), F(static_cast<R>(sy) * half), F(static_cast<R>(sz) * half)};
}

// cvttss2si: truncate, out of range or NaN -> 0x80000000
inline i32 truncate_float_to_int(float f) {
    if (!(f > -2147483904.0f && f < 2147483648.0f)) return static_cast<i32>(0x80000000u);
    return static_cast<i32>(f);
}
// CRT _ftol2 (00BF7420) on an SSE2 CPU: cvttsd2si of the x87 value as double
inline i32 ftol_sse2(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return static_cast<i32>(0x80000000u);
    return static_cast<i32>(v);
}

// ------------------------------------------------------------------ 009FF3A0 BSP_Math_MinFloatToInt: trunc(min(f, n))
// f > n ? n : f (NaN f stays f -> 0x80000000), n converted with cvtsi2ss
inline i32 min_float_to_int(i32 n, float f) {
    const float nf = static_cast<float>(n);
    return truncate_float_to_int(f > nf ? nf : f);
}

// ------------------------------------------------------------------ 00B50020 BSP_vector4_add: out = b + a
// component by component, each written before the next is read (out may alias a or b)
template <class Rin> inline void vec4_add_to(Vec4f& out, const Vec4f& a, const Vec4f& b) { using R = ::mgf::reg_t<Rin>;
    out.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.x, a.x)); });
    out.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.y, a.y)); });
    out.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.z, a.z)); });
    out.w = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.w, a.w)); });
}

// ------------------------------------------------------------------ 00B6D630 BSP_matrix_add: out = b + a (16 floats in order)
template <class Rin> inline void mat44_add_to(Mat44f& out, const Mat44f& a, const Mat44f& b) { using R = ::mgf::reg_t<Rin>;
    for (int i = 0; i < 16; ++i)
        out.m[i] = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::add(b.m[i], a.m[i])); });
}

// ------------------------------------------------------------------ 0046FDD0 BSP_Vector3_ProjectOntoAxis
// n = axis / |axis| (F each), d = F((v.y n.y + v.x n.x) + v.z n.z); result n * d. Inputs are all read first.
template <class Rin> inline Vec3f vec3_project_onto_axis(const Vec3f& v, const Vec3f& axis) { using R = ::mgf::reg_t<Rin>;
    const R inv = vec3_inverse_length<R>(axis);
    const float nx = F(static_cast<R>(axis.x) * inv), ny = F(static_cast<R>(axis.y) * inv), nz = F(inv * static_cast<R>(axis.z));
    const float d = x87_exact<R>([&](auto o) {
        using O = decltype(o);
        return F(O::add(O::add(O::mul(v.y, ny), O::mul(v.x, nx)), O::mul(v.z, nz)));
    });
    Vec3f r;
    r.x = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(nx, d)); });
    r.y = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(ny, d)); });
    r.z = x87_exact<R>([&](auto o) { using O = decltype(o); return F(O::mul(nz, d)); });
    return r;
}

// ------------------------------------------------------------------ 0085BF90 BSP_Aabb_PointDistanceSquared
// per axis the gap to the box (lo - p if > 0, else p - hi if > 0, else 0) squared; sum (y + x) + z.
// A NaN gap fails its > 0 test (term 0) and squares are >= 0, so no term and no sum is a NaN from 2 NaNs (plain ops).
template <class Rin> inline float aabb_point_distance_squared(const Vec3f& p, const Vec3f& lo, const Vec3f& hi) { using R = ::mgf::reg_t<Rin>;
    auto term = [](float pi, float low, float high) {
        const float d = F(static_cast<R>(low) - static_cast<R>(pi));
        if (d > 0.0f) return F(static_cast<R>(d) * static_cast<R>(d));
        const float g = F(static_cast<R>(pi) - static_cast<R>(high));
        return (g > 0.0f) ? F(static_cast<R>(g) * static_cast<R>(g)) : 0.0f;
    };
    const float sx = term(p.x, lo.x, hi.x), sy = term(p.y, lo.y, hi.y), sz = term(p.z, lo.z, hi.z);
    return F((static_cast<R>(sy) + static_cast<R>(sx)) + static_cast<R>(sz));
}

// ------------------------------------------------------------------ 0093EFC0 BSP_Matrix44_NotEqual: any a[i] != b[i] (NaN -> true)
inline bool mat44_not_equal(const Mat44f& a, const Mat44f& b) {
    for (int i = 0; i < 16; ++i)
        if (!(a.m[i] == b.m[i])) return true;
    return false;
}

// ------------------------------------------------------------------ 00ADEB40 BSP_Vector3f_TripleProduct: a . (b x c)
// t = b x c (stored floats), F((t.y a.y + t.x a.x) + t.z a.z)
template <class Rin> inline float vec3_triple_product(const Vec3f& a, const Vec3f& b, const Vec3f& c) { using R = ::mgf::reg_t<Rin>;
    const Vec3f t = vec3_cross<R>(b, c);
    return x87_exact<R>([&](auto o) {
        using O = decltype(o);
        return F(O::add(O::add(O::mul(t.y, a.y), O::mul(t.x, a.x)), O::mul(t.z, a.z)));
    });
}

// ------------------------------------------------------------------ 00521370 BSP_Direction_ToPitchYaw
// pitch = asin_clamped(clamp(dir.y, -1, 1)), written first; then yaw = atan2(dir.x, dir.z) (pitch may alias dir)
template <class Rin> inline void direction_to_pitch_yaw(const Vec3f& dir, float& pitch, float& yaw) { using R = ::mgf::reg_t<Rin>;
    float y = dir.y;
    if (-1.0f > y) y = -1.0f;
    else if (y > 1.0f) y = 1.0f;
    pitch = asin_clamped<R>(y);
    const float dx = dir.x, dz = dir.z;
    yaw = static_cast<float>(crt_atan2(static_cast<double>(dx), static_cast<double>(dz)));
}

// ------------------------------------------------------------------ 004FB850 BSP_Color_ConvertFloatRgbaToArgb
// each channel _ftol2(c * 255) clamped to 0..255; returns the 4 bytes B, G, R, A (byte 0 = B) as one little-endian u32
template <class Rin> inline u32 color_to_argb(const Vec4f& c) { using R = ::mgf::reg_t<Rin>;
    auto q = [](R v) -> u32 {
        const i32 x = ftol_sse2(static_cast<double>(v));
        return x < 0 ? 0u : (x > 255 ? 255u : static_cast<u32>(x));
    };
    const R k = static_cast<R>(255.0);
    const u32 red = q(static_cast<R>(c.x) * k);
    const u32 green = q(static_cast<R>(c.y) * k);
    const u32 blue = q(static_cast<R>(c.z) * k);
    const u32 alpha = q(k * static_cast<R>(c.w));
    return blue | (green << 8) | (red << 16) | (alpha << 24);
}

}  // namespace mgf
