// xnetworka3e510e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3e510e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3e510e {
namespace {
// A3E510
u8 XenonSystemManager_HasSelectedUser(XenonSystemManager* self) {
    return self->field_119;
}

// A3E520
u8 XenonSystemManager_IsLiveEnabledAccount(XenonSystemManager* self) {
    return self->field_11A;
}

// A3E530
s32 XenonSystemManager_GetSlotState8C(XenonSystemManager* self, s32 slot) {
    return at<s32>(self, slot * 4 + 140);
}

// A3E560
bool XLiveSystem_LaunchUpdate(s32 arg1, s32 arg2) {
    if (arg1 == 0) return false;
    struct { Object_2 part; u8 rest[28]; } local_{};
    Object_2& local = local_.part;
    std::memset(&local, 0, 60u);
    local.field_0 = 60;
    local.field_4 = 1024;
    local.field_C = kText_open;
    local.field_10 = arg1;
    local.field_14 = arg2;
    local.field_1C = 5;
    return call<s32>(imported(kImport_ShellExecuteExA), 0, {&local}) != 0;
}

// A3E5D0
u64 XenonSystemManager_GetOnlineXuid(XenonSystemManager* self) {
    const s32 value_3B8 = self->field_3B8;
    if (value_3B8 == 1) return 0ull;
    u64 local[5]{};
    exe::XUserGetSigninInfo(value_3B8, 2, local);
    return *local;
}

// A3E600
void XLiveManager_RefreshProfileName_Provisional(XLiveManager* self, u32 arg1) {
    u32 local[32]{};
    if (arg1 & 1 && exe::function_A4D566(0, local, 128) == 0) {
        void* p = &self->field_90;
        const s32 strcmp = exe::strcmp(p, local);
        if (strcmp != 0) {
            std::memcpy(p, local, 128u);
            if (self->field_11C == 0) {
                const s32 value_18 = self->field_18;
                if (value_18 != 0) call(u32(value_18), 0);
            }
        }
    }
}

// A3E6A0
void XLiveManager_RestartSignin_Provisional(XLiveManager* self) {
    if (self->field_120 != 0 && self->field_3BC != 0) self->field_3BC = 0;
    self->field_119 = 0;
    self->field_11A = 0;
    self->field_11C = 1;
    self->field_2F = 0;
    self->field_2D = 0;
    self->field_2E = 0;
    self->field_120 = 0;
    self->field_124 = -1;
    self->field_3B8 = 1;
    self->field_2C = 1;
    self->field_31 = 0;
}

// A3E700
void XLiveSystem_ResetUiSlots(XLiveSystem* self) {
    self->field_3B0 = 0;
    self->field_3B4 = 1;
    self->field_3B8 = 1;
}

// A3EAC0
s32 XenonSystemManager_GetActiveUserSlot(XenonSystemManager* self) {
    return self->field_11C;
}

// A3EAD0
s32 XenonSystemManager_GetSelectedSignInState(XenonSystemManager* self) {
    return at<s32>(self, self->field_11C * 4 + 140);
}

// A3EAE0
void* XenonSystemManager_GetSelectedUsername(XenonSystemManager* self) {
    return as<void>(advance(self, self->field_11C * 128 + 144));
}

// A3EB00
u64 XenonSystemManager_GetActiveXuid(XenonSystemManager* self) {
    return at<u64>(self, self->field_11C * 8 + 272);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_HasSelectedUser), "auto_network", "XenonSystemManager_HasSelectedUser", GAME_MEMBER(XenonSystemManager_HasSelectedUser)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_IsLiveEnabledAccount), "auto_network", "XenonSystemManager_IsLiveEnabledAccount", GAME_MEMBER(XenonSystemManager_IsLiveEnabledAccount)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetSlotState8C), "auto_network", "XenonSystemManager_GetSlotState8C", GAME_MEMBER(XenonSystemManager_GetSlotState8C)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_LaunchUpdate), "auto_network", "XLiveSystem_LaunchUpdate", GAME_STDCALL(XLiveSystem_LaunchUpdate)},
    {EXE_ROW(fn::network::XenonSystemManager_GetOnlineXuid), "auto_network", "XenonSystemManager_GetOnlineXuid", GAME_MEMBER(XenonSystemManager_GetOnlineXuid)},
    {EXE_ROW(fn::network::BSP_XLiveManager_RefreshProfileName_Provisional), "auto_network", "XLiveManager_RefreshProfileName_Provisional", GAME_MEMBER(XLiveManager_RefreshProfileName_Provisional)},
    {EXE_ROW(fn::network::BSP_XLiveManager_RestartSignin_Provisional), "auto_network", "XLiveManager_RestartSignin_Provisional", GAME_MEMBER(XLiveManager_RestartSignin_Provisional)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_ResetUiSlots), "auto_network", "XLiveSystem_ResetUiSlots", GAME_MEMBER(XLiveSystem_ResetUiSlots)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetActiveUserSlot), "auto_network", "XenonSystemManager_GetActiveUserSlot", GAME_MEMBER(XenonSystemManager_GetActiveUserSlot)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetSelectedSignInState), "auto_network", "XenonSystemManager_GetSelectedSignInState", GAME_MEMBER(XenonSystemManager_GetSelectedSignInState)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetSelectedUsername), "auto_network", "XenonSystemManager_GetSelectedUsername", GAME_MEMBER(XenonSystemManager_GetSelectedUsername)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetActiveXuid), "auto_network", "XenonSystemManager_GetActiveXuid", GAME_MEMBER(XenonSystemManager_GetActiveXuid)},
};
extern "C" const x32::Fn k3a_00A3E560 = GAME_STDCALL(XLiveSystem_LaunchUpdate); extern "C" void k3_00A3E560(x32::Cpu& c) { k3a_00A3E560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E600 = GAME_MEMBER(XLiveManager_RefreshProfileName_Provisional); extern "C" void k3_00A3E600(x32::Cpu& c) { k3a_00A3E600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E510 = GAME_MEMBER(XenonSystemManager_HasSelectedUser); extern "C" void k3_00A3E510(x32::Cpu& c) { k3a_00A3E510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E520 = GAME_MEMBER(XenonSystemManager_IsLiveEnabledAccount); extern "C" void k3_00A3E520(x32::Cpu& c) { k3a_00A3E520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E530 = GAME_MEMBER(XenonSystemManager_GetSlotState8C); extern "C" void k3_00A3E530(x32::Cpu& c) { k3a_00A3E530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E6A0 = GAME_MEMBER(XLiveManager_RestartSignin_Provisional); extern "C" void k3_00A3E6A0(x32::Cpu& c) { k3a_00A3E6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E700 = GAME_MEMBER(XLiveSystem_ResetUiSlots); extern "C" void k3_00A3E700(x32::Cpu& c) { k3a_00A3E700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EAC0 = GAME_MEMBER(XenonSystemManager_GetActiveUserSlot); extern "C" void k3_00A3EAC0(x32::Cpu& c) { k3a_00A3EAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EAD0 = GAME_MEMBER(XenonSystemManager_GetSelectedSignInState); extern "C" void k3_00A3EAD0(x32::Cpu& c) { k3a_00A3EAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EAE0 = GAME_MEMBER(XenonSystemManager_GetSelectedUsername); extern "C" void k3_00A3EAE0(x32::Cpu& c) { k3a_00A3EAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EB00 = GAME_MEMBER(XenonSystemManager_GetActiveXuid); extern "C" void k3_00A3EB00(x32::Cpu& c) { k3a_00A3EB00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
