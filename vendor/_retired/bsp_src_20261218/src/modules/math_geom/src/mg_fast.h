// mg_fast.h - plain C++ core of the hottest small math_geom leaves (o_port_entry_cost step d, 12/12/2026). CHUA THU in game.
//
// Same results as the Env templates in mg_vec.h (port_math_geom_1211), written as ordinary C++ over structs:
//   - no Env, no register state: game memory is reached through GPtr<T> (a 32-bit game address) and at();
//   - compiles for x86 (bsp_ultra.dll, address = pointer) and x64 (native64: Legacy32 image mapped at g_legacy32_base);
//   - R = float (caller x87 PC24) or double (PC53): one rounded op per x87 op, F() = the exe's `fstp dword`;
//   - NaN results follow the x87 rule (larger significand wins), not the SSE one, and the CRT calls (sqrt, atan2, fmod)
//     have their NaN / domain cases fixed: x86 and x64 builds give the same bits, and the vanilla exe's too where
//     today's Env port differed in NaN payload / sign only (bench\math_geom: interp 46, length_sq 10, length_sq2 42 of
//     1200 inputs). Every non-NaN value is the same as mg_vec.h.
// The 32-bit ABI (ecx/edx/stack args, ret N, ST0, kept registers) lives only in the thin stubs of mg_game32.cpp.
// Build like the module: /O2 /fp:precise, x86 /arch:SSE2, no FMA (no -ffast-math, no /fp:fast).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <type_traits>
#include <emmintrin.h>

namespace mgf {

using u32 = uint32_t;

// the hot path must not become a call (MSVC kept crt_sqrt_float out of line: +5 ns per normalize)
#if defined(_MSC_VER)
#define MGF_INLINE __forceinline
#define MGF_NOINLINE __declspec(noinline)
#else
#define MGF_INLINE inline __attribute__((always_inline))
#define MGF_NOINLINE __attribute__((noinline))
#endif

// ------------------------------------------------------------------ game memory
// A pointer as the 32-bit game stores it. On x86 the address is the pointer; on x64 the Legacy32 image sits at a base.
template <class T> struct GPtr {
    u32 addr;
};
#if defined(_M_IX86) || defined(__i386__)
template <class T> inline T* at(GPtr<T> p) { return reinterpret_cast<T*>(static_cast<uintptr_t>(p.addr)); }
#else
inline uintptr_t g_legacy32_base = 0;   // set by the x64 host once the 32-bit image is mapped
template <class T> inline T* at(GPtr<T> p) { return reinterpret_cast<T*>(g_legacy32_base + p.addr); }
#endif

struct Vec2f {
    float x, y;
};
struct Vec3f {
    float x, y, z;
};
struct Aabb3f {   // BSP_Aabb3: min corner then max corner
    Vec3f lo;
    Vec3f hi;
};
struct Vec4f {
    float x, y, z, w;
};
// 4x4 matrix as the exe stores it: 16 floats, row-major, row-vector convention (p' = p * M, row 3 = translation)
struct Mat44f {
    float m[16];
    float& at(int row, int col) { return m[4 * row + col]; }
    const float& at(int row, int col) const { return m[4 * row + col]; }
};
struct Sphere3f {   // centre then radius
    Vec3f centre;
    float radius;
};
static_assert(sizeof(Vec4f) == 16 && sizeof(Mat44f) == 64 && sizeof(Sphere3f) == 16, "Vec4f / Mat44f / Sphere3f layout");
static_assert(sizeof(Vec2f) == 8 && offsetof(Vec2f, y) == 4, "Vec2f layout");
static_assert(sizeof(Vec3f) == 12 && offsetof(Vec3f, y) == 4 && offsetof(Vec3f, z) == 8, "Vec3f layout");
static_assert(sizeof(Aabb3f) == 24 && offsetof(Aabb3f, hi) == 12, "Aabb3f layout");
static_assert(sizeof(GPtr<Vec3f>) == 4, "GPtr is 32 bits");

// ------------------------------------------------------------------ float helpers
MGF_INLINE u32 bits_of(const float& f) { u32 b; std::memcpy(&b, &f, 4); return b; }
MGF_INLINE float float_of(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline bool is_nan_bits(u32 b) { return (b & 0x7F800000u) == 0x7F800000u && (b & 0x007FFFFFu) != 0; }
// fld dword + fstp dword: the exact bits, except a signalling NaN comes out quiet
inline u32 x87_copy_bits(u32 b) { return is_nan_bits(b) ? (b | 0x00400000u) : b; }
// the exe's `fstp dword`: round the register value to float
template <class R> inline float F(R v) { return static_cast<float>(v); }

// ------------------------------------------------------------------ X24: one x87 register at PC24 (agent f24, 14/12/2026)
// At PC24 the x87 rounds every arithmetic result to a 24-bit significand but keeps its 15-bit exponent: an unstored
// intermediate above FLT_MAX or below FLT_MIN stays finite / normal until the `fstp dword` (plain float would give inf,
// NaN after inf - inf, or a subnormal rounded once too early). X24 holds the register value in a double:
//   - value invariant: at most 24 significant bits, exponent anything double can hold;
//   - + - * / sqrt: exact result rounded to double (53 bits) then to 24 bits, round-to-nearest-even. For operands of
//     <= 24 bits this double rounding is innocuous (53 >= 2*24 + 2; Figueroa, "When is double rounding innocuous?",
//     1995: q >= 2p+1 for + -, 2p for * /, 2p+2 for sqrt), so it equals the x87's single rounding to 24 bits;
//     a * b of two 24-bit values is even exact in double (48 bits);
//   - hot path: a result in [FLT_MIN, FLT_MAX] is rounded by the float conversion (same 24-bit grid there); outside it
//     (the wide exponent) out of line: SSE2 integer rounding at bit 29 of the double;
//   - results below DBL_MIN (only after 3+ chained tiny products): * and / are redone scaled by 2^128 (round to 24 bits
//     first, then scale back, exact while the value's top bit is >= 2^-1051); a subnormal-double sum is exact in double
//     and is rounded to 24 bits the same way. Below 2^-1051 or above DBL_MAX (never reached from float operands in <= 6
//     chained products) the double range is the limit and a second rounding / inf can occur - documented, not x87;
//   - loads: from float exact (a NaN widened by bits: an sNaN stays signalling for the x87 NaN pick, as with R = float),
//     from double / int exact (fld qword / fild:
//     the x87 does not round loads to PC). Every qword constant mgf uses is a float value (kHalfPi, kTwoPi, 0.5, 255 ...);
//   - F(X24) = `fstp dword`: one rounding from the exact 24-bit value to float (subnormal / overflow to inf correct);
//   - NaN: the double NaN carries the float payload << 29 like the x87 register (<< 40); x87_nan_pick / X87Ops work on it
//     through FloatTraits<X24> (= double bits), and the stored float keeps the top payload bits as fstp does.
// mgf templates are written for R in {float, double}; R = float is mapped to X24 inside each template (reg_t below), so
// every caller that says <float> (adapters, mg_game32.cpp, other modules) gets the x87 PC24 behaviour.
// round a normal double (or inf / a NaN of <= 24 payload bits: unchanged, its low 29 bits are 0) to 24 bits, nearest
// even: add half an ulp - 1 + the kept lsb at bit 29 (53 - 24), clear bits 0..28; a carry moves the exponent (2^1024
// -> inf). SSE2 integer ops on the xmm register (x86 /arch:SSE2 and x64): no store / reload of the double.
MGF_INLINE double x24_round_normal(double x) {
    const __m128i b = _mm_castpd_si128(_mm_set_sd(x));
    const __m128i lsb = _mm_and_si128(_mm_srli_epi64(b, 29), _mm_set_epi32(0, 0, 0, 1));
    const __m128i r = _mm_add_epi64(b, _mm_add_epi64(lsb, _mm_set_epi32(0, 0, 0, 0x0FFFFFFF)));
    return _mm_cvtsd_f64(_mm_castsi128_pd(_mm_and_si128(r, _mm_set_epi32(-1, -1, -1, static_cast<int>(0xE0000000u)))));
}
constexpr double kDblMin = 2.2250738585072014e-308;    // 2^-1022
constexpr double kFltMinD = 1.1754943508222875e-38;    // 2^-126
constexpr double kFltMaxD = 3.4028234663852886e+38;    // FLT_MAX
constexpr double kTwo64 = 18446744073709551616.0;      // 2^64
constexpr double kTwo128 = 3.4028236692093846e+38;     // 2^128
constexpr double kTwoM128 = 2.9387358770557188e-39;    // 2^-128
// Outside the float normal range (the wide-exponent part), 0, inf, NaN: rare, out of line. A subnormal double here is
// an exact sum: scale by 2^128 (exact), round, scale back (one rounding, exact while the top bit is >= 2^-1051).
// No CRT ldexp / frexp (the x86 CRT may use the x87, whose precision control is the game's).
MGF_NOINLINE inline double x24_round_wide(double x) {
    if (!(std::fabs(x) < kDblMin)) return x24_round_normal(x);
    if (x == 0.0) return x;
    return x24_round_normal(x * kTwo128) * kTwoM128;
}
// hot path: |x| in [FLT_MIN, FLT_MAX] -> the float conversion IS the 24-bit round-to-nearest-even (cvtsd2ss + cvtss2sd)
MGF_INLINE double x24_round(double x) {
    const double m = std::fabs(x);
    double q = static_cast<double>(static_cast<float>(x));
    if (!(m >= kFltMinD && m <= kFltMaxD)) q = x24_round_wide(x);
    return q;
}
struct X24 {
    double v;
    X24() = default;
    template <class T, typename std::enable_if<std::is_same<T, float>::value, int>::type = 0>
    MGF_INLINE X24(T f) : v(load(f)) {}                                   // fld dword (implicit: float operands)
    MGF_INLINE explicit X24(double d) : v(d) {}                           // fld qword (exact)
    MGF_INLINE X24(int i) : v(static_cast<double>(i)) {}                  // fild / small constants (exact; implicit: `R two = 2`)
    MGF_INLINE explicit operator double() const { return v; }             // exact (compare with a qword constant)
    MGF_INLINE explicit operator float() const { return static_cast<float>(v); }   // = F(): fstp dword
    static MGF_INLINE X24 raw(double d) { X24 r; r.v = d; return r; }
    // float -> double exact; a NaN is widened by bits so a signalling NaN stays signalling (cvtss2sd would quiet it):
    // x87_nan_pick then sees the same quiet / signalling operands as with R = float
    static MGF_INLINE double load(float f) {
        if (f == f) return static_cast<double>(f);
        u32 b;
        std::memcpy(&b, &f, 4);
        const uint64_t d = (static_cast<uint64_t>(b & 0x80000000u) << 32) | 0x7FF0000000000000ull |
                           (static_cast<uint64_t>(b & 0x007FFFFFu) << 29);
        double r;
        std::memcpy(&r, &d, 8);
        return r;
    }
    // * and / outside the float range. Result below DBL_MIN (exact value not in r): redo it scaled by 2^128 - for a
    // tiny a*b both |a|, |b| < 2^52 so a*2^64, b*2^64 are exact and normal and their product exact; for a tiny a/b,
    // |a| < 4 - round to 24 bits, scale back by 2^-128 (one rounding, exact while the top bit is >= 2^-1051).
    static MGF_NOINLINE double mul_wide(double a, double b, double r) {
        if (!(std::fabs(r) < kDblMin)) return x24_round_normal(r);
        if (a == 0.0 || b == 0.0) return r;   // exact zero (operands finite: r is not inf / NaN here)
        return x24_round_normal((a * kTwo64) * (b * kTwo64)) * kTwoM128;
    }
    static MGF_NOINLINE double div_wide(double a, double b, double r) {
        if (!(std::fabs(r) < kDblMin)) return x24_round_normal(r);
        if (a == 0.0 || std::fabs(b) == HUGE_VAL) return r;   // 0 / x, x / inf: exact zero
        return x24_round_normal((a * kTwo128) / b) * kTwoM128;
    }
    friend MGF_INLINE X24 operator+(X24 a, X24 b) { return raw(x24_round(a.v + b.v)); }
    friend MGF_INLINE X24 operator-(X24 a, X24 b) { return raw(x24_round(a.v - b.v)); }
    friend MGF_INLINE X24 operator*(X24 a, X24 b) {
        const double r = a.v * b.v, m = std::fabs(r);
        X24 q;
        q.v = static_cast<double>(static_cast<float>(r));
        if (!(m >= kFltMinD && m <= kFltMaxD)) q.v = mul_wide(a.v, b.v, r);
        return q;
    }
    friend MGF_INLINE X24 operator/(X24 a, X24 b) {
        const double r = a.v / b.v, m = std::fabs(r);
        X24 q;
        q.v = static_cast<double>(static_cast<float>(r));
        if (!(m >= kFltMinD && m <= kFltMaxD)) q.v = div_wide(a.v, b.v, r);
        return q;
    }
    MGF_INLINE X24 operator-() const { return raw(-v); }   // fchs: exact
    friend MGF_INLINE bool operator==(X24 a, X24 b) { return a.v == b.v; }
    friend MGF_INLINE bool operator!=(X24 a, X24 b) { return a.v != b.v; }
    friend MGF_INLINE bool operator<(X24 a, X24 b) { return a.v < b.v; }
    friend MGF_INLINE bool operator>(X24 a, X24 b) { return a.v > b.v; }
    friend MGF_INLINE bool operator<=(X24 a, X24 b) { return a.v <= b.v; }
    friend MGF_INLINE bool operator>=(X24 a, X24 b) { return a.v >= b.v; }
};
static_assert(sizeof(X24) == 8, "X24 is one double");
// fstp dword of a PC24 register
MGF_INLINE float F(X24 v) { return static_cast<float>(v.v); }
// register type of a precision tag: float (PC24) -> X24, anything else -> itself (idempotent: reg_t<X24> = X24)
template <class R> struct RegOf { using type = R; };
// Switch (stage11 DRAFT_5, default 0 = today's R=float): MGF_PC24_WIDE=1 makes PC24 use X24 (bit-exact also when an
// unstored intermediate leaves float range; 4.5-7.5x slower per op, work\ag_f24\NOTES_f24.md). Build-time only.
#ifndef MGF_PC24_WIDE
#define MGF_PC24_WIDE 0
#endif
#if MGF_PC24_WIDE
template <> struct RegOf<float> { using type = X24; };
#endif
template <class R> using reg_t = typename RegOf<R>::type;
// ------------------------------------------------------------------ x87 NaN rule (HOW_TO_SUBMIT, measured on the CPU)
// Two NaN operands: the one with the larger significand, made quiet; one quiet + one signalling -> the quiet one;
// equal significands -> the positive one. One NaN operand -> that NaN, quiet. SSE (and so plain C++) would return the
// first operand instead, and x86 / x64 compilers order operands differently, so every 2-operand op goes through these.
// Fast path: one compare per op; the NaN work runs only when the result is a NaN.
template <class R> struct FloatTraits;
template <> struct FloatTraits<float> { using Bits = uint32_t; static constexpr Bits kQuiet = 1u << 22, kMant = (1u << 23) - 1, kSign = 1u << 31; };
template <> struct FloatTraits<double> { using Bits = uint64_t; static constexpr Bits kQuiet = 1ull << 51, kMant = (1ull << 52) - 1, kSign = 1ull << 63; };
template <> struct FloatTraits<X24> : FloatTraits<double> {};   // the register value is a double
template <class R> inline typename FloatTraits<R>::Bits raw_bits(R v) { typename FloatTraits<R>::Bits b; std::memcpy(&b, &v, sizeof v); return b; }
template <class R> inline R from_raw(typename FloatTraits<R>::Bits b) { R v; std::memcpy(&v, &b, sizeof v); return v; }
template <class R> inline R x87_nan_pick(R a, R b) {
    using T = FloatTraits<R>;
    const bool a_nan = a != a, b_nan = b != b;
    const auto ua = raw_bits(a), ub = raw_bits(b);
    typename T::Bits picked;
    if (a_nan && b_nan) {
        const bool a_quiet = (ua & T::kQuiet) != 0, b_quiet = (ub & T::kQuiet) != 0;
        if (a_quiet != b_quiet) picked = a_quiet ? ua : ub;
        else if ((ua & T::kMant) != (ub & T::kMant)) picked = (ua & T::kMant) > (ub & T::kMant) ? ua : ub;
        else picked = (ua & T::kSign) ? ub : ua;
    } else {
        picked = a_nan ? ua : ub;
    }
    return from_raw<R>(picked | T::kQuiet);
}
// result is a NaN: from NaN operand(s) -> x87 pick; from an invalid op (inf - inf, 0 * inf, 0 / 0) -> the default NaN,
// which SSE and x87 both produce as the negative quiet NaN (x87 "real indefinite").
template <class R> inline R x87_nan_result(R a, R b, R result) { return (a != a || b != b) ? x87_nan_pick(a, b) : result; }
// Arithmetic policies: FastOps = plain C++ (SSE returns the FIRST NaN operand); X87Ops = the x87 rule above. A function
// whose output can come from an op with TWO NaN operands runs with FastOps and, only when that output is a NaN, once more
// with X87Ops (identical for every non-NaN value). One NaN operand, or an invalid op (default NaN), is the same in both.
template <class R> struct FastOps {
    static MGF_INLINE R add(R a, R b) { return a + b; }
    static MGF_INLINE R sub(R a, R b) { return a - b; }
    static MGF_INLINE R mul(R a, R b) { return a * b; }
    static MGF_INLINE R div(R a, R b) { return a / b; }
};
template <class R> struct X87Ops {
    static MGF_INLINE R add(R a, R b) { const R r = a + b; return r == r ? r : x87_nan_result(a, b, r); }
    static MGF_INLINE R sub(R a, R b) { const R r = a - b; return r == r ? r : x87_nan_result(a, b, r); }
    static MGF_INLINE R mul(R a, R b) { const R r = a * b; return r == r ? r : x87_nan_result(a, b, r); }
    static MGF_INLINE R div(R a, R b) { const R r = a / b; return r == r ? r : x87_nan_result(a, b, r); }
};
inline double quiet_nan_of(double v) { return from_raw<double>(raw_bits(v) | FloatTraits<double>::kQuiet); }
inline double default_nan() { return from_raw<double>(0xFFF8000000000000ull); }   // x87 real indefinite

// CRT calls of the exe, with the NaN / domain cases fixed so x86 and x64 builds agree (and agree with x87):
MGF_INLINE double crt_sqrt(double x) {
    if (x != x) return quiet_nan_of(x);
    if (x < 0.0) return default_nan();                 // domain error (-0 stays -0 below)
    return std::sqrt(x);
}
MGF_INLINE double crt_atan2(double y, double x) {
    if (y != y || x != x) return x87_nan_pick(y, x);  // fpatan: two-operand NaN rule
    return std::atan2(y, x);
}
MGF_INLINE double crt_fmod(double x, double y) {
    if (x != x || y != y) return x87_nan_pick(x, y);
    if (std::isinf(x) || y == 0.0) return default_nan();   // fprem: invalid operation
    return std::fmod(x, y);
}
// fsqrt at PC24 (NaN -> quiet, negative -> indefinite, -0 -> -0); 53-bit sqrt then 24 bits (innocuous, 53 >= 2*24+2)
MGF_INLINE X24 sqrt24(X24 a) { return X24::raw(x24_round(crt_sqrt(a.v))); }
MGF_INLINE double sqrt24(double a) { return crt_sqrt(a); }
// CRT sqrt called by the exe on a float, result stored as float
MGF_INLINE float crt_sqrt_float(float x) { return static_cast<float>(crt_sqrt(static_cast<double>(x))); }

// ---- added 14/12/2026 (stage11_math_1412, agent vec) for mgf_vec.h; usable by every mgf_*.h
// CRT atan (00BF8490): NaN -> the same NaN, quiet
MGF_INLINE double crt_atan(double x) {
    if (x != x) return quiet_nan_of(x);
    return std::atan(x);
}
// x87 fsin / fcos (inline in the exe): NaN -> quiet NaN, +-inf -> indefinite, |x| >= 2^63 -> x unchanged (C2 set, the
// exe never checks it). Otherwise the double sin / cos (as the Unicorn harness does; the CPU's 66-bit pi reduction can
// differ in the last bits for large |x|).
// fsin / fcos on a float a with 2^23 <= |a| < 2^63: the x87 reduces with its 66-bit pi (pi66 = 0x3243F6A8885A308D3 / 2^64),
// a = n * pi66/2 + r, and returns sin / cos(r + n*pi/2). The x86 and x64 CRTs disagree there (x86 reduces like the x87,
// x64 with the true pi: cross_mat, 2^25 and up), so the reduction is done here exactly in integers: a = M * 2^k (k >= 0),
// R = a * 2^65 mod P (P = pi66/2 * 2^65 = 0x3243F6A8885A308D3), long division one bit at a time; then std::sin/std::cos
// of |r| <= pi/4 only (same bits on x86 and x64).
inline void x87_reduce_large(float a, double& r, unsigned& quadrant) {
    const uint64_t p_hi = 0x3u, p_lo = 0x243F6A8885A308D3ull;
    const u32 b = bits_of(a);
    const int k = static_cast<int>((b >> 23) & 0xFFu) - 127 - 23;
    uint64_t hi = 0, lo = (b & 0x7FFFFFu) | 0x800000u;
    unsigned q = 0;
    for (int i = 0; i < k + 65; ++i) {
        hi = (hi << 1) | (lo >> 63);
        lo <<= 1;
        q <<= 1;
        if (hi > p_hi || (hi == p_hi && lo >= p_lo)) {
            hi = hi - p_hi - (lo < p_lo ? 1u : 0u);
            lo -= p_lo;
            q |= 1u;
        }
    }
    // nearest multiple: R > P/2 -> r = R - P, n + 1
    const uint64_t half_hi = p_hi >> 1, half_lo = (p_lo >> 1) | (p_hi << 63);
    double mag;
    if (hi > half_hi || (hi == half_hi && lo > half_lo)) {
        const uint64_t d_lo = p_lo - lo, d_hi = p_hi - hi - (p_lo < lo ? 1u : 0u);
        mag = -(static_cast<double>(d_hi) * 18446744073709551616.0 + static_cast<double>(d_lo));
        ++q;
    } else {
        mag = static_cast<double>(hi) * 18446744073709551616.0 + static_cast<double>(lo);
    }
    r = std::ldexp(mag, -65);
    quadrant = q & 3u;
}
// `fld dword; fsin; fstp dword` / fcos: NaN -> that NaN quiet, +-inf -> x87 real indefinite (invalid),
// |a| >= 2^63 -> out of range, the operand stays (C2 = 1) and is stored back
inline float x87_sin_float(float a) {
    if (a != a) return float_of(bits_of(a) | 0x00400000u);
    if (std::isinf(a)) return float_of(0xFFC00000u);
    const float m = float_of(bits_of(a) & 0x7FFFFFFFu);
    if (m < 8388608.0f) return static_cast<float>(std::sin(static_cast<double>(a)));
    if (m >= 9.2233720368547758e18f) return a;
    double r; unsigned n;
    x87_reduce_large(m, r, n);
    const double s = (n & 1u) ? std::cos(r) : std::sin(r);
    const double v = (n & 2u) ? -s : s;
    return static_cast<float>(a < 0.0f ? -v : v);
}
inline float x87_cos_float(float a) {
    if (a != a) return float_of(bits_of(a) | 0x00400000u);
    if (std::isinf(a)) return float_of(0xFFC00000u);
    const float m = float_of(bits_of(a) & 0x7FFFFFFFu);
    if (m < 8388608.0f) return static_cast<float>(std::cos(static_cast<double>(a)));
    if (m >= 9.2233720368547758e18f) return a;
    double r; unsigned n;
    x87_reduce_large(m, r, n);
    const double c = (n & 1u) ? std::sin(r) : std::cos(r);   // cos(r + pi/2) = -sin r, cos(r + pi) = -cos r, ...
    return static_cast<float>(((n + 1u) & 2u) ? -c : c);
}
// double form (vec group, tan / direction): |x| >= 2^23 holding a float value -> the exact x87 reduction above
// (merge 14/12: the x86 and x64 CRT sin/cos differ there from 2^25 up).
inline bool x87_large_float(double x) {
    const double m = std::fabs(x);
    return m >= 8388608.0 && m < 9223372036854775808.0 && static_cast<double>(static_cast<float>(x)) == x;
}
MGF_INLINE double x87_fsin(double x) {
    if (x != x) return quiet_nan_of(x);
    if (std::isinf(x)) return default_nan();
    if (std::fabs(x) >= 9223372036854775808.0) return x;
    if (x87_large_float(x)) {
        double r; unsigned n;
        x87_reduce_large(static_cast<float>(std::fabs(x)), r, n);
        const double s = (n & 1u) ? std::cos(r) : std::sin(r);
        const double v = (n & 2u) ? -s : s;
        return x < 0.0 ? -v : v;
    }
    return std::sin(x);
}
MGF_INLINE double x87_fcos(double x) {
    if (x != x) return quiet_nan_of(x);
    if (std::isinf(x)) return default_nan();
    if (std::fabs(x) >= 9223372036854775808.0) return x;
    if (x87_large_float(x)) {
        double r; unsigned n;
        x87_reduce_large(static_cast<float>(std::fabs(x)), r, n);
        const double c = (n & 1u) ? std::sin(r) : std::cos(r);
        return ((n + 1u) & 2u) ? -c : c;
    }
    return std::cos(x);
}
// Value that may come from an op with two NaN operands: fn(ops) is a generic lambda `[&](auto o) { using O =
// decltype(o); return F(O::add(...)); }`. Runs with FastOps; only when the float result is a NaN, again with X87Ops.
template <class Rin, class Fn> MGF_INLINE float x87_exact(Fn&& fn) { using R = ::mgf::reg_t<Rin>;
    const float r = fn(FastOps<R>{});
    return r == r ? r : fn(X87Ops<R>{});
}

constexpr double kHalfPi = 1.5707963705062866;   // float(pi/2), the exe constant at 0xCE3830
constexpr double kTwoPi = 6.2831854820251465;    // float(2*pi), 0xCE3828
constexpr double kPi = 3.1415927410125732;       // float(pi), 0xCE3D28

// ------------------------------------------------------------------ 004011D0 BSP_Math_SqrtFloat: sqrt(x) as float
MGF_INLINE float sqrt_float(float x) { return crt_sqrt_float(x); }

// ------------------------------------------------------------------ 00414EB0 BSP_Geometry_HeadingAngle
// angle = atan2(y, x) stored as float; heading = pi/2 - angle, plus 2*pi when negative.
// Plain ops: the other operand is a constant, never a NaN (x87 and SSE agree).
template <class Rin> inline float heading_angle(const Vec2f& v) { using R = ::mgf::reg_t<Rin>;
    const float angle = static_cast<float>(crt_atan2(static_cast<double>(v.y), static_cast<double>(v.x)));
    float heading = F(static_cast<R>(kHalfPi) - static_cast<R>(angle));
    if (0.0f > heading) heading = F(static_cast<R>(heading) + static_cast<R>(kTwoPi));
    return heading;
}

// ------------------------------------------------------------------ 004155B0 BSP_Float_ClampByPointer
// value below lo -> lo; above hi -> hi; else value (hi is only read when value >= lo, like the exe)
inline float clamp_by_pointer(const float& value, const float& lo, const float& hi) {
    const float v = value;
    const float low = lo;
    if (low > v) return low;
    const float high = hi;
    if (v > high) return high;
    return v;
}

// ------------------------------------------------------------------ 00419010 BSP_Math_InterpolateClamped
// y on the line (x0, y0)-(x1, y1) at x, clamped to [min(y0, y1), max(y0, y1)]; x1 == x0 -> y0
template <class Rin, template <class> class Ops> inline float interpolate_clamped_with(float x0, float y0, float x1, float y1, float x) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const R t = O::div(O::sub(x, x0), O::sub(x1, x0));
    return F(O::add(O::mul(t, O::sub(y1, y0)), y0));
}
template <class Rin> inline float interpolate_clamped(float x0, float y0, float x1, float y1, float x) { using R = ::mgf::reg_t<Rin>;
    if (x1 == x0) return y0;
    float value = interpolate_clamped_with<R, FastOps>(x0, y0, x1, y1, x);
    if (value != value) value = interpolate_clamped_with<R, X87Ops>(x0, y0, x1, y1, x);
    const float high = (y0 > y1) ? y0 : y1;
    const float low = (y1 > y0) ? y0 : y1;
    if (low > value) return low;
    if (value > high) return high;
    return value;
}

// ------------------------------------------------------------------ 004193E0 BSP_Vector3f_LengthSquared
// x*x and y*y are stored as float, their sum is not, z*z is stored, the total is stored
template <class Rin, template <class> class Ops> inline float length_squared_stored_with(float x, float y, float z) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const float xx = F(O::mul(x, x));
    const float yy = F(O::mul(y, y));
    const R sum_xy = O::add(xx, yy);
    const float zz = F(O::mul(z, z));
    return F(O::add(sum_xy, zz));
}
template <class Rin> inline float length_squared_stored(const Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    const float x = v.x, y = v.y, z = v.z;
    const float result = length_squared_stored_with<R, FastOps>(x, y, z);
    return result == result ? result : length_squared_stored_with<R, X87Ops>(x, y, z);
}

// ------------------------------------------------------------------ 00427E30 BSP_Vector3f_LengthSquared (register only)
template <class Rin, template <class> class Ops> inline float length_squared_with(Rin x, Rin y, Rin z) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return F(O::add(O::add(O::mul(x, x), O::mul(y, y)), O::mul(z, z)));
}
template <class Rin> inline float length_squared(const Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    const R y = v.y, x = v.x, z = v.z;
    const float result = length_squared_with<R, FastOps>(x, y, z);
    return result == result ? result : length_squared_with<R, X87Ops>(x, y, z);
}

// ------------------------------------------------------------------ 00427D10 BSP_Aabb3_IncludePoint
// grow the box so it contains p; the minimum corner first, then the maximum corner, p read again for each (exe order)
MGF_INLINE void include_min(float& corner, const float& p) {
    const u32 value = x87_copy_bits(bits_of(p));
    if (corner > float_of(value)) std::memcpy(&corner, &value, 4);
}
MGF_INLINE void include_max(float& corner, const float& p) {
    const u32 value = x87_copy_bits(bits_of(p));
    if (float_of(value) > corner) std::memcpy(&corner, &value, 4);
}
MGF_INLINE Aabb3f* include_point(Aabb3f& box, const Vec3f& p) {
    include_min(box.lo.x, p.x);
    include_min(box.lo.y, p.y);
    include_min(box.lo.z, p.z);
    include_max(box.hi.x, p.x);
    include_max(box.hi.y, p.y);
    include_max(box.hi.z, p.z);
    return &box;
}

// ------------------------------------------------------------------ 0042B260 BSP_Geometry_NormalizeVectorWithFloor
// length = sqrt(|v|^2) when |v|^2 > 1e-10, else 1e-5; v /= length (in place).
// Plain ops: a NaN |v|^2 fails the > test (length = 1e-5), so length is never a NaN and each output NaN comes from
// one NaN operand (x, y or z) - x87 and SSE agree.
template <class Rin> inline void normalize_with_floor(Vec3f& v) { using R = ::mgf::reg_t<Rin>;
    const float y = v.y, x = v.x, z = v.z;
    const float length_sq = F((static_cast<R>(x) * static_cast<R>(x) + static_cast<R>(y) * static_cast<R>(y)) +
                              static_cast<R>(z) * static_cast<R>(z));
    const float length = (static_cast<double>(length_sq) > 1e-10) ? crt_sqrt_float(length_sq) : static_cast<float>(1.0000000000000001e-05);
    v.x = F(static_cast<R>(x) / static_cast<R>(length));
    v.y = F(static_cast<R>(y) / static_cast<R>(length));
    v.z = F(static_cast<R>(z) / static_cast<R>(length));
}

// ------------------------------------------------------------------ 00605070 BSP_Math_WrapAngleInPlace
// a = fmod(a, 2*pi) (stored), then one 2*pi step into (-pi, pi]. Plain ops: the other operand is a constant.
template <class Rin> inline void wrap_angle(float& angle) { using R = ::mgf::reg_t<Rin>;
    const float wrapped = static_cast<float>(crt_fmod(static_cast<double>(angle), kTwoPi));
    angle = wrapped;
    if (-kPi >= static_cast<double>(wrapped)) angle = F(static_cast<R>(wrapped) + static_cast<R>(kTwoPi));
    else if (static_cast<double>(wrapped) > kPi) angle = F(static_cast<R>(wrapped) - static_cast<R>(kTwoPi));
}

}  // namespace mgf
