// rl_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211) - khong sua tay.
// Khai bao chung cho rl_game32.cpp va rl_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "../../render_rest/src/rr_lift.h"
namespace rl { using namespace rr; }
extern "C" void (*bsp_lift_pop_hook)(rl::u32 mod, rl::u32 site, rl::u32 lifted, rl::u32 real);   // render_rest_install.cpp
namespace rl {
struct Rl32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Rl32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Rl32Regs) == 28, "Rl32Regs");
static_assert(sizeof(Rl32Out) == 16, "Rl32Out");
// claude3 g5 12/12: popchk -> bsp_lift_pop_hook('L', ...) (render_rest_install.cpp, statically set; RRPOP [L] lines)
struct Rl32Env : Game32Env {
    void popchk(u32 site, u32 k) { if (last_pop_ != 4u * k && bsp_lift_pop_hook) bsp_lift_pop_hook('L', site, k, last_pop_ / 4u); }
};
typedef CallRet (*Rl32LiftFn)(Rl32Env&, u32, u32, u32);
}  // namespace rr
extern "C" {
extern void* rl32_orig[];
// chay ham dich may tren stack rieng (xem rl_game32.cpp). Tra eax; o->st0, o->fallback.
rl::u32 __cdecl rl32_run_lift(int site, rl::u32 va, rl::u32 pop, rl::u32 frame, rl::u32 nargw, rl::Rl32LiftFn f24,
                              rl::Rl32LiftFn f53, rl::Rl32Regs* r, rl::Rl32Out* o);
}
#endif
