// ll_game32_g4.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g4 [0x927f60..0xac6600]: helper (ll32_lh_<va>) + thunk naked (ll32_l_<va>) cua ham dich may ll_lifted_g4.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "ll_game32_rt.h"
#include "ll_guest32.h"
#include "ll_lifted_g4.h"
using namespace lua_lift;

extern "C" {
// site 167 0x927f60 MissionScoring_NotifyEntity: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl ll32_lh_927f60(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(167, 0x927f60u, 0u, 88u, 4u, &l_927f60<PC24, Game32Env>, &l_927f60<PC53, Game32Env>, r, o); }
// site 168 0x928a00 MissionEntity_CreateLuaSelfTable: lift, EH frame -> guest path, pop 0, frame 180
static const Ll32GuestSite ll32_gs_928a00 = {168, 0x928a00u, 0u, 180u, 0u, &l_928a00<PC24, Guest32Env>, &l_928a00<PC53, Guest32Env>};
// site 169 0x928c80 MissionEntity_OnKilledReleaseLuaSelf: lift, EH frame -> guest path, pop 0, frame 168
static const Ll32GuestSite ll32_gs_928c80 = {169, 0x928c80u, 0u, 168u, 0u, &l_928c80<PC24, Guest32Env>, &l_928c80<PC53, Guest32Env>};
// site 170 0x928f50 MissionEntity_SetPartyRaceLuaMirror: lift, EH frame -> guest path, pop 12, frame 124
static const Ll32GuestSite ll32_gs_928f50 = {170, 0x928f50u, 12u, 124u, 0u, &l_928f50<PC24, Guest32Env>, &l_928f50<PC53, Guest32Env>};
// site 171 0x9290a0 MissionEntity_RegisterLuaScript: lift, EH frame -> guest path, pop 16, frame 108
static const Ll32GuestSite ll32_gs_9290a0 = {171, 0x9290a0u, 16u, 108u, 0u, &l_9290a0<PC24, Guest32Env>, &l_9290a0<PC53, Guest32Env>};
// site 172 0x929150 EntityThink_CallScriptFunction: lift, EH frame -> guest path, pop 0, frame 104
static const Ll32GuestSite ll32_gs_929150 = {172, 0x929150u, 0u, 104u, 0u, &l_929150<PC24, Guest32Env>, &l_929150<PC53, Guest32Env>};
// site 173 0x929800 MissionEntity_PublishLuaDead: lift, EH frame -> guest path, pop 0, frame 252
static const Ll32GuestSite ll32_gs_929800 = {173, 0x929800u, 0u, 252u, 0u, &l_929800<PC24, Guest32Env>, &l_929800<PC53, Guest32Env>};
// site 174 0x949750 SpawnManager_LuaSpawnNew: lift, EH frame -> guest path, pop 4, frame 2232
static const Ll32GuestSite ll32_gs_949750 = {174, 0x949750u, 4u, 2232u, 0u, &l_949750<PC24, Guest32Env>, &l_949750<PC53, Guest32Env>};
// site 175 0x95c1c0 Scene_ClassPreloadAliasForLuaClass: lift, EH frame -> guest path, pop 0, frame 232
static const Ll32GuestSite ll32_gs_95c1c0 = {175, 0x95c1c0u, 0u, 232u, 0u, &l_95c1c0<PC24, Guest32Env>, &l_95c1c0<PC53, Guest32Env>};
// site 176 0x95e5b0 Unit_ReadCommonLuaProperties: lift, EH frame -> guest path, pop 0, frame 132
static const Ll32GuestSite ll32_gs_95e5b0 = {176, 0x95e5b0u, 0u, 132u, 0u, &l_95e5b0<PC24, Guest32Env>, &l_95e5b0<PC53, Guest32Env>};
// site 177 0x960230 VehicleClass_ReadLuaFields: lift, EH frame -> guest path, pop 4, frame 684
static const Ll32GuestSite ll32_gs_960230 = {177, 0x960230u, 4u, 684u, 0u, &l_960230<PC24, Guest32Env>, &l_960230<PC53, Guest32Env>};
// site 178 0x964020 VehicleClass_CreateFromLuaType_Unreferenced: lift, EH frame -> guest path, pop 0, frame 228
static const Ll32GuestSite ll32_gs_964020 = {178, 0x964020u, 0u, 228u, 0u, &l_964020<PC24, Guest32Env>, &l_964020<PC53, Guest32Env>};
// site 179 0x968940 FireSubscription_Matches: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_968940(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(179, 0x968940u, 4u, 76u, 1u, &l_968940<PC24, Game32Env>, &l_968940<PC53, Game32Env>, r, o); }
// site 180 0x968e00 GenerateSubscription_Matches: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_968e00(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(180, 0x968e00u, 4u, 76u, 1u, &l_968e00<PC24, Game32Env>, &l_968e00<PC53, Game32Env>, r, o); }
// site 181 0x968ff0 EntityKilledSubscription_Matches: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_968ff0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(181, 0x968ff0u, 4u, 76u, 1u, &l_968ff0<PC24, Game32Env>, &l_968ff0<PC53, Game32Env>, r, o); }
// site 182 0x9690b0 HpEventSubscription_Matches: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ll32_lh_9690b0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(182, 0x9690b0u, 4u, 76u, 1u, &l_9690b0<PC24, Game32Env>, &l_9690b0<PC53, Game32Env>, r, o); }
// site 183 0x971130 MusicOverSubscription_Load: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl ll32_lh_971130(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(183, 0x971130u, 4u, 88u, 1u, &l_971130<PC24, Game32Env>, &l_971130<PC53, Game32Env>, r, o); }
// site 184 0x9728a0 LeakSubscription_Load: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl ll32_lh_9728a0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(184, 0x9728a0u, 4u, 88u, 1u, &l_9728a0<PC24, Game32Env>, &l_9728a0<PC53, Game32Env>, r, o); }
// site 185 0x972920 FireSubscription_Load: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl ll32_lh_972920(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(185, 0x972920u, 4u, 88u, 1u, &l_972920<PC24, Game32Env>, &l_972920<PC53, Game32Env>, r, o); }
// site 186 0x972fe0 HpEventSubscription_Load: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl ll32_lh_972fe0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(186, 0x972fe0u, 4u, 96u, 1u, &l_972fe0<PC24, Game32Env>, &l_972fe0<PC53, Game32Env>, r, o); }
// site 187 0x979140 SubscriptionSet_MatchesOrEmpty: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl ll32_lh_979140(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(187, 0x979140u, 4u, 92u, 1u, &l_979140<PC24, Game32Env>, &l_979140<PC53, Game32Env>, r, o); }
// site 188 0x97a330 ReconSubscription_Destruct: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_97a330 = {188, 0x97a330u, 0u, 120u, 0u, &l_97a330<PC24, Guest32Env>, &l_97a330<PC53, Guest32Env>};
// site 189 0x97b140 StockSubscription_Destruct: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_97b140 = {189, 0x97b140u, 0u, 120u, 0u, &l_97b140<PC24, Guest32Env>, &l_97b140<PC53, Guest32Env>};
// site 190 0x97c6d0 ZoneSubscription_Construct: lift, EH frame -> guest path, pop 0, frame 96
static const Ll32GuestSite ll32_gs_97c6d0 = {190, 0x97c6d0u, 0u, 96u, 0u, &l_97c6d0<PC24, Guest32Env>, &l_97c6d0<PC53, Guest32Env>};
// site 191 0x97cb80 GuiSubscription_Destruct: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_97cb80 = {191, 0x97cb80u, 0u, 120u, 0u, &l_97cb80<PC24, Guest32Env>, &l_97cb80<PC53, Guest32Env>};
// site 192 0x97ccf0 GenerateSubscription_Destruct: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_97ccf0 = {192, 0x97ccf0u, 0u, 120u, 0u, &l_97ccf0<PC24, Guest32Env>, &l_97ccf0<PC53, Guest32Env>};
// site 193 0x97cfa0 MusicOverSubscription_Destruct: lift, EH frame -> guest path, pop 0, frame 116
static const Ll32GuestSite ll32_gs_97cfa0 = {193, 0x97cfa0u, 0u, 116u, 0u, &l_97cfa0<PC24, Guest32Env>, &l_97cfa0<PC53, Guest32Env>};
// site 194 0x97d040 ChatSubscription_Construct: lift, EH frame -> guest path, pop 0, frame 96
static const Ll32GuestSite ll32_gs_97d040 = {194, 0x97d040u, 0u, 96u, 0u, &l_97d040<PC24, Guest32Env>, &l_97d040<PC53, Guest32Env>};
// site 195 0x97d120 ChatSubscription_Destruct: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_97d120 = {195, 0x97d120u, 0u, 120u, 0u, &l_97d120<PC24, Guest32Env>, &l_97d120<PC53, Guest32Env>};
// site 196 0x97d380 HpEventSubscription_Construct: lift, EH frame -> guest path, pop 0, frame 92
static const Ll32GuestSite ll32_gs_97d380 = {196, 0x97d380u, 0u, 92u, 0u, &l_97d380<PC24, Guest32Env>, &l_97d380<PC53, Guest32Env>};
// site 197 0xa13960 AiCommandMove_DescribeLua: lift, EH frame -> guest path, pop 4, frame 124
static const Ll32GuestSite ll32_gs_a13960 = {197, 0xa13960u, 4u, 124u, 0u, &l_a13960<PC24, Guest32Env>, &l_a13960<PC53, Guest32Env>};
// site 198 0xa16ef0 AiGroup_CreateFromScript: lift, EH frame -> guest path, pop 0, frame 120
static const Ll32GuestSite ll32_gs_a16ef0 = {198, 0xa16ef0u, 0u, 120u, 0u, &l_a16ef0<PC24, Guest32Env>, &l_a16ef0<PC53, Guest32Env>};
// site 199 0xa2eee0 AiGroup_FillLuaInfo: lift, EH frame -> guest path, pop 4, frame 252
static const Ll32GuestSite ll32_gs_a2eee0 = {199, 0xa2eee0u, 4u, 252u, 0u, &l_a2eee0<PC24, Guest32Env>, &l_a2eee0<PC53, Guest32Env>};
// site 200 0xa38430 LuaBinding_AISetTargetWeight: lift, EH frame -> guest path, pop 0, frame 1408
static const Ll32GuestSite ll32_gs_a38430 = {200, 0xa38430u, 0u, 1408u, 0u, &l_a38430<PC24, Guest32Env>, &l_a38430<PC53, Guest32Env>};
// site 201 0xa666e0 luaB_pairs: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_a666e0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(201, 0xa666e0u, 0u, 72u, 4u, &l_a666e0<PC24, Game32Env>, &l_a666e0<PC53, Game32Env>, r, o); }
// site 202 0xa66cb0 luaB_newproxy: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_a66cb0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(202, 0xa66cb0u, 0u, 72u, 4u, &l_a66cb0<PC24, Game32Env>, &l_a66cb0<PC53, Game32Env>, r, o); }
// site 203 0xa66ed0 luaB_auxwrap: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_a66ed0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(203, 0xa66ed0u, 0u, 72u, 4u, &l_a66ed0<PC24, Game32Env>, &l_a66ed0<PC53, Game32Env>, r, o); }
// site 204 0xa67210 luaopen_base: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ll32_lh_a67210(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(204, 0xa67210u, 0u, 72u, 4u, &l_a67210<PC24, Game32Env>, &l_a67210<PC53, Game32Env>, r, o); }
// site 205 0xa672d0 luaA_pushobject: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ll32_lh_a672d0(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(205, 0xa672d0u, 0u, 68u, 4u, &l_a672d0<PC24, Game32Env>, &l_a672d0<PC53, Game32Env>, r, o); }
// site 206 0xa7ff80 SoundSystem_InitializeLuaConfiguration: lift, EH frame -> guest path, pop 0, frame 2384
static const Ll32GuestSite ll32_gs_a7ff80 = {206, 0xa7ff80u, 0u, 2384u, 0u, &l_a7ff80<PC24, Guest32Env>, &l_a7ff80<PC53, Guest32Env>};
// site 207 0xac5770 GuiLayer_ComposeScriptPath: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl ll32_lh_ac5770(Ll32Regs* r, Ll32Out* o) { return ll32_run_lift(207, 0xac5770u, 4u, 96u, 1u, &l_ac5770<PC24, Game32Env>, &l_ac5770<PC53, Game32Env>, r, o); }
// site 208 0xac6600 GuiLayer_ConstructFromScript: lift, EH frame -> guest path, pop 12, frame 1372
static const Ll32GuestSite ll32_gs_ac6600 = {208, 0xac6600u, 12u, 1372u, 0u, &l_ac6600<PC24, Guest32Env>, &l_ac6600<PC53, Guest32Env>};
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
extern "C" __declspec(naked) void __stdcall ll32_l_927f60(void) {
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
        call ll32_lh_927f60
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
        jmp dword ptr [ll32_orig + 668]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_928a00(void) {
    __asm {
        push offset ll32_gs_928a00
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_928c80(void) {
    __asm {
        push offset ll32_gs_928c80
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_928f50(u32, u32, u32) {
    __asm {
        push offset ll32_gs_928f50
        call ll32_guest_enter
        ret 12
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_9290a0(u32, u32, u32, u32) {
    __asm {
        push offset ll32_gs_9290a0
        call ll32_guest_enter
        ret 16
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_929150(void) {
    __asm {
        push offset ll32_gs_929150
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_929800(void) {
    __asm {
        push offset ll32_gs_929800
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_949750(u32) {
    __asm {
        push offset ll32_gs_949750
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_95c1c0(void) {
    __asm {
        push offset ll32_gs_95c1c0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_95e5b0(void) {
    __asm {
        push offset ll32_gs_95e5b0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_960230(u32) {
    __asm {
        push offset ll32_gs_960230
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_964020(void) {
    __asm {
        push offset ll32_gs_964020
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_968940(u32) {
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
        call ll32_lh_968940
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
        jmp dword ptr [ll32_orig + 716]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_968e00(u32) {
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
        call ll32_lh_968e00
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
        jmp dword ptr [ll32_orig + 720]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_968ff0(u32) {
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
        call ll32_lh_968ff0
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
        jmp dword ptr [ll32_orig + 724]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_9690b0(u32) {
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
        call ll32_lh_9690b0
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
        jmp dword ptr [ll32_orig + 728]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_971130(u32) {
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
        call ll32_lh_971130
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
        jmp dword ptr [ll32_orig + 732]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_9728a0(u32) {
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
        call ll32_lh_9728a0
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
        jmp dword ptr [ll32_orig + 736]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_972920(u32) {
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
        call ll32_lh_972920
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
        jmp dword ptr [ll32_orig + 740]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_972fe0(u32) {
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
        call ll32_lh_972fe0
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
        jmp dword ptr [ll32_orig + 744]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_979140(u32) {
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
        call ll32_lh_979140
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
        jmp dword ptr [ll32_orig + 748]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97a330(void) {
    __asm {
        push offset ll32_gs_97a330
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97b140(void) {
    __asm {
        push offset ll32_gs_97b140
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97c6d0(void) {
    __asm {
        push offset ll32_gs_97c6d0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97cb80(void) {
    __asm {
        push offset ll32_gs_97cb80
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97ccf0(void) {
    __asm {
        push offset ll32_gs_97ccf0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97cfa0(void) {
    __asm {
        push offset ll32_gs_97cfa0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97d040(void) {
    __asm {
        push offset ll32_gs_97d040
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97d120(void) {
    __asm {
        push offset ll32_gs_97d120
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_97d380(void) {
    __asm {
        push offset ll32_gs_97d380
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a13960(u32) {
    __asm {
        push offset ll32_gs_a13960
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a16ef0(void) {
    __asm {
        push offset ll32_gs_a16ef0
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a2eee0(u32) {
    __asm {
        push offset ll32_gs_a2eee0
        call ll32_guest_enter
        ret 4
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a38430(void) {
    __asm {
        push offset ll32_gs_a38430
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a666e0(void) {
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
        call ll32_lh_a666e0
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
        jmp dword ptr [ll32_orig + 804]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a66cb0(void) {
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
        call ll32_lh_a66cb0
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
        jmp dword ptr [ll32_orig + 808]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a66ed0(void) {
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
        call ll32_lh_a66ed0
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
        jmp dword ptr [ll32_orig + 812]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a67210(void) {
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
        call ll32_lh_a67210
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
        jmp dword ptr [ll32_orig + 816]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a672d0(void) {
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
        call ll32_lh_a672d0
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
        jmp dword ptr [ll32_orig + 820]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_a7ff80(void) {
    __asm {
        push offset ll32_gs_a7ff80
        call ll32_guest_enter
        ret
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_ac5770(u32) {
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
        call ll32_lh_ac5770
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
        jmp dword ptr [ll32_orig + 828]
    }
}
extern "C" __declspec(naked) void __stdcall ll32_l_ac6600(u32, u32, u32) {
    __asm {
        push offset ll32_gs_ac6600
        call ll32_guest_enter
        ret 12
    }
}
#endif
