// ll_game32_g0.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g0 [0x435f40..0x5c9b10]: helper (ll32_lh_<va>) + thunk naked (ll32_l_<va>) cua ham dich may ll_lifted_g0.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ll_game32_rt.h"
#include "ll_guest32.h"
#include "ll_lifted_g0.h"
using namespace lua_lift;

extern "C" {
// site 0 0x435f40 LuaGlobalTable_WriteArchiveText_00435F40: lift, EH frame -> guest path, pop 0, frame 164
static const Ll32GuestSite ll32_gs_435f40 = {0, 0x435f40u, 0u, 164u, 0u, &l_435f40<PC24, Guest32Env>, &l_435f40<PC53, Guest32Env>};
// site 1 0x436c50 ProfileManager_CopyLuaValueAcrossStates: lift, EH frame -> guest path, pop 12, frame 400
static const Ll32GuestSite ll32_gs_436c50 = {1, 0x436c50u, 12u, 400u, 0u, &l_436c50<PC24, Guest32Env>, &l_436c50<PC53, Guest32Env>};
// site 2 0x43c530 LuaTable_DumpSourceText: lift, EH frame -> guest path, pop 8, frame 256
static const Ll32GuestSite ll32_gs_43c530 = {2, 0x43c530u, 8u, 256u, 0u, &l_43c530<PC24, Guest32Env>, &l_43c530<PC53, Guest32Env>};
// site 3 0x43d8f0 LuaTable_CopyIntoPropertyBag: lift, EH frame -> guest path, pop 0, frame 144
static const Ll32GuestSite ll32_gs_43d8f0 = {3, 0x43d8f0u, 0u, 144u, 0u, &l_43d8f0<PC24, Guest32Env>, &l_43d8f0<PC53, Guest32Env>};
// site 4 0x43eef0 STL_LuaObject_ConstructAt_0043EEF0: lift, EH frame -> guest path, pop 0, frame 88
static const Ll32GuestSite ll32_gs_43eef0 = {4, 0x43eef0u, 0u, 88u, 0u, &l_43eef0<PC24, Guest32Env>, &l_43eef0<PC53, Guest32Env>};
// site 5 0x43faf0 STL_LuaObjectRange_CopyBackward_0043FAF0: lift, pop 0, frame 84, 7 tu doi so
u32 __cdecl ll32_lh_43faf0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(5, 0x43faf0u, 0u, 84u, 7u, &l_43faf0<PC24, Game32Env>, &l_43faf0<PC53, Game32Env>, r, o); }
// site 6 0x440600 std_Uninit_fill_n_LuaObject_00440600: lift, EH frame -> guest path, pop 16, frame 116
static const Ll32GuestSite ll32_gs_440600 = {6, 0x440600u, 16u, 116u, 0u, &l_440600<PC24, Guest32Env>, &l_440600<PC53, Guest32Env>};
// site 7 0x440f50 DeviceEntity_OnKilledLua: lift, EH frame -> guest path, pop 0, frame 148
static const Ll32GuestSite ll32_gs_440f50 = {7, 0x440f50u, 0u, 148u, 0u, &l_440f50<PC24, Guest32Env>, &l_440f50<PC53, Guest32Env>};
// site 8 0x441a70 LuaReader_Destruct: lift, EH frame -> guest path, pop 4, frame 88
static const Ll32GuestSite ll32_gs_441a70 = {8, 0x441a70u, 4u, 88u, 0u, &l_441a70<PC24, Guest32Env>, &l_441a70<PC53, Guest32Env>};
// site 9 0x454ef0 ShakeChannel_Evaluate: lift, pop 8, frame 124, 2 tu doi so
u32 __cdecl ll32_lh_454ef0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(9, 0x454ef0u, 8u, 124u, 2u, &l_454ef0<PC24, Game32Env>, &l_454ef0<PC53, Game32Env>, r, o); }
// site 10 0x4b21e0 WreckClass_ReadLuaFields: lift, EH frame -> guest path, pop 4, frame 180
static const Ll32GuestSite ll32_gs_4b21e0 = {10, 0x4b21e0u, 4u, 180u, 0u, &l_4b21e0<PC24, Guest32Env>, &l_4b21e0<PC53, Guest32Env>};
// site 11 0x4c40a0 Game_UpdateInMissionSubsystems: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_4c40a0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(11, 0x4c40a0u, 0u, 72u, 4u, &l_4c40a0<PC24, Game32Env>, &l_4c40a0<PC53, Game32Env>, r, o); }
// site 12 0x4cc510 Game_ReleaseMissionResultStorage: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl ll32_lh_4cc510(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(12, 0x4cc510u, 0u, 84u, 4u, &l_4cc510<PC24, Game32Env>, &l_4cc510<PC53, Game32Env>, r, o); }
// site 13 0x4d30f0 Game_RefillScriptedNameList: lift, EH frame -> guest path, pop 0, frame 200
static const Ll32GuestSite ll32_gs_4d30f0 = {13, 0x4d30f0u, 0u, 200u, 0u, &l_4d30f0<PC24, Guest32Env>, &l_4d30f0<PC53, Guest32Env>};
// site 14 0x4d32a0 Game_NilScriptAddedGlobals: lift, EH frame -> guest path, pop 0, frame 208
static const Ll32GuestSite ll32_gs_4d32a0 = {14, 0x4d32a0u, 0u, 208u, 0u, &l_4d32a0<PC24, Guest32Env>, &l_4d32a0<PC53, Guest32Env>};
// site 15 0x4d7ea0 Game_CheckMissionCompletion: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl ll32_lh_4d7ea0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(15, 0x4d7ea0u, 0u, 92u, 4u, &l_4d7ea0<PC24, Game32Env>, &l_4d7ea0<PC53, Game32Env>, r, o); }
// site 16 0x4fda50 VehicleClassLua_GetNameOrNoUnlock: lift, EH frame -> guest path, pop 8, frame 176
static const Ll32GuestSite ll32_gs_4fda50 = {16, 0x4fda50u, 8u, 176u, 0u, &l_4fda50<PC24, Guest32Env>, &l_4fda50<PC53, Guest32Env>};
// site 17 0x4fdfd0 LuaObject_ReadStringField_004fdfd0: lift, EH frame -> guest path, pop 20, frame 116
static const Ll32GuestSite ll32_gs_4fdfd0 = {17, 0x4fdfd0u, 20u, 116u, 0u, &l_4fdfd0<PC24, Guest32Env>, &l_4fdfd0<PC53, Guest32Env>};
// site 18 0x5806a0 MainMenu_GetSelectedMission: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ll32_lh_5806a0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(18, 0x5806a0u, 0u, 76u, 4u, &l_5806a0<PC24, Game32Env>, &l_5806a0<PC53, Game32Env>, r, o); }
// site 19 0x583e50 MainMenu_ClearObjectiveRows: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl ll32_lh_583e50(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(19, 0x583e50u, 0u, 100u, 4u, &l_583e50<PC24, Game32Env>, &l_583e50<PC53, Game32Env>, r, o); }
// site 20 0x585ff0 STL_MissionObjectivePair_DestroyStrings: lift, EH frame -> guest path, pop 0, frame 96
static const Ll32GuestSite ll32_gs_585ff0 = {20, 0x585ff0u, 0u, 96u, 0u, &l_585ff0<PC24, Guest32Env>, &l_585ff0<PC53, Guest32Env>};
// site 21 0x58b000 STL_MissionScalarTree_EraseRange_0058b000: lift, pop 20, frame 100, 5 tu doi so
u32 __cdecl ll32_lh_58b000(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(21, 0x58b000u, 20u, 100u, 5u, &l_58b000<PC24, Game32Env>, &l_58b000<PC53, Game32Env>, r, o); }
// site 22 0x58bdf0 MainMenu_StartSelectedMission: lift, EH frame -> guest path, pop 0, frame 132
static const Ll32GuestSite ll32_gs_58bdf0 = {22, 0x58bdf0u, 0u, 132u, 0u, &l_58bdf0<PC24, Guest32Env>, &l_58bdf0<PC53, Guest32Env>};
// site 23 0x58d9e0 MainMenuScreen_BuildMissionMapIcons: lift, EH frame -> guest path, pop 4, frame 228
static const Ll32GuestSite ll32_gs_58d9e0 = {23, 0x58d9e0u, 4u, 228u, 0u, &l_58d9e0<PC24, Guest32Env>, &l_58d9e0<PC53, Guest32Env>};
// site 24 0x58ffe0 STL_MissionObjectiveTree_Assign_0058ffe0: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl ll32_lh_58ffe0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(24, 0x58ffe0u, 4u, 100u, 1u, &l_58ffe0<PC24, Game32Env>, &l_58ffe0<PC53, Game32Env>, r, o); }
// site 25 0x591190 STL_MissionScalarTree_DestroyAt10_00591190: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl ll32_lh_591190(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(25, 0x591190u, 4u, 96u, 1u, &l_591190<PC24, Game32Env>, &l_591190<PC53, Game32Env>, r, o); }
// site 26 0x591f70 STL_MissionNestedCounterTree_Destroy_00591f70: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl ll32_lh_591f70(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(26, 0x591f70u, 0u, 96u, 4u, &l_591f70<PC24, Game32Env>, &l_591f70<PC53, Game32Env>, r, o); }
// site 27 0x5920b0 STL_MissionNestedCounterTree_Destroy_005920b0: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl ll32_lh_5920b0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(27, 0x5920b0u, 0u, 96u, 4u, &l_5920b0<PC24, Game32Env>, &l_5920b0<PC53, Game32Env>, r, o); }
// site 28 0x592640 MainMenu_OnPlayMissionPromptResult: lift, EH frame -> guest path, pop 4, frame 112
static const Ll32GuestSite ll32_gs_592640 = {28, 0x592640u, 4u, 112u, 0u, &l_592640<PC24, Guest32Env>, &l_592640<PC53, Guest32Env>};
// site 29 0x592ae0 STL_MissionDamageCounterTree_Clear_00592ae0: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_592ae0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(29, 0x592ae0u, 0u, 72u, 4u, &l_592ae0<PC24, Game32Env>, &l_592ae0<PC53, Game32Env>, r, o); }
// site 30 0x592f10 STL_MissionDamageCounterTree_EraseRange: lift, pop 20, frame 100, 5 tu doi so
u32 __cdecl ll32_lh_592f10(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(30, 0x592f10u, 20u, 100u, 5u, &l_592f10<PC24, Game32Env>, &l_592f10<PC53, Game32Env>, r, o); }
// site 31 0x593180 STL_MissionKillCounterTree_EraseRange: lift, pop 20, frame 100, 5 tu doi so
u32 __cdecl ll32_lh_593180(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(31, 0x593180u, 20u, 100u, 5u, &l_593180<PC24, Game32Env>, &l_593180<PC53, Game32Env>, r, o); }
// site 32 0x593ca0 MissionScoreRecord_Assign: lift, EH frame -> guest path, pop 4, frame 108
static const Ll32GuestSite ll32_gs_593ca0 = {32, 0x593ca0u, 4u, 108u, 0u, &l_593ca0<PC24, Guest32Env>, &l_593ca0<PC53, Guest32Env>};
// site 33 0x5944a0 STL_Tree_Buynode_MissionScorePair_005944a0: lift, EH frame -> guest path, pop 20, frame 108
static const Ll32GuestSite ll32_gs_5944a0 = {33, 0x5944a0u, 20u, 108u, 0u, &l_5944a0<PC24, Guest32Env>, &l_5944a0<PC53, Guest32Env>};
// site 34 0x5c0700 STL_HudMinimapIconMap_Subscript_005c0700: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl ll32_lh_5c0700(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(34, 0x5c0700u, 4u, 108u, 1u, &l_5c0700<PC24, Game32Env>, &l_5c0700<PC53, Game32Env>, r, o); }
// site 35 0x5c2840 MissionTreeScreen_OnListboxSelectionChangedNoOp: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl ll32_lh_5c2840(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(35, 0x5c2840u, 8u, 64u, 2u, &l_5c2840<PC24, Game32Env>, &l_5c2840<PC53, Game32Env>, r, o); }
// site 36 0x5c3de0 MissionTree_AdvanceToNextMission: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl ll32_lh_5c3de0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(36, 0x5c3de0u, 0u, 100u, 4u, &l_5c3de0<PC24, Game32Env>, &l_5c3de0<PC53, Game32Env>, r, o); }
// site 37 0x5c4d40 MissionSideBlock_Destruct: lift, EH frame -> guest path, pop 0, frame 104
static const Ll32GuestSite ll32_gs_5c4d40 = {37, 0x5c4d40u, 0u, 104u, 0u, &l_5c4d40<PC24, Guest32Env>, &l_5c4d40<PC53, Guest32Env>};
// site 38 0x5c7b80 MissionRecord_Assign_Provisional: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl ll32_lh_5c7b80(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(38, 0x5c7b80u, 4u, 108u, 1u, &l_5c7b80<PC24, Game32Env>, &l_5c7b80<PC53, Game32Env>, r, o); }
// site 39 0x5c8ae0 MissionRecord_Destroy_Provisional: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_5c8ae0 = {39, 0x5c8ae0u, 0u, 120u, 0u, &l_5c8ae0<PC24, Guest32Env>, &l_5c8ae0<PC53, Guest32Env>};
// site 40 0x5c9b10 MissionGroup_Clear: lift, EH frame -> guest path, pop 0, frame 80
static const Ll32GuestSite ll32_gs_5c9b10 = {40, 0x5c9b10u, 0u, 80u, 0u, &l_5c9b10<PC24, Guest32Env>, &l_5c9b10<PC53, Guest32Env>};
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall ll32_l_435f40(void) {
    __asm {
        push offset ll32_gs_435f40
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_436c50(u32, u32, u32) {
    __asm {
        push offset ll32_gs_436c50
        call ll32_guest_enter
        ret 12
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_43c530(u32, u32) {
    __asm {
        push offset ll32_gs_43c530
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_43d8f0(void) {
    __asm {
        push offset ll32_gs_43d8f0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_43eef0(void) {
    __asm {
        push offset ll32_gs_43eef0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_43faf0(void) {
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
        call ll32_lh_43faf0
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
        jmp dword ptr [ll32_orig + 20]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_440600(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_440600
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_440f50(void) {
    __asm {
        push offset ll32_gs_440f50
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_441a70(u32) {
    __asm {
        push offset ll32_gs_441a70
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_454ef0(u32, u32) {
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
        call ll32_lh_454ef0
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
        jmp dword ptr [ll32_orig + 36]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4b21e0(u32) {
    __asm {
        push offset ll32_gs_4b21e0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4c40a0(void) {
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
        call ll32_lh_4c40a0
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
        jmp dword ptr [ll32_orig + 44]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4cc510(void) {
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
        call ll32_lh_4cc510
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
        jmp dword ptr [ll32_orig + 48]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4d30f0(void) {
    __asm {
        push offset ll32_gs_4d30f0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4d32a0(void) {
    __asm {
        push offset ll32_gs_4d32a0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4d7ea0(void) {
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
        call ll32_lh_4d7ea0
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
        jmp dword ptr [ll32_orig + 60]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4fda50(u32, u32) {
    __asm {
        push offset ll32_gs_4fda50
        call ll32_guest_enter
        ret 8
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_4fdfd0(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_4fdfd0
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5806a0(void) {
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
        call ll32_lh_5806a0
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
        jmp dword ptr [ll32_orig + 72]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_583e50(void) {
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
        call ll32_lh_583e50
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
        jmp dword ptr [ll32_orig + 76]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_585ff0(void) {
    __asm {
        push offset ll32_gs_585ff0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_58b000(u32, u32, u32, u32, u32) {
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
        call ll32_lh_58b000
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
        jmp dword ptr [ll32_orig + 84]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_58bdf0(void) {
    __asm {
        push offset ll32_gs_58bdf0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_58d9e0(u32) {
    __asm {
        push offset ll32_gs_58d9e0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_58ffe0(u32) {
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
        call ll32_lh_58ffe0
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
        jmp dword ptr [ll32_orig + 96]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_591190(u32) {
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
        call ll32_lh_591190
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
        jmp dword ptr [ll32_orig + 100]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_591f70(void) {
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
        call ll32_lh_591f70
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
        jmp dword ptr [ll32_orig + 104]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5920b0(void) {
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
        call ll32_lh_5920b0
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
        jmp dword ptr [ll32_orig + 108]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_592640(u32) {
    __asm {
        push offset ll32_gs_592640
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_592ae0(void) {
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
        call ll32_lh_592ae0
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
        jmp dword ptr [ll32_orig + 116]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_592f10(u32, u32, u32, u32, u32) {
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
        call ll32_lh_592f10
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
        jmp dword ptr [ll32_orig + 120]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_593180(u32, u32, u32, u32, u32) {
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
        call ll32_lh_593180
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
        jmp dword ptr [ll32_orig + 124]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_593ca0(u32) {
    __asm {
        push offset ll32_gs_593ca0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5944a0(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_5944a0
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c0700(u32) {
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
        call ll32_lh_5c0700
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
        jmp dword ptr [ll32_orig + 136]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c2840(u32, u32) {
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
        call ll32_lh_5c2840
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
        jmp dword ptr [ll32_orig + 140]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c3de0(void) {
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
        call ll32_lh_5c3de0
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
        jmp dword ptr [ll32_orig + 144]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c4d40(void) {
    __asm {
        push offset ll32_gs_5c4d40
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c7b80(u32) {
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
        call ll32_lh_5c7b80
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
        jmp dword ptr [ll32_orig + 152]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c8ae0(void) {
    __asm {
        push offset ll32_gs_5c8ae0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5c9b10(void) {
    __asm {
        push offset ll32_gs_5c9b10
        call ll32_guest_enter
        ret
    }
}
#endif
