// r2_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211) - khong sua tay.
// Khai bao chung cho r2_game32.cpp va r2_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "../../render_rest/src/rr_lift.h"
namespace rr {
struct R232Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct R232Out { double st0; u32 fallback; u32 edx; };
static_assert(sizeof(R232Regs) == 28, "R232Regs");
static_assert(sizeof(R232Out) == 16, "R232Out");
typedef CallRet (*R232LiftFn)(Game32Env&, u32, u32, u32);
}  // namespace rr
extern "C" {
extern void* r232_orig[];
// chay ham dich may tren stack rieng (xem r2_game32.cpp). Tra eax; o->st0, o->fallback.
rr::u32 __cdecl r232_run_lift(int site, rr::u32 va, rr::u32 pop, rr::u32 frame, rr::u32 nargw, rr::R232LiftFn f24,
                              rr::R232LiftFn f53, rr::R232Regs* r, rr::R232Out* o);
}
#endif
