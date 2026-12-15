// simd.h - lop SIMD nho cho guns fast (09/12). Hai kieu lan co cung giao dien:
//   F8 = 8 lan float AVX (__m256), M8 = mat na 8 lan;  F1 = 1 lan float (scalar SSE), M1 = bool.
// Kernel viet 1 lan dang template<class V> -> chay ca lo AVX lan phan duoi le (tail) / goi tung nong.
// Khong dung FMA (giu thu tu phep nhu ban khop bit khi co the; fast khong can khop bit nhung de phan tich sai so).
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#if defined(GUNS_FAST_AVX)
#include <immintrin.h>
#endif

namespace guns_fast {

// ------------------------------------------------------------------ 1 lan
struct M1 {
    bool b;
};
struct F1 {
    float v;
    static constexpr int W = 1;
    typedef M1 M;
    static F1 load(const float* p) { return F1{*p}; }
    static F1 set(float x) { return F1{x}; }
    void store(float* p) const { *p = v; }
};
inline F1 operator+(F1 a, F1 b) { return F1{a.v + b.v}; }
inline F1 operator-(F1 a, F1 b) { return F1{a.v - b.v}; }
inline F1 operator*(F1 a, F1 b) { return F1{a.v * b.v}; }
inline F1 operator/(F1 a, F1 b) { return F1{a.v / b.v}; }
inline F1 operator-(F1 a) { return F1{-a.v}; }
inline F1 vsqrt(F1 a) { return F1{std::sqrt(a.v)}; }
inline F1 vabs(F1 a) { return F1{std::fabs(a.v)}; }
// lam tron gan nhat (chan) bang so ma 1.5*2^23 (|a| < 2^22; lon hon da la so nguyen). /fp:precise khong gop (a+m)-m.
inline F1 vround(F1 a) {
    if (!(std::fabs(a.v) < 4194304.0f)) return a;
    const float m = a.v < 0.0f ? -12582912.0f : 12582912.0f;
    return F1{(a.v + m) - m};
}
inline F1 vrcp(F1 a) { return F1{1.0f / a.v}; }
inline F1 vfloor(F1 a) { return F1{std::floor(a.v)}; }
inline F1 vmin(F1 a, F1 b) { return F1{b.v < a.v ? b.v : a.v}; }
inline F1 vmax(F1 a, F1 b) { return F1{b.v > a.v ? b.v : a.v}; }
// so sanh co thu tu (NaN -> false), giong COMISS + JA/JB tren phan "khong NaN"
inline M1 gt(F1 a, F1 b) { return M1{a.v > b.v}; }
inline M1 ge(F1 a, F1 b) { return M1{a.v >= b.v}; }
inline M1 lt(F1 a, F1 b) { return M1{a.v < b.v}; }
inline M1 le(F1 a, F1 b) { return M1{a.v <= b.v}; }
inline M1 eq(F1 a, F1 b) { return M1{a.v == b.v}; }
inline M1 isnan_(F1 a) { return M1{a.v != a.v}; }
inline M1 operator&(M1 a, M1 b) { return M1{a.b && b.b}; }
inline M1 operator|(M1 a, M1 b) { return M1{a.b || b.b}; }
inline M1 operator~(M1 a) { return M1{!a.b}; }
inline M1 andnot(M1 a, M1 b) { return M1{!a.b && b.b}; }      // (~a) & b
inline F1 sel(M1 m, F1 a, F1 b) { return m.b ? a : b; }        // m ? a : b
inline int bits(M1 m) { return m.b ? 1 : 0; }
inline bool any(M1 m) { return m.b; }
inline M1 mtrue(F1) { return M1{true}; }
inline M1 mfalse(F1) { return M1{false}; }
inline M1 mload_u8(F1, const uint8_t* p) { return M1{*p != 0}; }
inline void mstore_u8(M1 m, uint8_t* p) { *p = m.b ? 1 : 0; }

#if defined(GUNS_FAST_AVX)
// ------------------------------------------------------------------ 8 lan AVX
struct M8 {
    __m256 m;
};
struct F8 {
    __m256 v;
    static constexpr int W = 8;
    typedef M8 M;
    static F8 load(const float* p) { return F8{_mm256_loadu_ps(p)}; }
    static F8 set(float x) { return F8{_mm256_set1_ps(x)}; }
    void store(float* p) const { _mm256_storeu_ps(p, v); }
};
inline F8 operator+(F8 a, F8 b) { return F8{_mm256_add_ps(a.v, b.v)}; }
inline F8 operator-(F8 a, F8 b) { return F8{_mm256_sub_ps(a.v, b.v)}; }
inline F8 operator*(F8 a, F8 b) { return F8{_mm256_mul_ps(a.v, b.v)}; }
inline F8 operator/(F8 a, F8 b) { return F8{_mm256_div_ps(a.v, b.v)}; }
inline F8 operator-(F8 a) { return F8{_mm256_xor_ps(a.v, _mm256_set1_ps(-0.0f))}; }
inline F8 vsqrt(F8 a) { return F8{_mm256_sqrt_ps(a.v)}; }
inline F8 vabs(F8 a) { return F8{_mm256_andnot_ps(_mm256_set1_ps(-0.0f), a.v)}; }
inline F8 vround(F8 a) { return F8{_mm256_round_ps(a.v, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC)}; }
inline F8 vfloor(F8 a) { return F8{_mm256_floor_ps(a.v)}; }
inline F8 vrcp(F8 a) { return F8{_mm256_rcp_ps(a.v)}; }      // sai so tuong doi <= 1.5*2^-12: CHI dung cho can sai so
inline F8 vmin(F8 a, F8 b) { return F8{_mm256_min_ps(a.v, b.v)}; }
inline F8 vmax(F8 a, F8 b) { return F8{_mm256_max_ps(a.v, b.v)}; }
inline M8 gt(F8 a, F8 b) { return M8{_mm256_cmp_ps(a.v, b.v, _CMP_GT_OQ)}; }
inline M8 ge(F8 a, F8 b) { return M8{_mm256_cmp_ps(a.v, b.v, _CMP_GE_OQ)}; }
inline M8 lt(F8 a, F8 b) { return M8{_mm256_cmp_ps(a.v, b.v, _CMP_LT_OQ)}; }
inline M8 le(F8 a, F8 b) { return M8{_mm256_cmp_ps(a.v, b.v, _CMP_LE_OQ)}; }
inline M8 eq(F8 a, F8 b) { return M8{_mm256_cmp_ps(a.v, b.v, _CMP_EQ_OQ)}; }
inline M8 isnan_(F8 a) { return M8{_mm256_cmp_ps(a.v, a.v, _CMP_UNORD_Q)}; }
inline M8 operator&(M8 a, M8 b) { return M8{_mm256_and_ps(a.m, b.m)}; }
inline M8 operator|(M8 a, M8 b) { return M8{_mm256_or_ps(a.m, b.m)}; }
inline M8 operator~(M8 a) { return M8{_mm256_xor_ps(a.m, _mm256_castsi256_ps(_mm256_set1_epi32(-1)))}; }
inline M8 andnot(M8 a, M8 b) { return M8{_mm256_andnot_ps(a.m, b.m)}; }
inline F8 sel(M8 m, F8 a, F8 b) { return F8{_mm256_blendv_ps(b.v, a.v, m.m)}; }
inline int bits(M8 m) { return _mm256_movemask_ps(m.m); }
inline bool any(M8 m) { return _mm256_movemask_ps(m.m) != 0; }
inline M8 mtrue(F8) { return M8{_mm256_castsi256_ps(_mm256_set1_epi32(-1))}; }
inline M8 mfalse(F8) { return M8{_mm256_setzero_ps()}; }
inline M8 mload_u8(F8, const uint8_t* p) {
    __m128i b = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(p));
    __m256i w = _mm256_cvtepu8_epi32(b);
    return M8{_mm256_castsi256_ps(_mm256_cmpgt_epi32(w, _mm256_setzero_si256()))};
}
inline void mstore_u8(M8 m, uint8_t* p) {
    const int b = _mm256_movemask_ps(m.m);
    for (int i = 0; i < 8; ++i) p[i] = (uint8_t)((b >> i) & 1);
}
#endif

// ------------------------------------------------------------------ ham chung tren V
// sin/cos vector: q = round(x*2/pi), r = x - q*pi/2 (Cody-Waite 3 hang), da thuc Cephes sinf/cosf tren [-pi/4, pi/4]
// (~1-2 ulp voi |x| <= 1e4), chon theo q mod 4. Khong nhanh re.
template <class V>
inline void vsincos(V x, V& s, V& c) {
    const V q = vround(x * V::set(0.63661977236758134f));
    const V r = ((x - q * V::set(1.5703125f)) - q * V::set(4.837512969970703125e-4f)) - q * V::set(7.54978995489188216e-8f);
    const V z = r * r;
    const V ps = r + r * z * (V::set(-1.6666654611e-1f) + z * (V::set(8.3321608736e-3f) + z * V::set(-1.9515295891e-4f)));
    const V pc = (V::set(1.0f) - V::set(0.5f) * z) +
                 z * z * (V::set(4.166664568298827e-2f) + z * (V::set(-1.388731625493765e-3f) + z * V::set(2.443315711809948e-5f)));
    const V qm = q - V::set(4.0f) * vfloor(q * V::set(0.25f));          // 0..3
    const auto odd = eq(qm, V::set(1.0f)) | eq(qm, V::set(3.0f));
    const auto sneg = ge(qm, V::set(2.0f));                             // sin am o q 2,3
    const auto cneg = eq(qm, V::set(1.0f)) | eq(qm, V::set(2.0f));      // cos am o q 1,2
    const V s0 = sel(odd, pc, ps), c0 = sel(odd, ps, pc);
    s = sel(sneg, -s0, s0);
    c = sel(cneg, -c0, c0);
}

// Cody-Waite chia 2pi(float exe = 6.2831854820251465) = C1 + C2, C1 it bit -> k*C1 chinh xac voi |k| < 2^15.
constexpr float kTwoPiC1 = 6.28125f;
constexpr float kTwoPiC2 = 1.9354820251464844e-3f;   // 6.2831854820251465 - 6.28125 (sai so ~1e-11)
// r = x - k*2pi, k = round(x / 2pi) -> r trong [-pi, pi] (+- vai ulp), roi dua ve (-pi, pi] theo dung luat exe.
template <class V>
inline V vwrap(V x) {
    const V k = vround(x * V::set(0.15915493667125702f));
    V r = (x - k * V::set(kTwoPiC1)) - k * V::set(kTwoPiC2);
    r = sel(le(r, V::set(-3.1415927410125732f)), r + V::set(6.2831854820251465f), r);
    r = sel(gt(r, V::set(3.1415927410125732f)), r - V::set(6.2831854820251465f), r);
    return r;
}
// 1 lan: co nhanh (khong tinh ca 2 nhanh). Cung ket qua voi ban template.
inline F1 vwrap(F1 x) {
    float r = x.v;
    if (!(std::fabs(r) < 3.0f)) {
        const float k = vround(F1{r * 0.15915493667125702f}).v;
        r = (r - k * kTwoPiC1) - k * kTwoPiC2;
    }
    if (r <= -3.1415927410125732f) r = r + 6.2831854820251465f;
    else if (r > 3.1415927410125732f) r = r - 6.2831854820251465f;
    return F1{r};
}
}  // namespace guns_fast
