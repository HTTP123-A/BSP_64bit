// xnetworka42960e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka42960e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka42960e {
namespace {
// A42960
u32 XLiveSystem_SetSlotFlag1C12(XLiveSystem* self, u32 i, s32 value) {
    if (i < 4u) self->items_1C12[s32(i)] = u8(value);
    return i;
}

// A429A0
void* XLiveSystem_GetList168(XLiveSystem* self) {
    return &self->field_168;
}

// A429D0
s32 XLiveSystem_PublishUserProperty(s32 arg1) {
    return exe::XLiveSystem_PublishUserProperty10000030(arg1);
}

// A429E0
void XLiveSystem_SetSessionUserProperties(XLiveSystem* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    exe::XLiveSession_SetUserProperties(&self->field_2098, arg1, arg2, arg3, arg4, arg5, arg6, arg7, 0);
}

// A42A30
void XLiveSystem_ShutdownVoice(XLiveSystem* self) {
    if (self->field_1D28 != 0) exe::XLiveVoice_Shutdown(&self->field_1C24);
}

// A42A50
void XLiveSystem_StepCountdown(XLiveSystem* self, float x1) {
    if (self->field_85 != 0) {
        const float x_88 = self->field_88;
        if (x_88 >= 0.0f) {
            const float x = x_88 - x1;
            self->field_88 = x;
            if (0.0f > x) callVirtual(self, 22 /* OnCountdownExpired */);
        }
    }
}

// A42F90
void* XLiveStatsBlock_EnsureLoaded(XLiveStatsBlock* self) {
    if (self->field_74 == 0) exe::XLiveStatsBlock_FillFromGame(self);
    return &self->field_64;
}

// A42FB0
VoiceChangeMessage* VoiceChangeMessage_Construct(VoiceChangeMessage* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 232);
    self->field_18 = u8(arg3);
    self->field_4 = 1;
    self->base = kTable_SessionMessage;
    self->field_20 = arg1;
    self->field_24 = arg2;
    return self;
}

// A43040
XLiveTaskStubPair* function_A43040(XLiveTaskStubPair* self, u32 arg1) {
    self->field_0 = kTable_XLiveTaskStubPair;
    exe::function_A48F00();
    if (arg1 & 1) exe::free(self);
    return self;
}

// A43070
XLiveTaskStubPair* XLiveTaskStubPair_Construct(XLiveTaskStubPair* self) {
    self->field_0 = kTable_XLiveTaskStubPair;
    self->field_4 = kTable_XLiveTaskStubPair;
    return self;
}

// A43080
void XLiveTaskStubPair_Destruct(XLiveTaskStubPair* self) {
    self->field_4 = kTable_XLiveTaskStubPair;
    exe::function_A48F00();
    self->field_0 = kTable_XLiveTaskStubPair;
    exe::function_A48F00();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_SetSlotFlag1C12), "auto_network", "XLiveSystem_SetSlotFlag1C12", GAME_MEMBER(XLiveSystem_SetSlotFlag1C12)},
    {EXE_ROW(fn::network::XLiveSystem_GetList168), "auto_network", "XLiveSystem_GetList168", GAME_MEMBER(XLiveSystem_GetList168)},
    {EXE_ROW(fn::network::XLiveSystem_PublishUserProperty), "auto_network", "XLiveSystem_PublishUserProperty", GAME_STDCALL(XLiveSystem_PublishUserProperty)},
    {EXE_ROW(fn::network::XLiveSystem_SetSessionUserProperties), "auto_network", "XLiveSystem_SetSessionUserProperties", GAME_MEMBER(XLiveSystem_SetSessionUserProperties)},
    {EXE_ROW(fn::network::XLiveSystem_ShutdownVoice), "auto_network", "XLiveSystem_ShutdownVoice", GAME_MEMBER(XLiveSystem_ShutdownVoice)},
    {EXE_ROW(fn::network::XLiveSystem_StepCountdown), "auto_network", "XLiveSystem_StepCountdown", GAME_MEMBER(XLiveSystem_StepCountdown)},
    {EXE_ROW(fn::network::XLiveStatsBlock_EnsureLoaded), "auto_network", "XLiveStatsBlock_EnsureLoaded", GAME_MEMBER(XLiveStatsBlock_EnsureLoaded)},
    {EXE_ROW(fn::sound::BSP_VoiceChangeMessage_Construct), "auto_network", "VoiceChangeMessage_Construct", GAME_MEMBER(VoiceChangeMessage_Construct)},
    {EXE_ROW(fn::network::function_A43040), "auto_network", "function_A43040", GAME_MEMBER(function_A43040)},
    {EXE_ROW(fn::ai::BSP_XLiveTaskStubPair_Construct), "auto_network", "XLiveTaskStubPair_Construct", GAME_MEMBER(XLiveTaskStubPair_Construct)},
    {EXE_ROW(fn::ai::BSP_XLiveTaskStubPair_Destruct), "auto_network", "XLiveTaskStubPair_Destruct", GAME_MEMBER(XLiveTaskStubPair_Destruct)},
};
extern "C" const x32::Fn k3a_00A42FB0 = GAME_MEMBER(VoiceChangeMessage_Construct); extern "C" void k3_00A42FB0(x32::Cpu& c) { k3a_00A42FB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
