// ll_game32_g2.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g2 [0x733ff0..0x8ac140]: helper (ll32_lh_<va>) + thunk naked (ll32_l_<va>) cua ham dich may ll_lifted_g2.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ll_game32_rt.h"
#include "ll_guest32.h"
#include "ll_lifted_g2.h"
using namespace lua_lift;

extern "C" {
// site 83 0x733ff0 MissionCountdown_Start: lift, pop 20, frame 88, 5 tu doi so
u32 __cdecl ll32_lh_733ff0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(83, 0x733ff0u, 20u, 88u, 5u, &l_733ff0<PC24, Game32Env>, &l_733ff0<PC53, Game32Env>, r, o); }
// site 84 0x734460 MissionNarrative_Read: lift, EH frame -> guest path, pop 4, frame 136
static const Ll32GuestSite ll32_gs_734460 = {84, 0x734460u, 4u, 136u, 0u, &l_734460<PC24, Guest32Env>, &l_734460<PC53, Guest32Env>};
// site 85 0x734b10 MissionNarrative_SendToParty: lift, EH frame -> guest path, pop 8, frame 140
static const Ll32GuestSite ll32_gs_734b10 = {85, 0x734b10u, 8u, 140u, 0u, &l_734b10<PC24, Guest32Env>, &l_734b10<PC53, Guest32Env>};
// site 86 0x734fa0 MissionNarrative_Clear: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl ll32_lh_734fa0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(86, 0x734fa0u, 0u, 80u, 4u, &l_734fa0<PC24, Game32Env>, &l_734fa0<PC53, Game32Env>, r, o); }
// site 87 0x735100 MissionNarrative_Update: lift, EH frame -> guest path, pop 4, frame 132
static const Ll32GuestSite ll32_gs_735100 = {87, 0x735100u, 4u, 132u, 0u, &l_735100<PC24, Guest32Env>, &l_735100<PC53, Guest32Env>};
// site 88 0x74d4a0 WreckableClass_ReadLuaFields: lift, EH frame -> guest path, pop 4, frame 156
static const Ll32GuestSite ll32_gs_74d4a0 = {88, 0x74d4a0u, 4u, 156u, 0u, &l_74d4a0<PC24, Guest32Env>, &l_74d4a0<PC53, Guest32Env>};
// site 89 0x753810 MetricsSystem_ReportMissionStart: lift, EH frame -> guest path, pop 8, frame 324
static const Ll32GuestSite ll32_gs_753810 = {89, 0x753810u, 8u, 324u, 0u, &l_753810<PC24, Guest32Env>, &l_753810<PC53, Guest32Env>};
// site 90 0x7556a0 MetricsSystem_ReportMissionEnd: lift, EH frame -> guest path, pop 0, frame 336
static const Ll32GuestSite ll32_gs_7556a0 = {90, 0x7556a0u, 0u, 336u, 0u, &l_7556a0<PC24, Guest32Env>, &l_7556a0<PC53, Guest32Env>};
// site 91 0x779af0 MissionEntity_OnKilledPlayerUnit: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ll32_lh_779af0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(91, 0x779af0u, 0u, 76u, 4u, &l_779af0<PC24, Game32Env>, &l_779af0<PC53, Game32Env>, r, o); }
// site 92 0x78eaa0 descriptor_identity_0078eaa0: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_78eaa0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(92, 0x78eaa0u, 0u, 64u, 4u, &l_78eaa0<PC24, Game32Env>, &l_78eaa0<PC53, Game32Env>, r, o); }
// site 93 0x78fd70 LuaTable_ReadXyz: lift, EH frame -> guest path, pop 0, frame 144
static const Ll32GuestSite ll32_gs_78fd70 = {93, 0x78fd70u, 0u, 144u, 0u, &l_78fd70<PC24, Guest32Env>, &l_78fd70<PC53, Guest32Env>};
// site 94 0x791c90 GoAroundModifier_Evaluate: lift, pop 12, frame 96, 3 tu doi so
u32 __cdecl ll32_lh_791c90(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(94, 0x791c90u, 12u, 96u, 3u, &l_791c90<PC24, Game32Env>, &l_791c90<PC53, Game32Env>, r, o); }
// site 95 0x7a3100 GoAroundModifier_ParseLua: lift, EH frame -> guest path, pop 4, frame 184
static const Ll32GuestSite ll32_gs_7a3100 = {95, 0x7a3100u, 4u, 184u, 0u, &l_7a3100<PC24, Guest32Env>, &l_7a3100<PC53, Guest32Env>};
// site 96 0x7aafd0 LuaObject_GetFloatField_007aafd0: lift, EH frame -> guest path, pop 20, frame 108
static const Ll32GuestSite ll32_gs_7aafd0 = {96, 0x7aafd0u, 20u, 108u, 0u, &l_7aafd0<PC24, Guest32Env>, &l_7aafd0<PC53, Guest32Env>};
// site 97 0x7ac780 MParatrooperClass_ReadLuaFields: lift, EH frame -> guest path, pop 4, frame 144
static const Ll32GuestSite ll32_gs_7ac780 = {97, 0x7ac780u, 4u, 144u, 0u, &l_7ac780<PC24, Guest32Env>, &l_7ac780<PC53, Guest32Env>};
// site 98 0x7fcd90 Rewards_EvaluateRankAward: lift, EH frame -> guest path, pop 4, frame 804
static const Ll32GuestSite ll32_gs_7fcd90 = {98, 0x7fcd90u, 4u, 804u, 0u, &l_7fcd90<PC24, Guest32Env>, &l_7fcd90<PC53, Guest32Env>};
// site 99 0x7fd510 STL_MissionScoreMapNode_EraseSubtree: lift, EH frame -> guest path, pop 4, frame 104
static const Ll32GuestSite ll32_gs_7fd510 = {99, 0x7fd510u, 4u, 104u, 0u, &l_7fd510<PC24, Guest32Env>, &l_7fd510<PC53, Guest32Env>};
// site 100 0x7fd780 MissionProgress_Destroy: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_7fd780 = {100, 0x7fd780u, 0u, 120u, 0u, &l_7fd780<PC24, Guest32Env>, &l_7fd780<PC53, Guest32Env>};
// site 101 0x8082a0 SensorClassTable_LoadFromLua: lift, EH frame -> guest path, pop 4, frame 456
static const Ll32GuestSite ll32_gs_8082a0 = {101, 0x8082a0u, 4u, 456u, 0u, &l_8082a0<PC24, Guest32Env>, &l_8082a0<PC53, Guest32Env>};
// site 102 0x83b5e0 GameSettings_LoadFromLuaGlobals: lift, EH frame -> guest path, pop 0, frame 3384
static const Ll32GuestSite ll32_gs_83b5e0 = {102, 0x83b5e0u, 0u, 3384u, 0u, &l_83b5e0<PC24, Guest32Env>, &l_83b5e0<PC53, Guest32Env>};
// site 103 0x8429c0 VehicleClass_ReadLuaFieldsThunk_008429c0: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ll32_lh_8429c0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(103, 0x8429c0u, 4u, 64u, 1u, &l_8429c0<PC24, Game32Env>, &l_8429c0<PC53, Game32Env>, r, o); }
// site 104 0x865ab0 RainDescriptor_Update: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl ll32_lh_865ab0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(104, 0x865ab0u, 0u, 100u, 4u, &l_865ab0<PC24, Game32Env>, &l_865ab0<PC53, Game32Env>, r, o); }
// site 105 0x865cf0 RainDescriptor_GetSingleton: lift, EH frame -> guest path, pop 0, frame 80
static const Ll32GuestSite ll32_gs_865cf0 = {105, 0x865cf0u, 0u, 80u, 0u, &l_865cf0<PC24, Guest32Env>, &l_865cf0<PC53, Guest32Env>};
// site 106 0x875670 StepJobInterpolation_GetDescriptor: lift, EH frame -> guest path, pop 0, frame 92
static const Ll32GuestSite ll32_gs_875670 = {106, 0x875670u, 0u, 92u, 0u, &l_875670<PC24, Guest32Env>, &l_875670<PC53, Guest32Env>};
// site 107 0x875750 StepJobWave2_GetDescriptor: lift, EH frame -> guest path, pop 0, frame 92
static const Ll32GuestSite ll32_gs_875750 = {107, 0x875750u, 0u, 92u, 0u, &l_875750<PC24, Guest32Env>, &l_875750<PC53, Guest32Env>};
// site 108 0x87ca80 DamageableClass_ReadLuaFields: lift, EH frame -> guest path, pop 4, frame 340
static const Ll32GuestSite ll32_gs_87ca80 = {108, 0x87ca80u, 4u, 340u, 0u, &l_87ca80<PC24, Guest32Env>, &l_87ca80<PC53, Guest32Env>};
// site 109 0x885fb0 MissionLuaHost_RunScriptWithVariants: lift, EH frame -> guest path, pop 8, frame 120
static const Ll32GuestSite ll32_gs_885fb0 = {109, 0x885fb0u, 8u, 120u, 0u, &l_885fb0<PC24, Guest32Env>, &l_885fb0<PC53, Guest32Env>};
// site 110 0x886370 MissionLua_RunScriptFolder: lift, EH frame -> guest path, pop 8, frame 196
static const Ll32GuestSite ll32_gs_886370 = {110, 0x886370u, 8u, 196u, 0u, &l_886370<PC24, Guest32Env>, &l_886370<PC53, Guest32Env>};
// site 111 0x886e00 MissionLua_BuildVariantFromStack: lift, EH frame -> guest path, pop 16, frame 312
static const Ll32GuestSite ll32_gs_886e00 = {111, 0x886e00u, 16u, 312u, 0u, &l_886e00<PC24, Guest32Env>, &l_886e00<PC53, Guest32Env>};
// site 112 0x8876b0 MissionLuaDeferredCall_Destruct: lift, EH frame -> guest path, pop 0, frame 100
static const Ll32GuestSite ll32_gs_8876b0 = {112, 0x8876b0u, 0u, 100u, 0u, &l_8876b0<PC24, Guest32Env>, &l_8876b0<PC53, Guest32Env>};
// site 113 0x887c30 MissionLuaCallQueue_InsertNode: lift, EH frame -> guest path, pop 12, frame 104
static const Ll32GuestSite ll32_gs_887c30 = {113, 0x887c30u, 12u, 104u, 0u, &l_887c30<PC24, Guest32Env>, &l_887c30<PC53, Guest32Env>};
// site 114 0x887e50 MissionLuaHost_CallNamedThreadSafe: lift, EH frame -> guest path, pop 20, frame 168
static const Ll32GuestSite ll32_gs_887e50 = {114, 0x887e50u, 20u, 168u, 0u, &l_887e50<PC24, Guest32Env>, &l_887e50<PC53, Guest32Env>};
// site 115 0x888230 MissionLuaHost_DrainQueuedCalls: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl ll32_lh_888230(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(115, 0x888230u, 0u, 92u, 4u, &l_888230<PC24, Game32Env>, &l_888230<PC53, Game32Env>, r, o); }
// site 116 0x8890f0 Game_IsScriptLoadActive: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_8890f0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(116, 0x8890f0u, 0u, 64u, 4u, &l_8890f0<PC24, Game32Env>, &l_8890f0<PC53, Game32Env>, r, o); }
// site 117 0x88b1b0 MissionEntity_FindByName: lift, EH frame -> guest path, pop 8, frame 108
static const Ll32GuestSite ll32_gs_88b1b0 = {117, 0x88b1b0u, 8u, 108u, 0u, &l_88b1b0<PC24, Guest32Env>, &l_88b1b0<PC53, Guest32Env>};
// site 118 0x88ba30 LuaObject_SetVector3Fields: lift, EH frame -> guest path, pop 0, frame 116
static const Ll32GuestSite ll32_gs_88ba30 = {118, 0x88ba30u, 0u, 116u, 0u, &l_88ba30<PC24, Guest32Env>, &l_88ba30<PC53, Guest32Env>};
// site 119 0x88ffd0 LuaBinding_SetFormationShape: lift, EH frame -> guest path, pop 0, frame 1424
static const Ll32GuestSite ll32_gs_88ffd0 = {119, 0x88ffd0u, 0u, 1424u, 0u, &l_88ffd0<PC24, Guest32Env>, &l_88ffd0<PC53, Guest32Env>};
// site 120 0x891d50 LuaBinding_ShipUseCatapult: lift, EH frame -> guest path, pop 0, frame 1420
static const Ll32GuestSite ll32_gs_891d50 = {120, 0x891d50u, 0u, 1420u, 0u, &l_891d50<PC24, Guest32Env>, &l_891d50<PC53, Guest32Env>};
// site 121 0x891fb0 LuaBinding_GameCameraLookAtTarget: lift, EH frame -> guest path, pop 0, frame 1440
static const Ll32GuestSite ll32_gs_891fb0 = {121, 0x891fb0u, 0u, 1440u, 0u, &l_891fb0<PC24, Guest32Env>, &l_891fb0<PC53, Guest32Env>};
// site 122 0x8a3e70 LuaBinding_PilotMoveOnPath: lift, EH frame -> guest path, pop 0, frame 1440
static const Ll32GuestSite ll32_gs_8a3e70 = {122, 0x8a3e70u, 0u, 1440u, 0u, &l_8a3e70<PC24, Guest32Env>, &l_8a3e70<PC53, Guest32Env>};
// site 123 0x8a4c90 LuaBinding_PilotSetTarget: lift, EH frame -> guest path, pop 0, frame 1420
static const Ll32GuestSite ll32_gs_8a4c90 = {123, 0x8a4c90u, 0u, 1420u, 0u, &l_8a4c90<PC24, Guest32Env>, &l_8a4c90<PC53, Guest32Env>};
// site 124 0x8ac140 Lua_AddUntouchableUnit: lift, EH frame -> guest path, pop 0, frame 1376
static const Ll32GuestSite ll32_gs_8ac140 = {124, 0x8ac140u, 0u, 1376u, 0u, &l_8ac140<PC24, Guest32Env>, &l_8ac140<PC53, Guest32Env>};
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall ll32_l_733ff0(u32, u32, u32, u32, u32) {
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
        call ll32_lh_733ff0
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
        jmp dword ptr [ll32_orig + 332]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_734460(u32) {
    __asm {
        push offset ll32_gs_734460
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_734b10(u32, u32) {
    __asm {
        push offset ll32_gs_734b10
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_734fa0(void) {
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
        call ll32_lh_734fa0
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
        jmp dword ptr [ll32_orig + 344]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_735100(u32) {
    __asm {
        push offset ll32_gs_735100
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_74d4a0(u32) {
    __asm {
        push offset ll32_gs_74d4a0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_753810(u32, u32) {
    __asm {
        push offset ll32_gs_753810
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7556a0(void) {
    __asm {
        push offset ll32_gs_7556a0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_779af0(void) {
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
        call ll32_lh_779af0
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
        jmp dword ptr [ll32_orig + 364]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_78eaa0(void) {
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
        call ll32_lh_78eaa0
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
        jmp dword ptr [ll32_orig + 368]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_78fd70(void) {
    __asm {
        push offset ll32_gs_78fd70
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_791c90(u32, u32, u32) {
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
        call ll32_lh_791c90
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
        ret 12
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
        jmp dword ptr [ll32_orig + 376]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7a3100(u32) {
    __asm {
        push offset ll32_gs_7a3100
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7aafd0(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_7aafd0
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7ac780(u32) {
    __asm {
        push offset ll32_gs_7ac780
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7fcd90(u32) {
    __asm {
        push offset ll32_gs_7fcd90
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7fd510(u32) {
    __asm {
        push offset ll32_gs_7fd510
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_7fd780(void) {
    __asm {
        push offset ll32_gs_7fd780
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8082a0(u32) {
    __asm {
        push offset ll32_gs_8082a0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_83b5e0(void) {
    __asm {
        push offset ll32_gs_83b5e0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8429c0(u32) {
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
        call ll32_lh_8429c0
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
        jmp dword ptr [ll32_orig + 412]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_865ab0(void) {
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
        call ll32_lh_865ab0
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
        jmp dword ptr [ll32_orig + 416]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_865cf0(void) {
    __asm {
        push offset ll32_gs_865cf0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_875670(void) {
    __asm {
        push offset ll32_gs_875670
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_875750(void) {
    __asm {
        push offset ll32_gs_875750
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_87ca80(u32) {
    __asm {
        push offset ll32_gs_87ca80
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_885fb0(u32, u32) {
    __asm {
        push offset ll32_gs_885fb0
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_886370(u32, u32) {
    __asm {
        push offset ll32_gs_886370
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_886e00(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_886e00
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8876b0(void) {
    __asm {
        push offset ll32_gs_8876b0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_887c30(u32, u32, u32) {
    __asm {
        push offset ll32_gs_887c30
        call ll32_guest_enter
        ret 12
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_887e50(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_887e50
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_888230(void) {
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
        call ll32_lh_888230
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
        jmp dword ptr [ll32_orig + 460]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8890f0(void) {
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
        call ll32_lh_8890f0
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
        jmp dword ptr [ll32_orig + 464]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_88b1b0(u32, u32) {
    __asm {
        push offset ll32_gs_88b1b0
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_88ba30(void) {
    __asm {
        push offset ll32_gs_88ba30
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_88ffd0(void) {
    __asm {
        push offset ll32_gs_88ffd0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_891d50(void) {
    __asm {
        push offset ll32_gs_891d50
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_891fb0(void) {
    __asm {
        push offset ll32_gs_891fb0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8a3e70(void) {
    __asm {
        push offset ll32_gs_8a3e70
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8a4c90(void) {
    __asm {
        push offset ll32_gs_8a4c90
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8ac140(void) {
    __asm {
        push offset ll32_gs_8ac140
        call ll32_guest_enter
        ret
    }
}
#endif
