/* libm_crt2008 (09/12): MSVC 2008 CRT math of battlestationspacific.exe (vanilla, MD5 06154A80), see crt2008_math.h.
**
** Build: any C compiler with SSE2 intrinsics, IEEE double arithmetic WITHOUT contraction into FMA (MSVC /fp:precise,
** x64 or x86 /arch:SSE2 = the default). The double-double helpers below rely on that.
*/
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>

#include "crt2008_f80.h"
#include "crt2008_math.h"

/* x87 transcendentals: the real instructions on x86 / x64 (crt2008_x87hw.h); the software model with
** /DCRT2008_X87_SOFT or on other targets (about 1..4 results per million differ from the CPU by 1 ulp there). */
#if !defined(CRT2008_X87_SOFT) && defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64)) && !defined(_M_ARM64EC)
#define CRT2008_X87_HW 1
#include "crt2008_x87hw.h"
#endif

#if defined(_MSC_VER)
#define CRT_TLS __declspec(thread)
#elif defined(__cplusplus)
#define CRT_TLS thread_local   /* included by C++ (own/crt.cpp) */
#else
#define CRT_TLS _Thread_local
#endif

int crt2008_mut = 0;
unsigned crt2008_bad_access = 0;
void crt2008_set_mut(int m) { crt2008_mut = m; }

/* ================================================================================================ lifted SSE2 code
** Emulated machine state of one call (see tools\lift.py): GP registers, flags, xmm0-7, x87 stack + control word and a
** small stack at a fake address. Memory reads go to that stack or to the copy of the exe's .rdata (crt_ro). */
#define STK_BASE 0x7FFE0000u
#define STK_SIZE 0x400u

typedef struct { uint32_t eax, ecx, edx, ebx, esp, ebp, esi, edi; } CrtRegs;
typedef struct { int cf, zf, sf, of, pf; } CrtFlags;
typedef struct { F80 st[8]; int top; unsigned cw; } CrtX87;

static CRT_TLS unsigned char crt_scratch[16];          /* per thread: PC24 and PC53 callers run concurrently */

static const unsigned char *crt_rp(const unsigned char *stk, uint32_t a, uint32_t n);
static unsigned char *crt_wp(unsigned char *stk, uint32_t a, uint32_t n) {
    if (a - STK_BASE <= STK_SIZE - n) return stk + (a - STK_BASE);
    crt2008_bad_access = a;
    return crt_scratch;
}

static int crt_parity8(uint32_t r) {
    r &= 0xFF;
    r ^= r >> 4;
    r ^= r >> 2;
    r ^= r >> 1;
    return !(r & 1);
}

static uint32_t crt_rd32(const unsigned char *stk, uint32_t a) { uint32_t v; memcpy(&v, crt_rp(stk, a, 4), 4); return v; }
static uint32_t crt_rd16(const unsigned char *stk, uint32_t a) { uint16_t v; memcpy(&v, crt_rp(stk, a, 2), 2); return v; }
static uint32_t crt_rd8(const unsigned char *stk, uint32_t a) { return *crt_rp(stk, a, 1); }
static double crt_rdd(const unsigned char *stk, uint32_t a) { double v; memcpy(&v, crt_rp(stk, a, 8), 8); return v; }
static void crt_wr32(unsigned char *stk, uint32_t a, uint32_t v) { memcpy(crt_wp(stk, a, 4), &v, 4); }
static void crt_wr16(unsigned char *stk, uint32_t a, uint32_t v) { uint16_t w = (uint16_t)v; memcpy(crt_wp(stk, a, 2), &w, 2); }
static void crt_wr8(unsigned char *stk, uint32_t a, uint32_t v) { *crt_wp(stk, a, 1) = (unsigned char)v; }
static void crt_wrd(unsigned char *stk, uint32_t a, double v) { memcpy(crt_wp(stk, a, 8), &v, 8); }

static uint32_t crt_cvtsd2si(__m128i x) {
    if (crt2008_mut == 3) return (uint32_t)_mm_cvttsd_si32(_mm_castsi128_pd(x));   /* mutation: truncate */
    return (uint32_t)_mm_cvtsd_si32(_mm_castsi128_pd(x));
}

#define PD(x) _mm_castsi128_pd(x)
#define PI(x) _mm_castpd_si128(x)
#define MOVSD(d, s) PI(_mm_move_sd(PD(d), PD(s)))
#define RD8(a) crt_rd8(S, (a))
#define RD16(a) crt_rd16(S, (a))
#define RD32(a) crt_rd32(S, (a))
#define RDD(a) crt_rdd(S, (a))
#define WR8(a, v) crt_wr8(S, (a), (v))
#define WR16(a, v) crt_wr16(S, (a), (v))
#define WR32(a, v) crt_wr32(S, (a), (v))
#define WRD(a, v) crt_wrd(S, (a), (v))
#define LD64(a) _mm_loadl_epi64((const __m128i *)crt_rp(S, (a), 8))
#define LD128(a) _mm_loadu_si128((const __m128i *)crt_rp(S, (a), 16))
#define ST64(a, x) _mm_storel_epi64((__m128i *)crt_wp(S, (a), 8), (x))
#define ST128(a, x) _mm_storeu_si128((__m128i *)crt_wp(S, (a), 16), (x))
#define PARITY(r) crt_parity8((uint32_t)(r))
#define CVTSD2SI(x) crt_cvtsd2si(x)
#define COMISD(a, b) do { double a_ = _mm_cvtsd_f64(PD(a)), b_ = _mm_cvtsd_f64(PD(b)); \
        if (a_ != a_ || b_ != b_) { F.zf = 1; F.pf = 1; F.cf = 1; } \
        else { F.zf = a_ == b_; F.cf = a_ < b_; F.pf = 0; } F.of = 0; F.sf = 0; } while (0)
#define ST(i) FP.st[(FP.top + (i)) & 7]
#define FPUSH(v) do { F80 v_ = (v); FP.top = (FP.top - 1) & 7; FP.st[FP.top] = v_; } while (0)
#define FPOP() (FP.top = (FP.top + 1) & 7)
#define CW FP.cw
#define PCB crt_pcbits(FP.cw)
#define LIFT_STATE(cw0) \
    unsigned char S[STK_SIZE]; CrtRegs R; CrtFlags F; CrtX87 FP; __m128i X[8]; int k_; \
    memset(S, 0, sizeof S); memset(&R, 0, sizeof R); memset(&F, 0, sizeof F); memset(&FP, 0, sizeof FP); \
    for (k_ = 0; k_ < 8; k_++) X[k_] = _mm_setzero_si128(); \
    FP.cw = (cw0); R.esp = STK_BASE + STK_SIZE - 0x40u; R.ebp = R.esp

static int crt_pcbits(unsigned cw) {
    if (crt2008_mut == 2) return 64;                    /* mutation: x87 precision control ignored */
    return f80_pcbits(cw);
}

/* x87 trig fallbacks of the SSE2 sin/cos/tan (|x| >= 86016, inf, nan): defined below */
static F80 x87_trig(int kind, double x);
/* [esp] = return address, [esp+4] = the argument (qword); the x87 code pushes the result and returns */
#define EXT_bfe62f FPUSH(x87_trig(0, RDD(R.esp + 4u)))
#define EXT_bfe78f FPUSH(x87_trig(1, RDD(R.esp + 4u)))
#define EXT_bfa06f FPUSH(x87_trig(2, RDD(R.esp + 4u)))

#include "crt2008_sse2.inc"

static const unsigned char *crt_rp(const unsigned char *stk, uint32_t a, uint32_t n) {
    if (a - STK_BASE <= STK_SIZE - n) return stk + (a - STK_BASE);
    if (a - CRT_RO_BASE <= CRT_RO_SIZE - n) {
        if (crt2008_mut == 1 && a <= 0xD6E284u && 0xD6E284u < a + n) {   /* mutation: sin/cos table entry 5 (32-byte rows from 0xD6E1E0), 1 bit */
            static unsigned char m1[16];
            memcpy(m1, crt_ro + (a - CRT_RO_BASE), n);
            m1[0xD6E284u - a] ^= 0x10;
            return m1;
        }
        if (crt2008_mut == 4 && a <= 0xD74D80u && 0xD74D80u < a + n) {   /* mutation: exp constant, 1 bit */
            static unsigned char m4[16];
            memcpy(m4, crt_ro + (a - CRT_RO_BASE), n);
            m4[0xD74D80u - a] ^= 1;
            return m4;
        }
        return crt_ro + (a - CRT_RO_BASE);
    }
    if (a - CRT_BSS_BASE <= CRT_BSS_SIZE - n) {            /* .bss read (0x109E1B8 user-_matherr flag): 0 */
        memset(crt_scratch, 0, sizeof crt_scratch);
        return crt_scratch;
    }
    crt2008_bad_access = a;
    memset(crt_scratch, 0, sizeof crt_scratch);
    return crt_scratch;
}

#ifndef CRT2008_X87_HW   /* ==================================================== software model of the x87 instructions */
/* ================================================================================================ double-double
** ~104-bit arithmetic for the x87 transcendental instructions (fpatan, fsin/fcos/fptan, f2xm1 paths): their results
** are within 1 ulp of extended precision; we compute far more precisely and round to 64 bits once. */
typedef struct { double hi, lo; } DD;

static DD dd_make(double hi, double lo) { DD r; r.hi = hi; r.lo = lo; return r; }
static DD dd_quick(double a, double b) { double s = a + b; return dd_make(s, b - (s - a)); }
static DD dd_two_sum(double a, double b) {
    double s = a + b, bb = s - a;
    return dd_make(s, (a - (s - bb)) + (b - bb));
}
static void dd_split(double a, double *h, double *l) {
    double t = 134217729.0 * a;
    *h = t - (t - a);
    *l = a - *h;
}
static DD dd_two_prod(double a, double b) {
    double p = a * b, ah, al, bh, bl;
    dd_split(a, &ah, &al);
    dd_split(b, &bh, &bl);
    return dd_make(p, ((ah * bh - p) + ah * bl + al * bh) + al * bl);
}
static DD dd_add(DD a, DD b) {
    DD s = dd_two_sum(a.hi, b.hi), t = dd_two_sum(a.lo, b.lo);
    s.lo += t.hi;
    s = dd_quick(s.hi, s.lo);
    s.lo += t.lo;
    return dd_quick(s.hi, s.lo);
}
static DD dd_neg(DD a) { return dd_make(-a.hi, -a.lo); }
static DD dd_sub(DD a, DD b) { return dd_add(a, dd_neg(b)); }
static DD dd_mul(DD a, DD b) {
    DD p = dd_two_prod(a.hi, b.hi);
    p.lo += a.hi * b.lo + a.lo * b.hi;
    return dd_quick(p.hi, p.lo);
}
static DD dd_muld(DD a, double b) {
    DD p = dd_two_prod(a.hi, b);
    p.lo += a.lo * b;
    return dd_quick(p.hi, p.lo);
}
static DD dd_div(DD a, DD b) {
    double q1 = a.hi / b.hi, q2, q3;
    DD r = dd_sub(a, dd_muld(b, q1));
    q2 = r.hi / b.hi;
    r = dd_sub(r, dd_muld(b, q2));
    q3 = r.hi / b.hi;
    return dd_add(dd_quick(q1, q2), dd_make(q3, 0));
}
static DD dd_sqrt(DD a) {
    double s;
    DD r;
    if (a.hi <= 0) return dd_make(0, 0);
    s = _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_set_sd(a.hi)));
    r = dd_sub(a, dd_two_prod(s, s));
    return dd_add(dd_make(s, 0), dd_make(r.hi / (2 * s), 0));
}
static DD dd_d(double x) { return dd_make(x, 0); }

/* constants (hi, lo) */
#define DD_PI dd_make(3.141592653589793116, 1.2246467991473532072e-16)
#define DD_PI2 dd_make(1.5707963267948965580, 6.1232339957367660360e-17)
#define DD_LN2 dd_make(0.69314718055994528623, 2.3190468138462995584e-17)

/* exact rounding of a double-double to the x87 64-bit significand */
static F80 dd_to_f80(DD a) {
    if (crt2008_mut == 5) return f80_from_d(a.hi + a.lo);   /* mutation: no extended rounding step */
    return f80_add(f80_from_d(a.hi), f80_from_d(a.lo), 64);
}

/* atan(q), 0 <= q <= 1: four argument halvings q / (1 + sqrt(1 + q^2)), then the series */
static DD dd_atan01(DD q) {
    DD q2, term, sum;
    int i;
    for (i = 0; i < 4; i++)
        q = dd_div(q, dd_add(dd_d(1), dd_sqrt(dd_add(dd_d(1), dd_mul(q, q)))));
    q2 = dd_mul(q, q);
    term = q;
    sum = q;
    for (i = 1; i < 14; i++) {
        term = dd_mul(term, q2);
        sum = dd_add(sum, dd_div(i & 1 ? dd_neg(term) : term, dd_d(2.0 * i + 1)));
    }
    return dd_muld(sum, 16.0);
}

/* sin (kind 0) or cos (kind 1) of a reduced argument |r| <= pi/4 + small */
static DD dd_sincos_r(DD r, int kind) {
    DD r2 = dd_mul(r, r), term = kind ? dd_d(1) : r, sum = term;
    int i;
    for (i = 1; i < 18; i++) {
        double d = kind ? (2.0 * i - 1) * (2.0 * i) : (2.0 * i) * (2.0 * i + 1);
        term = dd_div(dd_mul(term, r2), dd_d(d));
        sum = dd_add(sum, i & 1 ? dd_neg(term) : term);
    }
    return sum;
}

/* ================================================================================================ x87 fsin/fcos/fptan
** The x87 reduces by multiples of pi/2 with a 66-bit pi (0xC90FDAA22168C234C * 2^-66), exactly, then evaluates the
** function of the reduced argument to extended precision. |x| >= 2^63 is first reduced by the CRT with fprem1 by
** 2*pi rounded to 64 bits (0xD6A67A). sin/cos/tan of inf -> indefinite (-nan); nan -> quiet nan. */
/* P66 = pi66 / 2 = 0xC90FDAA22168C234C * 2^-67, exactly as a double-double */
#define DD_P66 dd_make(1.5707963267948966, 6.123031769111886e-17)

/* exact 192-bit value c2:c1:c0 (c2 < 2^32 used) -> dd */
static DD dd_u128(uint64_t d1, uint64_t d0) {
    DD v = dd_two_sum((double)(d1 >> 32) * 79228162514264337593543950336.0, (double)(d1 & 0xFFFFFFFFull) * 18446744073709551616.0);
    v = dd_add(v, dd_two_sum((double)(d0 >> 32) * 4294967296.0, (double)(d0 & 0xFFFFFFFFull)));
    return v;
}

/* 192-bit two's-complement helpers (w[0] least significant) */
typedef struct { uint64_t w[3]; } U192;
static U192 u192_sub(U192 a, U192 b) {
    U192 r;
    uint64_t br = 0;
    int i;
    for (i = 0; i < 3; i++) {
        uint64_t t = a.w[i] - b.w[i], b1 = a.w[i] < b.w[i], t2 = t - br, b2 = t < br;
        r.w[i] = t2;
        br = b1 | b2;
    }
    return r;
}
static U192 u192_neg(U192 a) { U192 z = {{0, 0, 0}}; return u192_sub(z, a); }
/* n * (P66 * 2^67) = n * (Ph * 16 + Pl), n < 2^63 */
static U192 u192_nP(uint64_t n) {
    const uint64_t Ph = 0xC90FDAA22168C234ull, Pl = 0xC;
    uint64_t hi, lo, qh, ql, t;
    U192 r;
    f80_mul64(n, Ph, &hi, &lo);
    r.w[0] = lo << 4;
    r.w[1] = (hi << 4) | (lo >> 60);
    r.w[2] = hi >> 60;
    f80_mul64(n, Pl, &qh, &ql);
    t = r.w[0] + ql;
    if (t < r.w[0]) { r.w[1]++; if (!r.w[1]) r.w[2]++; }
    r.w[0] = t;
    t = r.w[1] + qh;
    if (t < r.w[1]) r.w[2]++;
    r.w[1] = t;
    return r;
}
static double u192_tod(U192 a) {                       /* approximate value of a signed 192-bit number */
    int neg = (int64_t)a.w[2] < 0;
    double v;
    if (neg) a = u192_neg(a);
    v = (double)a.w[2] * 340282366920938463463374607431768211456.0 +
        (double)a.w[1] * 18446744073709551616.0 + (double)a.w[0];
    return neg ? -v : v;
}

/* r = a - n * P66 exactly, a = A * 2^-67 >= 0 (< 2^63), n nearest; integer arithmetic in units of 2^-67 */
static int64_t reduce_pi66_A(U192 A, DD *rr) {
    const double P67 = 1.5707963267948966 * 147573952589676412928.0;     /* P66 * 2^67 */
    int it;
    int64_t n = (int64_t)(u192_tod(A) / P67 + 0.5);
    U192 D;
    D = u192_sub(A, u192_nP((uint64_t)n));
    for (it = 0; it < 4; it++) {                       /* correct n until |D| <= P/2 */
        double q = u192_tod(D) / P67;
        int64_t dn = (int64_t)(q < 0 ? q - 0.5 : q + 0.5);
        if (!dn) break;
        n += dn;
        D = u192_sub(A, u192_nP((uint64_t)n));
    }
    {
        int neg = (int64_t)D.w[2] < 0;
        if (neg) D = u192_neg(D);
        *rr = dd_muld(dd_u128(D.w[1], D.w[0]), 6.7762635780344027e-21);   /* * 2^-67 (exact) */
        if (neg) *rr = dd_neg(*rr);
    }
    return n;
}

/* |x| < 2^63 (double) */
static int64_t reduce_pi66(double ax, DD *rr) {
    uint64_t u = f80_dbits(ax), mx = (u & 0xFFFFFFFFFFFFFull) | 0x10000000000000ull;
    int sh = (int)((u >> 52) & 0x7FF) - 1075 + 67;     /* ax * 2^67 = mx * 2^sh, 31 <= sh < 130 here */
    U192 A = {{0, 0, 0}};
    if (sh < 64) { A.w[0] = mx << sh; A.w[1] = mx >> (64 - sh); }
    else if (sh == 64) { A.w[1] = mx; }
    else if (sh < 128) { A.w[1] = mx << (sh - 64); A.w[2] = mx >> (128 - sh); }
    else { A.w[2] = mx << (sh - 128); }
    return reduce_pi66_A(A, rr);
}

/* |x| >= 2^63: the CRT first does fprem1 by the tword at 0xD6A67A = 0xC90FDAA22168C235 (an integer: pi * 2^62 rounded
** to 64 bits), exactly, nearest quotient; returns |r| (< 2^63, integer) and its sign */
static uint64_t fprem1_big(double ax, int *neg) {
    const uint64_t C = 0xC90FDAA22168C235ull;
    uint64_t u = f80_dbits(ax), mx = (u & 0xFFFFFFFFFFFFFull) | 0x10000000000000ull, r;
    int e = (int)((u >> 52) & 0x7FF) - 1075, i;         /* ax = mx * 2^e, e >= 11 */
    r = mx % C;
    for (i = 0; i < e; i++) {                            /* r = 2r mod C */
        uint64_t t = r << 1;
        if ((r >> 63) || t >= C) t -= C;
        r = t;
    }
    *neg = r > C / 2;
    return *neg ? C - r : r;
}

/* kind 0 sin, 1 cos, 2 tan of n * P66 + r */
static F80 x87_trig_eval(int kind, int64_t n, DD r) {
    DD s = dd_sincos_r(r, 0), c = dd_sincos_r(r, 1), res;
    int q = (int)(n & 3);
    if (kind == 2) res = (q & 1) ? dd_neg(dd_div(c, s)) : dd_div(s, c);
    else if (kind == 0) res = q == 0 ? s : q == 1 ? c : q == 2 ? dd_neg(s) : dd_neg(c);
    else res = q == 0 ? c : q == 1 ? dd_neg(s) : q == 2 ? dd_neg(c) : s;
    return dd_to_f80(res);
}

#endif /* !CRT2008_X87_HW */

/* mutation 5: the extended result of a transcendental rounded to a double before it is used */
#ifdef CRT2008_X87_HW
static F80 hw_checked(F80 r) { return crt2008_mut == 5 ? f80_from_d(f80_to_d(r)) : r; }
#endif

static F80 x87_trig(int kind, double x) {
    uint64_t u = f80_dbits(x);
#ifndef CRT2008_X87_HW
    int neg = (int)(u >> 63);
    double ax = neg ? -x : x;
    F80 r;
    DD rr;
    int64_t n;
#endif
    if (((u >> 52) & 0x7FF) == 0x7FF) {
        if (u & 0xFFFFFFFFFFFFFull) return f80_nan_of(f80_from_d(x));     /* nan: quiet, sign kept */
        return f80_indef();                                                /* inf: indefinite */
    }
    if (crt2008_mut == 8) return f80_from_d(0.5);                         /* mutation: fallback skipped */
#ifdef CRT2008_X87_HW
    {
        /* the tword at 0xD6A67A: 403E C90FDAA22168C235 */
        static const unsigned char two_pi[10] = {0x35, 0xC2, 0x68, 0x21, 0xA2, 0xDA, 0x0F, 0xC9, 0x3E, 0x40};
        return hw_checked(x87hw_trig(kind, x, two_pi));
    }
#else
    if (((u >> 52) & 0x7FF) >= 1023 + 63) {
        int rneg;
        uint64_t ri = fprem1_big(ax, &rneg);
        U192 A;
        A.w[0] = 0;                                        /* ri * 2^67 = (ri << 3) * 2^64 */
        A.w[1] = ri << 3;
        A.w[2] = ri >> 61;
        n = reduce_pi66_A(A, &rr);
        neg ^= rneg && kind != 1;                          /* f(-|r|): sin, tan odd */
    } else {
        n = reduce_pi66(ax, &rr);
    }
    r = x87_trig_eval(kind, n, rr);
    return (neg && kind != 1) ? f80_neg(r) : r;                            /* sin, tan odd; cos even */
#endif
}

/* ================================================================================================ x87 dispatcher
** _cintrindisp2 0xC07EE0 (atan2, fmod) / _cintrindisp1 0xC07F1E (sinh, cosh, tanh): CW 0x133F (PC64, RC nearest)
** while the routine runs, operands classified with fxam (table 0xE15C8C), routine picked from the descriptor
** (atan2 0xE15C20, fmod 0xE15500, sinh 0xE168DA, cosh 0xE168FA, tanh 0xE1691A). The result stays in ST0 (extended)
** and the Lua wrapper stores it as a double. */
enum { CL_NUM = 0, CL_ZERO = 1, CL_INF = 2, CL_NAN = 3 };
static int cls(double x) {
    uint64_t u = f80_dbits(x);
    unsigned e = (unsigned)((u >> 52) & 0x7FF);
    if (e == 0x7FF) return (u & 0xFFFFFFFFFFFFFull) ? CL_NAN : CL_INF;
    if (e == 0 && !(u & 0xFFFFFFFFFFFFFull)) return CL_ZERO;
    return CL_NUM;
}
static double qnan_of(double x) { return f80_bitsd(f80_dbits(x) | 0x8000000000000ull); }
/* NaN operand(s) (routine 0xC0829D/0xC0829F/0xC082C7: faddp of the operands): the NaN, quieted; two NaNs -> the larger
** significand, equal significands -> negative only if both are (measured on the CPU) */
static double nan_pick(double a, double b) {
    uint64_t ua = f80_dbits(a), ub = f80_dbits(b), ma = (ua & 0xFFFFFFFFFFFFFull) | 0x8000000000000ull,
             mb = (ub & 0xFFFFFFFFFFFFFull) | 0x8000000000000ull;
    if (cls(a) == CL_NAN && cls(b) == CL_NAN) {
        if (ma != mb) return f80_bitsd(ma > mb ? (ua | 0x8000000000000ull) : (ub | 0x8000000000000ull));
        return f80_bitsd((ua & ub & 0x8000000000000000ull) | 0x7FF0000000000000ull | ma);
    }
    return qnan_of(cls(a) == CL_NAN ? a : b);
}
static double indef(void) { return f80_bitsd(0xFFF8000000000000ull); }     /* -1.#IND: invalid operation */

/* atan(|y| / |x|) for finite non-zero operands, to extended precision (fpatan) */
#ifdef CRT2008_X87_HW
static F80 fpatan_abs(double y, double x) {
    return hw_checked(x87hw_fpatan(f80_bitsd(f80_dbits(y) & ~0x8000000000000000ull),
                                   f80_bitsd(f80_dbits(x) & ~0x8000000000000000ull)));
}
#else
static F80 fpatan_abs(double y, double x) {
    uint64_t uy = f80_dbits(y) & ~0x8000000000000000ull, ux = f80_dbits(x) & ~0x8000000000000000ull;
    F80 fy = f80_from_d(f80_bitsd(uy)), fx = f80_from_d(f80_bitsd(ux)), r;
    int ey = fy.e, ex = fx.e, big = 0;
    DD a, b, t;
    /* both scaled to [1, 2) exactly; the ratio keeps its exponent outside the double-double */
    fy.e = 0;
    fx.e = 0;
    a = dd_d(f80_to_d(fy));
    b = dd_d(f80_to_d(fx));
    if (ey > ex || (ey == ex && a.hi > b.hi)) { DD tt = a; a = b; b = tt; big = 1; }   /* a / b < 1 */
    {
        int d = big ? ex - ey : ey - ex;                 /* ratio = (a / b) * 2^d, d <= 0 */
        DD q = dd_div(a, b);
        if (d < -60) {                                   /* atan(q) = q (1 - q^2/3 ...): q^2 < 2^-120 */
            if (!big) {
                r = dd_to_f80(q);
                r.e += d;
                return r;
            }
            t = d < -1000 ? DD_PI2 : dd_sub(DD_PI2, dd_muld(q, f80_bitsd((uint64_t)(1023 + d) << 52)));
        } else {
            q = dd_muld(q, f80_bitsd((uint64_t)(1023 + d) << 52));
            t = dd_atan01(q);
            if (big) t = dd_sub(DD_PI2, t);
        }
    }
    return dd_to_f80(t);
}
#endif

/* masked underflow of a dispatcher result (0xC0800A -> 0xC08035 -> _87except type 4): the value is scaled up by
** fscale, stored as a double (53-bit rounding), then denormalised by the CRT with the low bits dropped (truncation) */
static double underflow_result(F80 r) {
    F80 q = f80_round128(r.s, r.m, 0, r.e, 53);
    int keep = q.e + 1075;                               /* mantissa bits that fit above 2^-1074 */
    uint64_t m = q.m >> 11, s = (uint64_t)r.s << 63;     /* 53-bit integer mantissa, value m * 2^(q.e - 52) */
    if (crt2008_mut == 7) return f80_to_d(r);            /* mutation: plain rounding */
    if (keep <= 0) return f80_bitsd(s);
    return f80_bitsd(s | (m >> (53 - keep)));
}

double crt2008_atan2(double y, double x, unsigned cw) {
    int cy = cls(y), cx = cls(x), ys = (int)(f80_dbits(y) >> 63), xs = (int)(f80_dbits(x) >> 63);
    F80 r;
    double v;
    (void)cw;
    if (cy == CL_NAN || cx == CL_NAN) return nan_pick(y, x);
    if (cy == CL_NUM && cx == CL_NUM) {                  /* 0xC07E4C: fpatan(|y|, |x|), x < 0: pi - r, sign of y */
        r = fpatan_abs(y, x);
        if (xs) r = f80_sub(f80_const(0, 0xC90FDAA22168C235ull, 1), r, 64);   /* fldpi / fsubrp */
        if (ys) r = f80_neg(r);
        if (r.k == F80_NUM && r.e < -1022) return underflow_result(r);
        return f80_to_d(r);
    }
    if (cy == CL_INF && cx == CL_INF) return indef();    /* 0xC08306 */
    if (cx == CL_ZERO || cy == CL_INF) v = 1.5707963267948966;              /* 0xC07EC8: pi/2 */
    else v = xs ? 3.141592653589793 : 0.0;               /* 0xC07EA5: x < 0 (or -0) -> pi, else 0 */
    if (cy == CL_ZERO && cx == CL_ZERO) v = xs ? 3.141592653589793 : 0.0;
    return ys ? -v : v;
}

/* exact remainder with the sign of x (fprem loop) */
static double fmod_exact(double x, double y) {
    uint64_t ux = f80_dbits(x), uy = f80_dbits(y), sx = ux & 0x8000000000000000ull, i;
    int ex = (int)((ux >> 52) & 0x7FF), ey = (int)((uy >> 52) & 0x7FF);
    ux &= ~0x8000000000000000ull;
    uy &= ~0x8000000000000000ull;
    if (ux <= uy) {
        if (ux == uy) return f80_bitsd(sx);
        return x;
    }
    if (!ex) { for (i = ux << 12; !(i >> 63); ex--, i <<= 1) {} ux <<= -ex + 1; }
    else { ux &= 0xFFFFFFFFFFFFFull; ux |= 0x10000000000000ull; }
    if (!ey) { for (i = uy << 12; !(i >> 63); ey--, i <<= 1) {} uy <<= -ey + 1; }
    else { uy &= 0xFFFFFFFFFFFFFull; uy |= 0x10000000000000ull; }
    for (; ex > ey; ex--) {
        i = ux - uy;
        if (!(i >> 63)) {
            if (!i) return f80_bitsd(sx);
            ux = i;
        }
        ux <<= 1;
    }
    i = ux - uy;
    if (!(i >> 63)) {
        if (!i) return f80_bitsd(sx);
        ux = i;
    }
    for (; !(ux >> 52); ux <<= 1, ex--) {}
    if (ex > 0) { ux -= 0x10000000000000ull; ux |= (uint64_t)ex << 52; }
    else ux >>= -ex + 1;
    return f80_bitsd(ux | sx);
}

double crt2008_fmod(double x, double y, unsigned cw) {
    int cx = cls(x), cy = cls(y);
    (void)cw;
    if (cx == CL_NAN || cy == CL_NAN) return nan_pick(x, y);
    if (cx == CL_INF || cy == CL_ZERO || cy == CL_INF) return indef();      /* 0xC08306: invalid */
    if (cx == CL_ZERO) return 0.0;                       /* 0xC08264: fldz (+0 even for -0) */
    if (crt2008_mut == 6) {                              /* mutation: naive formula */
        double q = x / y;
        q = q < 0 ? -(double)(int64_t)-q : (double)(int64_t)q;
        return x - q * y;
    }
    return fmod_exact(x, y);
}

/* sinh / cosh / tanh: x87 code at PC64 (dispatcher CW 0x133F), every instruction emulated:
**   E (0xC189C8): t = x * fldl2e; n = frndint(t); f = t - n; g = f2xm1(|f|); f < 0: g = g / -(1 + g)  (0xC18A0B)
**                 n == 0 -> E = g (= e^x - 1, flag 0) else E = (g + 1) * 2^n (flag 1)
**   R (0xC18A0B): flag 1: 1 / E ; flag 0: E / -(1 + E)
**   sinh = (E - R) / 2 ; cosh = (E + R [+ 1 + 1 if flag 0]) / 2 ; tanh = (E - R) / (E + R [+1 +1]), |x| >= 19.06 -> +-1
** f2xm1: the real instruction (soft model: 2^a - 1 in double-double, rounded once to 64 bits). */
static F80 f80_one(void) { return f80_const(0, 0x8000000000000000ull, 0); }
#ifndef CRT2008_X87_HW
static DD f80_to_dd(F80 a) {                           /* exact: 64-bit significand = 53 + 11 bits */
    double hi, lo;
    if (a.k != F80_NUM) return dd_d(f80_to_d(a));
    hi = f80_to_d(f80_const(a.s, a.m & 0xFFFFFFFFFFFFF800ull, a.e));
    lo = f80_to_d(f80_sub(f80_const(a.s, a.m, a.e), f80_const(a.s, a.m & 0xFFFFFFFFFFFFF800ull, a.e), 64));
    return dd_make(hi, lo);
}
#endif
static F80 f80_rndint(F80 a) {                          /* frndint, RC nearest even */
    int fb;
    uint64_t mask, half, frac, m;
    if (a.k != F80_NUM || a.e >= 63) return a;
    if (a.e < -1) { F80 z = f80_const(a.s, 0, 0); z.k = F80_ZERO; return z; }
    fb = 63 - a.e;                                      /* fraction bits, 1..64 */
    if (fb == 64) {                                     /* 0.5 <= |a| < 1 */
        if (a.m > 0x8000000000000000ull) return f80_const(a.s, 0x8000000000000000ull, 0);
        { F80 z = f80_const(a.s, 0, 0); z.k = F80_ZERO; return z; }
    }
    mask = (1ull << fb) - 1;
    half = 1ull << (fb - 1);
    frac = a.m & mask;
    m = a.m & ~mask;
    if (frac > half || (frac == half && ((m >> fb) & 1))) {
        m += 1ull << fb;
        if (!m) return f80_const(a.s, 0x8000000000000000ull, a.e + 1);
    }
    if (!m) { F80 z = f80_const(a.s, 0, 0); z.k = F80_ZERO; return z; }
    return f80_const(a.s, m, a.e);
}
#ifdef CRT2008_X87_HW
static F80 f2xm1(F80 a) {                               /* 0 <= a <= 0.5 */
    if (a.k == F80_ZERO) return a;
    return hw_checked(x87hw_f2xm1(a));
}
#else
static F80 f2xm1(F80 a) {                               /* 0 <= a <= 0.5 */
    DD y, term, sum;
    int k;
    if (a.k == F80_ZERO) return a;
    if (a.e < -500) {                                   /* tiny: a ln2 (the next term is 2^-500 smaller); scaled so */
        F80 r;                                          /* the double-double does not underflow */
        a.e += 600;
        r = dd_to_f80(dd_mul(f80_to_dd(a), DD_LN2));
        r.e -= 600;
        return r;
    }
    y = dd_mul(f80_to_dd(a), DD_LN2);
    term = y;
    sum = y;
    for (k = 2; k < 26; k++) {
        term = dd_div(dd_mul(term, y), dd_d((double)k));
        sum = dd_add(sum, term);
    }
    return dd_to_f80(sum);
}
#endif
static F80 x87_E(F80 x, int *full) {
    const F80 L2E = f80_const(0, 0xB8AA3B295C17F0BCull, 0);       /* fldl2e, rounded to nearest */
    F80 t = f80_mul(x, L2E, 64), n = f80_rndint(t), f = f80_sub(t, n, 64), g;
    int fneg = f.k == F80_NUM && f.s;
    g = f2xm1(f80_abs(f));
    if (fneg) g = f80_div(g, f80_neg(f80_add(f80_one(), g, 64)), 64);
    if (n.k == F80_ZERO) { *full = 0; return g; }
    *full = 1;
    return f80_scale(f80_add(g, f80_one(), 64), n);
}
static F80 x87_R(F80 e, int full) {
    if (full) return f80_div(f80_one(), e, 64);
    return f80_div(e, f80_neg(f80_add(f80_one(), e, 64)), 64);
}
static F80 x87_D(F80 e, F80 r, int full) {              /* 0xC189F9: E + R, flag 0: + 1 + 1 */
    F80 s = f80_add(e, r, 64);
    if (!full) {
        s = f80_add(s, f80_one(), 64);
        s = f80_add(s, f80_one(), 64);
    }
    return s;
}
static double hyper(int kind, double x) {
    int c = cls(x), neg = (int)(f80_dbits(x) >> 63), full;
    double ax = neg ? -x : x;
    F80 fx, e, r, res;
    if (c == CL_NAN) return qnan_of(x);
    if (c == CL_ZERO) return kind == 1 ? 1.0 : x;
    if (c == CL_INF) return kind == 0 ? x : kind == 1 ? f80_bitsd(0x7FF0000000000000ull) : (neg ? -1.0 : 1.0);
    if (kind == 2 && ax >= 19.06154747) return neg ? -1.0 : 1.0;                /* limit 0xE168D0 */
    if (ax >= 22713.0) return kind == 0 && neg ? -f80_bitsd(0x7FF0000000000000ull) : f80_bitsd(0x7FF0000000000000ull);
    fx = f80_from_d(crt2008_mut == 9 ? x * 1.0000000000000002 : x);            /* mutation 9: input perturbed */
    e = x87_E(fx, &full);
    r = x87_R(e, full);
    if (kind == 0) res = f80_sub(e, r, 64);
    else if (kind == 1) res = x87_D(e, r, full);
    else return f80_to_d(f80_div(f80_sub(e, x87_R(e, full), 64), x87_D(e, r, full), 64));
    res.e -= 1;                                          /* fld1 / fchs / fscale: / 2 */
    return f80_to_d(res);
}

double crt2008_sinh(double x, unsigned cw) { (void)cw; return hyper(0, x); }
double crt2008_cosh(double x, unsigned cw) { (void)cw; return hyper(1, x); }
double crt2008_tanh(double x, unsigned cw) { (void)cw; return hyper(2, x); }

/* ================================================================================================ public: SSE2 ones */
double crt2008_sin(double x, unsigned cw) { return lifted_sin(x, 0, cw); }
double crt2008_cos(double x, unsigned cw) { return lifted_cos(x, 0, cw); }
double crt2008_tan(double x, unsigned cw) { return lifted_tan(x, 0, cw); }
double crt2008_asin(double x, unsigned cw) { return lifted_asin(x, 0, cw); }
double crt2008_acos(double x, unsigned cw) { return lifted_acos(x, 0, cw); }
double crt2008_atan(double x, unsigned cw) { return lifted_atan(x, 0, cw); }
double crt2008_exp(double x, unsigned cw) { return lifted_exp(x, 0, cw); }
double crt2008_log(double x, unsigned cw) { return lifted_log(x, 0, cw); }
double crt2008_log10(double x, unsigned cw) { return lifted_log10(x, 0, cw); }
double crt2008_pow(double x, double y, unsigned cw) { return lifted_pow(x, y, cw); }
