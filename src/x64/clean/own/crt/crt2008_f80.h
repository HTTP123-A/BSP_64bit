/* libm_crt2008 (09/12): x87 80-bit arithmetic in software, for the x87 instructions inside the CRT 2008 math code.
**
** Only what the CRT paths need: load/store double, add/sub/mul/div rounded to the precision control of the control
** word (PC24 / PC53 / PC64, round to nearest even), fscale, compare. The exponent is kept in an int (the x87 has 15
** bits; nothing here comes near it). A value is sign * m * 2^(e-63) with m normalised (bit 63 set) for k == F80_NUM.
** Portable C (x64 and x86): 64x64 -> 128 multiply and 128-bit shifts are done with two 64-bit halves.
*/
#ifndef crt2008_f80_h
#define crt2008_f80_h

#include <stdint.h>
#include <string.h>

enum { F80_ZERO = 0, F80_NUM = 1, F80_INF = 2, F80_NAN = 3 };
typedef struct { uint64_t m; int32_t e; uint8_t s, k; } F80;

static uint64_t f80_dbits(double x) { uint64_t u; memcpy(&u, &x, 8); return u; }
static double f80_bitsd(uint64_t u) { double x; memcpy(&x, &u, 8); return x; }

static int f80_clz64(uint64_t v) {
    int n = 0;
    if (!v) return 64;
    while (!(v & 0x8000000000000000ull)) { v <<= 1; n++; }
    return n;
}

/* precision control field of a control word -> mantissa bits */
static int f80_pcbits(unsigned cw) {
    unsigned pc = (cw >> 8) & 3;
    return pc == 0 ? 24 : pc == 2 ? 53 : pc == 3 ? 64 : 64;    /* 1 = reserved, behaves as 64 */
}

static F80 f80_from_d(double x) {
    F80 r;
    uint64_t u = f80_dbits(x), man = u & 0xFFFFFFFFFFFFFull;
    int ex = (int)((u >> 52) & 0x7FF);
    r.s = (uint8_t)(u >> 63);
    r.m = 0;
    r.e = 0;
    if (ex == 0x7FF) {
        r.k = man ? F80_NAN : F80_INF;
        r.m = man ? (0xC000000000000000ull | (man << 11)) : 0x8000000000000000ull;   /* fld qword quiets an sNaN */
        return r;
    }
    if (ex == 0 && man == 0) { r.k = F80_ZERO; return r; }
    r.k = F80_NUM;
    if (ex == 0) {                                  /* denormal double: normalise */
        int z = f80_clz64(man);
        r.m = man << z;
        r.e = -1022 - (z - 11);
        return r;
    }
    r.m = (man | 0x10000000000000ull) << 11;
    r.e = ex - 1023;
    return r;
}

static F80 f80_const(int s, uint64_t m, int e) { F80 r; r.s = (uint8_t)s; r.m = m; r.e = e; r.k = m ? F80_NUM : F80_ZERO; return r; }

/* round the 128-bit magnitude hi:lo (hi bit 63 set, value = hi:lo * 2^(e-127)) to p bits, nearest even */
static F80 f80_round128(int s, uint64_t hi, uint64_t lo, int e, int p) {
    F80 r;
    r.s = (uint8_t)s;
    r.k = F80_NUM;
    if (p == 64) {
        int up = (lo > 0x8000000000000000ull) || (lo == 0x8000000000000000ull && (hi & 1));
        if (up) {
            hi++;
            if (!hi) { hi = 0x8000000000000000ull; e++; }
        }
    } else {
        int sh = 64 - p;                                 /* drop sh low bits of hi, lo is sticky */
        uint64_t half = 1ull << (sh - 1), mask = (1ull << sh) - 1, rem = hi & mask;
        int sticky = lo != 0;
        hi &= ~mask;
        if (rem > half || (rem == half && (sticky || (hi >> sh) & 1))) {
            hi += 1ull << sh;
            if (!hi) { hi = 0x8000000000000000ull; e++; }
        }
    }
    r.m = hi;
    r.e = e;
    return r;
}

/* normalise hi:lo (non-zero) so that hi bit 63 is set; e is the exponent of bit 127 */
static void f80_norm128(uint64_t *hi, uint64_t *lo, int *e) {
    if (!*hi) { *hi = *lo; *lo = 0; *e -= 64; }
    {
        int z = f80_clz64(*hi);
        if (z) {
            *hi = (*hi << z) | (*lo >> (64 - z));
            *lo <<= z;
            *e -= z;
        }
    }
}

static F80 f80_nan_of(F80 a) { a.k = F80_NAN; a.m |= 0x4000000000000000ull; return a; }
static F80 f80_indef(void) { F80 r; r.s = 1; r.k = F80_NAN; r.m = 0xC000000000000000ull; r.e = 0; return r; }

/* a + b (sub: b negated by the caller), rounded to p bits */
static F80 f80_add(F80 a, F80 b, int p) {
    uint64_t ah, al, bh, bl;
    int d, e;
    if (a.k == F80_NAN || b.k == F80_NAN) {
        if (a.k == F80_NAN && b.k == F80_NAN) return f80_nan_of(a.m >= b.m ? a : b);   /* larger significand */
        return f80_nan_of(a.k == F80_NAN ? a : b);
    }
    if (a.k == F80_INF || b.k == F80_INF) {
        if (a.k == F80_INF && b.k == F80_INF && a.s != b.s) return f80_indef();
        return a.k == F80_INF ? a : b;
    }
    if (a.k == F80_ZERO && b.k == F80_ZERO) { F80 z = a; z.s = (uint8_t)(a.s & b.s); return z; }   /* RN: -0 only if both */
    if (a.k == F80_ZERO) return f80_round128(b.s, b.m, 0, b.e, p);
    if (b.k == F80_ZERO) return f80_round128(a.s, a.m, 0, a.e, p);
    if (a.e < b.e || (a.e == b.e && a.m < b.m)) { F80 t = a; a = b; b = t; }      /* |a| >= |b| */
    d = a.e - b.e;
    ah = a.m; al = 0;
    if (d == 0) { bh = b.m; bl = 0; }
    else if (d < 64) { bh = b.m >> d; bl = b.m << (64 - d); }
    else if (d == 64) { bh = 0; bl = b.m; }
    else if (d < 128) { bh = 0; bl = (b.m >> (d - 64)) | (uint64_t)((b.m << (128 - d)) != 0); }
    else { bh = 0; bl = 1; }                         /* sticky only */
    e = a.e;
    if (a.s == b.s) {
        uint64_t lo = al + bl, t = ah + bh, hi = t + (lo < al);
        int carry = (t < ah) || (hi < t);
        if (carry) {                                  /* shift right one, keep sticky */
            lo = (lo >> 1) | (hi << 63) | (lo & 1);
            hi = (hi >> 1) | 0x8000000000000000ull;
            e++;
        }
        return f80_round128(a.s, hi, lo, e, p);
    } else {
        uint64_t lo = al - bl, hi = ah - bh - (al < bl);
        if (!hi && !lo) { F80 z; z.s = 0; z.k = F80_ZERO; z.m = 0; z.e = 0; return z; }   /* RN: +0 */
        f80_norm128(&hi, &lo, &e);
        return f80_round128(a.s, hi, lo, e, p);
    }
}

static F80 f80_neg(F80 a) { a.s ^= 1; return a; }
static F80 f80_abs(F80 a) { a.s = 0; return a; }
static F80 f80_sub(F80 a, F80 b, int p) { return f80_add(a, f80_neg(b), p); }

static void f80_mul64(uint64_t a, uint64_t b, uint64_t *hi, uint64_t *lo) {
    uint64_t a0 = (uint32_t)a, a1 = a >> 32, b0 = (uint32_t)b, b1 = b >> 32;
    uint64_t p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
    uint64_t mid = (p00 >> 32) + (uint32_t)p01 + (uint32_t)p10;
    *lo = (mid << 32) | (uint32_t)p00;
    *hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32);
}

static F80 f80_mul(F80 a, F80 b, int p) {
    uint64_t hi, lo;
    int e;
    if (a.k == F80_NAN || b.k == F80_NAN) {
        if (a.k == F80_NAN && b.k == F80_NAN) return f80_nan_of(a.m >= b.m ? a : b);
        return f80_nan_of(a.k == F80_NAN ? a : b);
    }
    if ((a.k == F80_INF && b.k == F80_ZERO) || (a.k == F80_ZERO && b.k == F80_INF)) return f80_indef();
    if (a.k == F80_INF || b.k == F80_INF) { F80 r = a.k == F80_INF ? a : b; r.s = (uint8_t)(a.s ^ b.s); return r; }
    if (a.k == F80_ZERO || b.k == F80_ZERO) { F80 z; z.k = F80_ZERO; z.s = (uint8_t)(a.s ^ b.s); z.m = 0; z.e = 0; return z; }
    f80_mul64(a.m, b.m, &hi, &lo);
    e = a.e + b.e + 1;                               /* product in [2^126, 2^128) */
    f80_norm128(&hi, &lo, &e);
    return f80_round128(a.s ^ b.s, hi, lo, e, p);
}

/* a / b rounded to p bits (bitwise long division, 66 quotient bits + sticky) */
static F80 f80_div(F80 a, F80 b, int p) {
    uint64_t q = 0, rh, rl, qlo = 0;
    int i, e;
    if (a.k == F80_NAN || b.k == F80_NAN) {
        if (a.k == F80_NAN && b.k == F80_NAN) return f80_nan_of(a.m >= b.m ? a : b);
        return f80_nan_of(a.k == F80_NAN ? a : b);
    }
    if ((a.k == F80_INF && b.k == F80_INF) || (a.k == F80_ZERO && b.k == F80_ZERO)) return f80_indef();
    if (a.k == F80_INF || b.k == F80_ZERO) { F80 r; r.k = F80_INF; r.s = (uint8_t)(a.s ^ b.s); r.m = 0x8000000000000000ull; r.e = 0; return r; }
    if (a.k == F80_ZERO || b.k == F80_INF) { F80 z; z.k = F80_ZERO; z.s = (uint8_t)(a.s ^ b.s); z.m = 0; z.e = 0; return z; }
    /* remainder r = a.m (as 65-bit value rh:rl with rh in {0,1}), quotient bits from 2^0 downwards */
    rh = 0; rl = a.m;
    e = a.e - b.e;
    for (i = 0; i < 128; i++) {
        int bit;
        /* compare r >= b.m */
        bit = rh || rl >= b.m;
        if (bit) { rl -= b.m; rh = 0; }
        if (i < 64) q = (q << 1) | (uint64_t)bit; else qlo = (qlo << 1) | (uint64_t)bit;
        rh = rl >> 63;
        rl <<= 1;
    }
    qlo |= (rh || rl) ? 1 : 0;                      /* sticky */
    /* q:qlo = a.m / b.m * 2^127 ; value = q:qlo * 2^(e - 127) */
    {
        uint64_t hi = q, lo = qlo;
        int ee = e;
        f80_norm128(&hi, &lo, &ee);
        return f80_round128(a.s ^ b.s, hi, lo, ee, p);
    }
}

/* fstp qword: round to double (53 bits, denormals with fewer bits, overflow to inf, RN) */
static double f80_to_d(F80 a) {
    uint64_t m, s = (uint64_t)a.s << 63;
    int e;
    if (a.k == F80_ZERO) return f80_bitsd(s);
    if (a.k == F80_INF) return f80_bitsd(s | 0x7FF0000000000000ull);
    if (a.k == F80_NAN) return f80_bitsd(s | 0x7FF8000000000000ull | ((a.m >> 11) & 0xFFFFFFFFFFFFFull));
    e = a.e;
    if (e >= -1022) {
        F80 r = f80_round128(a.s, a.m, 0, e, 53);
        e = r.e;
        if (e > 1023) return f80_bitsd(s | 0x7FF0000000000000ull);
        m = r.m >> 11;
        return f80_bitsd(s | ((uint64_t)(e + 1023) << 52) | (m & 0xFFFFFFFFFFFFFull));
    } else {
        /* denormal: keep bits down to 2^-1074 */
        int keep = 53 - (-1022 - e);                /* number of mantissa bits kept (may be <= 0) */
        uint64_t mm;
        if (keep < 0) return f80_bitsd(s);           /* below half the smallest denormal */
        if (keep == 0)                               /* [2^-1075, 2^-1074): up unless exactly half (tie -> even 0) */
            return f80_bitsd(s | (a.m > 0x8000000000000000ull ? 1u : 0u));
        {
            int sh = 64 - keep;
            uint64_t half = 1ull << (sh - 1), mask = sh == 64 ? ~0ull : (1ull << sh) - 1, rem = a.m & mask;
            mm = a.m >> sh;
            if (rem > half || (rem == half && (mm & 1))) mm++;
            return f80_bitsd(s | mm);                /* mm may carry into the smallest normal: still right */
        }
    }
}

/* fscale: a * 2^trunc(b) (exact unless out of range) */
static F80 f80_scale(F80 a, F80 b) {
    if (a.k != F80_NUM || b.k != F80_NUM) return a;
    {
        double bd = f80_to_d(b);
        /* truncation toward zero, like fscale; 32 bits as the long of the Windows build (out of range / NaN: the "integer indefinite") */
        const int32_t n = (bd > -2147483649.0 && bd < 2147483648.0) ? (int32_t)bd : INT32_MIN;
        a.e += n;
    }
    return a;
}

/* compare: -1 a<b, 0 equal, 1 a>b, 2 unordered */
static int f80_cmp(F80 a, F80 b) {
    int sa, sb;
    if (a.k == F80_NAN || b.k == F80_NAN) return 2;
    if (a.k == F80_ZERO && b.k == F80_ZERO) return 0;
    sa = a.k == F80_ZERO ? 0 : a.s ? -1 : 1;
    sb = b.k == F80_ZERO ? 0 : b.s ? -1 : 1;
    if (sa != sb) return sa < sb ? -1 : 1;
    if (a.k == F80_INF || b.k == F80_INF) {
        if (a.k == b.k) return 0;
        return (a.k == F80_INF) == (sa > 0) ? 1 : -1;
    }
    if (a.e != b.e || a.m != b.m) {
        int gt = a.e > b.e || (a.e == b.e && a.m > b.m);
        return (gt == (sa > 0)) ? 1 : -1;
    }
    return 0;
}

#endif
