// ll_game32_g1.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g1 [0x5c9b60..0x700330]: helper (ll32_lh_<va>) + thunk naked (ll32_l_<va>) cua ham dich may ll_lifted_g1.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ll_game32_rt.h"
#include "ll_guest32.h"
#include "ll_lifted_g1.h"
using namespace lua_lift;

extern "C" {
// site 41 0x5c9b60 MissionTree_DestroyGroup: lift, EH frame -> guest path, pop 0, frame 96
static const Ll32GuestSite ll32_gs_5c9b60 = {41, 0x5c9b60u, 0u, 96u, 0u, &l_5c9b60<PC24, Guest32Env>, &l_5c9b60<PC53, Guest32Env>};
// site 42 0x5ca300 MissionTree_CopyGroupRange: lift, EH frame -> guest path, pop 16, frame 116
static const Ll32GuestSite ll32_gs_5ca300 = {42, 0x5ca300u, 16u, 116u, 0u, &l_5ca300<PC24, Guest32Env>, &l_5ca300<PC53, Guest32Env>};
// site 43 0x5ca900 MissionTreeScreen_Destruct: lift, EH frame -> guest path, pop 0, frame 88
static const Ll32GuestSite ll32_gs_5ca900 = {43, 0x5ca900u, 0u, 88u, 0u, &l_5ca900<PC24, Guest32Env>, &l_5ca900<PC53, Guest32Env>};
// site 44 0x5e2f00 Game_SyncLobbySettingsFromLua: lift, EH frame -> guest path, pop 0, frame 184
static const Ll32GuestSite ll32_gs_5e2f00 = {44, 0x5e2f00u, 0u, 184u, 0u, &l_5e2f00<PC24, Guest32Env>, &l_5e2f00<PC53, Guest32Env>};
// site 45 0x5ed5d0 HudObjectivesScreen_SetExpanded: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl ll32_lh_5ed5d0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(45, 0x5ed5d0u, 4u, 96u, 1u, &l_5ed5d0<PC24, Game32Env>, &l_5ed5d0<PC53, Game32Env>, r, o); }
// site 46 0x5ee440 HudObjectivesScreen_Construct: lift, EH frame -> guest path, pop 0, frame 84
static const Ll32GuestSite ll32_gs_5ee440 = {46, 0x5ee440u, 0u, 84u, 0u, &l_5ee440<PC24, Guest32Env>, &l_5ee440<PC53, Guest32Env>};
// site 47 0x5eea00 HudObjectivesScreen_Enter: lift, EH frame -> guest path, pop 0, frame 128
static const Ll32GuestSite ll32_gs_5eea00 = {47, 0x5eea00u, 0u, 128u, 0u, &l_5eea00<PC24, Guest32Env>, &l_5eea00<PC53, Guest32Env>};
// site 48 0x5eef60 HudObjectivesScreen_Update: lift, pop 4, frame 152, 1 tu doi so
u32 __cdecl ll32_lh_5eef60(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(48, 0x5eef60u, 4u, 152u, 1u, &l_5eef60<PC24, Game32Env>, &l_5eef60<PC53, Game32Env>, r, o); }
// site 49 0x626c50 LuaOptionTables_ApplyDefaultStrings: lift, pop 0, frame 116, 4 tu doi so
u32 __cdecl ll32_lh_626c50(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(49, 0x626c50u, 0u, 116u, 4u, &l_626c50<PC24, Game32Env>, &l_626c50<PC53, Game32Env>, r, o); }
// site 50 0x627960 MissionObjectives_RebuildLists: lift, EH frame -> guest path, pop 0, frame 424
static const Ll32GuestSite ll32_gs_627960 = {50, 0x627960u, 0u, 424u, 0u, &l_627960<PC24, Guest32Env>, &l_627960<PC53, Guest32Env>};
// site 51 0x62bb60 STL_Map_Subscript_0062BB60: lift, EH frame -> guest path, pop 4, frame 156
static const Ll32GuestSite ll32_gs_62bb60 = {51, 0x62bb60u, 4u, 156u, 0u, &l_62bb60<PC24, Guest32Env>, &l_62bb60<PC53, Guest32Env>};
// site 52 0x667eb0 STL_Map_U16Int_Subscript_00667eb0: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl ll32_lh_667eb0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(52, 0x667eb0u, 4u, 108u, 1u, &l_667eb0<PC24, Game32Env>, &l_667eb0<PC53, Game32Env>, r, o); }
// site 53 0x66e610 STL_Map_U16Map_Subscript_0066e610: lift, EH frame -> guest path, pop 4, frame 156
static const Ll32GuestSite ll32_gs_66e610 = {53, 0x66e610u, 4u, 156u, 0u, &l_66e610<PC24, Guest32Env>, &l_66e610<PC53, Guest32Env>};
// site 54 0x68ee00 AwardTracker_DropMissionSeenHint: lift, EH frame -> guest path, pop 4, frame 168
static const Ll32GuestSite ll32_gs_68ee00 = {54, 0x68ee00u, 4u, 168u, 0u, &l_68ee00<PC24, Guest32Env>, &l_68ee00<PC53, Guest32Env>};
// site 55 0x6ad600 Game_ClearMissionLuaGlobals: lift, EH frame -> guest path, pop 0, frame 168
static const Ll32GuestSite ll32_gs_6ad600 = {55, 0x6ad600u, 0u, 168u, 0u, &l_6ad600<PC24, Guest32Env>, &l_6ad600<PC53, Guest32Env>};
// site 56 0x6addc0 MissionLoad_ResolveTableRefByStringKey: lift, EH frame -> guest path, pop 28, frame 220
static const Ll32GuestSite ll32_gs_6addc0 = {56, 0x6addc0u, 28u, 220u, 0u, &l_6addc0<PC24, Guest32Env>, &l_6addc0<PC53, Guest32Env>};
// site 57 0x6aedc0 MissionSave_EncodeEntityRefByIntKey: lift, EH frame -> guest path, pop 20, frame 140
static const Ll32GuestSite ll32_gs_6aedc0 = {57, 0x6aedc0u, 20u, 140u, 0u, &l_6aedc0<PC24, Guest32Env>, &l_6aedc0<PC53, Guest32Env>};
// site 58 0x6aef70 MissionSave_EncodeEntityRefByNumberKey: lift, EH frame -> guest path, pop 24, frame 140
static const Ll32GuestSite ll32_gs_6aef70 = {58, 0x6aef70u, 24u, 140u, 0u, &l_6aef70<PC24, Guest32Env>, &l_6aef70<PC53, Guest32Env>};
// site 59 0x6af420 MissionEntityNameMap_Rebuild: lift, EH frame -> guest path, pop 0, frame 264
static const Ll32GuestSite ll32_gs_6af420 = {59, 0x6af420u, 0u, 264u, 0u, &l_6af420<PC24, Guest32Env>, &l_6af420<PC53, Guest32Env>};
// site 60 0x6af870 MissionEntityNameMap_Destruct: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl ll32_lh_6af870(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(60, 0x6af870u, 0u, 96u, 4u, &l_6af870<PC24, Game32Env>, &l_6af870<PC53, Game32Env>, r, o); }
// site 61 0x6aff90 MissionLuaFunctionNames_Destruct: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_6aff90 = {61, 0x6aff90u, 0u, 120u, 0u, &l_6aff90<PC24, Guest32Env>, &l_6aff90<PC53, Guest32Env>};
// site 62 0x6b0020 MissionLoad_DecodeTableByStringKey: lift, EH frame -> guest path, pop 28, frame 288
static const Ll32GuestSite ll32_gs_6b0020 = {62, 0x6b0020u, 28u, 288u, 0u, &l_6b0020<PC24, Guest32Env>, &l_6b0020<PC53, Guest32Env>};
// site 63 0x6b0650 MissionSave_NameTablesByIntKey: lift, EH frame -> guest path, pop 24, frame 272
static const Ll32GuestSite ll32_gs_6b0650 = {63, 0x6b0650u, 24u, 272u, 0u, &l_6b0650<PC24, Guest32Env>, &l_6b0650<PC53, Guest32Env>};
// site 64 0x6b0be0 MissionLoad_DecodeTableByNumberKey: lift, EH frame -> guest path, pop 24, frame 288
static const Ll32GuestSite ll32_gs_6b0be0 = {64, 0x6b0be0u, 24u, 288u, 0u, &l_6b0be0<PC24, Guest32Env>, &l_6b0be0<PC53, Guest32Env>};
// site 65 0x6b1190 MissionSave_StripTableNames: lift, EH frame -> guest path, pop 20, frame 208
static const Ll32GuestSite ll32_gs_6b1190 = {65, 0x6b1190u, 20u, 208u, 0u, &l_6b1190<PC24, Guest32Env>, &l_6b1190<PC53, Guest32Env>};
// site 66 0x6b1490 MissionLoad_StripVisitMarks: lift, EH frame -> guest path, pop 20, frame 228
static const Ll32GuestSite ll32_gs_6b1490 = {66, 0x6b1490u, 20u, 228u, 0u, &l_6b1490<PC24, Guest32Env>, &l_6b1490<PC53, Guest32Env>};
// site 67 0x6b1e40 MissionSave_NameTablesByNumberKey: lift, EH frame -> guest path, pop 24, frame 276
static const Ll32GuestSite ll32_gs_6b1e40 = {67, 0x6b1e40u, 24u, 276u, 0u, &l_6b1e40<PC24, Guest32Env>, &l_6b1e40<PC53, Guest32Env>};
// site 68 0x6b23e0 MissionLoad_DecodeLuaState: lift, EH frame -> guest path, pop 0, frame 268
static const Ll32GuestSite ll32_gs_6b23e0 = {68, 0x6b23e0u, 0u, 268u, 0u, &l_6b23e0<PC24, Guest32Env>, &l_6b23e0<PC53, Guest32Env>};
// site 69 0x6b2fc0 MissionSave_EncodeFunctionRefByNumberKey: lift, EH frame -> guest path, pop 24, frame 132
static const Ll32GuestSite ll32_gs_6b2fc0 = {69, 0x6b2fc0u, 24u, 132u, 0u, &l_6b2fc0<PC24, Guest32Env>, &l_6b2fc0<PC53, Guest32Env>};
// site 70 0x6b3fd0 MissionSave_EncodeTableByStringKey: lift, EH frame -> guest path, pop 32, frame 396
static const Ll32GuestSite ll32_gs_6b3fd0 = {70, 0x6b3fd0u, 32u, 396u, 0u, &l_6b3fd0<PC24, Guest32Env>, &l_6b3fd0<PC53, Guest32Env>};
// site 71 0x6b4cb0 MissionSave_EncodeTableByNumberKey: lift, EH frame -> guest path, pop 28, frame 396
static const Ll32GuestSite ll32_gs_6b4cb0 = {71, 0x6b4cb0u, 28u, 396u, 0u, &l_6b4cb0<PC24, Guest32Env>, &l_6b4cb0<PC53, Guest32Env>};
// site 72 0x6b5bf0 MissionSave_EncodeTableByCStringKey: lift, EH frame -> guest path, pop 28, frame 392
static const Ll32GuestSite ll32_gs_6b5bf0 = {72, 0x6b5bf0u, 28u, 392u, 0u, &l_6b5bf0<PC24, Guest32Env>, &l_6b5bf0<PC53, Guest32Env>};
// site 73 0x6b68c0 MissionSave_EncodeLuaState: lift, EH frame -> guest path, pop 0, frame 336
static const Ll32GuestSite ll32_gs_6b68c0 = {73, 0x6b68c0u, 0u, 336u, 0u, &l_6b68c0<PC24, Guest32Env>, &l_6b68c0<PC53, Guest32Env>};
// site 74 0x6b8000 LuaStack_ToBoolean: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ll32_lh_6b8000(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(74, 0x6b8000u, 4u, 64u, 1u, &l_6b8000<PC24, Game32Env>, &l_6b8000<PC53, Game32Env>, r, o); }
// site 75 0x6b8120 LuaMachine_PushString: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ll32_lh_6b8120(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(75, 0x6b8120u, 4u, 64u, 1u, &l_6b8120<PC24, Game32Env>, &l_6b8120<PC53, Game32Env>, r, o); }
// site 76 0x6b8470 LuaMachine_GetTable: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ll32_lh_6b8470(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(76, 0x6b8470u, 4u, 64u, 1u, &l_6b8470<PC24, Game32Env>, &l_6b8470<PC53, Game32Env>, r, o); }
// site 77 0x6b8740 LuaMachine_Construct: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ll32_lh_6b8740(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(77, 0x6b8740u, 0u, 76u, 4u, &l_6b8740<PC24, Game32Env>, &l_6b8740<PC53, Game32Env>, r, o); }
// site 78 0x6c19d0 AirOpsBlock_DeclareLuaProperties: lift, EH frame -> guest path, pop 4, frame 140
static const Ll32GuestSite ll32_gs_6c19d0 = {78, 0x6c19d0u, 4u, 140u, 0u, &l_6c19d0<PC24, Guest32Env>, &l_6c19d0<PC53, Guest32Env>};
// site 79 0x6d0b80 RunwayClass_ReadLuaFields: lift, EH frame -> guest path, pop 4, frame 132
static const Ll32GuestSite ll32_gs_6d0b80 = {79, 0x6d0b80u, 4u, 132u, 0u, &l_6d0b80<PC24, Guest32Env>, &l_6d0b80<PC53, Guest32Env>};
// site 80 0x6edfc0 MissionLuaVariantMap_InitHead_006edfc0: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ll32_lh_6edfc0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(80, 0x6edfc0u, 0u, 68u, 4u, &l_6edfc0<PC24, Game32Env>, &l_6edfc0<PC53, Game32Env>, r, o); }
// site 81 0x6ee4e0 LuaVariantMap_InsertUnique: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl ll32_lh_6ee4e0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(81, 0x6ee4e0u, 8u, 108u, 2u, &l_6ee4e0<PC24, Game32Env>, &l_6ee4e0<PC53, Game32Env>, r, o); }
// site 82 0x700330 LuaObject_ReadNumberField_00700330: lift, EH frame -> guest path, pop 20, frame 108
static const Ll32GuestSite ll32_gs_700330 = {82, 0x700330u, 20u, 108u, 0u, &l_700330<PC24, Guest32Env>, &l_700330<PC53, Guest32Env>};
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall ll32_l_5c9b60(void) {
    __asm {
        push offset ll32_gs_5c9b60
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5ca300(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_5ca300
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5ca900(void) {
    __asm {
        push offset ll32_gs_5ca900
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5e2f00(void) {
    __asm {
        push offset ll32_gs_5e2f00
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5ed5d0(u32) {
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
        call ll32_lh_5ed5d0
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
        jmp dword ptr [ll32_orig + 180]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5ee440(void) {
    __asm {
        push offset ll32_gs_5ee440
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5eea00(void) {
    __asm {
        push offset ll32_gs_5eea00
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_5eef60(u32) {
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
        call ll32_lh_5eef60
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
        jmp dword ptr [ll32_orig + 192]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_626c50(void) {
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
        call ll32_lh_626c50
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
        jmp dword ptr [ll32_orig + 196]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_627960(void) {
    __asm {
        push offset ll32_gs_627960
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_62bb60(u32) {
    __asm {
        push offset ll32_gs_62bb60
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_667eb0(u32) {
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
        call ll32_lh_667eb0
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
        jmp dword ptr [ll32_orig + 208]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_66e610(u32) {
    __asm {
        push offset ll32_gs_66e610
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_68ee00(u32) {
    __asm {
        push offset ll32_gs_68ee00
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6ad600(void) {
    __asm {
        push offset ll32_gs_6ad600
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6addc0(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6addc0
        call ll32_guest_enter
        ret 28
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6aedc0(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6aedc0
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6aef70(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6aef70
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6af420(void) {
    __asm {
        push offset ll32_gs_6af420
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6af870(void) {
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
        call ll32_lh_6af870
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
        jmp dword ptr [ll32_orig + 240]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6aff90(void) {
    __asm {
        push offset ll32_gs_6aff90
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b0020(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b0020
        call ll32_guest_enter
        ret 28
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b0650(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b0650
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b0be0(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b0be0
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b1190(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b1190
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b1490(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b1490
        call ll32_guest_enter
        ret 20
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b1e40(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b1e40
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b23e0(void) {
    __asm {
        push offset ll32_gs_6b23e0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b2fc0(u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b2fc0
        call ll32_guest_enter
        ret 24
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b3fd0(u32, u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b3fd0
        call ll32_guest_enter
        ret 32
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b4cb0(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b4cb0
        call ll32_guest_enter
        ret 28
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b5bf0(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_6b5bf0
        call ll32_guest_enter
        ret 28
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b68c0(void) {
    __asm {
        push offset ll32_gs_6b68c0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b8000(u32) {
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
        call ll32_lh_6b8000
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
        jmp dword ptr [ll32_orig + 296]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b8120(u32) {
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
        call ll32_lh_6b8120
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
        jmp dword ptr [ll32_orig + 300]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b8470(u32) {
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
        call ll32_lh_6b8470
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
        jmp dword ptr [ll32_orig + 304]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6b8740(void) {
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
        call ll32_lh_6b8740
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
        jmp dword ptr [ll32_orig + 308]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6c19d0(u32) {
    __asm {
        push offset ll32_gs_6c19d0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6d0b80(u32) {
    __asm {
        push offset ll32_gs_6d0b80
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6edfc0(void) {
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
        call ll32_lh_6edfc0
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
        jmp dword ptr [ll32_orig + 320]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_6ee4e0(u32, u32) {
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
        call ll32_lh_6ee4e0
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
        jmp dword ptr [ll32_orig + 324]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_700330(u32, u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_700330
        call ll32_guest_enter
        ret 20
    }
}
#endif
