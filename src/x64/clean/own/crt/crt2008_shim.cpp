// crt2008_shim.cpp (B17 CRT, claude2 09/12/2026): see ..\include\crt2008_shim.h. Builds for x86 and x64, /W4 /WX,
// /fp:precise (no FMA contraction, no x87 code on x86 with /arch:SSE2).
// Semantics follow the MSVC 2008 CRT the exe links (release build, "C" locale); invalid-parameter paths (NULL pointers,
// bad radix...) are NOT reproduced: the exe calls _invalid_parameter_noinfo -> Watson -> process exit there.
#include "crt2008_shim.h"
#include <atomic>
#include <cmath>
#include <cstring>
#include <climits>
#include <cwchar>
#include <cstdlib>
#include <cstdio>

extern "C" {
double crt2008_sin(double x, unsigned cw);
double crt2008_cos(double x, unsigned cw);
double crt2008_tan(double x, unsigned cw);
double crt2008_asin(double x, unsigned cw);
double crt2008_acos(double x, unsigned cw);
double crt2008_atan(double x, unsigned cw);
double crt2008_atan2(double y, double x, unsigned cw);
double crt2008_exp(double x, unsigned cw);
double crt2008_log(double x, unsigned cw);
double crt2008_log10(double x, unsigned cw);
double crt2008_pow(double x, double y, unsigned cw);
double crt2008_sinh(double x, unsigned cw);
double crt2008_cosh(double x, unsigned cw);
double crt2008_tanh(double x, unsigned cw);
double crt2008_fmod(double x, double y, unsigned cw);
}

namespace crt2008 {
#include "crt2008_tables.inc"

int g_mut = 0;
static std::atomic<uint32_t> g_mask{CRT2008_SHIM_DEFAULT_MASK};
uint32_t Mask() { return g_mask.load(std::memory_order_relaxed); }
void SetMask(uint32_t m) { g_mask.store(m, std::memory_order_relaxed); }

static thread_local int t_pc = 53;
void SetThreadPC(int bits) { t_pc = bits == 24 ? 24 : 53; }
int ThreadPC() { return t_pc; }
static unsigned Cw() { return t_pc == 24 ? 0x007Fu : 0x027Fu; }

static uint64_t Bits(double d) { uint64_t u; std::memcpy(&u, &d, 8); return u; }

// ------------------------------------------------------------------ math
// _CIsqrt 0xBF7030 runs fsqrt under the CALLER's control word (measured 09/12: PC24 results have 24-bit significands):
// PC53 = the correctly rounded double sqrt; PC24 = the exact root rounded ONCE to 24 bits (nearest even, x87 exponent
// range, so no subnormal step), then stored as double (exact). Done exactly with doubles: scale x by 4^k into [1,4),
// t = 24-bit truncation of the root, then decide with the 25-bit midpoint m (m*m has <= 50 bits: exact).
static double Sqrt24(double x) {
    if (!(x > 0) || !std::isfinite(x)) return std::sqrt(x);   // +-0, negative, NaN, inf: as at 53 bits
    int e = 0;
    std::frexp(x, &e);
    const int k = (e - 1) >> 1;                                // floor((e - 1) / 2)
    const double xs = std::ldexp(x, -2 * k);                    // [1, 4), exact
    const double ulp = 1.0 / 8388608.0;                         // 2^-23: 24-bit grid in [1, 2)
    double t = std::floor(std::sqrt(xs) / ulp) * ulp;
    if (t * t > xs) t -= ulp;                                   // the 53-bit root rounded up over a grid point
    const double m = t + 0.5 * ulp, mm = m * m;
    double r = t;
    if (xs > mm) r = t + ulp;
    else if (xs == mm && std::fmod(t / ulp, 2.0) != 0.0) r = t + ulp;   // tie: even
    return std::ldexp(r, k);
}
double sqrt(double x) {
    if (!On(kMath)) return std::sqrt(x);
    return t_pc == 24 ? Sqrt24(x) : std::sqrt(x);
}
double floor(double x) {
    if (!On(kMath)) return std::floor(x);
    if (g_mut == 6) return std::trunc(x);
    return std::floor(x);
}
double ceil(double x) { return std::ceil(x); }
int32_t ftol2_sse(double x) {
    if (x != x || x >= 2147483648.0 || x <= -2147483649.0) return INT32_MIN;   // cvttsd2si "integer indefinite"
    if (g_mut == 5) return static_cast<int32_t>(std::nearbyint(x));
    return static_cast<int32_t>(x);
}
int64_t ftol2(double x) {
    if (x != x || x >= 9223372036854775808.0 || x < -9223372036854775808.0) return INT64_MIN;   // fistp indefinite
    return static_cast<int64_t>(x);
}
int finite(double x) { return (Bits(x) & 0x7FF0000000000000ull) != 0x7FF0000000000000ull; }
int isnan(double x) { return x != x; }
#define CRT2008_FWD1(n) double n(double x) { return On(kMath) ? crt2008_##n(x, Cw()) : std::n(x); }
#define CRT2008_FWD2(n) double n(double x, double y) { return On(kMath) ? crt2008_##n(x, y, Cw()) : std::n(x, y); }
CRT2008_FWD1(sin) CRT2008_FWD1(cos) CRT2008_FWD1(tan) CRT2008_FWD1(asin) CRT2008_FWD1(acos) CRT2008_FWD1(atan)
CRT2008_FWD1(exp) CRT2008_FWD1(log) CRT2008_FWD1(log10) CRT2008_FWD1(sinh) CRT2008_FWD1(cosh) CRT2008_FWD1(tanh)
CRT2008_FWD2(atan2) CRT2008_FWD2(pow)

static std::atomic<bool> g_fprem{false};
void SetFmodFprem(bool on) { g_fprem.store(on, std::memory_order_relaxed); }
bool FmodFprem() { return g_fprem.load(std::memory_order_relaxed); }
// AF1C40 (installed exe): fxch / fprem until C2 clear / fstp st(1). fprem is exact (no rounding, PC ignored), so the
// result is the C99 fmod; only the x87 NaN rules need care: invalid (y = 0, x = inf) -> default NaN; NaN operands are
// quieted by fld first, then the NaN with the larger significand wins, the positive one on a tie (measured 09/12).
static double FmodFpremImpl(double x, double y) {
    const uint64_t q = 0x0008000000000000ull, frac = 0x000FFFFFFFFFFFFFull;
    const uint64_t bx = Bits(x) | (x != x ? q : 0), by = Bits(y) | (y != y ? q : 0);
    const bool nx = x != x, ny = y != y;
    if (nx || ny) {
        uint64_t r = nx ? bx : by;
        if (nx && ny) {
            if ((by & frac) > (bx & frac)) r = by;
            else if ((by & frac) == (bx & frac) && !(by >> 63)) r = by;
        }
        double d; std::memcpy(&d, &r, 8); return d;
    }
    if (y == 0 || !std::isfinite(x)) { const uint64_t r = 0xFFF8000000000000ull; double d; std::memcpy(&d, &r, 8); return d; }
    return std::fmod(x, y);
}
double fmod(double x, double y) {
    if (!On(kMath)) return std::fmod(x, y);
    return FmodFprem() ? FmodFpremImpl(x, y) : crt2008_fmod(x, y, Cw());
}
#undef CRT2008_FWD1
#undef CRT2008_FWD2

// ------------------------------------------------------------------ 64-bit helpers (no trap where the exe has none)
int64_t allmul(int64_t a, int64_t b) { return static_cast<int64_t>(static_cast<uint64_t>(a) * static_cast<uint64_t>(b)); }
int64_t alldiv(int64_t a, int64_t b) { return (a == INT64_MIN && b == -1) ? INT64_MIN : a / b; }   // b == 0: the exe traps too
int64_t allrem(int64_t a, int64_t b) { return (b == -1) ? 0 : a % b; }
uint64_t aulldiv(uint64_t a, uint64_t b) { return a / b; }
uint64_t aullrem(uint64_t a, uint64_t b) { return a % b; }
int64_t allshl(int64_t a, unsigned n) { n &= 0xFF; return n >= 64 ? 0 : static_cast<int64_t>(static_cast<uint64_t>(a) << n); }
int64_t allshr(int64_t a, unsigned n) { n &= 0xFF; return n >= 64 ? (a < 0 ? -1 : 0) : (a >> n); }
uint64_t aullshr(uint64_t a, unsigned n) { n &= 0xFF; return n >= 64 ? 0 : (a >> n); }
div_t div(int a, int b) {
    div_t r;
    if (a == INT_MIN && b == -1) { r.quot = INT_MIN; r.rem = 0; return r; }   // idiv would trap (exe too)
    r.quot = a / b; r.rem = a % b;
    return r;
}

// ------------------------------------------------------------------ memory
void* memmove(void* d, const void* s, size_t n) { return std::memmove(d, s, n); }
void* memcpy(void* d, const void* s, size_t n) { return std::memmove(d, s, n); }   // exe: overlap-safe
void* memset(void* d, int c, size_t n) { return std::memset(d, c, n); }
int memcmp(const void* a, const void* b, size_t n) {
    const unsigned char* x = static_cast<const unsigned char*>(a);
    const unsigned char* y = static_cast<const unsigned char*>(b);
    for (size_t i = 0; i < n; ++i)
        if (x[i] != y[i]) return g_mut == 7 ? int(x[i]) - int(y[i]) : (x[i] < y[i] ? -1 : 1);
    return 0;
}
const void* memchr(const void* s, int c, size_t n) {
    const unsigned char* p = static_cast<const unsigned char*>(s);
    for (size_t i = 0; i < n; ++i) if (p[i] == static_cast<unsigned char>(c)) return p + i;
    return nullptr;
}
int memcpy_s(void* d, size_t dn, const void* s, size_t n) {
    if (n == 0) return 0;
    if (!d) return 22;
    if (!s || dn < n) { std::memset(d, 0, dn); return !s ? 22 : 34; }
    std::memmove(d, s, n);
    return 0;
}
int memmove_s(void* d, size_t dn, const void* s, size_t n) {
    if (n == 0) return 0;
    if (!d || !s) return 22;
    if (dn < n) return 34;
    std::memmove(d, s, n);
    return 0;
}

// ------------------------------------------------------------------ strings
int strcmp(const char* a, const char* b) {
    const unsigned char* x = reinterpret_cast<const unsigned char*>(a);
    const unsigned char* y = reinterpret_cast<const unsigned char*>(b);
    while (*x && *x == *y) { ++x; ++y; }
    return *x == *y ? 0 : (*x < *y ? -1 : 1);   // strcmp.asm: sbb eax,eax / sbb eax,-1
}
int stricmp(const char* a, const char* b) {   // __ascii_stricmp
    int f, l;
    do {
        f = static_cast<unsigned char>(*a++); if (f >= 'A' && f <= 'Z' && g_mut != 1) f += 'a' - 'A';
        l = static_cast<unsigned char>(*b++); if (l >= 'A' && l <= 'Z' && g_mut != 1) l += 'a' - 'A';
    } while (f && f == l);
    return f - l;
}
int strncmp(const char* a, const char* b, size_t n) {
    if (!n) return 0;
    while (--n && *a && *a == *b) { ++a; ++b; }
    return static_cast<unsigned char>(*a) - static_cast<unsigned char>(*b);
}
const char* strchr(const char* s, int c) {
    const char ch = static_cast<char>(c);
    for (;; ++s) { if (*s == ch) return s; if (!*s) return nullptr; }
}
const char* strrchr(const char* s, int c) {
    const char ch = static_cast<char>(c); const char* r = nullptr;
    for (;; ++s) { if (*s == ch) r = s; if (!*s) return r; }
}
const char* strstr(const char* s, const char* k) {
    if (!*k) return s;
    for (; *s; ++s) {
        const char* p = s; const char* q = k;
        while (*p && *q && *p == *q) { ++p; ++q; }
        if (!*q) return s;
    }
    return nullptr;
}
size_t strspn(const char* s, const char* set) {
    size_t n = 0;
    for (; s[n]; ++n) { const char* p = set; while (*p && *p != s[n]) ++p; if (!*p) break; }
    return n;
}
size_t strcspn(const char* s, const char* set) {
    size_t n = 0;
    for (; s[n]; ++n) { const char* p = set; while (*p && *p != s[n]) ++p; if (*p) break; }
    return n;
}
const char* strpbrk(const char* s, const char* set) { const size_t n = strcspn(s, set); return s[n] ? s + n : nullptr; }
char* strncpy(char* d, const char* s, size_t n) {
    size_t i = 0;
    for (; i < n && s[i]; ++i) d[i] = s[i];
    for (; i < n; ++i) d[i] = 0;
    return d;
}
int wcsncmp(const wchar16* a, const wchar16* b, size_t n) {
    if (!n) return 0;
    while (--n && *a && *a == *b) { ++a; ++b; }
    return static_cast<int>(static_cast<unsigned short>(*a)) - static_cast<int>(static_cast<unsigned short>(*b));
}
const wchar16* wcschr(const wchar16* s, wchar16 c) {
    for (; *s && *s != c; ++s) {}
    return *s == c ? s : nullptr;
}
size_t wcscspn(const wchar16* s, const wchar16* set) {
    size_t n = 0;
    for (; s[n]; ++n) { const wchar16* p = set; while (*p && *p != s[n]) ++p; if (*p) break; }
    return n;
}
wchar16* wcsncpy(wchar16* d, const wchar16* s, size_t n) {
    size_t i = 0;
    for (; i < n && s[i]; ++i) d[i] = s[i];
    for (; i < n; ++i) d[i] = 0;
    return d;
}
int wcsicmp(const wchar16* a, const wchar16* b) {   // __ascii_wcsicmp
    unsigned f, l;
    do {
        f = static_cast<unsigned short>(*a++); if (f >= L'A' && f <= L'Z') f += L'a' - L'A';
        l = static_cast<unsigned short>(*b++); if (l >= L'A' && l <= L'Z') l += L'a' - L'A';
    } while (f && f == l);
    return static_cast<int>(f - l);
}

// ------------------------------------------------------------------ ctype ("C" locale table of the exe)
static int Ct(int c, int m) { return (c >= -1 && c <= 255) ? (kCtypeC[c + 1] & m) : 0; }
int isupper(int c) { return Ct(c, 0x01); }
int islower(int c) { return Ct(c, 0x02); }
int isdigit(int c) { return Ct(c, 0x04); }
int isspace(int c) { return g_mut == 8 ? (Ct(c, 0x08) ? 1 : 0) : Ct(c, 0x08); }
int ispunct(int c) { return Ct(c, 0x10); }
int iscntrl(int c) { return Ct(c, 0x20); }
int isxdigit(int c) { return Ct(c, 0x80); }
int isalpha(int c) { return Ct(c, 0x103); }
int isalnum(int c) { return Ct(c, 0x107); }
int toupper(int c) { return static_cast<unsigned>(c - 'a') <= 25u ? c - 0x20 : c; }
int tolower(int c) { return static_cast<unsigned>(c - 'A') <= 25u ? c + 0x20 : c; }

// ------------------------------------------------------------------ conversions (strtoxl of the 2008 CRT)
int32_t strtol(const char* nptr, char** endptr, int ibase, int* errnoOut) {   // the 2008 CRT: unsigned long = 32 bits (also on Linux)
    enum { FL_NEG = 2, FL_OVERFLOW = 4, FL_READDIGIT = 8 };
    int flags = 0;
    if (endptr) *endptr = const_cast<char*>(nptr);
    if (ibase != 0 && (ibase < 2 || ibase > 36)) return 0;   // exe: _invalid_parameter (EINVAL)
    const char* p = nptr;
    uint32_t number = 0;
    char c = *p++;
    while (isspace(static_cast<unsigned char>(c))) c = *p++;
    if (c == '-') { flags |= FL_NEG; c = *p++; }
    else if (c == '+') c = *p++;
    if (ibase == 0) {
        if (c != '0') ibase = 10;
        else if (*p == 'x' || *p == 'X') ibase = 16;
        else ibase = 8;
    }
    if (ibase == 16 && c == '0' && (*p == 'x' || *p == 'X')) { ++p; c = *p++; }
    const uint32_t maxval = UINT32_MAX / static_cast<uint32_t>(ibase);
    for (;;) {
        unsigned digval;
        const int uc = static_cast<unsigned char>(c);
        if (isdigit(uc)) digval = static_cast<unsigned>(uc - '0');
        else if (isalpha(uc)) digval = static_cast<unsigned>(toupper(uc) - 'A' + 10);
        else break;
        if (digval >= static_cast<unsigned>(ibase)) break;
        flags |= FL_READDIGIT;
        if (number < maxval || (number == maxval && digval <= UINT32_MAX % static_cast<uint32_t>(ibase))) {
            number = number * static_cast<uint32_t>(ibase) + digval;
        } else {
            flags |= FL_OVERFLOW;
            if (!endptr) break;
        }
        c = *p++;
    }
    --p;
    if (!(flags & FL_READDIGIT)) {
        if (endptr) p = nptr;
        number = 0;
    } else if (g_mut != 2 && ((flags & FL_OVERFLOW) || ((flags & FL_NEG) && number > 0x80000000ul) || (!(flags & FL_NEG) && number > 0x7FFFFFFFul))) {
        if (errnoOut) *errnoOut = 34;   // ERANGE
        number = (flags & FL_NEG) ? 0x80000000ul : 0x7FFFFFFFul;
    }
    if (endptr) *endptr = const_cast<char*>(p);
    if (flags & FL_NEG) number = 0u - number;
    return static_cast<int32_t>(number);
}
int32_t atol(const char* s) { return strtol(s, nullptr, 10); }
int atoi(const char* s) { return static_cast<int>(atol(s)); }
char* itoa(int v, char* buf, int radix) {
    char* p = buf;
    uint32_t val = static_cast<uint32_t>(v);                               // 32 bits on Linux too: a long has 64 there, and -1 came out as -18446744069414584321
    if (radix == 10 && v < 0) { *p++ = '-'; val = 0u - val; }
    char* first = p;
    do {
        const unsigned d = static_cast<unsigned>(val % static_cast<unsigned>(radix));
        val /= static_cast<unsigned>(radix);
        *p++ = static_cast<char>(d > 9 ? d - 10 + 'a' : d + '0');
    } while (val > 0);
    *p-- = 0;
    while (first < p) { const char t = *p; *p-- = *first; *first++ = t; }
    return buf;
}

// ------------------------------------------------------------------ rand (_tiddata.holdrand, new thread = 1)
static thread_local uint32_t t_holdrand = 1;
void srand(unsigned seed) { t_holdrand = seed; }
int rand() {
    t_holdrand = t_holdrand * (g_mut == 4 ? 214011u : 214013u) + 2531011u;
    return static_cast<int>((t_holdrand >> 16) & 0x7FFF);
}

// ------------------------------------------------------------------ qsort (qsort.c of the 2008 CRT: CUTOFF 8, median of
// three, "mid" follows a swapped pivot, shortsort = selection of the maximum)
namespace {
struct Cmp {
    int (*plain)(const void*, const void*); int (*ctx)(void*, const void*, const void*); void* c;
    int operator()(const void* a, const void* b) const { return plain ? plain(a, b) : ctx(c, a, b); }
};
void Swap(char* a, char* b, size_t w) { if (a != b) while (w--) { const char t = *a; *a++ = *b; *b++ = t; } }
void ShortSort(char* lo, char* hi, size_t w, const Cmp& cmp) {
    while (hi > lo) {
        char* max = lo;
        for (char* p = lo + w; p <= hi; p += w) if (cmp(p, max) > 0) max = p;
        Swap(max, hi, w);
        hi -= w;
    }
}
void Sort(void* base, size_t num, size_t width, const Cmp& comp) {
    const size_t cutoff = g_mut == 3 ? 9 : 8;
    enum { STKSIZ = 8 * sizeof(void*) - 2 };
    char* lostk[STKSIZ]; char* histk[STKSIZ];
    if (num < 2 || width == 0) return;
    int stkptr = 0;
    char* lo = static_cast<char*>(base);
    char* hi = static_cast<char*>(base) + width * (num - 1);
recurse:
    {
        const size_t size = static_cast<size_t>(hi - lo) / width + 1;
        if (size <= cutoff) {
            ShortSort(lo, hi, width, comp);
        } else {
            char* mid = lo + (size / 2) * width;
            if (comp(lo, mid) > 0) Swap(lo, mid, width);
            if (comp(lo, hi) > 0) Swap(lo, hi, width);
            if (comp(mid, hi) > 0) Swap(mid, hi, width);
            char* loguy = lo; char* higuy = hi;
            for (;;) {
                if (mid > loguy) { do { loguy += width; } while (loguy < mid && comp(loguy, mid) <= 0); }
                if (mid <= loguy) { do { loguy += width; } while (loguy <= hi && comp(loguy, mid) <= 0); }
                do { higuy -= width; } while (higuy > mid && comp(higuy, mid) > 0);
                if (higuy < loguy) break;
                Swap(loguy, higuy, width);
                if (mid == higuy) mid = loguy;
            }
            higuy += width;
            if (mid < higuy) { do { higuy -= width; } while (higuy > mid && comp(higuy, mid) == 0); }
            if (mid >= higuy) { do { higuy -= width; } while (higuy > lo && comp(higuy, mid) == 0); }
            if (higuy - lo >= hi - loguy) {
                if (lo < higuy) { lostk[stkptr] = lo; histk[stkptr] = higuy; ++stkptr; }
                if (loguy < hi) { lo = loguy; goto recurse; }
            } else {
                if (loguy < hi) { lostk[stkptr] = loguy; histk[stkptr] = hi; ++stkptr; }
                if (lo < higuy) { hi = higuy; goto recurse; }
            }
        }
    }
    --stkptr;
    if (stkptr >= 0) { lo = lostk[stkptr]; hi = histk[stkptr]; goto recurse; }
}
}  // namespace
void qsort(void* base, size_t num, size_t width, int (*cmp)(const void*, const void*)) {
    if (!On(kSort)) { std::qsort(base, num, width, cmp); return; }
    Sort(base, num, width, Cmp{cmp, nullptr, nullptr});
}
void qsort_ctx(void* base, size_t num, size_t width, int (*cmp)(void*, const void*, const void*), void* ctx) {
    Sort(base, num, width, Cmp{nullptr, cmp, ctx});
}

}  // namespace crt2008
