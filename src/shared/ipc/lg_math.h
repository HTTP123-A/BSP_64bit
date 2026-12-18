// lg_math.h - deterministic double math for code that must give the SAME BITS in the 32-bit DLL (MSVC x86 /arch:SSE2),
// the 64-bit worker (MSVC x64) and Linux (gcc x64). Measured 08/12 (test\lg_libm_probe.cpp, 2M arguments): the MSVC x86
// and x64 CRTs differ by 1 ulp in tan (3.6 %), acos (7.7 %), sin (3.1 %) and even pow(x, 2.0) (0.1 %); sqrt is IEEE in all.
// Algorithms and coefficients: fdlibm 5.3 (k_sin.c, k_cos.c, k_tan.c, e_rem_pio2.c, e_acos.c):
//   Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved. Developed at SunSoft, a Sun Microsystems, Inc. business.
//   Permission to use, copy, modify, and distribute this software is freely granted, provided that this notice is preserved.
// Only IEEE double + - * / and sqrt: deterministic as long as the compiler does not contract to FMA (MSVC default
// /fp:precise does not; gcc needs -ffp-contract=off) and doubles are not evaluated in x87 registers (x86 needs /arch:SSE2).
// Argument reduction: |x| < 2^19 * pi/2 exact as fdlibm; larger |x| (never in guidance) falls back to the CRT and counts.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

// x86 MSVC returns double in ST(0) from a function that is not inlined, and then does the caller's next * or / on the
// x87 (fmul/fdiv with a memory operand, seen 08/12 in the listing of msl_core_det): under the game's PC24 that rounds to
// 24 bits (32-bit vs 64-bit differed by 1.3e-5). Every function here is therefore force-inlined, so results stay in SSE2.
#if defined(_MSC_VER)
#define LGM_INLINE __forceinline
#else
#define LGM_INLINE inline __attribute__((always_inline))
#endif

namespace lgm {

LGM_INLINE uint32_t Hi(double x) { uint64_t b; std::memcpy(&b, &x, 8); return uint32_t(b >> 32); }
LGM_INLINE uint32_t Lo(double x) { uint64_t b; std::memcpy(&b, &x, 8); return uint32_t(b); }
LGM_INLINE double ZeroLo(double x) { uint64_t b; std::memcpy(&b, &x, 8); b &= 0xFFFFFFFF00000000ull; std::memcpy(&x, &b, 8); return x; }
LGM_INLINE double FromHi(uint32_t hi) { const uint64_t b = uint64_t(hi) << 32; double x; std::memcpy(&x, &b, 8); return x; }
inline uint32_t& LargeArgs() { static uint32_t n = 0; return n; }   // arguments that needed the CRT (not deterministic)

LGM_INLINE double KSin(double x, double y, int iy) {
    const double S1 = -1.66666666666666324348e-01, S2 = 8.33333333332248946124e-03, S3 = -1.98412698298579493134e-04,
                 S4 = 2.75573137070700676789e-06, S5 = -2.50507602534068634195e-08, S6 = 1.58969099521155010221e-10;
    if ((Hi(x) & 0x7fffffff) < 0x3e400000 && int(x) == 0) return x;
    const double z = x * x, v = z * x, r = S2 + z * (S3 + z * (S4 + z * (S5 + z * S6)));
    if (iy == 0) return x + v * (S1 + z * r);
    return x - ((z * (0.5 * y - v * r) - y) - v * S1);
}

LGM_INLINE double KCos(double x, double y) {
    const double C1 = 4.16666666666666019037e-02, C2 = -1.38888888888741095749e-03, C3 = 2.48015872894767294178e-05,
                 C4 = -2.75573143513906633035e-07, C5 = 2.08757232129817482790e-09, C6 = -1.13596475577881948265e-11;
    const uint32_t ix = Hi(x) & 0x7fffffff;
    if (ix < 0x3e400000 && int(x) == 0) return 1.0;
    const double z = x * x, r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
    if (ix < 0x3FD33333) return 1.0 - (0.5 * z - (z * r - x * y));
    const double qx = ix > 0x3fe90000 ? 0.28125 : FromHi(ix - 0x00200000);
    const double hz = 0.5 * z - qx, a = 1.0 - qx;
    return a - (hz - (z * r - x * y));
}

LGM_INLINE double KTan(double x, double y, int iy) {
    const double T[13] = {3.33333333333334091986e-01, 1.33333333333201242699e-01, 5.39682539762260521377e-02, 2.18694882948595424599e-02,
                          8.86323982359930005737e-03, 3.59207910759131235356e-03, 1.45620945432529025516e-03, 5.88041240820264096874e-04,
                          2.46463134818469906812e-04, 7.81794442939557092300e-05, 7.14072491382608190305e-05, -1.85586374855275456654e-05,
                          2.59073051863633712884e-05};
    const double pio4 = 7.85398163397448278999e-01, pio4lo = 3.06161699786838301793e-17;
    const int32_t hx = int32_t(Hi(x));
    const uint32_t ix = uint32_t(hx) & 0x7fffffff;
    if (ix < 0x3e300000 && int(x) == 0) {
        if (((ix | Lo(x)) | uint32_t(iy + 1)) == 0) return 1.0 / std::fabs(x);
        return iy == 1 ? x : -1.0 / x;
    }
    const bool big = ix >= 0x3FE59428;
    if (big) {
        if (hx < 0) { x = -x; y = -y; }
        const double z = pio4 - x, w = pio4lo - y;
        x = z + w; y = 0.0;
    }
    double z = x * x, w = z * z;
    double r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
    double v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
    const double s = z * x;
    r = y + z * (s * (r + v) + y);
    r += T[0] * s;
    w = x + r;
    if (big) {
        v = double(iy);
        return double(1 - ((hx >> 30) & 2)) * (v - 2.0 * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) return w;
    z = ZeroLo(w);
    v = r - (z - x);
    const double a = -1.0 / w;
    const double t = ZeroLo(a);
    const double s2 = 1.0 + t * z;
    return t + a * (s2 + t * v);
}

// x = n * pi/2 + (y0 + y1); returns n, or INT32_MIN when |x| is too large for the exact medium reduction
LGM_INLINE int32_t RemPio2(double x, double& y0, double& y1) {
    const double invpio2 = 6.36619772367581382433e-01, pio2_1 = 1.57079632673412561417e+00, pio2_1t = 6.07710050650619224932e-11,
                 pio2_2 = 6.07710050630396597660e-11, pio2_2t = 2.02226624879595063154e-21, pio2_3 = 2.02226624871116645580e-21,
                 pio2_3t = 8.47842766036889956997e-32;
    const int32_t hx = int32_t(Hi(x));
    const uint32_t ix = uint32_t(hx) & 0x7fffffff;
    if (ix <= 0x3fe921fb) { y0 = x; y1 = 0; return 0; }
    if (ix < 0x4002d97c) {   // |x| < 3pi/4: n = +-1
        if (hx > 0) {
            double z = x - pio2_1;
            if (ix != 0x3ff921fb) { y0 = z - pio2_1t; y1 = (z - y0) - pio2_1t; }
            else { z -= pio2_2; y0 = z - pio2_2t; y1 = (z - y0) - pio2_2t; }
            return 1;
        }
        double z = x + pio2_1;
        if (ix != 0x3ff921fb) { y0 = z + pio2_1t; y1 = (z - y0) + pio2_1t; }
        else { z += pio2_2; y0 = z + pio2_2t; y1 = (z - y0) + pio2_2t; }
        return -1;
    }
    if (ix > 0x413921fb) return INT32_MIN;
    double t = std::fabs(x);
    const int32_t n = int32_t(t * invpio2 + 0.5);
    const double fn = double(n);
    double r = t - fn * pio2_1, w = fn * pio2_1t;
    // fdlibm skips the cancellation check when x is far from a multiple of pi/2 (table npio2_hw); doing it always gives
    // the same result there (no cancellation -> same branch) and is never less accurate.
    const int32_t j = int32_t(ix >> 20);
    y0 = r - w;
    int32_t i = j - int32_t((Hi(y0) >> 20) & 0x7ff);
    if (i > 16) {
        t = r; w = fn * pio2_2; r = t - w; w = fn * pio2_2t - ((t - r) - w); y0 = r - w;
        i = j - int32_t((Hi(y0) >> 20) & 0x7ff);
        if (i > 49) { t = r; w = fn * pio2_3; r = t - w; w = fn * pio2_3t - ((t - r) - w); y0 = r - w; }
    }
    y1 = (r - y0) - w;
    if (hx < 0) { y0 = -y0; y1 = -y1; return -n; }
    return n;
}

LGM_INLINE double sin(double x) {
    if ((Hi(x) & 0x7fffffff) <= 0x3fe921fb) return KSin(x, 0, 0);
    if ((Hi(x) & 0x7fffffff) >= 0x7ff00000) return x - x;
    double y0, y1;
    const int32_t n = RemPio2(x, y0, y1);
    if (n == INT32_MIN) { ++LargeArgs(); return std::sin(x); }
    switch (n & 3) {
    case 0: return KSin(y0, y1, 1);
    case 1: return KCos(y0, y1);
    case 2: return -KSin(y0, y1, 1);
    default: return -KCos(y0, y1);
    }
}

LGM_INLINE double tan(double x) {
    if ((Hi(x) & 0x7fffffff) <= 0x3fe921fb) return KTan(x, 0, 1);
    if ((Hi(x) & 0x7fffffff) >= 0x7ff00000) return x - x;
    double y0, y1;
    const int32_t n = RemPio2(x, y0, y1);
    if (n == INT32_MIN) { ++LargeArgs(); return std::tan(x); }
    return KTan(y0, y1, 1 - ((n & 1) << 1));
}

LGM_INLINE double acos(double x) {
    const double pio2_hi = 1.57079632679489655800e+00, pio2_lo = 6.12323399573676603587e-17, pi = 3.14159265358979311600e+00,
                 pS0 = 1.66666666666666657415e-01, pS1 = -3.25565818622400915405e-01, pS2 = 2.01212532134862925881e-01,
                 pS3 = -4.00555345006794114027e-02, pS4 = 7.91534994289814532176e-04, pS5 = 3.47933107596021167570e-05,
                 qS1 = -2.40339491173441421878e+00, qS2 = 2.02094576023350569471e+00, qS3 = -6.88283971605453293030e-01,
                 qS4 = 7.70381505559019352791e-02;
    const int32_t hx = int32_t(Hi(x));
    const uint32_t ix = uint32_t(hx) & 0x7fffffff;
    if (ix >= 0x3ff00000) {
        if (((ix - 0x3ff00000) | Lo(x)) == 0) return hx > 0 ? 0.0 : pi + 2.0 * pio2_lo;
        return (x - x) / (x - x);
    }
    // rational approximation p(z)/q(z), written out (a lambda may stay a call and return through ST(0) on x86)
#define LGM_ACOS_PQ(z) ((z) * (pS0 + (z) * (pS1 + (z) * (pS2 + (z) * (pS3 + (z) * (pS4 + (z) * pS5)))))) /                        (1.0 + (z) * (qS1 + (z) * (qS2 + (z) * (qS3 + (z) * qS4))))
    if (ix < 0x3fe00000) {
        if (ix <= 0x3c600000) return pio2_hi + pio2_lo;
        const double z = x * x, r = LGM_ACOS_PQ(z);
        return pio2_hi - (x - (pio2_lo - x * r));
    }
    if (hx < 0) {
        const double z = (1.0 + x) * 0.5, s = std::sqrt(z), r = LGM_ACOS_PQ(z), w = r * s - pio2_lo;
        return pi - 2.0 * (s + w);
    }
    const double z = (1.0 - x) * 0.5, s = std::sqrt(z), df = ZeroLo(s), c = (z - df * df) / (s + df);
    const double r = LGM_ACOS_PQ(z), w = r * s + c;
    return 2.0 * (df + w);
#undef LGM_ACOS_PQ
}

// Lua 5.1 x ^ 2 = pow(x, 2): x * x is the correctly rounded square; only integer exponent 2 is used by msl_core
LGM_INLINE double pow(double x, double y) { return y == 2.0 ? x * x : std::pow(x, y); }

}  // namespace lgm
