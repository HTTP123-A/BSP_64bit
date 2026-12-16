// xnetwork75f6f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75f6f0e_calls.h"

namespace game::xnetwork75f6f0e {
namespace {
// 75F6F0
bool SessionMessage38_IsType(s32 arg1) {
    return arg1 == 38;
}

// 75F700
void SessionMessage38_Write(SessionMessage38* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteQword(bitCursor, self->field_18, self->field_1C);
}

// 75F730
s32 SessionMessage38_Read(SessionMessage38* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    return exe::BitCursor_ReadQword(bitCursor, &self->field_18);
}

// 75F780
SessionMessage39* SessionMessage39_Construct(SessionMessage39* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 39;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage39;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage39;
    return self;
}

// 75F800
bool SessionMessage39_IsType(s32 arg1) {
    return arg1 == 39;
}

// 75F890
SessionMessage40* SessionMessage40_Construct(SessionMessage40* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 40;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage40;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage40;
    return self;
}

// 75F910
bool SessionMessage40_IsType(s32 arg1) {
    return arg1 == 40;
}

// 75F920
void SessionMessage40_Write(SessionMessage40* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteQword(bitCursor, self->field_18, self->field_1C);
    exe::BitCursor_WriteQword(bitCursor, self->field_20, self->field_24);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
}

// 75F970
void SessionMessage40_Read(SessionMessage40* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadQword(bitCursor, &self->field_18);
    exe::BitCursor_ReadQword(bitCursor, &self->field_20);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
}

// 75F9D0
SessionMessage* SessionMessage_VOICECHANGE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 232;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_SessionMessage_;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 75FA50
bool SessionMessage_VOICECHANGE_IsType(s32 type) {
    return type == 232;
}

// 75FA60
void SessionMessage_VOICECHANGE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteQword(bitCursor, self->entries, self->field_24);
    exe::BitCursor_WriteBoolean(bitCursor, self->name);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage38_IsType), "auto_network", "SessionMessage38_IsType", GAME_STDCALL(SessionMessage38_IsType)},
    {EXE_ROW(fn::network::SessionMessage38_Write), "auto_network", "SessionMessage38_Write", GAME_MEMBER(SessionMessage38_Write)},
    {EXE_ROW(fn::network::SessionMessage38_Read), "auto_network", "SessionMessage38_Read", GAME_MEMBER(SessionMessage38_Read)},
    {EXE_ROW(fn::network::SessionMessage39_Construct), "auto_network", "SessionMessage39_Construct", GAME_MEMBER(SessionMessage39_Construct)},
    {EXE_ROW(fn::network::SessionMessage39_IsType), "auto_network", "SessionMessage39_IsType", GAME_STDCALL(SessionMessage39_IsType)},
    {EXE_ROW(fn::network::SessionMessage40_Construct), "auto_network", "SessionMessage40_Construct", GAME_MEMBER(SessionMessage40_Construct)},
    {EXE_ROW(fn::network::SessionMessage40_IsType), "auto_network", "SessionMessage40_IsType", GAME_STDCALL(SessionMessage40_IsType)},
    {EXE_ROW(fn::network::SessionMessage40_Write), "auto_network", "SessionMessage40_Write", GAME_MEMBER(SessionMessage40_Write)},
    {EXE_ROW(fn::network::SessionMessage40_Read), "auto_network", "SessionMessage40_Read", GAME_MEMBER(SessionMessage40_Read)},
    {EXE_ROW(fn::network::SessionMessage_VOICECHANGE_Construct), "auto_network", "SessionMessage_VOICECHANGE_Construct", GAME_MEMBER(SessionMessage_VOICECHANGE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VOICECHANGE_IsType), "auto_network", "SessionMessage_VOICECHANGE_IsType", GAME_STDCALL(SessionMessage_VOICECHANGE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_VOICECHANGE_Write), "auto_network", "SessionMessage_VOICECHANGE_Write", GAME_MEMBER(SessionMessage_VOICECHANGE_Write)},
};
const bool installed = install(rows);
}  // namespace
}
