// Ban AVX2 (256 bit): 8 float / 4 double moi lan. Bien dich /arch:AVX2; chi duoc goi khi
// best_impl() == Avx2. Khong dung FMA (phai khop lam tron tung phep cua x87).
#include <immintrin.h>

#include <cmath>
#include <cstring>

#include "ocean_internal.h"

namespace bspo {
namespace detail {
namespace {
struct Avx2 {
    using F = __m256;
    using D = __m256d;
    static constexpr int L = 8;
    static F load(const float* p) { return _mm256_loadu_ps(p); }
    static void store(float* p, F v) { _mm256_storeu_ps(p, v); }
    static F set(float v) { return _mm256_set1_ps(v); }
    static F add(F a, F b) { return _mm256_add_ps(a, b); }
    static F sub(F a, F b) { return _mm256_sub_ps(a, b); }
    static F mul(F a, F b) { return _mm256_mul_ps(a, b); }
    static F neg(F a) { return _mm256_xor_ps(a, _mm256_set1_ps(-0.0f)); }
    static D dset(double v) { return _mm256_set1_pd(v); }
    static D dadd(D a, D b) { return _mm256_add_pd(a, b); }
    static D dsub(D a, D b) { return _mm256_sub_pd(a, b); }
    static D dmul(D a, D b) { return _mm256_mul_pd(a, b); }
    static D dneg(D a) { return _mm256_xor_pd(a, _mm256_set1_pd(-0.0)); }
    static D dxor(D a, D b) { return _mm256_xor_pd(a, b); }
    static D dsel(D m, D a, D b) { return _mm256_blendv_pd(b, a, m); }
    static D lo(F v) { return _mm256_cvtps_pd(_mm256_castps256_ps128(v)); }
    static D hi(F v) { return _mm256_cvtps_pd(_mm256_extractf128_ps(v, 1)); }
    static F pack(D l, D h) {
        return _mm256_insertf128_ps(_mm256_castps128_ps256(_mm256_cvtpd_ps(l)), _mm256_cvtpd_ps(h), 1);
    }
    static D bit0_mask(D m) {
        __m256i i = _mm256_slli_epi64(_mm256_castpd_si256(m), 63);
        i = _mm256_srai_epi32(_mm256_shuffle_epi32(i, _MM_SHUFFLE(3, 3, 1, 1)), 31);
        return _mm256_castsi256_pd(i);
    }
    static D bit1_sign(D m, int add) {
        __m256i i = _mm256_castpd_si256(m);
        if (add) i = _mm256_add_epi64(i, _mm256_set1_epi64x(1));
        i = _mm256_and_si256(_mm256_slli_epi64(i, 62),
                             _mm256_set1_epi64x(static_cast<long long>(0x8000000000000000ull)));
        return _mm256_castsi256_pd(i);
    }
    static bool any_abs_gt(F v, float lim) {
        const F a = _mm256_and_ps(v, _mm256_castsi256_ps(_mm256_set1_epi32(0x7fffffff)));
        return _mm256_movemask_ps(_mm256_cmp_ps(a, _mm256_set1_ps(lim), _CMP_GT_OQ)) != 0;
    }
    static void store_interleaved(float* p, F re, F im) {
        const F l = _mm256_unpacklo_ps(re, im), h = _mm256_unpackhi_ps(re, im);
        _mm256_storeu_ps(p, _mm256_permute2f128_ps(l, h, 0x20));
        _mm256_storeu_ps(p + 8, _mm256_permute2f128_ps(l, h, 0x31));
    }
};
}  // namespace
}  // namespace detail
}  // namespace bspo

#define BSPO_SIMD_NS simd_avx2
#include "ocean_simd_impl.h"

namespace bspo {
namespace detail {
void grid64_avx2(int dir, float* pairs, Fpu fpu) { simd_avx2::grid64<Avx2>(dir, pairs, fpu); }
void advance_avx2(const SpectrumIn& in, float time, const SpectrumOut& out, Fpu fpu) {
    simd_avx2::advance<Avx2>(in, time, out, fpu);
}
}  // namespace detail
}  // namespace bspo
