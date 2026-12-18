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
};
typedef void (*Fn)(Cpu&);
// x32common (L 11/12): one runtime for every lifted module. Each module has its own sorted table x32::<mod>_table /
// <mod>_table_n (tools/x32lift.py) and its installer calls register_table() before hooking; find() searches the tables in
// registration order (first registered wins, like HookJmp). Lifted functions should live in namespace x32::<mod> (lifter --mod).
struct Entry { u32 va; Fn fn; };
bool register_table(const char* mod, const Entry* table, u32 n);   // false: already registered / too many tables

#if defined(_M_IX86)
#define X32_GB ((u8*)0)
#define X32_FS ((x32::u32)__readfsdword(0x18))   // fs: = the thread's TEB (linear address)
#else
extern u8* g_base;
extern u32 g_fs;                                 // guest address of the emulated TEB (fs: base)
#define X32_GB g_base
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
void call(Cpu& c, u32 target);                  // the lifted function if there is one, else the host handler
extern void (*g_ext)(Cpu& c, u32 target);       // host handler for exe functions that are not lifted: must pop return address + args
Fn   find(u32 target);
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
// L 12/12 [x32] preserve_check (diagnosis, default 0): ebx/esi/edi/ebp must survive every call. g_pres_chk is set at install;
// pres_bad logs the call site once. A ShipAi list slot got x32_ext's ext_back through an edi that a callee did not restore.
namespace x32 { extern int g_pres_chk; void pres_pre(u32 target, const Cpu& c); void pres_chk(u32 site, u32 target, u32 b0, u32 p0, u32 s0, u32 d0, const Cpu& c); }
#define CALLF(site, fn, target, n, fl) do { const u32 pb_ = ebx, pp_ = ebp, ps_ = esi, pd_ = edi; esp -= 4; m32(esp) = (site); SV_ if (x32::g_pres_chk) x32::pres_pre(target, c); fn(c); if (x32::g_pres_chk) x32::pres_chk(site, target, pb_, pp_, ps_, pd_, c); LD_ } while (0)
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
