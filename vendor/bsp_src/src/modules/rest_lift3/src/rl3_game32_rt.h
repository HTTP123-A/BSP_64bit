// rl3_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211) - khong sua tay.
// Khai bao chung cho rl3_game32.cpp va rl3_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "../../render_rest/src/rr_lift.h"
namespace rl3 { using namespace rr; }
extern "C" void (*bsp_lift_pop_hook)(rl3::u32 mod, rl3::u32 site, rl3::u32 lifted, rl3::u32 real);   // render_rest_install.cpp
namespace rl3 {
struct Rl332Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Rl332Out { double st0; u32 fallback; u32 edx; };
static_assert(sizeof(Rl332Regs) == 28, "Rl332Regs");
static_assert(sizeof(Rl332Out) == 16, "Rl332Out");
// claude3 g5 12/12: popchk -> bsp_lift_pop_hook('3', ...) (render_rest_install.cpp, statically set; RRPOP [L] lines)
struct Rl332Env : Game32Env {
    void popchk(u32 site, u32 k) { if (last_pop_ != 4u * k && bsp_lift_pop_hook) bsp_lift_pop_hook('3', site, k, last_pop_ / 4u); }
};
typedef CallRet (*Rl332LiftFn)(Rl332Env&, u32, u32, u32);
}  // namespace rr
extern "C" {
extern void* rl332_orig[];
// chay ham dich may tren stack rieng (xem rl3_game32.cpp). Tra eax; o->st0, o->fallback.
rl3::u32 __cdecl rl332_run_lift(int site, rl3::u32 va, rl3::u32 pop, rl3::u32 frame, rl3::u32 nargw, rl3::Rl332LiftFn f24,
                              rl3::Rl332LiftFn f53, rl3::Rl332Regs* r, rl3::Rl332Out* o);
}
#endif
