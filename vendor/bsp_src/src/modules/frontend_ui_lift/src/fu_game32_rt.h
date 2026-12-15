// fu_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (frontend_ui_lift, port_frontend_ui_lift_1211) - khong sua tay.
// Khai bao chung cho fu_game32.cpp va fu_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "fu_lift.h"
namespace fu {
struct Fu32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Fu32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Fu32Regs) == 28, "Fu32Regs");
static_assert(sizeof(Fu32Out) == 16, "Fu32Out");
typedef CallRet (*Fu32LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace fu
extern "C" {
extern void* fu32_orig[];
// chay ham dich may tren stack rieng (xem fu_game32.cpp). Tra eax; o->st0, o->fallback.
fu::u32 __cdecl fu32_run_lift(int site, fu::u32 va, fu::u32 pop, fu::u32 frame, fu::u32 nargw, fu::Fu32LiftFn f24,
                              fu::Fu32LiftFn f53, fu::Fu32Regs* r, fu::Fu32Out* o);
}
#endif
