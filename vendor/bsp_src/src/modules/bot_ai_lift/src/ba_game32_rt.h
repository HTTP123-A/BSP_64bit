// ba_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (bot_ai_lift, port_bot_ai_lift_1211) - khong sua tay.
// Khai bao chung cho ba_game32.cpp va ba_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "ba_lift.h"
namespace ba {
struct Ba32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Ba32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Ba32Regs) == 28, "Ba32Regs");
static_assert(sizeof(Ba32Out) == 16, "Ba32Out");
typedef CallRet (*Ba32LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace ba
extern "C" {
extern void* ba32_orig[];
// chay ham dich may tren stack rieng (xem ba_game32.cpp). Tra eax; o->st0, o->fallback.
ba::u32 __cdecl ba32_run_lift(int site, ba::u32 va, ba::u32 pop, ba::u32 frame, ba::u32 nargw, ba::Ba32LiftFn f24,
                              ba::Ba32LiftFn f53, ba::Ba32Regs* r, ba::Ba32Out* o);
}
#endif
