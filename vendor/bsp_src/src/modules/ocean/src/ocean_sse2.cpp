// Ban SSE2 (128 bit): 4 float / 2 double moi lan. Chay tren moi CPU x64 va x86 co SSE2.
#include <emmintrin.h>

#include <cmath>
#include <cstring>

#include "ocean_internal.h"

namespace bspo {
namespace detail {
namespace {
struct Sse2 {
    using F = __m128;
    using D = __m128d;
    static constexpr int L = 4;
    static F load(const float* p) { return _mm_loadu_ps(p); }
    static void store(float* p, F v) { _mm_storeu_ps(p, v); }
    static F set(float v) { return _mm_set1_ps(v); }
    static F add(F a, F b) { return _mm_add_ps(a, b); }
    static F sub(F a, F b) { return _mm_sub_ps(a, b); }
    static F mul(F a, F b) { return _mm_mul_ps(a, b); }
    static F neg(F a) { return _mm_xor_ps(a, _mm_set1_ps(-0.0f)); }
    static D dset(double v) { return _mm_set1_pd(v); }
    static D dadd(D a, D b) { return _mm_add_pd(a, b); }
    static D dsub(D a, D b) { return _mm_sub_pd(a, b); }
    static D dmul(D a, D b) { return _mm_mul_pd(a, b); }
    static D dneg(D a) { return _mm_xor_pd(a, _mm_set1_pd(-0.0)); }
    static D dxor(D a, D b) { return _mm_xor_pd(a, b); }
    static D dsel(D m, D a, D b) { return _mm_or_pd(_mm_and_pd(m, a), _mm_andnot_pd(m, b)); }
    static D lo(F v) { return _mm_cvtps_pd(v); }
    static D hi(F v) { return _mm_cvtps_pd(_mm_movehl_ps(v, v)); }
    static F pack(D l, D h) { return _mm_movelh_ps(_mm_cvtpd_ps(l), _mm_cvtpd_ps(h)); }
    static D bit0_mask(D m) {
        __m128i i = _mm_slli_epi64(_mm_castpd_si128(m), 63);
        i = _mm_srai_epi32(_mm_shuffle_epi32(i, _MM_SHUFFLE(3, 3, 1, 1)), 31);
        return _mm_castsi128_pd(i);
    }
    static D bit1_sign(D m, int add) {
        __m128i i = _mm_castpd_si128(m);
        if (add) i = _mm_add_epi64(i, _mm_set1_epi64x(1));
        i = _mm_and_si128(_mm_slli_epi64(i, 62), _mm_set1_epi64x(static_cast<long long>(0x8000000000000000ull)));
        return _mm_castsi128_pd(i);
    }
    static bool any_abs_gt(F v, float lim) {
        const F a = _mm_and_ps(v, _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff)));
        return _mm_movemask_ps(_mm_cmpgt_ps(a, _mm_set1_ps(lim))) != 0;
    }
    static void store_interleaved(float* p, F re, F im) {
        _mm_storeu_ps(p, _mm_unpacklo_ps(re, im));
        _mm_storeu_ps(p + 4, _mm_unpackhi_ps(re, im));
    }
};
}  // namespace
}  // namespace detail
}  // namespace bspo

#define BSPO_SIMD_NS simd_sse2
#include "ocean_simd_impl.h"

namespace bspo {
namespace detail {
void grid64_sse2(int dir, float* pairs, Fpu fpu) { simd_sse2::grid64<Sse2>(dir, pairs, fpu); }
void advance_sse2(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu) {
    simd_sse2::advance<Sse2>(in, time, out, fpu);
}
}  // namespace detail
}  // namespace bspo
