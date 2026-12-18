// bsp_half.h - float -> half Y HET D3DXFloat32To16Array cua D3DX9_40.dll (game goi o 0xBA512B, UploadHeightTexture).
// Suy tu do diem chuyen (tools\half_edges) va kiem tren TOAN BO 2^32 mau bit (tools\half_probe): 0 lech.
// Khac IEEE (lam tron gan nhat, hoa ve chan):
//   - so thuong: (bits + 0xFFF) >> 13  -> diem giua lam tron XUONG (khong ve chan); tran -> inf
//   - subnormal half: m24 duoc dich truoc a = 113 - e bit voi them (2^(a-1) - 1), roi lam tron nhu tren
//   - NaN -> +-inf (0x7C00 | dau)
#pragma once
#include <stdint.h>
#include <string.h>

static inline uint16_t bsp_float_to_half_d3dx(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    const uint32_t s = (u >> 16) & 0x8000u;
    const uint32_t e = (u >> 23) & 0xFFu;
    const uint32_t m = u & 0x7FFFFFu;
    if (e == 0xFF) return (uint16_t)(s | 0x7C00u);            // inf va NaN
    if (e >= 143) return (uint16_t)(s | 0x7C00u);             // tran
    uint32_t t;
    if (e >= 113) {
        t = ((e - 112u) << 23) | m;
    } else {
        if (e < 101) return (uint16_t)s;
        const uint32_t a = 113u - e;                           // 1..12
        t = ((0x800000u | m) + ((1u << (a - 1)) - 1u)) >> a;
    }
    uint32_t h = (t + 0x0FFFu) >> 13;
    if (h > 0x7C00u) h = 0x7C00u;
    return (uint16_t)(s | h);
}

// DUONG VO HUONG cua D3DXFloat32To16Array (n < 8; game goi n = 4 o 0xBA512B!): thuat toan chuan hoa ve [1024, 2048)
// roi lam tron gan nhat-chan; tran / inf / NaN -> 0x7FFF (dau: 0xFFFF); subnormal lam tron rieng.
// (D3DX9_40: n >= 8 di duong SIMD = bsp_float_to_half_d3dx o tren; n < 8 di duong nay. Kiem: tools\half_probe ... 4)
static inline uint16_t bsp_float_to_half_d3dx_scalar(float in) {
    uint32_t u;
    memcpy(&u, &in, 4);
    const uint32_t sign = u >> 31;
    const uint32_t ex = (u >> 23) & 0xFFu;
    if (ex == 0xFF) return (uint16_t)(sign ? 0xFFFFu : 0x7FFFu);          // inf / NaN
    if ((u & 0x7FFFFFFFu) == 0) return (uint16_t)(sign ? 0x8000u : 0u);  // +-0
    float tmp = in < 0.0f ? -in : in;
    int exp = 0;
    if (tmp < 1024.0f) { do { tmp *= 2.0f; --exp; } while (tmp < 1024.0f); }
    else if (tmp >= 2048.0f) { do { tmp /= 2.0f; ++exp; } while (tmp >= 2048.0f); }
    exp += 10 + 15;
    const int origexp = exp;
    uint32_t mantissa = (uint32_t)tmp;
    const float frac = tmp - (float)mantissa;
    if ((frac == 0.5f && (mantissa & 1u)) || frac > 0.5f) ++mantissa;
    if (mantissa == 2048u) { mantissa = 1024u; ++exp; }
    uint32_t ret;
    if (exp > 31) {
        ret = 0x7FFFu;
    } else if (exp <= 0) {
        if (exp < -11) return (uint16_t)(sign ? 0x8000u : 0u);
        exp = origexp;
        uint32_t m = (uint32_t)(tmp * 8192.0f);
        m >>= (1 - exp);
        m -= ~(m >> 13) & 1u;
        m = (m + 4096u) >> 13;
        ret = m;
    } else {
        ret = ((uint32_t)exp << 10) | (mantissa & 0x3FFu);
    }
    return (uint16_t)(ret | (sign << 15));
}

// Ban NHANH cua duong vo huong (cung ket qua tren 2^32 float, tools\half_fast_check): nhan [1024, 2048) chinh xac nen
// so thuong = lam tron gan nhat-chan tren bit; exp half 31 KHONG thanh inf (D3DX ghi 0x7C00|m), tran exp 32 -> 0x7FFF.
// Subnormal / 0 (e < 113) hiem -> goi ban goc.
// Dang dong cua nhanh subnormal (e < 113) cua ban goc: tmp*8192 = M24 chinh xac, origexp = e - 112,
// co nho khi lam tron M24/2^13 len 2048 (M24 >= 0xFFF000); e <= 100 (va float subnormal) luon ra 0.
static inline uint16_t bsp_float_to_half_d3dx_scalar_sub(uint32_t u) {
    const uint32_t s = (u >> 16) & 0x8000u;
    const uint32_t e = (u >> 23) & 0xFFu;
    if (e <= 100u) return (uint16_t)s;
    const uint32_t m24 = 0x800000u | (u & 0x7FFFFFu);
    const int oe = (int)e - 112;                        // -11..0
    if (oe == 0 && m24 >= 0xFFF000u) return (uint16_t)(s | 0x400u);   // nho len exp 1 -> so thuong nho nhat
    uint32_t m = m24 >> (1 - oe);
    m -= ~(m >> 13) & 1u;
    m = (m + 4096u) >> 13;
    return (uint16_t)(s | m);
}

static inline uint16_t bsp_float_to_half_d3dx_scalar_fast(float in) {
    uint32_t u;
    memcpy(&u, &in, 4);
    const uint32_t s = (u >> 16) & 0x8000u;
    const uint32_t e = (u >> 23) & 0xFFu;
    if (e < 113) return bsp_float_to_half_d3dx_scalar_sub(u);
    if (e >= 144) return (uint16_t)(s | 0x7FFFu);
    const uint32_t t = ((e - 112u) << 23) | (u & 0x7FFFFFu);
    uint32_t h = (t + 0x0FFFu + ((t >> 13) & 1u)) >> 13;
    if (h > 0x7FFFu) h = 0x7FFFu;
    return (uint16_t)(s | h);
}

#if defined(_M_X64) || defined(_M_IX86) || defined(__SSE2__)
#include <emmintrin.h>
// n float -> n half nhu bsp_float_to_half_d3dx_scalar (duong n < 8 cua D3DX), SSE2 4 lan / vong; lan subnormal -> ban goc.
static inline void bsp_float_to_half_d3dx_scalar_sse2(uint16_t* out, const float* in, unsigned n) {
    const __m128i mExp = _mm_set1_epi32(0xFF), mMan = _mm_set1_epi32(0x7FFFFF), c112 = _mm_set1_epi32(112);
    const __m128i c113 = _mm_set1_epi32(113), c143 = _mm_set1_epi32(143), cFFF = _mm_set1_epi32(0xFFF);
    const __m128i one = _mm_set1_epi32(1), c7FFF = _mm_set1_epi32(0x7FFF), sgn16 = _mm_set1_epi16((short)0x8000);
    unsigned i = 0;
    for (; i + 8 <= n; i += 8) {
        __m128i hv[2], sv[2];
        int sub = 0;
        for (int k = 0; k < 2; ++k) {
            const __m128i u = _mm_castps_si128(_mm_loadu_ps(in + i + 4 * k));
            const __m128i e = _mm_and_si128(_mm_srli_epi32(u, 23), mExp);
            const __m128i t = _mm_or_si128(_mm_slli_epi32(_mm_sub_epi32(e, c112), 23), _mm_and_si128(u, mMan));
            __m128i h = _mm_srli_epi32(_mm_add_epi32(_mm_add_epi32(t, cFFF), _mm_and_si128(_mm_srli_epi32(t, 13), one)), 13);
            const __m128i big = _mm_or_si128(_mm_cmpgt_epi32(e, c143), _mm_cmpgt_epi32(h, c7FFF));   // e >= 144 / tran
            h = _mm_or_si128(_mm_andnot_si128(big, h), _mm_and_si128(big, c7FFF));
            sub |= _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(c113, e)));   // e < 113: subnormal / 0
            hv[k] = h;
            sv[k] = _mm_srai_epi32(u, 31);
        }
        __m128i r = _mm_or_si128(_mm_packs_epi32(hv[0], hv[1]), _mm_and_si128(_mm_packs_epi32(sv[0], sv[1]), sgn16));
        _mm_storeu_si128((__m128i*)(out + i), r);
        if (sub)
            for (unsigned j = i; j < i + 8; ++j) {
                uint32_t uj;
                memcpy(&uj, in + j, 4);
                if (((uj >> 23) & 0xFFu) < 113u) out[j] = bsp_float_to_half_d3dx_scalar_sub(uj);
            }
    }
    for (; i < n; ++i) out[i] = bsp_float_to_half_d3dx_scalar_fast(in[i]);
}
#endif

static inline void bsp_float_to_half_d3dx_array(uint16_t* out, const float* in, unsigned n) {
    for (unsigned i = 0; i < n; ++i) out[i] = n >= 8 ? bsp_float_to_half_d3dx(in[i]) : bsp_float_to_half_d3dx_scalar(in[i]);
}
