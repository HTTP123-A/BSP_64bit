/* S3/B4 lua_vm_x64 (09/12): see vm64_num.h. Portable C99 (+ fma); build with /fp:precise (no contraction). */
#include "vm64_num.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_M_X64) || defined(__x86_64__) || defined(_M_IX86) || defined(__i386__)
#include <emmintrin.h>
#define VM64_HAVE_SSE2 1
#endif

VM64_TLS int vm64_pc = 24;
int vm64_mut = 0;
/* mutations (harness self-test, must all be caught):
**  1 add plain double   2 mul plain double   3 div plain double   4 hashnum 5.1.5 (ltable.c)   5 d2i truncates
**  6 sqrt plain double  7 num2str = CRT %.14g   8 strtod = CRT strtod   9 fmtnum = CRT snprintf
** 10 mod without the intermediate PC rounding   11 deg/rad plain double (lmathlib.c)   12 sub plain double
** 13 unsigned -> double without the PC24 fadd   14 printf digits correctly rounded instead of the $I10_OUTPUT port
** 15 strtod digits correctly rounded instead of the __strgtold12/_ld12tod port
** 16 strtoul of the host CRT (negative overflow = ULONG_MAX) */

static uint64_t bits_of(double x) { uint64_t u; memcpy(&u, &x, 8); return u; }
static double dbl_of(uint64_t u) { double x; memcpy(&x, &u, 8); return x; }
static double pow2(int k) { return dbl_of((uint64_t)(k + 1023) << 52); }   /* -1022 <= k <= 1023 */

/* ---------------------------------------------------------------- rounding helpers
** rn24(hi, lo): hi = fl53(exact), lo = exact - hi (|lo| <= ulp53(hi)/2), hi NORMAL. Returns the exact value rounded
** once to a 24-bit significand (ties to even), which is what x87 PC24 produces; the double then holds it exactly.
** Only when the low 29 bits of hi are exactly the half point can lo change the decision. */
static double rn24(double hi, double lo) {
  uint64_t u = bits_of(hi);
  const uint64_t r = u & 0x1FFFFFFFull, half = 0x10000000ull;
  u &= ~0x1FFFFFFFull;
  if (r > half || (r == half && (lo != 0.0 ? ((lo > 0.0) == (hi > 0.0)) : ((u >> 29) & 1))))
    u += 0x20000000ull;                                  /* carry into the exponent is right (and -> inf at the top) */
  return dbl_of(u);
}

/* x87 store of r * 2^e (r normal, already rounded to the PC precision with an unbounded exponent): fstp qword rounds
** once more into the double range (denormal grid, ties to even) or overflows to inf. */
static double store_scaled(double r, int e) {
  if (e >= -1022 && e <= 1023) return r * pow2(e);
  if (e > 1023) return (r * pow2(1023)) * pow2(e - 1023 > 1023 ? 1023 : e - 1023);
  if (e + 1074 < -4) return r * 0.0;                     /* far below the smallest denormal: +-0 */
  {
    const double y = r * pow2(e + 1074);                 /* exact (normal range), units of 2^-1074 */
    const double n = nearbyint(y);                       /* ties to even = the store's rounding */
    return n * pow2(-1022) * pow2(-52);                  /* exact */
  }
}

/* ---------------------------------------------------------------- the x87 operations */
/* s = fl53(a + b) computed by the caller with the SAME operation as the x87 (a - b for fsub: a NaN keeps its sign) */
static double add24(double a, double b, double s) {
  {
    const uint64_t e = (bits_of(s) >> 52) & 0x7FF;
    if (e == 0x7FF || s == 0.0) return s;
    if (e == 0) return rn24(s * 0x1p200, 0.0) * 0x1p-200;   /* exact sum; rounding to 24 bits stays on the 2^-1074 grid */
    {
      const double bb = s - a, err = (a - (s - bb)) + (b - bb);  /* TwoSum */
      return rn24(s, err);
    }
  }
}

double vm64_add(double a, double b) {
  const double s = a + b;
  if (vm64_pc != 24 || vm64_mut == 1) return s;          /* PC53: = IEEE add (a sum in the denormal range is exact) */
  return add24(a, b, s);
}

double vm64_sub(double a, double b) {
  const double s = a - b;
  if (vm64_pc != 24 || vm64_mut == 12) return s;
  return add24(a, -b, s);
}

/* fast path needs the fma error term / remainder to stay normal: |p| and |a| >= 2^-960; else rescale with frexp and
** let store_scaled do the x87 store rounding (denormal results, underflow to 0). */
double vm64_mul(double a, double b) {
  const double p = a * b;
  if (vm64_mut == 2 && vm64_pc == 24) return p;
  if (!isfinite(p) || a == 0.0 || b == 0.0) return p;
  if (fabs(p) >= 0x1p-960) return vm64_pc == 24 ? rn24(p, fma(a, b, -p)) : p;
  {
    int ea, eb;
    const double ma = frexp(a, &ea), mb = frexp(b, &eb), q = ma * mb;   /* exact error below: q in [0.25, 1) */
    const double r = vm64_pc == 24 ? rn24(q, fma(ma, mb, -q)) : q;
    return store_scaled(r, ea + eb);
  }
}

double vm64_div(double a, double b) {
  const double q = a / b;
  if (vm64_mut == 3 && vm64_pc == 24) return q;
  if (!isfinite(q) || a == 0.0 || !isfinite(b)) return q;
  if (fabs(q) >= 0x1p-960 && fabs(a) >= 0x1p-960) return vm64_pc == 24 ? rn24(q, fma(-q, b, a)) : q;
  {
    int ea, eb;
    const double ma = frexp(a, &ea), mb = frexp(b, &eb), q2 = ma / mb;  /* q2 in (0.5, 2) */
    const double r = vm64_pc == 24 ? rn24(q2, fma(-q2, mb, ma)) : q2;
    return store_scaled(r, ea - eb);
  }
}

/* OP_MOD 0xA6E2D9: fdivp, store (argument of the CRT floor), floor, fmul, fsubr, store. The quotient is stored to a
** double; the product f*b stays in ST0, rounded to the PC precision but with the 15-bit x87 exponent (no overflow, no
** denormal), then a - product is rounded to the PC precision once more and stored. */
static double rnpc(double hi, double lo) { return vm64_pc == 24 ? rn24(hi, lo) : hi; }
static int ilogb_(double x) { int e; frexp(x, &e); return e; }   /* |x| in [2^(e-1), 2^e) */

double vm64_mod(double a, double b) {
  const double f = floor(vm64_div(a, b));
  if (vm64_mut == 10) return vm64_sub(a, vm64_mul(f, b));   /* mutation: product stored to a double */
  if (!isfinite(a) || !isfinite(b) || !isfinite(f) || f == 0.0) return vm64_sub(a, f * b);
  {
    int ef, eb;
    const double mf = frexp(f, &ef), mb = frexp(b, &eb), m = mf * mb;
    const double P = rnpc(m, fma(mf, mb, -m));         /* product = P * 2^E, P normal in [0.25, 1] */
    const int E = ef + eb;
    if (a == 0.0) return store_scaled(-P, E);           /* a - P: exact, a = +-0 (f == 0 handled above) */
    {
      const int ea = ilogb_(a), top = ea > E ? ea : E;
      if (ea - E > 200) return store_scaled(rnpc(ldexp(a, -ea), -P * 0x1p-300), ea);   /* P only breaks ties */
      if (E - ea > 200) return store_scaled(-P, E);     /* P already rounded; a below half an ulp */
      {
        const int s = -top;                              /* scaled: larger operand ~1, smaller >= 2^-201 (exact) */
        const double as = ldexp(a, s), ps = P * pow2(E + s);
        const double hi = as - ps, bb = hi - as, err = (as - (hi - bb)) + (-ps - bb);   /* TwoSum */
        if (hi == 0.0) return 0.0;                        /* x87 x - x = +0 (round to nearest) */
        {
          const int eh = ilogb_(hi);
          return store_scaled(rnpc(hi * pow2(-eh), err * pow2(-eh)), eh - s);
        }
      }
    }
  }
}

double vm64_pow(double a, double b) { return pow(a, b); }   /* CRT SSE2 pow in the exe; host pow here (see REPORT) */

double vm64_sqrt(double a) {
  const double s = sqrt(a);
  if (vm64_pc != 24 || vm64_mut == 6 || !(a > 0.0) || !isfinite(a)) return s;
  if (a < 0x1p-900) return vm64_sqrt(a * 0x1p200) * 0x1p-100;   /* exact rescale (even power) */
  return rn24(s, fma(-s, s, a));                         /* sign of a - s*s decides the midpoint case */
}

int vm64_d2i(double d) {                                 /* fld / fistp dword with RC = nearest */
  if (vm64_mut == 5) return (d >= -2147483648.0 && d < 2147483648.0) ? (int)d : INT_MIN;
#ifdef VM64_HAVE_SSE2
  return _mm_cvtsd_si32(_mm_set_sd(d));                  /* cvtsd2si: MXCSR nearest, invalid -> 0x80000000 = fistp */
#else
  {
    const double r = nearbyint(d);
    return (r >= -2147483648.0 && r <= 2147483647.0) ? (int)r : INT_MIN;
  }
#endif
}

double vm64_u2d(uint32_t u) {                       /* luaO_str2d 0xA6BB6A: fild dword / jge / fadd [0xD57DA0] */
  const double v = (double)(int)(unsigned int)u;
  if ((int)(unsigned int)u >= 0 || vm64_mut == 13) return (double)(unsigned int)u;
  return vm64_add(v, 4294967296.0);
}

double vm64_frexp(double x, int *e) {                    /* CRT frexp 0xBFEF3B (C code, probed in Unicorn) */
  if (x == 0.0) { *e = 0; return 0.0; }
  if (isnan(x)) { *e = -1; return x; }
  if (isinf(x)) { *e = -1; return dbl_of(0xFFF8000000000000ull); }
  return frexp(x, e);
}

/* ---------------------------------------------------------------- MSVC 2008 printf of doubles
** _fltout2: sign, decpt and a digit string: 17 significant digits ($I10_OUTPUT), or "1#INF" "1#IND" "1#QNAN" "1#SNAN"
** with decpt 1. _fptostr: takes n characters (then '0's), rounds half-up on the CHARACTER after them (so "1#INF" at
** 3 digits gives "1#J"), a carry out of the first digit raises decpt. Then _cftoe / _cftof / _cftog lay it out. */
typedef struct { int neg, decpt; char m[24]; } Flt;

/* ---- $I10_OUTPUT 0xC2BE39 (with __dtold 0xC271C1, __multtenpow12 and __ld12mul inlined), ported from the exe's
** machine code. It scales the 80-bit value by 10^-r with a TRUNCATED 96-bit multiply (only the upper partial
** products), so digits past ~17 are not those of the exact value: "%.17g" of 38.2752532958984375 gives
** ...437 (exe) where a correctly rounded printf gives ...438. _LDBL12 = u16 xt | u32 manlo | u32 manhi | u16 exp. */
#include "vm64_i10tab.h"
typedef unsigned char L12[12];
static unsigned rd16(const unsigned char *p) { return (unsigned)p[0] | (unsigned)p[1] << 8; }
static uint32_t rd32(const unsigned char *p) { uint32_t v; memcpy(&v, p, 4); return v; }
static void wr16(unsigned char *p, unsigned v) { p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); }
static void wr32(unsigned char *p, uint32_t v) { memcpy(p, &v, 4); }
static void shl96(unsigned char *p) {
  const uint32_t a = rd32(p), b = rd32(p + 4), c = rd32(p + 8);
  wr32(p, a << 1); wr32(p + 4, b << 1 | a >> 31); wr32(p + 8, c << 1 | b >> 31);
}
static void shr96(unsigned char *p) {
  const uint32_t a = rd32(p), b = rd32(p + 4), c = rd32(p + 8);
  wr32(p, a >> 1 | b << 31); wr32(p + 4, b >> 1 | c << 31); wr32(p + 8, c >> 1);
}
static void put_inf12(unsigned char *px, unsigned sign) {
  wr32(px, 0); wr32(px + 4, 0); wr32(px + 8, sign ? 0xFFFF8000u : 0x7FFF8000u);
}

static void ld12mul(unsigned char *px, const unsigned char *py) {
  unsigned char t[16];                                   /* 96-bit product + room for the exe's stray carry */
  unsigned ex = rd16(px + 10), ey = rd16(py + 10);
  const unsigned sign = (ex ^ ey) & 0x8000;
  unsigned es;
  int i, k, sticky = 0;
  memset(t, 0, sizeof t);
  ex &= 0x7FFF; ey &= 0x7FFF;
  es = (ex + ey) & 0xFFFF;
  if (ex >= 0x7FFF || ey >= 0x7FFF || es > 0xBFFD) { put_inf12(px, sign); return; }
  if (es <= 0x3FBF) { memset(px, 0, 12); return; }
  if (ex == 0) {
    es++;
    if ((rd32(px + 8) & 0x7FFFFFFF) == 0 && rd32(px + 4) == 0 && rd32(px) == 0) { wr16(px + 10, 0); return; }
  }
  if (ey == 0) {
    es++;
    if ((rd32(py + 8) & 0x7FFFFFFF) == 0 && rd32(py + 4) == 0 && rd32(py) == 0) { memset(px, 0, 12); return; }
  }
  for (i = 0; i < 5; i++)
    for (k = 0; k < 5 - i; k++) {
      const uint32_t prod = (uint32_t)rd16(px + 2 * i + 2 * k) * rd16(py + 8 - 2 * k);
      const uint32_t r = rd32(t + 2 * i), s = r + prod;
      wr32(t + 2 * i, s);
      if (s < r || s < prod) wr16(t + 2 * i + 4, rd16(t + 2 * i + 4) + 1);   /* 16-bit increment, no further carry */
    }
  es = (es + 0xC002) & 0xFFFF;
  while ((int16_t)es > 0 && !(rd32(t + 8) & 0x80000000u)) { shl96(t); es = (es - 1) & 0xFFFF; }
  if ((int16_t)es <= 0) {
    es = (es - 1) & 0xFFFF;
    if ((int16_t)es < 0) {
      unsigned n = (-(int)es) & 0xFFFF;
      es = (es + n) & 0xFFFF;
      while (n--) { if (t[0] & 1) sticky++; shr96(t); }
      if (sticky) t[0] |= 1;
    }
  }
  if (rd16(t) > 0x8000 || (rd32(t) & 0x1FFFF) == 0x18000) {
    if (rd32(t + 2) == 0xFFFFFFFFu) {
      wr32(t + 2, 0);
      if (rd32(t + 6) == 0xFFFFFFFFu) {
        wr32(t + 6, 0);
        if (rd16(t + 10) == 0xFFFF) { wr16(t + 10, 0x8000); es = (es + 1) & 0xFFFF; }
        else wr16(t + 10, rd16(t + 10) + 1);
      } else wr32(t + 6, rd32(t + 6) + 1);
    } else wr32(t + 2, rd32(t + 2) + 1);
  }
  if (es >= 0x7FFF) { put_inf12(px, sign); return; }
  wr16(px, rd16(t + 2)); wr32(px + 2, rd32(t + 4)); wr32(px + 6, rd32(t + 8)); wr16(px + 10, es | sign);
}

/* x finite, nonzero. ndigits: 17 for _fltout2. Fills f->m (stripped digits) and f->decpt. */
static void i10_output(double x, int ndigits, Flt *f) {
  static const unsigned char one_tenth[12] = {0xCC,0xCC,0xCC,0xCC,0xCC,0xCC,0xCC,0xCC,0xCC,0xCC,0xFB,0x3F};
  const uint64_t u = bits_of(x);
  uint32_t manhi = (uint32_t)(u >> 32) & 0xFFFFF, manlo = (uint32_t)u, msb = 0x80000000u;
  unsigned dexp = (unsigned)(u >> 52) & 0x7FF, expn;
  L12 ld;
  int ir, pw, j, len;
  char man[24], *p, *q;
  /* __dtold */
  if (dexp == 0) { expn = 0x3C01; msb = 0; } else expn = dexp + 0x3C00;
  manhi = manhi << 11 | manlo >> 21 | msb; manlo <<= 11;
  while (!(manhi & 0x80000000u)) { manhi = manhi << 1 | manlo >> 31; manlo <<= 1; expn = (expn - 1) & 0xFFFF; }
  /* decimal exponent estimate */
  ir = (int16_t)(((int32_t)(expn * 0x4D10) + (int32_t)(((expn >> 8) + 2 * (manhi >> 24)) * 0x4D) - 0x134312F4) >> 16);
  wr16(ld, 0); wr32(ld + 2, manlo); wr32(ld + 6, manhi); wr16(ld + 10, expn);
  /* __multtenpow12(&ld, -ir, 1) */
  pw = -ir;
  if (pw != 0) {
    const unsigned char (*tab)[12] = pw > 0 ? i10_pos : i10_neg;
    int g = 0;
    if (pw < 0) pw = -pw;
    for (; pw; g++, pw >>= 3) {
      const int last3 = pw & 7;
      if (last3) {
        L12 un;
        const unsigned char *py = tab[7 * g + last3 - 1];
        if (rd16(py) >= 0x8000) { memcpy(un, py, 12); wr32(un + 2, rd32(un + 2) - 1); py = un; }   /* "unround" */
        ld12mul(ld, py);
      }
    }
  }
  if (rd16(ld + 10) >= 0x3FFF) { ir++; ld12mul(ld, one_tenth); }
  if (ndigits > 21) ndigits = 21;
  {
    const int ub = (int)rd16(ld + 10) - 0x3FFE;
    wr16(ld + 10, 0);
    for (j = 0; j < 8; j++) shl96(ld);
    if (ub < 0) { int n = (-ub) & 0xFF; while (n-- > 0) shr96(ld); }
  }
  for (j = 0; j <= ndigits; j++) {                       /* ndigits + 1 digits: digit = ld * 10 >> 88 */
    L12 tmp;
    uint32_t a0, a1, a2, b0, b1, b2, s0, s1, c0, c1;
    memcpy(tmp, ld, 12);
    shl96(ld); shl96(ld);
    a0 = rd32(ld); a1 = rd32(ld + 4); a2 = rd32(ld + 8);
    b0 = rd32(tmp); b1 = rd32(tmp + 4); b2 = rd32(tmp + 8);
    s0 = a0 + b0; c0 = s0 < a0;
    s1 = a1 + b1; c1 = s1 < a1; s1 += c0; c1 |= (c0 && s1 == 0);
    wr32(ld, s0); wr32(ld + 4, s1); wr32(ld + 8, a2 + b2 + c1);
    shl96(ld);
    man[j] = (char)(ld[11] + '0');
    ld[11] = 0;
  }
  q = man + ndigits - 1;                                 /* last kept digit; man[ndigits] decides */
  if (man[ndigits] >= '5') {
    for (; q >= man && *q == '9'; q--) *q = '0';
    if (q < man) { q++; ir++; }
    (*q)++;
  } else {
    for (; q >= man && *q == '0'; q--) ;
    if (q < man) { strcpy(f->m, "0"); f->decpt = 0; return; }
  }
  len = (int)(q - man) + 1;
  memcpy(f->m, man, len); f->m[len] = 0;
  f->decpt = ir;
  (void)p;
}

static void fltout(double x, Flt *f) {
  const uint64_t u = bits_of(x);
  f->neg = (int)(u >> 63);
  if (((u >> 52) & 0x7FF) == 0x7FF) {
    const char *s = (u & 0xFFFFFFFFFFFFFull) == 0 ? "1#INF"
                  : u == 0xFFF8000000000000ull ? "1#IND"
                  : (u & 0x8000000000000ull) ? "1#QNAN" : "1#SNAN";
    strcpy(f->m, s);
    f->decpt = 1;
    return;
  }
  if (x == 0.0) { strcpy(f->m, "0"); f->decpt = 0; return; }
  if (vm64_mut != 14) { i10_output(x, 17, f); return; }
  {
    char t[40];
    int i;
    snprintf(t, sizeof t, "%.16e", fabs(x));              /* correctly rounded 17 digits: d.dddddddddddddddde+XX */
    f->m[0] = t[0];
    memcpy(f->m + 1, t + 2, 16);
    f->m[17] = 0;
    for (i = 17; i > 1 && f->m[i - 1] == '0'; --i) f->m[i - 1] = 0;
    f->decpt = atoi(strchr(t, 'e') + 1) + 1;
  }
}

/* out must hold max(n,0) + 2 chars. */
static void fptostr(char *out, int n, Flt *f) {
  char *p = out;
  const char *m = f->m;
  *p++ = '0';
  while (n > 0) { *p++ = *m ? *m++ : '0'; n--; }
  *p = 0;
  if (n >= 0 && *m >= '5') {
    p--;
    while (*p == '9') *p-- = '0';
    *p += 1;
  }
  if (*out == '1') f->decpt++;
  else memmove(out, out + 1, strlen(out + 1) + 1);
}

#define FMT_MAX 512

static int put_e(char *o, const char *d, int ndec, int caps, int alt, int expo) {
  int k = 0;
  o[k++] = d[0];
  if (ndec > 0 || alt) o[k++] = '.';
  if (ndec > 0) { memcpy(o + k, d + 1, (size_t)ndec); k += ndec; }
  o[k++] = caps ? 'E' : 'e';
  o[k++] = expo < 0 ? '-' : '+';
  if (expo < 0) expo = -expo;
  o[k++] = (char)('0' + expo / 100);
  o[k++] = (char)('0' + expo / 10 % 10);
  o[k++] = (char)('0' + expo % 10);
  o[k] = 0;
  return k;
}

/* d = digits for decpt (count = decpt + ndec when decpt > 0) */
static int put_f(char *o, const char *d, int decpt, int ndec, int alt) {
  int k = 0, i, dl = (int)strlen(d), di = 0;
  if (decpt <= 0) o[k++] = '0';
  else for (i = 0; i < decpt; ++i) o[k++] = di < dl ? d[di++] : '0';
  if (ndec > 0 || alt) o[k++] = '.';
  if (ndec > 0) {
    int z = decpt < 0 ? (-decpt < ndec ? -decpt : ndec) : 0;
    for (i = 0; i < z; ++i) o[k++] = '0';
    for (i = z; i < ndec; ++i) o[k++] = di < dl ? d[di++] : '0';
  }
  o[k] = 0;
  return k;
}

static void cropzeros(char *s) {
  char *p = strchr(s, '.'), *stop;
  if (!p) return;
  p++;
  while (*p && *p != 'e' && *p != 'E') p++;
  stop = p--;
  while (*p == '0') p--;
  if (*p == '.') p--;
  memmove(p + 1, stop, strlen(stop) + 1);
}

/* body of one conversion (no sign), into o; returns length */
static int conv(char *o, char c, int prec, int alt, Flt *f) {
  char d[FMT_MAX + 64];
  const int caps = (c == 'E' || c == 'G');
  if (prec > FMT_MAX) prec = FMT_MAX;
  if (c == 'e' || c == 'E') {
    const int z = f->m[0] == '0';
    fptostr(d, prec + 1, f);
    return put_e(o, d, prec, caps, alt, z ? 0 : f->decpt - 1);
  }
  if (c == 'f') {
    fptostr(d, prec + f->decpt, f);
    return put_f(o, d, f->decpt, prec, alt);
  }
  {   /* g / G */
    int P = prec == 0 ? 1 : prec, X, n;
    const int z = f->m[0] == '0';
    fptostr(d, P, f);
    d[P] = 0;                                            /* round expansion: drop the extra digit */
    X = f->decpt - 1;                                    /* zero: decpt 0 -> "%#g" gives 0.000000 like the exe */
    if (!z && (X < -4 || X >= P)) n = put_e(o, d, P - 1, caps, alt, X);
    else n = put_f(o, d, f->decpt, P - 1 - X, alt);
    if (!alt) { cropzeros(o); n = (int)strlen(o); }
    return n;
  }
}

int vm64_fmtnum(char *buf, size_t size, const char *form, double x) {
  int left = 0, plus = 0, space = 0, alt = 0, zero = 0, width = 0, prec = -1, n, pad;
  const char *p = form;
  char body[FMT_MAX + 80], c;
  char sign = 0;
  Flt f;
  if (vm64_mut == 9) return snprintf(buf, size, form, x);
  if (*p == '%') p++;
  for (;; p++) {
    if (*p == '-') left = 1; else if (*p == '+') plus = 1; else if (*p == ' ') space = 1;
    else if (*p == '#') alt = 1; else if (*p == '0') zero = 1; else break;
  }
  while (isdigit((unsigned char)*p)) width = width * 10 + (*p++ - '0');
  if (*p == '.') { p++; prec = 0; while (isdigit((unsigned char)*p)) prec = prec * 10 + (*p++ - '0'); }
  c = *p;
  if (prec < 0) prec = 6;
  fltout(x, &f);
  n = conv(body, c, prec, alt, &f);
  if (f.neg) sign = '-'; else if (plus) sign = '+'; else if (space) sign = ' ';
  pad = width - n - (sign != 0);
  if (pad < 0) pad = 0;
  {
    char out[FMT_MAX + 200];
    int k = 0, i;
    if (!left && !zero) for (i = 0; i < pad; ++i) out[k++] = ' ';
    if (sign) out[k++] = sign;
    if (!left && zero) for (i = 0; i < pad; ++i) out[k++] = '0';
    memcpy(out + k, body, (size_t)n); k += n;
    if (left) for (i = 0; i < pad; ++i) out[k++] = ' ';
    out[k] = 0;
    if (size) { strncpy(buf, out, size - 1); buf[size - 1] = 0; }
    return k;
  }
}

int vm64_num2str(char *buf, double x) {                 /* LUAI_MAXNUMBER2STR = 32 */
  if (vm64_mut == 7) return sprintf(buf, "%.14g", x);
  return vm64_fmtnum(buf, 32, "%.14g", x);
}

/* ---------------------------------------------------------------- MSVC 2008 strtod
** [space][sign](digits[.digits]|.digits)[(e|E|d|D)[sign]digits]; no hex, no inf/nan. The number is converted the
** way the exe's CRT does it (strtod 0xC0373C -> _fltin2 0xC13A3F -> __strgtold12 0xC140DD, __mtold12 0xC29F92,
** _ld12tod 0xC293DF), ported from the machine code:
**  - at most 25 significant digits are kept; with more than 24 the 24th digit is incremented when IT is >= 5 (CRT
**    bug) and the 25th is dropped; the digits become an exact 80-bit integer (__mtold12);
**  - scaling by 10^e uses the truncated 96-bit multiply of $I10_OUTPUT (with "unround"), after clearing the low 16
**    mantissa bits;
**  - _ld12cvt rounds to 53 bits UP only when the round bit and some lower bit are set (an exact half rounds DOWN);
**    a denormal result is rounded to 53 bits and then shifted, so its last bit is truncated;
**  - overflow -> +-HUGE_VAL, underflow to zero -> +0.0 (sign lost). */
static int msvc_space(int ch) { return ch == ' ' || (ch >= 9 && ch <= 13); }

/* MSVC 2008 strtoul (strtoxl): on overflow the value saturates to ULONG_MAX and a '-' sign is applied AFTERWARDS, so
** "-100000000" in base 16 gives 1. The Universal CRT returns ULONG_MAX there. Everything else is the same.
** Used by tonumber(s, base) and by the 0x... branch of luaO_str2d. */
/* LP64 (23.12): unsigned long of MSVC = 32 bits; Linux strtoul is 64-bit and gave 4294967296 for "100000000" (base 16) where Windows
** saturates at 4294967295 (then vm64_u2d made it 0). Parsed with strtoull, saturated at 32 bits here: the same numbers on both. */
uint32_t vm64_strtoul(const char *s, char **endptr, int base) {
  const char *p = s;
  unsigned long long r, magnitude;
  int neg, overflow;
  while (msvc_space((unsigned char)*p)) p++;
  neg = *p == '-';
  errno = 0;
  r = strtoull(s, endptr, base);              /* the C library applies a '-' (mod 2^64) */
  magnitude = neg ? 0ull - r : r;
  overflow = errno == ERANGE || magnitude > 0xFFFFFFFFull;
  errno = overflow ? ERANGE : 0;
  if (overflow) return (neg && vm64_mut != 16) ? 1u : 0xFFFFFFFFu;
  return neg ? 0u - (uint32_t)magnitude : (uint32_t)magnitude;
}

static void shr_man(uint32_t *m, int n) {              /* 3-word mantissa, m[0] most significant */
  const int ws = n / 32, bs = n % 32;
  int i;
  uint32_t carry = 0;
  if (bs)
    for (i = 0; i < 3; i++) { const uint32_t lo = m[i] & ~(0xFFFFFFFFu << bs); m[i] = m[i] >> bs | carry; carry = lo << (32 - bs); }
  for (i = 2; i >= 0; i--) m[i] = i >= ws ? m[i - ws] : 0;
}

/* _RoundMan(man, 53): -> 1 on a carry out of the top word */
static int round_man(uint32_t *m) {
  int carry = 0, i;
  if ((m[1] & (1u << 10)) && ((m[1] & 0x3FFu) || m[2])) {
    uint32_t s = m[1] + (1u << 11);
    const int c = s < m[1];
    m[1] = s;
    if (c) { m[0]++; carry = m[0] == 0; }
  }
  m[1] &= 0xFFFFFFFFu << 10;                             /* the round bit itself is kept (shifted out later) */
  for (i = 2; i < 3; i++) m[i] = 0;
  return carry;
}

/* -> 0 ok, 1 overflow, 2 underflow */
static int ld12tod(const unsigned char *ld, double *d) {
  const unsigned ew = rd16(ld + 10);
  const uint32_t sign = (ew & 0x8000) ? 0x80000000u : 0;
  int e = (int)(ew & 0x7FFF) - 0x3FFF, st = 0;
  uint32_t m[3], sv[3], bexp = 0;
  m[0] = rd32(ld + 6); m[1] = rd32(ld + 2); m[2] = rd16(ld) << 16;
  if (e == -0x3FFF) {
    if (m[0] | m[1] | m[2]) { m[0] = m[1] = m[2] = 0; st = 2; }
  } else {
    const int e0 = e;
    memcpy(sv, m, sizeof m);
    if (round_man(m)) e++;
    if (e < -1023 - 53) { m[0] = m[1] = m[2] = 0; st = 2; }
    else if (e <= -1023) {
      memcpy(m, sv, sizeof m);
      shr_man(m, -1023 - e0);
      round_man(m);
      shr_man(m, 12);
      st = 2;
    } else if (e >= 1024) {
      m[0] = 0x80000000u; m[1] = m[2] = 0;
      shr_man(m, 11);
      bexp = 1024 + 1023;
      st = 1;
    } else {
      bexp = (uint32_t)(e + 1023);
      m[0] &= 0x7FFFFFFFu;
      shr_man(m, 11);
    }
  }
  *d = dbl_of((uint64_t)(bexp << 20 | sign | m[0]) << 32 | m[1]);
  return st;
}

static double crt_strtod(const char *p, const char *mend) {
  unsigned char man[25];
  int neg = 0, nd = 0, dexp = 0, ev = 0, eneg = 0, e, st;
  uint32_t w[3] = {0, 0, 0};
  unsigned ex = 0x404E;
  L12 ld;
  double d;
  if (*p == '+' || *p == '-') neg = *p++ == '-';
  while (*p == '0') p++;
  for (; *p >= '0' && *p <= '9'; p++) { if (nd < 25) man[nd++] = (unsigned char)(*p - '0'); else dexp++; }
  if (*p == '.') {
    p++;
    if (nd == 0) for (; *p == '0'; p++) dexp--;
    for (; *p >= '0' && *p <= '9'; p++) if (nd < 25) { man[nd++] = (unsigned char)(*p - '0'); dexp--; }
  }
  if (p < mend) {                                        /* exponent (validated by the caller) */
    p++;
    if (*p == '+' || *p == '-') eneg = *p++ == '-';
    for (; p < mend; p++) { ev = ev * 10 + (*p - '0'); if (ev > 5200) { ev = 5201; break; } }
  }
  if (nd == 0) return neg ? -0.0 : 0.0;
  if (nd > 24) { if (man[23] >= 5) man[23]++; nd = 24; dexp++; }
  while (man[nd - 1] == 0) { nd--; dexp++; }
  {                                                      /* __mtold12: exact w = w * 10 + digit, normalize */
    int i;
    for (i = 0; i < nd; i++) {
      const uint64_t a0 = (uint64_t)w[0] * 10 + man[i];
      const uint64_t a1 = (uint64_t)w[1] * 10 + (a0 >> 32);
      w[2] = w[2] * 10 + (uint32_t)(a1 >> 32); w[1] = (uint32_t)a1; w[0] = (uint32_t)a0;
    }
    while (w[2] == 0) { w[2] = w[1] >> 16; w[1] = w[1] << 16 | w[0] >> 16; w[0] <<= 16; ex -= 16; }
    while (!(w[2] & 0x8000)) { w[2] = w[2] << 1 | w[1] >> 31; w[1] = w[1] << 1 | w[0] >> 31; w[0] <<= 1; ex--; }
    wr32(ld, w[0]); wr32(ld + 4, w[1]); wr32(ld + 8, w[2]); wr16(ld + 10, ex);
  }
  e = (eneg ? -ev : ev) + dexp;
  if (e > 5200) return neg ? -HUGE_VAL : HUGE_VAL;
  if (e < -5200) return 0.0;
  if (e != 0) {                                          /* inlined __multtenpow12(&ld, e, 0) */
    const unsigned char (*tab)[12] = e > 0 ? i10_pos : i10_neg;
    int pw = e > 0 ? e : -e, g;
    wr16(ld, 0);
    for (g = 0; pw; g++, pw >>= 3) {
      const int last3 = pw & 7;
      if (last3) {
        L12 un;
        const unsigned char *py = tab[7 * g + last3 - 1];
        if (rd16(py) >= 0x8000) { memcpy(un, py, 12); wr32(un + 2, rd32(un + 2) - 1); py = un; }
        ld12mul(ld, py);
      }
    }
  }
  if (neg) wr16(ld + 10, rd16(ld + 10) | 0x8000);
  st = ld12tod(ld, &d);
  if (st == 1) return neg ? -HUGE_VAL : HUGE_VAL;
  if (st == 2 && d == 0.0) return 0.0;
  return d;
}

double vm64_strtod(const char *s, char **endptr) {
  const char *p = s, *start, *mend;
  int nd = 0;
  if (vm64_mut == 8) return strtod(s, endptr);
  while (msvc_space((unsigned char)*p)) p++;
  start = p;
  if (*p == '+' || *p == '-') p++;
  while (*p >= '0' && *p <= '9') { p++; nd++; }
  if (*p == '.') { p++; while (*p >= '0' && *p <= '9') { p++; nd++; } }
  if (nd == 0) { if (endptr) *endptr = (char *)s; return 0.0; }
  mend = p;
  if (*p == 'e' || *p == 'E' || *p == 'd' || *p == 'D') {
    const char *q = p + 1;
    if (*q == '+' || *q == '-') q++;
    if (*q >= '0' && *q <= '9') { while (*q >= '0' && *q <= '9') q++; mend = q; }
  }
  if (endptr) *endptr = (char *)mend;
  if (vm64_mut != 15) return crt_strtod(start, mend);
  {                                                      /* mutation 15: host strtod (correctly rounded) */
    char small[128], *b = small;
    const size_t len = (size_t)(mend - start);
    size_t i;
    double r;
    if (len + 1 > sizeof small) b = (char *)malloc(len + 1);
    if (!b) return 0.0;
    for (i = 0; i < len; ++i) b[i] = (start[i] == 'd' || start[i] == 'D') ? 'e' : start[i];
    b[len] = 0;
    r = strtod(b, NULL);
    if (b != small) free(b);
    return r;
  }
}
