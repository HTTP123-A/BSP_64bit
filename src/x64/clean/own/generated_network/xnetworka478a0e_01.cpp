// xnetworka478a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka478a0e_calls.h"

namespace game::xnetworka478a0e {
namespace {
// A478A0
u8 XLiveSystem_GetFlag124(XLiveSystem* self) {
    return self->updateRequired;
}

// A478B0
u8 XLiveSystem_HasLastError(XLiveSystem* self) {
    return self->field_1BD5;
}

// A478C0
u8 XLiveSystem_GetFlag1BDC(XLiveSystem* self) {
    return self->field_1BDC;
}

// A478D0
OnlinePlayerInfo* XLiveSystem_GetBlock128(XLiveSystem* self) {
    return &self->field_128;
}

// A478E0
u8 XLiveSystem_IsSearchActive(XLiveSystem* self) {
    return self->field_ED;
}

// A47900
bool XLiveSystem_IsSessionActive(XLiveSystem* self) {
    const s32 value_21F0 = self->field_21F0;
    if (value_21F0 != 4 && value_21F0 != 2 && value_21F0 != 3) return false;
    return true;
}

// A47920
bool XLiveSystem_IsVoiceActive(XLiveSystem* self) {
    return self->field_1D28 != 0;
}

// A479F0
float XLiveSystem_GetFloat1D40(XLiveSystem* self) {
    return self->field_1D40;
}

// A47A40
void* XLiveSystem_GetBlock8C(XLiveSystem* self) {
    return &self->field_8C;
}

// A47A60
bool XLiveSystem_HasPlayers(XLiveSystem* self) {
    auto* result = callVirtual<Object_3*>(self, 32 /* GetPlayerList */);
    return result->field_8 != 0;
}

// A47AA0
bool XLiveSystem_ResetSessionKeepLocalPlayer(XLiveSystem* self) {
    exe::XLiveSystem_LeaveSession(self);
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    local.field_18 = 15u;
    local.field_14 = 0;
    local.field_4 = 0;
    local.field_2C = 0;
    local.field_30 = 0;
    local.field_38 = 0;
    local.field_39 = 0;
    local.field_3A = 1;
    local.field_3B = 0;
    exe::OnlinePlayerInfo_Assign(&self->field_128, &local);
    if (local.field_18 >= 16u) exe::free(at<s32>(&local, 4));
    local.field_18 = 15u;
    local.field_14 = 0;
    local.field_4 = 0;
    exe::XLiveSystem_AddLocalPlayerRecord(self);
    return true;
}

// A47B50
Object_5* XLiveSystem_MakeEmptyPlayerList(Object_5* object) {
    object->field_4 = exe::function_A43D40();
    object->field_8 = 0;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_GetFlag124), "auto_network", "XLiveSystem_GetFlag124", GAME_MEMBER(XLiveSystem_GetFlag124)},
    {EXE_ROW(fn::network::XLiveSystem_HasLastError), "auto_network", "XLiveSystem_HasLastError", GAME_MEMBER(XLiveSystem_HasLastError)},
    {EXE_ROW(fn::network::XLiveSystem_GetFlag1BDC), "auto_network", "XLiveSystem_GetFlag1BDC", GAME_MEMBER(XLiveSystem_GetFlag1BDC)},
    {EXE_ROW(fn::network::XLiveSystem_GetBlock128), "auto_network", "XLiveSystem_GetBlock128", GAME_MEMBER(XLiveSystem_GetBlock128)},
    {EXE_ROW(fn::network::XLiveSystem_IsSearchActive), "auto_network", "XLiveSystem_IsSearchActive", GAME_MEMBER(XLiveSystem_IsSearchActive)},
    {EXE_ROW(fn::network::XLiveSystem_IsSessionActive), "auto_network", "XLiveSystem_IsSessionActive", GAME_MEMBER(XLiveSystem_IsSessionActive)},
    {EXE_ROW(fn::network::XLiveSystem_IsVoiceActive), "auto_network", "XLiveSystem_IsVoiceActive", GAME_MEMBER(XLiveSystem_IsVoiceActive)},
    {EXE_ROW(fn::network::XLiveSystem_GetFloat1D40), "auto_network", "XLiveSystem_GetFloat1D40", GAME_MEMBER(XLiveSystem_GetFloat1D40)},
    {EXE_ROW(fn::network::XLiveSystem_GetBlock8C), "auto_network", "XLiveSystem_GetBlock8C", GAME_MEMBER(XLiveSystem_GetBlock8C)},
    {EXE_ROW(fn::network::XLiveSystem_HasPlayers), "auto_network", "XLiveSystem_HasPlayers", GAME_MEMBER(XLiveSystem_HasPlayers)},
    {EXE_ROW(fn::network::XLiveSystem_ResetSessionKeepLocalPlayer), "auto_network", "XLiveSystem_ResetSessionKeepLocalPlayer", GAME_MEMBER(XLiveSystem_ResetSessionKeepLocalPlayer)},
    {EXE_ROW(fn::network::XLiveSystem_MakeEmptyPlayerList), "auto_network", "XLiveSystem_MakeEmptyPlayerList", GAME_STDCALL(XLiveSystem_MakeEmptyPlayerList)},
};
const bool installed = install(rows);
}  // namespace
}
