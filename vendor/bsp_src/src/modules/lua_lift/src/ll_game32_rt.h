// ll_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (lua_lift, port_lua_lift_1211) - khong sua tay.
// Khai bao chung cho ll_game32.cpp va ll_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "ll_lift.h"
namespace lua_lift {
struct Ll32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Ll32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Ll32Regs) == 28, "Ll32Regs");
static_assert(sizeof(Ll32Out) == 16, "Ll32Out");
typedef CallRet (*Ll32LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace lua_lift
extern "C" {
extern void* ll32_orig[];
// chay ham dich may tren stack rieng (xem ll_game32.cpp). Tra eax; o->st0, o->fallback.
lua_lift::u32 __cdecl ll32_run_lift(int site, lua_lift::u32 va, lua_lift::u32 pop, lua_lift::u32 frame, lua_lift::u32 nargw, lua_lift::Ll32LiftFn f24,
                              lua_lift::Ll32LiftFn f53, lua_lift::Ll32Regs* r, lua_lift::Ll32Out* o);
}
#endif
