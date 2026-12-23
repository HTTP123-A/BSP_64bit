// x32lift.h - runtime of the functions translated from the exe's x86 code by tools/x32lift.py (port_ui_menu_1211).
// Guest = the 32-bit address space of the game. Every guest access goes through GB (guest base):
//   hybrid (x86, in the game process): GB = 0, guest addresses are the real ones;
//   native / tests (x64): GB = a reserved 4 GB block (x32::reserve), guest pointers stay 32-bit values inside it.
// x87: precision follows c.cw (PC24 main thread / PC53 workers), see rpc().
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#if defined(_M_IX86)
#include <intrin.h>
#endif
#include <intrin.h>
#if defined(_MSC_VER)
#pragma warning(disable : 4102 4101 4189 4065 4244 4756 4723)   // generated code: unreferenced labels / locals
#endif
namespace x32 {
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;
union Xmm { float f[4]; u32 u[4]; double d[2]; };
struct Cpu {
    u32 eax, ecx, edx, ebx, esp, ebp, esi, edi;   // +0
    u32 top; u16 cw, pad;                         // +20h
    double st[8];                                 // +28h
    Xmm x[8];                                     // +68h
    void* user;
    u16 sw = 0, fl = 0; u32 df = 1;                       // guest64: x87 condition bits, direction flag (+1 / -1)
};
typedef void (*Fn)(Cpu&);
// x32common (L 11/12): one runtime for every lifted module. Each module has its own sorted table x32::<mod>_table /
// <mod>_table_n (tools/x32lift.py) and its installer calls register_table() before hooking; find() searches the tables in
// registration order (first registered wins, like HookJmp). Lifted functions should live in namespace x32::<mod> (lifter --mod).
struct Entry { u32 va; Fn fn; Fn* slot; };     // slot: what every call of this function goes through (set_fn changes it)

#if defined(_M_IX86)
#define X32_GB ((u8*)0)
#define X32_FS ((x32::u32)__readfsdword(0x18))   // fs: = the thread's TEB (linear address)
#else
extern __declspec(thread) u32 g_fs;                                 // guest address of the emulated TEB (fs: base)
#define X32_GB ((u8*)0)   /* guest64: the guest lies at its own addresses in this 64-bit process */
#define X32_FS x32::g_fs
#endif
static inline u8&  m8 (u32 a) { return *(u8*) (X32_GB + a); }
static inline u16& m16(u32 a) { return *(u16*)(X32_GB + a); }
static inline u32& m32(u32 a) { return *(u32*)(X32_GB + a); }
static inline u64& m64(u32 a) { return *(u64*)(X32_GB + a); }
static inline float&  mf(u32 a) { return *(float*) (X32_GB + a); }
static inline double& md(u32 a) { return *(double*)(X32_GB + a); }
static inline u32 par8(u32 v) { v ^= v >> 4; return (0x9669u >> (v & 15)) & 1u; }   // 1 = even parity (PF)
// x87 precision control from the live control word (c.cw, set by the thunk from the caller's fnstcw):
// PC=00 -> 24-bit (float), else 53/64-bit (double). Rounds every arithmetic result like the FPU would.
static inline double rpc(u16 cw, double v) {
    if (((cw >> 8) & 3) != 0) return v;
    double a = std::fabs(v);
    if ((a >= 1.17549435e-38 && a <= 3.40282347e+38) || a == 0.0 || !(a == a)) return (double)(float)v;
    // outside the float range the FPU still has the extended exponent: round the significand to 24 bits only
    // (the denormal / overflow happens later, at the fst to memory)
    if (a > 1e308) return v;
    int e; double m = std::frexp(v, &e); m = std::nearbyint(m * 16777216.0) / 16777216.0; return std::ldexp(m, e);
}
// guest64: x87 + - * / sqrt under the control word. 24-bit mode: the double result is already rounded once; only when it sits exactly
// between two floats does that matter -> the sign of the first rounding error decides. Same bits as the chip.
static __forceinline bool r24(double s, double& r) {
    const __m128 f = _mm_cvtsd_ss(_mm_setzero_ps(), _mm_set_sd(s)); r = _mm_cvtsd_f64(_mm_cvtss_sd(_mm_setzero_pd(), f));
    const u32 e = ((u32)_mm_cvtsi128_si32(_mm_castps_si128(f)) >> 23) & 0xFFu, low = (u32)_mm_cvtsi128_si32(_mm_castpd_si128(_mm_set_sd(s))) & 0x1FFFFFFFu;
    return (e - 2u <= 252u) & (low != 0x10000000u);
}
double slow_add(double a, double b); double slow_mul(double a, double b); double slow_div(double a, double b); double slow_sqrt(double a);
static __forceinline double xadd(u16 cw, double a, double b) { const double s = a + b; double r; return (cw & 0x300) ? s : r24(s, r) ? r : slow_add(a, b); }
static __forceinline double xsub(u16 cw, double a, double b) { return xadd(cw, a, -b); }
static __forceinline double xmul(u16 cw, double a, double b) { const double s = a * b; double r; return (cw & 0x300) ? s : r24(s, r) ? r : slow_mul(a, b); }
static __forceinline double xdiv(u16 cw, double a, double b) { const double s = a / b; double r; return (cw & 0x300) ? s : r24(s, r) ? r : slow_div(a, b); }
static __forceinline double xsqrt(u16 cw, double a) { const double s = std::sqrt(a); double r; return (cw & 0x300) ? s : r24(s, r) ? r : slow_sqrt(a); }
extern "C" { void x87_sin(double*); void x87_cos(double*); void x87_tan(double*); void x87_2xm1(double*);      // runtime/x87.asm: the chip's own instructions
             void x87_patan(double* y_out, const double* x); void x87_yl2x(double* y_out, const double* x); }
static inline s64 rnd(double v, u16 cw) {   // fistp by the rounding control
    switch ((cw >> 10) & 3) {
        case 0: v = std::nearbyint(v); break;
        case 1: v = std::floor(v); break;
        case 2: v = std::ceil(v); break;
        default: v = std::trunc(v);
    }
    return (v >= -9.2233720368547758e18 && v < 9.2233720368547758e18) ? (s64)v : (s64)0x8000000000000000ull;
}
static inline u32 fi32(s64 v) { return (v < -2147483648ll || v > 2147483647ll) ? 0x80000000u : (u32)(s32)v; }
static inline u32 cvtt(double v) { return (v > -2147483649.0 && v < 2147483648.0) ? (u32)(s32)v : 0x80000000u; }
static inline s64 ftol2(double v) { return rnd(v, 0xc00); }
// guest64: helpers of lifter/insn2.py
static inline __m128i xgsi(Cpu& c, int n) { return _mm_loadu_si128((__m128i*)&c.x[n]); }
static inline __m128d xgpd(Cpu& c, int n) { return _mm_castsi128_pd(xgsi(c, n)); }
static inline __m128 xgps(Cpu& c, int n) { return _mm_castsi128_ps(xgsi(c, n)); }
static inline void xs(Cpu& c, int n, __m128i v) { _mm_storeu_si128((__m128i*)&c.x[n], v); }
static inline void xs(Cpu& c, int n, __m128d v) { xs(c, n, _mm_castpd_si128(v)); }
static inline void xs(Cpu& c, int n, __m128 v) { xs(c, n, _mm_castps_si128(v)); }
static inline __m128i xlsi(u32 a) { return _mm_loadu_si128((__m128i*)&m8(a)); }
static inline __m128d xlpd(u32 a) { return _mm_castsi128_pd(xlsi(a)); }
static inline __m128 xlps(u32 a) { return _mm_castsi128_ps(xlsi(a)); }
static inline __m128d xl8pd(u32 a) { return _mm_load_sd(&md(a)); }
static inline __m128i xl8si(u32 a) { return _mm_castpd_si128(xl8pd(a)); }
static inline __m128 xl8ps(u32 a) { return _mm_castpd_ps(xl8pd(a)); }
static inline __m128 xl4ps(u32 a) { return _mm_load_ss(&mf(a)); }
static inline __m128i xl4si(u32 a) { return _mm_castps_si128(xl4ps(a)); }
static inline double ld80(u32 a) {
    u64 m = m64(a); u32 se = m16(a + 8); int e = (int)(se & 0x7FFF); if (!m) return (se >> 15) ? -0.0 : 0.0;
    if (e == 0x7FFF) return (m << 1) ? NAN : ((se >> 15) ? -INFINITY : INFINITY);
    int sh = 0; while (!(m >> 63)) { m <<= 1; ++sh; }                      // 64 -> 53 bits, nearest even
    u64 r = m & 0x7FF, q = m >> 11; if (r > 0x400 || (r == 0x400 && (q & 1))) ++q;
    double v = std::ldexp((double)q, e - sh - 16383 - 52); return (se >> 15) ? -v : v;
}
static inline void st80(u32 a, double v) {
    u32 s = std::signbit(v) ? 0x8000u : 0u; v = std::fabs(v); u64 m = 0; u32 e = 0;
    if (v != v) { m = 0xC000000000000000ull; e = 0x7FFF; } else if (std::isinf(v)) { m = 1ull << 63; e = 0x7FFF; }
    else if (v != 0) { int x; double f = std::frexp(v, &x); m = (u64)std::ldexp(f, 64 - 11) << 11; e = (u32)(x - 1 + 16383); }
    m64(a) = m; m16(a + 8) = (u16)(s | e);
}
static inline void fnstenv(Cpu& c, u32 a) { for (u32 k = 0; k < 28; k += 4) m32(a + k) = 0; m32(a) = 0xFFFF0000u | c.cw; m32(a + 4) = 0xFFFF0000u | c.sw | (c.top << 11); m32(a + 8) = 0xFFFFFFFFu; }
static inline void fldenv(Cpu& c, u32 a) { c.cw = m16(a); c.sw = m16(a + 4) & 0x4700; c.top = (m16(a + 4) >> 11) & 7; }
static inline void fnsave(Cpu& c, u32 a) { fnstenv(c, a); for (u32 k = 0; k < 8; ++k) st80(a + 28 + 10 * k, c.st[(c.top + k) & 7]); c.cw = 0x37F; c.sw = 0; c.top = 0; }
static inline void frstor(Cpu& c, u32 a) { fldenv(c, a); for (u32 k = 0; k < 8; ++k) c.st[(c.top + k) & 7] = ld80(a + 28 + 10 * k); }
static inline u16 fxam(double v) { return (u16)((std::signbit(v) ? 0x200 : 0) | (v != v ? 0x100 : std::isinf(v) ? 0x500 : v == 0 ? 0x4000 : 0x400)); }
template <class T> static inline T rotl(T v, u32 n) { const u32 b = 8 * sizeof(T); n %= b; return n ? (T)((v << n) | (v >> (b - n))) : v; }
template <class T> static inline T rotr(T v, u32 n) { const u32 b = 8 * sizeof(T); n %= b; return n ? (T)((v >> n) | (v << (b - n))) : v; }
static inline u32 shld(u32 a, u32 b, u32 n) { return n ? (a << n) | (b >> (32 - n)) : a; }
static inline u32 shrd(u32 a, u32 b, u32 n) { return n ? (a >> n) | (b << (32 - n)) : a; }
static inline u64 rdtsc() { return __rdtsc(); }
static inline void cpuid_(u32& a, u32& b, u32& c, u32& d) { int r[4]; __cpuidex(r, (int)a, (int)c); a = r[0]; b = r[1]; c = r[2]; d = r[3]; }
// lock xadd / lock cmpxchg on a 4-byte guest word. The lifter wrote (long*): 4 bytes on Windows, 8 on Linux (LP64), so the word is taken as
// void* and the atomic is done on 32 bits on both (xlong32: the long of MSVC's intrinsics, int32_t elsewhere)
#if defined(_MSC_VER)
using xlong32 = long;   // lp64-ok: MSVC, 4 bytes
#else
using xlong32 = int32_t;
#endif
static_assert(sizeof(xlong32) == 4);
static inline u32 xadd_(void* p, u32 v) { return (u32)_InterlockedExchangeAdd(static_cast<volatile xlong32*>(p), (xlong32)v); }
static inline u32 cas_(void* p, u32 v, u32 cmp) { return (u32)_InterlockedCompareExchange(static_cast<volatile xlong32*>(p), (xlong32)v, (xlong32)cmp); }
void call(Cpu& c, u32 target);                  // the lifted function if there is one, else the host handler
extern void (*g_ext)(Cpu& c, u32 target);       // host handler for exe functions that are not lifted: must pop return address + args
Fn   find(u32 target);
void trap(Cpu& c, u32 va);                       // an instruction the lifter does not know
struct Landing { u32 va, owner; u8 by_ebp; }; extern const Landing landing_table[]; extern const u32 landing_table_n;
void run_resume(Cpu& c, u32 owner, void (*body)(Cpu&, u32));   // function with landing points (longjmp, catch, __except): INTERFACE.md
bool reserve();                                 // x64: reserve the 4 GB guest space (native / tests)
}
#define R(v) x32::rpc(c.cw, (v))
#define ST(i) c.st[(c.top + (i)) & 7]
#define FPUSH(v) do { double fpush_v__ = (v); c.top = (c.top - 1) & 7; c.st[c.top & 7] = fpush_v__; } while (0)
#define FPOP() (c.top = (c.top + 1) & 7)
#define LD_ eax = c.eax; ecx = c.ecx; edx = c.edx; ebx = c.ebx; esp = c.esp; ebp = c.ebp; esi = c.esi; edi = c.edi;
#define SV_ c.eax = eax; c.ecx = ecx; c.edx = edx; c.ebx = ebx; c.esp = esp; c.ebp = ebp; c.esi = esi; c.edi = edi;
#define REGS_ u32 eax, ecx, edx, ebx, esp, ebp, esi, edi; u32 cf = 0, zf = 0, sf = 0, of = 0, pf = 0, lt = 0; LD_
#if defined(X32_TEST)
// tests: every call made by the function under test is stubbed the same way on the exe side (unicorn) and here;
// the return site is written under esp like the real call does (esp itself stays at the args for t_call)
namespace x32 { void t_call(Cpu& c, u32 site, u32 target, u32 argbytes, u32 flags); extern u32 g_ticks, g_tick_limit, g_last_label; }
// loop guard of the tests only: every label counts; over the limit the run ends (harness: C++ step limit)
#define X32_TICK(a) do { x32::g_last_label = (a); if (++x32::g_ticks > x32::g_tick_limit) { SV_ return; } } while (0)
#define CALLF(site, fn, target, n, fl) do { m32(esp - 4u) = (site); SV_ x32::t_call(c, site, target, n, fl); LD_ } while (0)
#define CALLD(site, target, n, fl) do { m32(esp - 4u) = (site); SV_ x32::t_call(c, site, target, n, fl); LD_ } while (0)
#define CALLI(site, texpr, n, fl) do { u32 t_ = (texpr); m32(esp - 4u) = (site); SV_ x32::t_call(c, site, t_, n, (fl) | 2u); LD_ } while (0)
#define TAILF(site, fn, target) do { SV_ x32::t_call(c, site, target, 0, 4u); return; } while (0)
#define TAILD(site, target) do { SV_ x32::t_call(c, site, target, 0, 4u); return; } while (0)
#define TAILI(site, texpr) do { u32 t_ = (texpr); SV_ x32::t_call(c, site, t_, 0, 6u); return; } while (0)
#else
#define CALLF(site, fn, target, n, fl) do { esp -= 4; m32(esp) = (site); SV_ fn(c); LD_ } while (0)
#define CALLD(site, target, n, fl) do { esp -= 4; m32(esp) = (site); SV_ x32::call(c, target); LD_ } while (0)
#define CALLI(site, texpr, n, fl) do { u32 t_ = (texpr); esp -= 4; m32(esp) = (site); SV_ x32::call(c, t_); LD_ } while (0)
#define TAILF(site, fn, target) do { SV_ fn(c); return; } while (0)
#define TAILD(site, target) do { SV_ x32::call(c, target); return; } while (0)
#define TAILI(site, texpr) do { u32 t_ = (texpr); SV_ x32::call(c, t_); return; } while (0)
#endif
#if !defined(X32_TEST)
#define X32_TICK(a) ((void)0)
#endif
#define RET(n) do { esp += 4u + (n); SV_ return; } while (0)
