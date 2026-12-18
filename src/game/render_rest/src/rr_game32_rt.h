// rr_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211) - khong sua tay.
// Khai bao chung cho rr_game32.cpp va rr_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "rr_lift.h"
namespace rr {
struct Rr32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Rr32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Rr32Regs) == 28, "Rr32Regs");
static_assert(sizeof(Rr32Out) == 16, "Rr32Out");
typedef CallRet (*Rr32LiftFn)(Game32Env&, u32, u32, u32);
typedef CallRet (*Rr32LeafFn)(Game32LeafEnv&, u32, u32, u32);   // k_lift_entry_cost step c
struct Rr32DirectEnt {                                          // k_lift_entry_cost step d: one per lifted site (group TUs)
    u32 va;
    unsigned short site;
    unsigned char pop, st0;
    u32 frame, nargw;
    Rr32LiftFn f24, f53;
};
}  // namespace rr
extern "C" {
extern void* rr32_orig[];
// chay ham dich may tren stack rieng (xem rr_game32.cpp). Tra eax; o->st0, o->fallback.
rr::u32 __cdecl rr32_run_lift(int site, rr::u32 va, rr::u32 pop, rr::u32 frame, rr::u32 nargw, rr::Rr32LiftFn f24,
                              rr::Rr32LiftFn f53, rr::Rr32Regs* r, rr::Rr32Out* o);
// k_lift_entry_cost step c: leaf lift, guest frame in a 2 KB block of this C++ frame (no TLS, no private stack)
extern volatile long rr32_leaf_on, rr32_slow;
rr::u32 __cdecl rr32_run_leaf(int site, rr::u32 va, rr::u32 pop, rr::u32 nargw, rr::Rr32LeafFn f24, rr::Rr32LeafFn f53,
                              rr::Rr32Regs* r, rr::Rr32Out* o);
}
#endif
