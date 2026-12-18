// ac_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (app_core_lift, port_app_core_lift_1211) - khong sua tay.
// Khai bao chung cho ac_game32.cpp va ac_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "ac_lift.h"
namespace ac {
struct Ac32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Ac32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Ac32Regs) == 28, "Ac32Regs");
static_assert(sizeof(Ac32Out) == 16, "Ac32Out");
typedef CallRet (*Ac32LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace ac
extern "C" {
extern void* ac32_orig[];
// chay ham dich may tren stack rieng (xem ac_game32.cpp). Tra eax; o->st0, o->fallback.
ac::u32 __cdecl ac32_run_lift(int site, ac::u32 va, ac::u32 pop, ac::u32 frame, ac::u32 nargw, ac::Ac32LiftFn f24,
                              ac::Ac32LiftFn f53, ac::Ac32Regs* r, ac::Ac32Out* o);
}
#endif
