// xnetworka427d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka427d0e_calls.h"

namespace game::xnetworka427d0e {
namespace {
// A427D0
void XLiveSystem_RemoveRemoteTalker(XLiveSystem* self, s32 arg1, s32 arg2) {
    if (self->field_1D28 != 0) exe::XLiveVoice_RemoveRemoteTalker(&self->field_1C24, arg1, arg2);
}

// A42800
void XLiveSystem_SetTalkerMuteListFlag(XLiveSystem* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (self->field_1D28 != 0) exe::XLiveVoice_SetTalkerMuteListFlag(&self->field_1C24, extra, arg1, arg2, u8(arg3), u8(arg4));
}

// A42830
u8 XLiveSystem_IsRemoteTalking(XLiveSystem* self, s32 arg1, s32 arg2, s32 arg3) {
    bool yes{};
    if (self->field_1D28 == 0) {
        yes = false;
    }
    else {
        yes = exe::XLiveVoice_IsRemoteTalking(&self->field_1C24, arg1, arg2, u8(arg3)) != 0;
    }
    return yes;
}

// A42870
u8 XLiveSystem_GetSlotFlag1C02(XLiveSystem* self, s32 slot) {
    const s32 value = u8(slot);
    s32 value_1C02{};
    if (u8(value) < 4) {
        auto* object = as<Object_3>(&self->items_0[u8(value)]);
        if (object->field_1D4C != 0) {
            value_1C02 = object->field_1C02;
            return u8(value_1C02);
        }
    }
    value_1C02 = 0;
    return u8(value_1C02);
}

// A428A0
void* XLiveSystem_GetBlock1F1C(XLiveSystem* self) {
    return &self->field_1F1C;
}

// A428B0
void* XLiveSystem_GetVoiceMaskRecord(XLiveSystem* self, s32 index) {
    return as<void>(advance(self, u8(index) * 28 + 7516));
}

// A428D0
s32 XLiveSystem_HasPlayersDispatch_Unreferenced(XLiveSystem* self) {
    const s32 result = callVirtual<s32>(self, 16 /* HasPlayers */);
    if (u8(result) != 0) return result;
    return callVirtual<s32>(self, 17 /* Copy */);
}

// A428F0
u8 XLiveSystem_GetFlag2060(XLiveSystem* self, s32 i) {
    return self->items_2060[u8(i)];
}

// A42900
u8 XLiveSystem_GetFlag205C(XLiveSystem* self, s32 i) {
    return at<u8>(self, u8(i) + 8284);
}

// A42910
s32 XLiveSystem_ClearFlag2060(XLiveSystem* self, s32 i) {
    const s32 value = u8(i);
    self->items_2060[value] = 0;
    return value;
}

// A42920
s32 XLiveSystem_ClearFlag205C(XLiveSystem* self, s32 i) {
    const s32 value = u8(i);
    at<u8>(self, value + 8284) = 0;
    return value;
}

// A42940
u8 XLiveSystem_GetSlotFlag1C12(XLiveSystem* self, s32 i) {
    const s32 value = u8(i);
    if (u8(value) >= 4) return 0;
    return self->items_1C12[u8(value)];
}

// ---- functions whose arguments come in registers
void enter_A42800(Cpu& c) { enterPrivate(c, 4, [&] { return XLiveSystem_SetTalkerMuteListFlag(incoming<XLiveSystem*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_RemoveRemoteTalker), "auto_network", "XLiveSystem_RemoveRemoteTalker", GAME_MEMBER(XLiveSystem_RemoveRemoteTalker)},
    {s32(game::exe::fn::network::BSP_XLiveSystem_SetTalkerMuteListFlag), "auto_network", "XLiveSystem_SetTalkerMuteListFlag", enter_A42800},
    {EXE_ROW(fn::network::XLiveSystem_IsRemoteTalking), "auto_network", "XLiveSystem_IsRemoteTalking", GAME_MEMBER(XLiveSystem_IsRemoteTalking)},
    {EXE_ROW(fn::network::XLiveSystem_GetSlotFlag1C02), "auto_network", "XLiveSystem_GetSlotFlag1C02", GAME_MEMBER(XLiveSystem_GetSlotFlag1C02)},
    {EXE_ROW(fn::network::XLiveSystem_GetBlock1F1C), "auto_network", "XLiveSystem_GetBlock1F1C", GAME_MEMBER(XLiveSystem_GetBlock1F1C)},
    {EXE_ROW(fn::network::XLiveSystem_GetVoiceMaskRecord), "auto_network", "XLiveSystem_GetVoiceMaskRecord", GAME_MEMBER(XLiveSystem_GetVoiceMaskRecord)},
    {EXE_ROW(fn::network::XLiveSystem_HasPlayersDispatch_Unreferenced), "auto_network", "XLiveSystem_HasPlayersDispatch_Unreferenced", GAME_MEMBER(XLiveSystem_HasPlayersDispatch_Unreferenced)},
    {EXE_ROW(fn::network::XLiveSystem_GetFlag2060), "auto_network", "XLiveSystem_GetFlag2060", GAME_MEMBER(XLiveSystem_GetFlag2060)},
    {EXE_ROW(fn::network::XLiveSystem_GetFlag205C), "auto_network", "XLiveSystem_GetFlag205C", GAME_MEMBER(XLiveSystem_GetFlag205C)},
    {EXE_ROW(fn::network::XLiveSystem_ClearFlag2060), "auto_network", "XLiveSystem_ClearFlag2060", GAME_MEMBER(XLiveSystem_ClearFlag2060)},
    {EXE_ROW(fn::network::XLiveSystem_ClearFlag205C), "auto_network", "XLiveSystem_ClearFlag205C", GAME_MEMBER(XLiveSystem_ClearFlag205C)},
    {EXE_ROW(fn::network::XLiveSystem_GetSlotFlag1C12), "auto_network", "XLiveSystem_GetSlotFlag1C12", GAME_MEMBER(XLiveSystem_GetSlotFlag1C12)},
};
const bool installed = install(rows);
}  // namespace
}
