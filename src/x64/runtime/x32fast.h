// x32fast.h - for the fast translation (lifter_fast/fast.py), after x32lift.h
#pragma once
#if !defined(X32_FAST_OWN_BASE)      // the oracle brings its own x32lift.h
#include "x32lift.h"
#endif
namespace x32 {
static __forceinline double fr(u16 cw, double v) { return (cw & 0x300) ? v : (double)(float)v; }        // the x87 rounds each result to 24 bits when the control word says so
static __forceinline u32 fist(double v, u16 cw) { return (cw & 0xC00) ? fi32(rnd(v, cw)) : (u32)_mm_cvtsd_si32(_mm_set_sd(v)); }
template <class T> static __forceinline u32 swof(T a, T b) { return (a != a || b != b) ? 0x4500u : a < b ? 0x100u : a == b ? 0x4000u : 0u; }
static __forceinline u32 _fu(float f) { return (u32)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f))); }
static __forceinline float _uf(u32 u) { return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)u))); }
}
#if defined(GO_)
#define FGO(target, fn) GO_(target, fn)
#else
#define FGO(target, fn) fn(c)
#endif
// X32_CHECK: after every call the x87 stack in c has to be as at the entry (all live values are locals); faults go to xchk.txt
#if defined(X32_CHECK)
#include <cstdio>
namespace x32 { static __declspec(noinline) void xchk(const char* f, int line, int want, int is) { static xlong32 n; if (_InterlockedIncrement(&n) > 40) return; if (FILE* o = fopen("xchk.txt", "a")) { fprintf(o, "%s %d want %d is %d\n", f, line, want, is); fclose(o); } } }
#define XTOP_ int top0_ = c.top & 7;
// one value more than expected: a callee whose float this function only hands on to its own caller (00ADA900). It stays on c.st, the caller takes it: right as it is
#define XCHK_ if ((c.top & 7) == ((top0_ - 1) & 7)) top0_ = c.top & 7; else if ((c.top & 7) != top0_) { x32::xchk(__FUNCTION__, __LINE__, top0_, c.top & 7); c.top = top0_; }
#else
#define XTOP_
#define XCHK_
#endif
