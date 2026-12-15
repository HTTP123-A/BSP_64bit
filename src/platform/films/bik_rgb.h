// bik_rgb.h - Y, U, V -> 32-bit pixels (B, G, R, 0), exactly the arithmetic of the game's binkw32.dll (12.4 fixed point, colour not smoothed between pixels). All 65536 pairs for red and blue, all U/V for green at 4 brightnesses: same result.
#pragma once
#include <emmintrin.h>
#include <cstdint>
namespace films {
static inline void bik_bgrx(const uint8_t* const pl[4], const int st[4], unsigned w, unsigned h, uint8_t* out, size_t pitch) {
    const __m128i z = _mm_setzero_si128(), cy = _mm_set1_epi16(19081), cc = _mm_set1_epi16(26640), kr = _mm_set1_epi16(-3632), kb = _mm_set1_epi16(-4467), kg = _mm_set1_epi16(2215);
    for (unsigned y = 0; y < h; ++y) {
        const uint8_t *Y = pl[0] + (size_t)y * st[0], *U = pl[1] + (size_t)(y / 2) * st[1], *V = pl[2] + (size_t)(y / 2) * st[2]; uint8_t* o = out + y * pitch; alignas(16) uint8_t tail[64];
        for (unsigned x = 0; x < w; x += 16) {   // the planes are at least 16 wide and a multiple of 16
            const __m128i yy = _mm_loadu_si128((const __m128i*)(Y + x)); const __m128i a = _mm_mulhi_epi16(_mm_slli_epi16(_mm_unpacklo_epi8(_mm_loadl_epi64((const __m128i*)(U + x / 2)), z), 4), cc), b = _mm_mulhi_epi16(_mm_slli_epi16(_mm_unpacklo_epi8(_mm_loadl_epi64((const __m128i*)(V + x / 2)), z), 5), cc);
            const __m128i r = _mm_add_epi16(_mm_add_epi16(b, b), kr), bl = _mm_add_epi16(_mm_add_epi16(_mm_slli_epi16(a, 2), a), kb), g = _mm_sub_epi16(kg, _mm_add_epi16(a, b));
            const __m128i y0 = _mm_mulhi_epi16(_mm_slli_epi16(_mm_unpacklo_epi8(yy, z), 6), cy), y1 = _mm_mulhi_epi16(_mm_slli_epi16(_mm_unpackhi_epi8(yy, z), 6), cy);
            const auto one = [&](__m128i k) { return _mm_packus_epi16(_mm_srai_epi16(_mm_add_epi16(y0, _mm_unpacklo_epi16(k, k)), 4), _mm_srai_epi16(_mm_add_epi16(y1, _mm_unpackhi_epi16(k, k)), 4)); };
            const __m128i R = one(r), G = one(g), B = one(bl), bg0 = _mm_unpacklo_epi8(B, G), bg1 = _mm_unpackhi_epi8(B, G), r0 = _mm_unpacklo_epi8(R, z), r1 = _mm_unpackhi_epi8(R, z); const bool end = x + 16 > w; __m128i* d = (__m128i*)(end ? tail : o + 4 * x);
            _mm_storeu_si128(d, _mm_unpacklo_epi16(bg0, r0)); _mm_storeu_si128(d + 1, _mm_unpackhi_epi16(bg0, r0)); _mm_storeu_si128(d + 2, _mm_unpacklo_epi16(bg1, r1)); _mm_storeu_si128(d + 3, _mm_unpackhi_epi16(bg1, r1)); if (end) memcpy(o + 4 * x, tail, (w - x) * 4);
        }
    }
}
}
