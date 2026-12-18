// dp_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (dyn_physics_lift, port_dyn_physics_lift_1211) - khong sua tay.
// Khai bao chung cho dp_game32.cpp va dp_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "dp_lift.h"
namespace dp {
struct Dp32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Dp32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Dp32Regs) == 28, "Dp32Regs");
static_assert(sizeof(Dp32Out) == 16, "Dp32Out");
typedef CallRet (*Dp32LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace dp
extern "C" {
extern void* dp32_orig[];
// chay ham dich may tren stack rieng (xem dp_game32.cpp). Tra eax; o->st0, o->fallback.
dp::u32 __cdecl dp32_run_lift(int site, dp::u32 va, dp::u32 pop, dp::u32 frame, dp::u32 nargw, dp::Dp32LiftFn f24,
                              dp::Dp32LiftFn f53, dp::Dp32Regs* r, dp::Dp32Out* o);
}
#endif
