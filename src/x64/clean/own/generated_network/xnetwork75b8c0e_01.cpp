// xnetwork75b8c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75b8c0e_calls.h"

namespace game::xnetwork75b8c0e {
namespace {
// 75B8C0
SessionMessage* SessionMessageModeTwo_ScalarDelete(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75B950
void SessionMessage75_Write(SessionMessage75* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_18, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 6);
    if (self->field_20 == 0) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 9);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_2C, 1);
        exe::BitCursor_WriteBoolean(bitCursor, self->field_30);
    }
}

// 75B9E0
void SessionMessage75_Read(SessionMessage75* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    auto* p = &self->field_20;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_28, 6);
    if (*p == 0) {
        exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 9);
        exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_2C, 1);
        exe::BitCursor_ReadBoolean(bitCursor, &self->field_30);
    }
}

// 75BA70
void SessionMessage76_Write(SessionMessage76* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_18, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 9);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 6);
}

// 75BAD0
void SessionMessage76_Read(SessionMessage76* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 9);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 6);
}

// 75BB30
SessionMessage* SessionMessage_ENTITY_RELOCATE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 151;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 75BB90
s32 SessionMessage_ENTITY_RELOCATE_IsType(s32 type) {
    if (type != 151 && type != 73 && type != 70) return 0;
    return 1;
}

// 75BBD0
void SessionMessage_ENTITY_RELOCATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteBoolean(bitCursor, self->entries);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_21);
    if (self->entries != 0) exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
    if (self->field_21 != 0) exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->position, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_28, 4);
}

// 75BC80
void SessionMessage_ENTITY_RELOCATE_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    auto* p = &self->entries;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    auto* p2 = &self->field_21;
    exe::BitCursor_ReadBoolean(bitCursor, p2);
    if (*p != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    if (*p2 != 0) exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->position, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_28, 4);
}

// 75BD50
SessionMessage78* SessionMessage78_Construct(SessionMessage78* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 78;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage78;
    return self;
}

// 75BDC0
s32 SessionMessage78_MatchesType(s32 arg1) {
    if (arg1 != 78 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75BE00
void SessionMessage78_Write(SessionMessage78* self, BitCursor* c) {
    exe::BitCursor_WriteByteBits(c, self->field_10, 8);
    exe::BitCursor_WriteWordBits(c, self->field_18, 12);
    exe::BitCursor_WriteBoolean(c, self->field_1A);
    exe::BitCursor_WriteBoolean(c, self->field_1C);
    exe::BitCursor_WriteBoolean(c, self->field_20);
    exe::BitCursor_WriteUnsignedDwordBits(c, self->field_24, 4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessageModeTwo_ScalarDelete), "auto_network", "SessionMessageModeTwo_ScalarDelete", GAME_MEMBER(SessionMessageModeTwo_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage75_Write), "auto_network", "SessionMessage75_Write", GAME_MEMBER(SessionMessage75_Write)},
    {EXE_ROW(fn::network::SessionMessage75_Read), "auto_network", "SessionMessage75_Read", GAME_MEMBER(SessionMessage75_Read)},
    {EXE_ROW(fn::network::SessionMessage76_Write), "auto_network", "SessionMessage76_Write", GAME_MEMBER(SessionMessage76_Write)},
    {EXE_ROW(fn::network::SessionMessage76_Read), "auto_network", "SessionMessage76_Read", GAME_MEMBER(SessionMessage76_Read)},
    {EXE_ROW(fn::network::SessionMessage_ENTITY_RELOCATE_Construct), "auto_network", "SessionMessage_ENTITY_RELOCATE_Construct", GAME_MEMBER(SessionMessage_ENTITY_RELOCATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_ENTITY_RELOCATE_IsType), "auto_network", "SessionMessage_ENTITY_RELOCATE_IsType", GAME_STDCALL(SessionMessage_ENTITY_RELOCATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_ENTITY_RELOCATE_Write), "auto_network", "SessionMessage_ENTITY_RELOCATE_Write", GAME_MEMBER(SessionMessage_ENTITY_RELOCATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_ENTITY_RELOCATE_Read), "auto_network", "SessionMessage_ENTITY_RELOCATE_Read", GAME_MEMBER(SessionMessage_ENTITY_RELOCATE_Read)},
    {EXE_ROW(fn::network::SessionMessage78_Construct), "auto_network", "SessionMessage78_Construct", GAME_MEMBER(SessionMessage78_Construct)},
    {EXE_ROW(fn::network::SessionMessage78_MatchesType), "auto_network", "SessionMessage78_MatchesType", GAME_STDCALL(SessionMessage78_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage78_Write), "auto_network", "SessionMessage78_Write", GAME_MEMBER(SessionMessage78_Write)},
};
const bool installed = install(rows);
}  // namespace
}
