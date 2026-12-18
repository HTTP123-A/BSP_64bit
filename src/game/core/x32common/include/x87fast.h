// x87fast.h (L 12/12): the lifted modules' 24-bit x87 arithmetic, fast path. Same bits as round24 / TwoSum / fma in the *_env.h files, which stay the slow path.
// s = RN53(exact). When s is not a 24-bit tie, RN24(s) = RN24(exact) and cvtsd2ss gives it, as long as the float is normal with exponent field 2..254
// (field 1: values just below FLT_MIN round with another step; 0 / 255: zero, denormal, overflow, NaN) -> everything else goes to the caller's slow path.
#pragma once
#include <emmintrin.h>

namespace x87fast {
// true: r = s rounded to 24 bits. false: use the slow path.
__forceinline bool round(__m128d s, double& r) {
    const __m128 f = _mm_cvtsd_ss(_mm_setzero_ps(), s);
    r = _mm_cvtsd_f64(_mm_cvtss_sd(_mm_setzero_pd(), f));
    const unsigned e = (static_cast<unsigned>(_mm_cvtsi128_si32(_mm_castps_si128(f))) >> 23) & 0xFFu;
    const unsigned low = static_cast<unsigned>(_mm_cvtsi128_si32(_mm_castpd_si128(s))) & 0x1FFFFFFFu;
    return (e - 2u <= 252u) & (low != 0x10000000u);
}
__forceinline bool add(double a, double b, double& r) { return round(_mm_add_sd(_mm_set_sd(a), _mm_set_sd(b)), r); }
__forceinline bool sub(double a, double b, double& r) { return round(_mm_sub_sd(_mm_set_sd(a), _mm_set_sd(b)), r); }
__forceinline bool mul(double a, double b, double& r) { return round(_mm_mul_sd(_mm_set_sd(a), _mm_set_sd(b)), r); }
__forceinline bool div(double a, double b, double& r) { return round(_mm_div_sd(_mm_set_sd(a), _mm_set_sd(b)), r); }
__forceinline bool sqrt(double a, double& r) { const __m128d x = _mm_set_sd(a); return round(_mm_sqrt_sd(x, x), r); }
}  // namespace x87fast
