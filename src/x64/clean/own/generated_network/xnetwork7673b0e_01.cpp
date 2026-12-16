// xnetwork7673b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7673b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7673b0e {
namespace {
// 7673B0
SessionMessage* SessionMessage_VOICEDATA_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 41;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 2;
    self->vtable = kTable_SessionMessage_;
    self->field_24 = 0;
    self->field_28 = 0;
    self->position = 0;
    return self;
}

// 767460
void SessionMessage_VOICEDATA_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::VoiceDataPayload_WriteBits(bitCursor, &self->name);
}

// 767490
void SessionMessage_VOICEDATA_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::VoiceDataPayload_ReadBits(bitCursor, &self->name);
}

// 7674C0
void SessionMessage_VOICEDATA_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage_;
    const s32 value_24 = self->field_24;
    if (value_24 != 0) exe::free(value_24);
    self->field_24 = 0;
    self->field_28 = 0;
    self->position = 0;
    self->vtable = kTable_SessionMessageRoot;
}

// 767500
SessionMessage* function_767500(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage_;
    const s32 value_24 = self->field_24;
    if (value_24 != 0) exe::free(value_24);
    self->field_24 = 0;
    self->field_28 = 0;
    self->position = 0;
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 767570
SessionMessage69* SessionMessage69_Construct(SessionMessage69* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 69;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage69;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28.field_4 = 0;
    self->field_28.field_8 = 0;
    self->field_28.field_C = 0;
    return self;
}

// 767600
bool SessionMessage69_MatchesType(s32 t) {
    return t == 69;
}

// 767610
void SessionMessage69_Destroy(SessionMessage69* self) {
    self->field_0 = kTable_SessionMessage69;
    const s32 value_4 = self->field_28.field_4;
    auto* object = &self->field_28;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_0 = kTable_SessionMessageRoot;
}

// 7676C0
SessionMessage* SessionMessage_PATH_CREATE_ConstructForRead(SessionMessage* self) {
    exe::NetEntityCreateMessage_ConstructForRead(self);
    self->vtable = kTable_SessionMessage__;
    self->field_114 = 0;
    self->field_118 = 0;
    self->field_11C = 0;
    return self;
}

// 767710
s32 SessionMessage_PATH_CREATE_IsType(s32 arg1) {
    if (arg1 != 216 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 767740
void SessionMessage_PATH_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage__;
    const s32 value_114 = self->field_114;
    if (value_114 != 0) exe::free(value_114);
    self->field_114 = 0;
    self->field_118 = 0;
    self->field_11C = 0;
    const s32 value_C0 = self->field_C0;
    self->vtable = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free_BF6989(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->vtable = kTable_SessionMessageRoot;
}

// 7677E0
s32 SessionMessage_PLANE_CREATE_IsType(s32 arg1) {
    if (arg1 != 192 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_VOICEDATA_Construct), "auto_network", "SessionMessage_VOICEDATA_Construct", GAME_MEMBER(SessionMessage_VOICEDATA_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VOICEDATA_Write), "auto_network", "SessionMessage_VOICEDATA_Write", GAME_MEMBER(SessionMessage_VOICEDATA_Write)},
    {EXE_ROW(fn::network::SessionMessage_VOICEDATA_Read), "auto_network", "SessionMessage_VOICEDATA_Read", GAME_MEMBER(SessionMessage_VOICEDATA_Read)},
    {EXE_ROW(fn::sound::BSP_SessionMessage_VOICEDATA_Destruct), "auto_network", "SessionMessage_VOICEDATA_Destruct", GAME_MEMBER(SessionMessage_VOICEDATA_Destruct)},
    {EXE_ROW(fn::network::function_767500), "auto_network", "function_767500", GAME_MEMBER(function_767500)},
    {EXE_ROW(fn::network::BSP_SessionMessage69_Construct), "auto_network", "SessionMessage69_Construct", GAME_MEMBER(SessionMessage69_Construct)},
    {EXE_ROW(fn::network::SessionMessage69_MatchesType), "auto_network", "SessionMessage69_MatchesType", GAME_STDCALL(SessionMessage69_MatchesType)},
    {EXE_ROW(fn::network::BSP_SessionMessage69_Destroy), "auto_network", "SessionMessage69_Destroy", GAME_MEMBER(SessionMessage69_Destroy)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_ConstructForRead), "auto_network", "SessionMessage_PATH_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_PATH_CREATE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_IsType), "auto_network", "SessionMessage_PATH_CREATE_IsType", GAME_STDCALL(SessionMessage_PATH_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_Destruct), "auto_network", "SessionMessage_PATH_CREATE_Destruct", GAME_MEMBER(SessionMessage_PATH_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CREATE_IsType), "auto_network", "SessionMessage_PLANE_CREATE_IsType", GAME_STDCALL(SessionMessage_PLANE_CREATE_IsType)},
};
extern "C" const x32::Fn k3a_007674C0 = GAME_MEMBER(SessionMessage_VOICEDATA_Destruct); extern "C" void k3_007674C0(x32::Cpu& c) { k3a_007674C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00767610 = GAME_MEMBER(SessionMessage69_Destroy); extern "C" void k3_00767610(x32::Cpu& c) { k3a_00767610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00767570 = GAME_MEMBER(SessionMessage69_Construct); extern "C" void k3_00767570(x32::Cpu& c) { k3a_00767570(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
