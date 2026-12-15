// nl_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (net_lift, port_net_lift_1211) - khong sua tay.
// Khai bao chung cho nl_game32.cpp va nl_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "nl_lift.h"
namespace nl {
struct Nl32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Nl32Out { double st0; u32 fallback; u32 edx; };
static_assert(sizeof(Nl32Regs) == 28, "Nl32Regs");
static_assert(sizeof(Nl32Out) == 16, "Nl32Out");
typedef CallRet (*Nl32LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace nl
extern "C" {
extern void* nl32_orig[];
// chay ham dich may tren stack rieng (xem nl_game32.cpp). Tra eax; o->st0, o->fallback.
nl::u32 __cdecl nl32_run_lift(int site, nl::u32 va, nl::u32 pop, nl::u32 frame, nl::u32 nargw, nl::Nl32LiftFn f24,
                              nl::Nl32LiftFn f53, nl::Nl32Regs* r, nl::Nl32Out* o);
}
#endif
