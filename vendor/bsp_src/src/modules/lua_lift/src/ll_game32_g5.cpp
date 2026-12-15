// ll_game32_g5.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g5 [0xac6be0..0xcc5b38]: helper (ll32_lh_<va>) + thunk naked (ll32_l_<va>) cua ham dich may ll_lifted_g5.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ll_game32_rt.h"
#include "ll_guest32.h"
#include "ll_lifted_g5.h"
#include "ll_lifted_hyb.h"   // lh_<va>: dich tu bsp_hybrid.exe (fxlift.py --hyb)
using namespace lua_lift;

extern "C" {
// site 209 0xac6be0 GuiPreloadLuaAssets_Unreferenced: lift, EH frame -> guest path, pop 8, frame 220
static const Ll32GuestSite ll32_gs_ac6be0 = {209, 0xac6be0u, 8u, 220u, 0u, &l_ac6be0<PC24, Guest32Env>, &l_ac6be0<PC53, Guest32Env>};
// site 210 0xb02210 SmartAreaEmissionDefinition_Load: lift, EH frame -> guest path, pop 4, frame 216
static const Ll32GuestSite ll32_gs_b02210 = {210, 0xb02210u, 4u, 216u, 0u, &l_b02210<PC24, Guest32Env>, &l_b02210<PC53, Guest32Env>};
// site 211 0xb02fd0 SphereEmissionDefinition_Load: lift, EH frame -> guest path, pop 4, frame 216
static const Ll32GuestSite ll32_gs_b02fd0 = {211, 0xb02fd0u, 4u, 216u, 0u, &l_b02fd0<PC24, Guest32Env>, &l_b02fd0<PC53, Guest32Env>};
// site 212 0xb039f0 ConeEmissionDefinition_Destroy: lift, EH frame -> guest path, pop 0, frame 88
static const Ll32GuestSite ll32_gs_b039f0 = {212, 0xb039f0u, 0u, 88u, 0u, &l_b039f0<PC24, Guest32Env>, &l_b039f0<PC53, Guest32Env>};
// site 213 0xb03ec0 ConeEmissionDefinition_Load: lift, EH frame -> guest path, pop 4, frame 216
static const Ll32GuestSite ll32_gs_b03ec0 = {213, 0xb03ec0u, 4u, 216u, 0u, &l_b03ec0<PC24, Guest32Env>, &l_b03ec0<PC53, Guest32Env>};
// site 214 0xb5a1f0 MshdLayer_ReadLua: lift, EH frame -> guest path, pop 4, frame 200
static const Ll32GuestSite ll32_gs_b5a1f0 = {214, 0xb5a1f0u, 4u, 200u, 0u, &l_b5a1f0<PC24, Guest32Env>, &l_b5a1f0<PC53, Guest32Env>};
// site 215 0xb5aff0 MshdVersion_ReadLua: lift, EH frame -> guest path, pop 4, frame 196
static const Ll32GuestSite ll32_gs_b5aff0 = {215, 0xb5aff0u, 4u, 196u, 0u, &l_b5aff0<PC24, Guest32Env>, &l_b5aff0<PC53, Guest32Env>};
// site 216 0xb66000 LuaObject_IsBoolean: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_b66000(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(216, 0xb66000u, 0u, 64u, 4u, &l_b66000<PC24, Game32Env>, &l_b66000<PC53, Game32Env>, r, o); }
// site 217 0xb66270 LuaObject_GetNumber: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ll32_lh_b66270(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(217, 0xb66270u, 0u, 68u, 4u, &l_b66270<PC24, Game32Env>, &l_b66270<PC53, Game32Env>, r, o); }
// site 218 0xb66710 LuaObject_PushCString: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl ll32_lh_b66710(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(218, 0xb66710u, 4u, 68u, 1u, &l_b66710<PC24, Game32Env>, &l_b66710<PC53, Game32Env>, r, o); }
// site 219 0xb66790 LuaObject_SetCString: lift, pop 8, frame 68, 2 tu doi so
u32 __cdecl ll32_lh_b66790(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(219, 0xb66790u, 8u, 68u, 2u, &l_b66790<PC24, Game32Env>, &l_b66790<PC53, Game32Env>, r, o); }
// site 220 0xb66c00 LuaStateOwner_ConstructBorrowed: lift tu bsp_hybrid.exe, pop 4, frame 72, 1 tu doi so
u32 __cdecl ll32_lh_b66c00(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(220, 0xb66c00u, 4u, 72u, 1u, &lh_b66c00<PC24, Game32Env>, &lh_b66c00<PC53, Game32Env>, r, o); }
// site 221 0xb66fa0 LuaObject_CopyConstruct: lift tu bsp_hybrid.exe, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_b66fa0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(221, 0xb66fa0u, 4u, 76u, 1u, &lh_b66fa0<PC24, Game32Env>, &lh_b66fa0<PC53, Game32Env>, r, o); }
// site 222 0xb67190 LuaObject_IterateNext: lift tu bsp_hybrid.exe, pop 8, frame 92, 2 tu doi so
u32 __cdecl ll32_lh_b67190(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(222, 0xb67190u, 8u, 92u, 2u, &lh_b67190<PC24, Game32Env>, &lh_b67190<PC53, Game32Env>, r, o); }
// site 223 0xb67700 LuaObject_Destruct: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl ll32_lh_b67700(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(223, 0xb67700u, 0u, 80u, 4u, &l_b67700<PC24, Game32Env>, &l_b67700<PC53, Game32Env>, r, o); }
// site 224 0xb67720 LuaObject_GetByIndex: lift tu bsp_hybrid.exe, pop 8, frame 92, 2 tu doi so
u32 __cdecl ll32_lh_b67720(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(224, 0xb67720u, 8u, 92u, 2u, &lh_b67720<PC24, Game32Env>, &lh_b67720<PC53, Game32Env>, r, o); }
// site 225 0xb67800 LuaObject_GetByName: lift tu bsp_hybrid.exe, pop 8, frame 88, 2 tu doi so
u32 __cdecl ll32_lh_b67800(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(225, 0xb67800u, 8u, 88u, 2u, &lh_b67800<PC24, Game32Env>, &lh_b67800<PC53, Game32Env>, r, o); }
// site 226 0xb67930 LuaObject_NewTable: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_b67930(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(226, 0xb67930u, 4u, 76u, 1u, &l_b67930<PC24, Game32Env>, &l_b67930<PC53, Game32Env>, r, o); }
// site 227 0xb67f10 LuaObject_ReadPackedBgra: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl ll32_lh_b67f10(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(227, 0xb67f10u, 4u, 112u, 1u, &l_b67f10<PC24, Game32Env>, &l_b67f10<PC53, Game32Env>, r, o); }
// site 228 0xb68100 LuaObject_GetByNativeString_00b68100: lift, pop 8, frame 80, 2 tu doi so
u32 __cdecl ll32_lh_b68100(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(228, 0xb68100u, 8u, 80u, 2u, &l_b68100<PC24, Game32Env>, &l_b68100<PC53, Game32Env>, r, o); }
// site 229 0xb68550 LuaObject_GetTypeName: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ll32_lh_b68550(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(229, 0xb68550u, 4u, 72u, 1u, &l_b68550<PC24, Game32Env>, &l_b68550<PC53, Game32Env>, r, o); }
// site 230 0xb68d70 LuaObject_ResolveDotPath: lift, EH frame -> guest path, pop 12, frame 180
static const Ll32GuestSite ll32_gs_b68d70 = {230, 0xb68d70u, 12u, 180u, 0u, &l_b68d70<PC24, Guest32Env>, &l_b68d70<PC53, Guest32Env>};
// site 231 0xb692c0 LuaObject_GetPathAsString: lift, EH frame -> guest path, pop 8, frame 116
static const Ll32GuestSite ll32_gs_b692c0 = {231, 0xb692c0u, 8u, 116u, 0u, &l_b692c0<PC24, Guest32Env>, &l_b692c0<PC53, Guest32Env>};
// site 232 0xb69d40 LuaStateOwner_RunScriptWithOverrides: lift, EH frame -> guest path, pop 8, frame 112
static const Ll32GuestSite ll32_gs_b69d40 = {232, 0xb69d40u, 8u, 112u, 0u, &l_b69d40<PC24, Guest32Env>, &l_b69d40<PC53, Guest32Env>};
// site 233 0xb69e00 LuaStateOwner_DoFileCallback: lift, EH frame -> guest path, pop 0, frame 1360
static const Ll32GuestSite ll32_gs_b69e00 = {233, 0xb69e00u, 0u, 1360u, 0u, &l_b69e00<PC24, Guest32Env>, &l_b69e00<PC53, Guest32Env>};
// site 234 0xb69f20 LuaStateOwner_RegisterDoFile: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_b69f20(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(234, 0xb69f20u, 0u, 72u, 4u, &l_b69f20<PC24, Game32Env>, &l_b69f20<PC53, Game32Env>, r, o); }
// site 235 0xb6a020 LuaStateOwner_Open: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl ll32_lh_b6a020(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(235, 0xb6a020u, 4u, 100u, 1u, &l_b6a020<PC24, Game32Env>, &l_b6a020<PC53, Game32Env>, r, o); }
// site 236 0xb6a390 LuaObject_WriteLuaSourceText: lift, EH frame -> guest path, pop 24, frame 556
static const Ll32GuestSite ll32_gs_b6a390 = {236, 0xb6a390u, 24u, 556u, 0u, &l_b6a390<PC24, Guest32Env>, &l_b6a390<PC53, Guest32Env>};
// site 237 0xbd51e0 LuaObject_ReadVector2XY: lift, EH frame -> guest path, pop 20, frame 140
static const Ll32GuestSite ll32_gs_bd51e0 = {237, 0xbd51e0u, 20u, 140u, 0u, &l_bd51e0<PC24, Guest32Env>, &l_bd51e0<PC53, Guest32Env>};
// site 238 0xbd5790 LuaReader_LookupChild: lift, EH frame -> guest path, pop 8, frame 124
static const Ll32GuestSite ll32_gs_bd5790 = {238, 0xbd5790u, 8u, 124u, 0u, &l_bd5790<PC24, Guest32Env>, &l_bd5790<PC53, Guest32Env>};
// site 239 0xbd5f50 LuaReader_EnumerateKeys: lift, EH frame -> guest path, pop 4, frame 168
static const Ll32GuestSite ll32_gs_bd5f50 = {239, 0xbd5f50u, 4u, 168u, 0u, &l_bd5f50<PC24, Guest32Env>, &l_bd5f50<PC53, Guest32Env>};
// site 240 0xbd63b0 LuaReader_StoreValue: lift, EH frame -> guest path, pop 0, frame 216
static const Ll32GuestSite ll32_gs_bd63b0 = {240, 0xbd63b0u, 0u, 216u, 0u, &l_bd63b0<PC24, Guest32Env>, &l_bd63b0<PC53, Guest32Env>};
// site 241 0xbd68d0 LuaReader_ReadFieldOrDefault: lift, EH frame -> guest path, pop 24, frame 120
static const Ll32GuestSite ll32_gs_bd68d0 = {241, 0xbd68d0u, 24u, 120u, 0u, &l_bd68d0<PC24, Guest32Env>, &l_bd68d0<PC53, Guest32Env>};
// site 242 0xbd7000 LuaObject_WriteVector2XY: lift, EH frame -> guest path, pop 20, frame 104
static const Ll32GuestSite ll32_gs_bd7000 = {242, 0xbd7000u, 20u, 104u, 0u, &l_bd7000<PC24, Guest32Env>, &l_bd7000<PC53, Guest32Env>};
// site 243 0xbdef90 VfsManager_AppendLuaScriptOverrides: lift, EH frame -> guest path, pop 8, frame 168
static const Ll32GuestSite ll32_gs_bdef90 = {243, 0xbdef90u, 8u, 168u, 0u, &l_bdef90<PC24, Guest32Env>, &l_bdef90<PC53, Guest32Env>};
// site 244 0xc43ca0 Dyn_Body_InitFromDescriptor: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl ll32_lh_c43ca0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(244, 0xc43ca0u, 0u, 84u, 4u, &l_c43ca0<PC24, Game32Env>, &l_c43ca0<PC53, Game32Env>, r, o); }
// site 245 0xc64f93 EH_MissionEntityLock_Get: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_c64f93(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(245, 0xc64f93u, 0u, 64u, 4u, &l_c64f93<PC24, Game32Env>, &l_c64f93<PC53, Game32Env>, r, o); }
// site 246 0xca6ef9 EH_MissionEntity_LuaSelfObject: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_ca6ef9(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(246, 0xca6ef9u, 0u, 64u, 4u, &l_ca6ef9<PC24, Game32Env>, &l_ca6ef9<PC53, Game32Env>, r, o); }
// site 247 0xca70d0 EH_MissionEntity_OnKilledReleaseLuaSelf: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_ca70d0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(247, 0xca70d0u, 0u, 64u, 4u, &l_ca70d0<PC24, Game32Env>, &l_ca70d0<PC53, Game32Env>, r, o); }
// site 248 0xcc59a1 EHHandler_LuaReaderLookupChild_00cc59a1: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_cc59a1(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(248, 0xcc59a1u, 0u, 64u, 4u, &l_cc59a1<PC24, Game32Env>, &l_cc59a1<PC53, Game32Env>, r, o); }
// site 249 0xcc5af8 EHHandler_LuaReader_StoreValue_00cc5af8: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_cc5af8(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(249, 0xcc5af8u, 0u, 64u, 4u, &l_cc5af8<PC24, Game32Env>, &l_cc5af8<PC53, Game32Env>, r, o); }
// site 250 0xcc5b38 EHHandler_LuaReader_ReadFieldOrDefault_00cc5b38: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_cc5b38(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(250, 0xcc5b38u, 0u, 64u, 4u, &l_cc5b38<PC24, Game32Env>, &l_cc5b38<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall ll32_l_ac6be0(u32, u32) {
    __asm {
        push offset ll32_gs_ac6be0
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b02210(u32) {
    __asm {
        push offset ll32_gs_b02210
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b02fd0(u32) {
    __asm {
        push offset ll32_gs_b02fd0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b039f0(void) {
    __asm {
        push offset ll32_gs_b039f0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b03ec0(u32) {
    __asm {
        push offset ll32_gs_b03ec0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b5a1f0(u32) {
    __asm {
        push offset ll32_gs_b5a1f0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b5aff0(u32) {
    __asm {
        push offset ll32_gs_b5aff0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b66000(void) {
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
        call ll32_lh_b66000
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
        jmp dword ptr [ll32_orig + 864]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b66270(void) {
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
        call ll32_lh_b66270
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
        fld qword ptr [esp]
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
        jmp dword ptr [ll32_orig + 868]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b66710(u32) {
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
        call ll32_lh_b66710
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
        jmp dword ptr [ll32_orig + 872]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b66790(u32, u32) {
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
        call ll32_lh_b66790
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
        ret 8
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
        jmp dword ptr [ll32_orig + 876]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b66c00(u32) {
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
        call ll32_lh_b66c00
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
        jmp dword ptr [ll32_orig + 880]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b66fa0(u32) {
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
        call ll32_lh_b66fa0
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
        jmp dword ptr [ll32_orig + 884]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b67190(u32, u32) {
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
        call ll32_lh_b67190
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
        ret 8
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
        jmp dword ptr [ll32_orig + 888]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b67700(void) {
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
        call ll32_lh_b67700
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
        jmp dword ptr [ll32_orig + 892]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b67720(u32, u32) {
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
        call ll32_lh_b67720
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
        ret 8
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
        jmp dword ptr [ll32_orig + 896]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b67800(u32, u32) {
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
        call ll32_lh_b67800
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
        ret 8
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
        jmp dword ptr [ll32_orig + 900]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b67930(u32) {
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
        call ll32_lh_b67930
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
        jmp dword ptr [ll32_orig + 904]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b67f10(u32) {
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
        call ll32_lh_b67f10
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
        jmp dword ptr [ll32_orig + 908]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b68100(u32, u32) {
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
        call ll32_lh_b68100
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
        ret 8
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
        jmp dword ptr [ll32_orig + 912]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b68550(u32) {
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
        call ll32_lh_b68550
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
        jmp dword ptr [ll32_orig + 916]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b68d70(u32, u32, u32) {
    __asm {
        push offset ll32_gs_b68d70
        call ll32_guest_enter
        ret 12
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b692c0(u32, u32) {
    __asm {
        push offset ll32_gs_b692c0
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b69d40(u32, u32) {
    __asm {
        push offset ll32_gs_b69d40
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b69e00(void) {
    __asm {
        push offset ll32_gs_b69e00
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b69f20(void) {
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
        call ll32_lh_b69f20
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
        jmp dword ptr [ll32_orig + 936]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b6a020(u32) {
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
        call ll32_lh_b6a020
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
        jmp dword ptr [ll32_orig + 940]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_b6a390(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_b6a390
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bd51e0(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_bd51e0
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bd5790(u32, u32) {
    __asm {
        push offset ll32_gs_bd5790
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bd5f50(u32) {
    __asm {
        push offset ll32_gs_bd5f50
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bd63b0(void) {
    __asm {
        push offset ll32_gs_bd63b0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bd68d0(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_bd68d0
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bd7000(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_bd7000
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_bdef90(u32, u32) {
    __asm {
        push offset ll32_gs_bdef90
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_c43ca0(void) {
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
        call ll32_lh_c43ca0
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
        jmp dword ptr [ll32_orig + 976]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_c64f93(void) {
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
        call ll32_lh_c64f93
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
        jmp dword ptr [ll32_orig + 980]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_ca6ef9(void) {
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
        call ll32_lh_ca6ef9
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
        jmp dword ptr [ll32_orig + 984]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_ca70d0(void) {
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
        call ll32_lh_ca70d0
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
        jmp dword ptr [ll32_orig + 988]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_cc59a1(void) {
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
        call ll32_lh_cc59a1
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
        jmp dword ptr [ll32_orig + 992]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_cc5af8(void) {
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
        call ll32_lh_cc5af8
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
        jmp dword ptr [ll32_orig + 996]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_cc5b38(void) {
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
        call ll32_lh_cc5b38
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
        jmp dword ptr [ll32_orig + 1000]
    }
}
#endif
