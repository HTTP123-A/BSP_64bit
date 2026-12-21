#include "identity_calls.h"
#include "../auto/plain_support.h"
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

// A3E5D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_A3E5D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34);
    eax = memory<u32>(ecx + 952);
    if (eax == 1) goto atA3E5F5;
    ecx = entry - 40;
    word2C = ecx;
    word30 = 2;
    word34 = eax;
    enter(c, entry - 52, game::exe::fn::other::XUserGetSigninInfo, game::exe::fn::network::XenonSystemManager_GetOnlineXuid + 26);  // XUserGetSigninInfo
    eax = word28;
    edx = word24;
    c.esp = entry + 4; return;
atA3E5F5:
    eax = 0;
    edx = 0;
    c.esp = entry + 4; return;
}

// A3E600
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_A3E600(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90);
    { const u8 result = u8(part<u8>(arg1, 0) & 1); zero = result == 0; }
    word84 = ebx;
    ebx = ecx;
    if (zero) goto atA3E680;
    word88 = 128u;
    eax = entry - 128;
    word8C = eax;
    word90 = 0;
    enter(c, entry - 144, game::exe::fn::network::fn_A4D566, game::exe::fn::network::BSP_XLiveManager_RefreshProfileName_Provisional + 36);
    if (eax != 0) goto atA3E680;
    word88 = edi;
    edi = ebx + 144;
    ecx = entry - 128;
    eax = edi;
atA3E635:
    setLow(edx, memory<u8>(eax));
    { const u8 left = u8(edx), right = memory<u8>(ecx), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA3E655;
    if (u8(edx) == 0) goto atA3E651;
    setLow(edx, memory<u8>(eax + 1));
    { const u8 left = u8(edx), right = memory<u8>(ecx + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA3E655;
    eax += 2;
    ecx += 2;
    if (u8(edx) != 0) goto atA3E635;
atA3E651:
    eax = 0;
    goto atA3E65A;
atA3E655:
    { const u64 left = eax, right = u64(eax) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(eax) - int(carry); eax = result; carry = left < right; }
    eax = eax - 0xFFFFFFFFu - u32(carry);
atA3E65A:
    if (eax == 0) goto atA3E67F;
    word8C = esi;
    ecx = 32u;
    esi = entry - 128;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    { const u32 left = memory<u32>(ebx + 284), right = 0, result = u32(left - right); zero = result == 0; }
    esi = word8C;
    if (!zero) goto atA3E67F;
    eax = memory<u32>(ebx + 24);
    if (eax == 0) goto atA3E67F;
    ecx = 0;
    enter(c, entry - 136, eax, game::exe::fn::network::BSP_XLiveManager_RefreshProfileName_Provisional + 127);
atA3E67F:
    edi = word88;
atA3E680:
    ebx = word84;
    c.esp = entry + 8; return;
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
    {EXE_ROW(fn::network::XenonSystemManager_GetOnlineXuid), "auto_network", "XenonSystemManager_GetOnlineXuid", enter_A3E5D0},
    {EXE_ROW(fn::network::BSP_XLiveManager_RefreshProfileName_Provisional), "auto_network", "XLiveManager_RefreshProfileName_Provisional", enter_A3E600},
    {EXE_ROW(fn::network::BSP_XLiveManager_RestartSignin_Provisional), "auto_network", "XLiveManager_RestartSignin_Provisional", GAME_MEMBER(XLiveManager_RestartSignin_Provisional)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_ResetUiSlots), "auto_network", "XLiveSystem_ResetUiSlots", GAME_MEMBER(XLiveSystem_ResetUiSlots)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetActiveUserSlot), "auto_network", "XenonSystemManager_GetActiveUserSlot", GAME_MEMBER(XenonSystemManager_GetActiveUserSlot)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetSelectedSignInState), "auto_network", "XenonSystemManager_GetSelectedSignInState", GAME_MEMBER(XenonSystemManager_GetSelectedSignInState)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetSelectedUsername), "auto_network", "XenonSystemManager_GetSelectedUsername", GAME_MEMBER(XenonSystemManager_GetSelectedUsername)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetActiveXuid), "auto_network", "XenonSystemManager_GetActiveXuid", GAME_MEMBER(XenonSystemManager_GetActiveXuid)},
};
extern "C" const x32::Fn k3a_00A3E600 = enter_A3E600; extern "C" void k3_00A3E600(x32::Cpu& c) { k3a_00A3E600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E510 = GAME_MEMBER(XenonSystemManager_HasSelectedUser); extern "C" void k3_00A3E510(x32::Cpu& c) { k3a_00A3E510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E520 = GAME_MEMBER(XenonSystemManager_IsLiveEnabledAccount); extern "C" void k3_00A3E520(x32::Cpu& c) { k3a_00A3E520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E6A0 = GAME_MEMBER(XLiveManager_RestartSignin_Provisional); extern "C" void k3_00A3E6A0(x32::Cpu& c) { k3a_00A3E6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E700 = GAME_MEMBER(XLiveSystem_ResetUiSlots); extern "C" void k3_00A3E700(x32::Cpu& c) { k3a_00A3E700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EAC0 = GAME_MEMBER(XenonSystemManager_GetActiveUserSlot); extern "C" void k3_00A3EAC0(x32::Cpu& c) { k3a_00A3EAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EAD0 = GAME_MEMBER(XenonSystemManager_GetSelectedSignInState); extern "C" void k3_00A3EAD0(x32::Cpu& c) { k3a_00A3EAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EAE0 = GAME_MEMBER(XenonSystemManager_GetSelectedUsername); extern "C" void k3_00A3EAE0(x32::Cpu& c) { k3a_00A3EAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EB00 = GAME_MEMBER(XenonSystemManager_GetActiveXuid); extern "C" void k3_00A3EB00(x32::Cpu& c) { k3a_00A3EB00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
