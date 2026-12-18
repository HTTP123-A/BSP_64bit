#pragma once
#include "x32lift.h"
// Hybrid UI calls cross the real entry. This keeps masks, byte failures and
// both headroom checks effective for direct, indirect and tail recursion.
#undef CALLF
#undef CALLD
#undef CALLI
#undef TAILF
#undef TAILD
#undef TAILI
#define CALLI(site, expr, n, fl) do { u32 dest_ = (expr); esp -= 4; m32(esp) = (site); SV_ x32::g_ext(c, dest_); LD_ } while (0)
#define CALLD(site, target, n, fl) CALLI(site, target, n, fl)
#define CALLF(site, fn, target, n, fl) CALLI(site, target, n, fl)
#define TAILI(site, expr) do { u32 dest_ = (expr); SV_ x32::g_ext(c, dest_); return; } while (0)
#define TAILD(site, target) TAILI(site, target)
#define TAILF(site, fn, target) TAILI(site, target)
