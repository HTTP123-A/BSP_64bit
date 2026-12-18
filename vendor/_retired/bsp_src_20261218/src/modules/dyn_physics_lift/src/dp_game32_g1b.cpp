// dp_game32_g1.cpp - SINH TU DONG boi tools\mkgame32.py (dyn_physics_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g1 [0xc37d30..0xc5d580]: helper (dp32_lh_<va>) + thunk naked (dp32_l_<va>) cua ham dich may dp_lifted_g1.h.
// split_g32.py (g5_split_dyn_physics_1212): TU g1b cua nhom g1 - 3 ham; giu nguyen dong cua dp_game32_g1.cpp (mkgame32 + stub_keep).
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "dp_game32_rt.h"
#include "dp_lifted_g1.h"
using namespace dp;

extern "C" {
// site 50 0xc49a30 Dyn_BoxBoxIntersect_vslot0: lift, pop 20, frame 640, 5 tu doi so
u32 __cdecl dp32_lh_c49a30(Dp32Regs* r, Dp32Out* o) { return dp32_run_lift(50, 0xc49a30u, 20u, 640u, 5u, &l_c49a30<PC24, Game32Env>, &l_c49a30<PC53, Game32Env>, r, o); }
// site 51 0xc3cc30 DYN_GeneralConvex_ReduceSimplex_00C3CC30: lift, pop 0, frame 172, 4 tu doi so
u32 __cdecl dp32_lh_c3cc30(Dp32Regs* r, Dp32Out* o) { return dp32_run_lift(51, 0xc3cc30u, 0u, 172u, 4u, &l_c3cc30<PC24, Game32Env>, &l_c3cc30<PC53, Game32Env>, r, o); }
// site 58 0xc4de40 Dyn_LCPSolver_BuildConstraintRows: lift, pop 4, frame 460, 1 tu doi so
u32 __cdecl dp32_lh_c4de40(Dp32Regs* r, Dp32Out* o) { return dp32_run_lift(58, 0xc4de40u, 4u, 460u, 1u, &l_c4de40<PC24, Game32Env>, &l_c4de40<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall dp32_l_c49a30(u32, u32, u32, u32, u32) {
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
        call dp32_lh_c49a30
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
        ret 20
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
        jmp dword ptr [dp32_orig + 200]
    }
}
extern "C" __declspec(naked) void __stdcall dp32_l_c3cc30(void) {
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
        call dp32_lh_c3cc30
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
        ret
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
        jmp dword ptr [dp32_orig + 204]
    }
}
extern "C" __declspec(naked) void __stdcall dp32_l_c4de40(u32) {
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
        call dp32_lh_c4de40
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
        ret 4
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
        jmp dword ptr [dp32_orig + 232]
    }
}
#endif
