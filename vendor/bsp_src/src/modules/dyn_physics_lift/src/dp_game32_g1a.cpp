// dp_game32_g1.cpp - SINH TU DONG boi tools\mkgame32.py (dyn_physics_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g1 [0xc37d30..0xc5d580]: helper (dp32_lh_<va>) + thunk naked (dp32_l_<va>) cua ham dich may dp_lifted_g1.h.
// split_g32.py (g5_split_dyn_physics_1212): TU g1a cua nhom g1 - 1 ham; giu nguyen dong cua dp_game32_g1.cpp (mkgame32 + stub_keep).
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "dp_game32_rt.h"
#include "dp_lifted_g1.h"
using namespace dp;

extern "C" {
// site 49 0xc44780 Dyn_ConvexRayIntersection_vslot0: lift, pop 16, frame 2064, 4 tu doi so
u32 __cdecl dp32_lh_c44780(Dp32Regs* r, Dp32Out* o) { return dp32_run_lift(49, 0xc44780u, 16u, 2064u, 4u, &l_c44780<PC24, Game32Env>, &l_c44780<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall dp32_l_c44780(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call dp32_lh_c44780
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [dp32_orig + 196]
    }
}
#endif
