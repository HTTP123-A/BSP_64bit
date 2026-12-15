// ll_game32_g3.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g3 [0x8ade00..0x927b40]: helper (ll32_lh_<va>) + thunk naked (ll32_l_<va>) cua ham dich may ll_lifted_g3.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ll_game32_rt.h"
#include "ll_guest32.h"
#include "ll_lifted_g3.h"
using namespace lua_lift;

extern "C" {
// site 125 0x8ade00 Lua_MW_AddMatrixInterpolator: lift, EH frame -> guest path, pop 0, frame 1456
static const Ll32GuestSite ll32_gs_8ade00 = {125, 0x8ade00u, 0u, 1456u, 0u, &l_8ade00<PC24, Guest32Env>, &l_8ade00<PC53, Guest32Env>};
// site 126 0x8aecd0 LuaNative_GetClosestBorderZone: lift, EH frame -> guest path, pop 0, frame 1452
static const Ll32GuestSite ll32_gs_8aecd0 = {126, 0x8aecd0u, 0u, 1452u, 0u, &l_8aecd0<PC24, Guest32Env>, &l_8aecd0<PC53, Guest32Env>};
// site 127 0x8b2320 Lua_SetSimplifiedReconMultiplier: lift, EH frame -> guest path, pop 0, frame 1376
static const Ll32GuestSite ll32_gs_8b2320 = {127, 0x8b2320u, 0u, 1376u, 0u, &l_8b2320<PC24, Guest32Env>, &l_8b2320<PC53, Guest32Env>};
// site 128 0x8b60c0 LuaBinding_MovCam_SetSecondaryTarget: lift, EH frame -> guest path, pop 0, frame 1440
static const Ll32GuestSite ll32_gs_8b60c0 = {128, 0x8b60c0u, 0u, 1440u, 0u, &l_8b60c0<PC24, Guest32Env>, &l_8b60c0<PC53, Guest32Env>};
// site 129 0x8b9190 LuaScoring_SetMissionScore: lift, EH frame -> guest path, pop 0, frame 1404
static const Ll32GuestSite ll32_gs_8b9190 = {129, 0x8b9190u, 0u, 1404u, 0u, &l_8b9190<PC24, Guest32Env>, &l_8b9190<PC53, Guest32Env>};
// site 130 0x8b93c0 LuaScoring_GetMissionScore: lift, EH frame -> guest path, pop 0, frame 1384
static const Ll32GuestSite ll32_gs_8b93c0 = {130, 0x8b93c0u, 0u, 1384u, 0u, &l_8b93c0<PC24, Guest32Env>, &l_8b93c0<PC53, Guest32Env>};
// site 131 0x8c9f80 LuaGui_FindWidgetFromStringArg: lift, EH frame -> guest path, pop 0, frame 100
static const Ll32GuestSite ll32_gs_8c9f80 = {131, 0x8c9f80u, 0u, 100u, 0u, &l_8c9f80<PC24, Guest32Env>, &l_8c9f80<PC53, Guest32Env>};
// site 132 0x8cd440 LuaObjectives_Add: lift, EH frame -> guest path, pop 0, frame 1528
static const Ll32GuestSite ll32_gs_8cd440 = {132, 0x8cd440u, 0u, 1528u, 0u, &l_8cd440<PC24, Guest32Env>, &l_8cd440<PC53, Guest32Env>};
// site 133 0x8cdd60 LuaObjectives_AddUnit: lift, EH frame -> guest path, pop 0, frame 1484
static const Ll32GuestSite ll32_gs_8cdd60 = {133, 0x8cdd60u, 0u, 1484u, 0u, &l_8cdd60<PC24, Guest32Env>, &l_8cdd60<PC53, Guest32Env>};
// site 134 0x8ce510 LuaObjectives_RemoveUnit: lift, EH frame -> guest path, pop 0, frame 1484
static const Ll32GuestSite ll32_gs_8ce510 = {134, 0x8ce510u, 0u, 1484u, 0u, &l_8ce510<PC24, Guest32Env>, &l_8ce510<PC53, Guest32Env>};
// site 135 0x8cefc0 LuaBinding_GetPayload: lift, EH frame -> guest path, pop 0, frame 1444
static const Ll32GuestSite ll32_gs_8cefc0 = {135, 0x8cefc0u, 0u, 1444u, 0u, &l_8cefc0<PC24, Guest32Env>, &l_8cefc0<PC53, Guest32Env>};
// site 136 0x8da130 Objective_IsActive: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_8da130(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(136, 0x8da130u, 0u, 64u, 4u, &l_8da130<PC24, Game32Env>, &l_8da130<PC53, Game32Env>, r, o); }
// site 137 0x8da140 Objective_IsShownInHud: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_8da140(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(137, 0x8da140u, 0u, 64u, 4u, &l_8da140<PC24, Game32Env>, &l_8da140<PC53, Game32Env>, r, o); }
// site 138 0x8da170 objective_forward_slot04_008da170: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_8da170(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(138, 0x8da170u, 0u, 64u, 4u, &l_8da170<PC24, Game32Env>, &l_8da170<PC53, Game32Env>, r, o); }
// site 139 0x8dacd0 ObjectiveEntry_IsRevealedToLocalSide_Provisional: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ll32_lh_8dacd0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(139, 0x8dacd0u, 0u, 64u, 4u, &l_8dacd0<PC24, Game32Env>, &l_8dacd0<PC53, Game32Env>, r, o); }
// site 140 0x8dad30 ObjectiveEntry_GetPosition: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ll32_lh_8dad30(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(140, 0x8dad30u, 4u, 72u, 1u, &l_8dad30<PC24, Game32Env>, &l_8dad30<PC53, Game32Env>, r, o); }
// site 141 0x8dbf40 ObjectiveKind_FromName: lift, EH frame -> guest path, pop 8, frame 100
static const Ll32GuestSite ll32_gs_8dbf40 = {141, 0x8dbf40u, 8u, 100u, 0u, &l_8dbf40<PC24, Guest32Env>, &l_8dbf40<PC53, Guest32Env>};
// site 142 0x8dd5c0 Objective_Construct: lift, EH frame -> guest path, pop 16, frame 108
static const Ll32GuestSite ll32_gs_8dd5c0 = {142, 0x8dd5c0u, 16u, 108u, 0u, &l_8dd5c0<PC24, Guest32Env>, &l_8dd5c0<PC53, Guest32Env>};
// site 143 0x8ddbe0 ObjectiveSync_DescribeObjectives: lift, pop 4, frame 116, 1 tu doi so
u32 __cdecl ll32_lh_8ddbe0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(143, 0x8ddbe0u, 4u, 116u, 1u, &l_8ddbe0<PC24, Game32Env>, &l_8ddbe0<PC53, Game32Env>, r, o); }
// site 144 0x8ddd30 ObjectiveSet_RemovePositionFromNamedObjective: lift, EH frame -> guest path, pop 16, frame 160
static const Ll32GuestSite ll32_gs_8ddd30 = {144, 0x8ddd30u, 16u, 160u, 0u, &l_8ddd30<PC24, Guest32Env>, &l_8ddd30<PC53, Guest32Env>};
// site 145 0x8df000 ObjectiveSync_ReadObjectives: lift, EH frame -> guest path, pop 4, frame 128
static const Ll32GuestSite ll32_gs_8df000 = {145, 0x8df000u, 4u, 128u, 0u, &l_8df000<PC24, Guest32Env>, &l_8df000<PC53, Guest32Env>};
// site 146 0x8dfe50 Objective_ClearUnitMarkersAndEmpty: lift, EH frame -> guest path, pop 4, frame 148
static const Ll32GuestSite ll32_gs_8dfe50 = {146, 0x8dfe50u, 4u, 148u, 0u, &l_8dfe50<PC24, Guest32Env>, &l_8dfe50<PC53, Guest32Env>};
// site 147 0x8e0060 ObjectiveSync_ApplyObjAddEntity: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_8e0060(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(147, 0x8e0060u, 4u, 76u, 1u, &l_8e0060<PC24, Game32Env>, &l_8e0060<PC53, Game32Env>, r, o); }
// site 148 0x8e1720 ObjectiveSet_SendCreateSnapshotToPeer: lift, EH frame -> guest path, pop 4, frame 136
static const Ll32GuestSite ll32_gs_8e1720 = {148, 0x8e1720u, 4u, 136u, 0u, &l_8e1720<PC24, Guest32Env>, &l_8e1720<PC53, Guest32Env>};
// site 149 0x8e1f80 ObjectiveSet_Add: lift, EH frame -> guest path, pop 16, frame 156
static const Ll32GuestSite ll32_gs_8e1f80 = {149, 0x8e1f80u, 16u, 156u, 0u, &l_8e1f80<PC24, Guest32Env>, &l_8e1f80<PC53, Guest32Env>};
// site 150 0x8e9fd0 PowerUpManager_PrepareFromLua: lift, EH frame -> guest path, pop 4, frame 204
static const Ll32GuestSite ll32_gs_8e9fd0 = {150, 0x8e9fd0u, 4u, 204u, 0u, &l_8e9fd0<PC24, Guest32Env>, &l_8e9fd0<PC53, Guest32Env>};
// site 151 0x8ecec0 PowerupConfig_LoadLua: lift, EH frame -> guest path, pop 0, frame 5516
static const Ll32GuestSite ll32_gs_8ecec0 = {151, 0x8ecec0u, 0u, 5516u, 0u, &l_8ecec0<PC24, Guest32Env>, &l_8ecec0<PC53, Guest32Env>};
// site 152 0x8f2f70 SceneEnum_DeclareSymbolsFromLua: lift, EH frame -> guest path, pop 8, frame 208
static const Ll32GuestSite ll32_gs_8f2f70 = {152, 0x8f2f70u, 8u, 208u, 0u, &l_8f2f70<PC24, Guest32Env>, &l_8f2f70<PC53, Guest32Env>};
// site 153 0x907ca0 STL_MissionScoreTree672_AllocateBlankNode: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ll32_lh_907ca0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(153, 0x907ca0u, 0u, 68u, 4u, &l_907ca0<PC24, Game32Env>, &l_907ca0<PC53, Game32Env>, r, o); }
// site 154 0x90abb0 MissionScoreRecord_SendSync: lift, EH frame -> guest path, pop 0, frame 540
static const Ll32GuestSite ll32_gs_90abb0 = {154, 0x90abb0u, 0u, 540u, 0u, &l_90abb0<PC24, Guest32Env>, &l_90abb0<PC53, Guest32Env>};
// site 155 0x90cdd0 StringIntMap_SumNationMissions: lift, EH frame -> guest path, pop 4, frame 192
static const Ll32GuestSite ll32_gs_90cdd0 = {155, 0x90cdd0u, 4u, 192u, 0u, &l_90cdd0<PC24, Guest32Env>, &l_90cdd0<PC53, Guest32Env>};
// site 156 0x90d2f0 LuaObjectHolder_Destruct: lift, EH frame -> guest path, pop 0, frame 84
static const Ll32GuestSite ll32_gs_90d2f0 = {156, 0x90d2f0u, 0u, 84u, 0u, &l_90d2f0<PC24, Guest32Env>, &l_90d2f0<PC53, Guest32Env>};
// site 157 0x90f290 MissionScoring_SetSlotActionMedal: lift, pop 12, frame 68, 3 tu doi so
u32 __cdecl ll32_lh_90f290(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(157, 0x90f290u, 12u, 68u, 3u, &l_90f290<PC24, Game32Env>, &l_90f290<PC53, Game32Env>, r, o); }
// site 158 0x90fa40 MissionScoring_SyncProfileCounters: lift, EH frame -> guest path, pop 0, frame 532
static const Ll32GuestSite ll32_gs_90fa40 = {158, 0x90fa40u, 0u, 532u, 0u, &l_90fa40<PC24, Guest32Env>, &l_90fa40<PC53, Guest32Env>};
// site 159 0x9105f0 ObjectiveListsMessage_Apply: lift, EH frame -> guest path, pop 0, frame 104
static const Ll32GuestSite ll32_gs_9105f0 = {159, 0x9105f0u, 0u, 104u, 0u, &l_9105f0<PC24, Guest32Env>, &l_9105f0<PC53, Guest32Env>};
// site 160 0x913d80 MissionScoring_RecordComponentFailure: lift, EH frame -> guest path, pop 12, frame 232
static const Ll32GuestSite ll32_gs_913d80 = {160, 0x913d80u, 12u, 232u, 0u, &l_913d80<PC24, Guest32Env>, &l_913d80<PC53, Guest32Env>};
// site 161 0x9150a0 MissionScoring_ForceRefresh: lift, EH frame -> guest path, pop 4, frame 144
static const Ll32GuestSite ll32_gs_9150a0 = {161, 0x9150a0u, 4u, 144u, 0u, &l_9150a0<PC24, Guest32Env>, &l_9150a0<PC53, Guest32Env>};
// site 162 0x91ce90 MissionScoreRecord_ConstructNativeContainers_Provisional: lift, EH frame -> guest path, pop 0, frame 92
static const Ll32GuestSite ll32_gs_91ce90 = {162, 0x91ce90u, 0u, 92u, 0u, &l_91ce90<PC24, Guest32Env>, &l_91ce90<PC53, Guest32Env>};
// site 163 0x920f00 LuaTable_FormatSummary: lift, EH frame -> guest path, pop 28, frame 196
static const Ll32GuestSite ll32_gs_920f00 = {163, 0x920f00u, 28u, 196u, 0u, &l_920f00<PC24, Guest32Env>, &l_920f00<PC53, Guest32Env>};
// site 164 0x921360 LuaWatchList_FormatValues: lift, EH frame -> guest path, pop 4, frame 504
static const Ll32GuestSite ll32_gs_921360 = {164, 0x921360u, 4u, 504u, 0u, &l_921360<PC24, Guest32Env>, &l_921360<PC53, Guest32Env>};
// site 165 0x927050 MissionEntity_ApplySpawnDescriptor: lift, EH frame -> guest path, pop 0, frame 276
static const Ll32GuestSite ll32_gs_927050 = {165, 0x927050u, 0u, 276u, 0u, &l_927050<PC24, Guest32Env>, &l_927050<PC53, Guest32Env>};
// site 166 0x927b40 MissionEntity_LuaSelfObject: lift, EH frame -> guest path, pop 4, frame 132
static const Ll32GuestSite ll32_gs_927b40 = {166, 0x927b40u, 4u, 132u, 0u, &l_927b40<PC24, Guest32Env>, &l_927b40<PC53, Guest32Env>};
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall ll32_l_8ade00(void) {
    __asm {
        push offset ll32_gs_8ade00
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8aecd0(void) {
    __asm {
        push offset ll32_gs_8aecd0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8b2320(void) {
    __asm {
        push offset ll32_gs_8b2320
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8b60c0(void) {
    __asm {
        push offset ll32_gs_8b60c0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8b9190(void) {
    __asm {
        push offset ll32_gs_8b9190
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8b93c0(void) {
    __asm {
        push offset ll32_gs_8b93c0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8c9f80(void) {
    __asm {
        push offset ll32_gs_8c9f80
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8cd440(void) {
    __asm {
        push offset ll32_gs_8cd440
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8cdd60(void) {
    __asm {
        push offset ll32_gs_8cdd60
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8ce510(void) {
    __asm {
        push offset ll32_gs_8ce510
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8cefc0(void) {
    __asm {
        push offset ll32_gs_8cefc0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8da130(void) {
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
        call ll32_lh_8da130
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
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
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
        jmp dword ptr [ll32_orig + 544]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8da140(void) {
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
        call ll32_lh_8da140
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
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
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
        jmp dword ptr [ll32_orig + 548]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8da170(void) {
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
        call ll32_lh_8da170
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
        jmp dword ptr [ll32_orig + 552]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8dacd0(void) {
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
        call ll32_lh_8dacd0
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
        jmp dword ptr [ll32_orig + 556]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8dad30(u32) {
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
        call ll32_lh_8dad30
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
        jmp dword ptr [ll32_orig + 560]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8dbf40(u32, u32) {
    __asm {
        push offset ll32_gs_8dbf40
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8dd5c0(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_8dd5c0
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8ddbe0(u32) {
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
        call ll32_lh_8ddbe0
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
        jmp dword ptr [ll32_orig + 572]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8ddd30(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_8ddd30
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8df000(u32) {
    __asm {
        push offset ll32_gs_8df000
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8dfe50(u32) {
    __asm {
        push offset ll32_gs_8dfe50
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8e0060(u32) {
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
        call ll32_lh_8e0060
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
        jmp dword ptr [ll32_orig + 588]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8e1720(u32) {
    __asm {
        push offset ll32_gs_8e1720
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8e1f80(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_8e1f80
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8e9fd0(u32) {
    __asm {
        push offset ll32_gs_8e9fd0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8ecec0(void) {
    __asm {
        push offset ll32_gs_8ecec0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_8f2f70(u32, u32) {
    __asm {
        push offset ll32_gs_8f2f70
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_907ca0(void) {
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
        call ll32_lh_907ca0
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
        jmp dword ptr [ll32_orig + 612]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_90abb0(void) {
    __asm {
        push offset ll32_gs_90abb0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_90cdd0(u32) {
    __asm {
        push offset ll32_gs_90cdd0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_90d2f0(void) {
    __asm {
        push offset ll32_gs_90d2f0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_90f290(u32, u32, u32) {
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
        call ll32_lh_90f290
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
        jmp dword ptr [ll32_orig + 628]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_90fa40(void) {
    __asm {
        push offset ll32_gs_90fa40
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_9105f0(void) {
    __asm {
        push offset ll32_gs_9105f0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_913d80(u32, u32, u32) {
    __asm {
        push offset ll32_gs_913d80
        call ll32_guest_enter
        ret 12
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_9150a0(u32) {
    __asm {
        push offset ll32_gs_9150a0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_91ce90(void) {
    __asm {
        push offset ll32_gs_91ce90
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_920f00(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_920f00
        call ll32_guest_enter
        ret 28
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_921360(u32) {
    __asm {
        push offset ll32_gs_921360
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_927050(void) {
    __asm {
        push offset ll32_gs_927050
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_927b40(u32) {
    __asm {
        push offset ll32_gs_927b40
        call ll32_guest_enter
        ret 4
    }
}
#include "mixed_entry_905350.inc"
#include "mixed_entry_5c2f70.inc"
#endif
