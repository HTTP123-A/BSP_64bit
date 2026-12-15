// lift_macros.h - the body macros of core\runtime\x32lift.h (lines 137-167, non-test branch) for lifter bodies compiled in clean\ (clean.h has the types). B10.6, ad7c.
#pragma once
#undef R
#define R(v) x32::rpc(c.cw, (v))
#undef ST
#define ST(i) c.st[(c.top + (i)) & 7]
#undef FPUSH
#define FPUSH(v) do { double fpush_v__ = (v); c.top = (c.top - 1) & 7; c.st[c.top & 7] = fpush_v__; } while (0)
#undef FPOP
#define FPOP() (c.top = (c.top + 1) & 7)
#undef LD_
#define LD_ eax = c.eax; ecx = c.ecx; edx = c.edx; ebx = c.ebx; esp = c.esp; ebp = c.ebp; esi = c.esi; edi = c.edi;
#undef SV_
#define SV_ c.eax = eax; c.ecx = ecx; c.edx = edx; c.ebx = ebx; c.esp = esp; c.ebp = ebp; c.esi = esi; c.edi = edi;
#undef REGS_
#define REGS_ u32 eax, ecx, edx, ebx, esp, ebp, esi, edi; u32 cf = 0, zf = 0, sf = 0, of = 0, pf = 0, lt = 0; LD_
#undef CALLF
#define CALLF(site, fn, target, n, fl) do { esp -= 4; m32(esp) = (site); SV_ fn(c); LD_ } while (0)
#undef CALLD
#define CALLD(site, target, n, fl) do { esp -= 4; m32(esp) = (site); SV_ x32::call(c, target); LD_ } while (0)
#undef CALLI
#define CALLI(site, texpr, n, fl) do { u32 t_ = (texpr); esp -= 4; m32(esp) = (site); SV_ x32::call(c, t_); LD_ } while (0)
#undef TAILF
#define TAILF(site, fn, target) do { SV_ fn(c); return; } while (0)
#undef TAILD
#define TAILD(site, target) do { SV_ x32::call(c, target); return; } while (0)
#undef TAILI
#define TAILI(site, texpr) do { u32 t_ = (texpr); SV_ x32::call(c, t_); return; } while (0)
#undef X32_TICK
#define X32_TICK(a) ((void)0)
#ifndef TK
#define TK(a) X32_TICK(a)
#endif
#undef RET
#define RET(n) do { esp += 4u + (n); SV_ return; } while (0)
