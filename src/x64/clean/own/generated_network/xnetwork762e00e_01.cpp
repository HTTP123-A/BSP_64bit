// xnetwork762e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork762e00e_calls.h"

namespace game::xnetwork762e00e {
namespace {
// 762E00
// to polish: 4 places without a name
void SessionMessage_PLANE_CONTROLFACTOR_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->entries, 0), 0, 0, 1.0f, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_24, 0), 0, 0, 1.0f, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_28, 0), 0, 0, 1.0f, 8);
}

// 762E90
void SessionMessage_PLANE_CONTROLFACTOR_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 0, 1.0f, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 0, 1.0f, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 0, 1.0f, 8);
}

// 762F20
// to polish: 2 places without a name
void SessionMessage_PLANE_HIT_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->entries, 0), 3);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_30, 3, 0, 1, 0x7f7fffff, 32);
}

// 763040
// to polish: 3 places without a name
void SessionMessage_PLANE_PCMDLASTTIME_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    exe::BitCursor_WriteSignedDwordBits(bitCursor, at<s32>(&self->field_24, 0), 4);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->entries, 0), 0, 1, 0x7f7fffff, 32);
}

// 7630B0
void SessionMessage_PLANE_PCMDLASTTIME_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_24, 4);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x7f7fffff, 32);
}

// 763140
// to polish: 2 places without a name
SessionMessage* SessionMessage_AIRBASE_SETSLOT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 129;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    at<u8>(&self->field_1A, 2) = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 7631A0
// to polish: 2 places without a name
SessionMessage* SessionMessage_AIRBASE_LAUNCHSLOT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 131;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    at<u8>(&self->field_1A, 2) = 0;
    self->field_4 = 1;
    self->vtable = kText__2v;
    return self;
}

// 763210
s32 SessionMessage_AIRBASE_LAUNCHSLOT_IsType(s32 type) {
    if (type != 131 && type != 73 && type != 70) return 0;
    return 1;
}

// 763260
// to polish: 2 places without a name
void SessionMessage_AIRBASE_LAUNCHSLOT_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->entries, 0), 6);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_24.field_0);
}

// 7632C0
void SessionMessage_AIRBASE_LAUNCHSLOT_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 6);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_24);
}

// 763320
// to polish: 2 places without a name
SessionMessage* SessionMessage_AIRBASE_CHANGESLOTSTATUS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 130;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    at<u8>(&self->field_1A, 2) = 0;
    self->field_4 = 1;
    self->vtable = kText_de;
    return self;
}

// 763380
// to polish: 2 places without a name
SessionMessage* SessionMessage_AIRBASE_SLOTSTATUSSYNC_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 132;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    at<u8>(&self->field_1A, 2) = 0;
    self->field_4 = 1;
    self->vtable = kTable_LandingSlotMessage;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PLANE_CONTROLFACTOR_Write), "auto_network", "SessionMessage_PLANE_CONTROLFACTOR_Write", GAME_MEMBER(SessionMessage_PLANE_CONTROLFACTOR_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CONTROLFACTOR_Read), "auto_network", "SessionMessage_PLANE_CONTROLFACTOR_Read", GAME_MEMBER(SessionMessage_PLANE_CONTROLFACTOR_Read)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_HIT_Write), "auto_network", "SessionMessage_PLANE_HIT_Write", GAME_MEMBER(SessionMessage_PLANE_HIT_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_PCMDLASTTIME_Write), "auto_network", "SessionMessage_PLANE_PCMDLASTTIME_Write", GAME_MEMBER(SessionMessage_PLANE_PCMDLASTTIME_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_PCMDLASTTIME_Read), "auto_network", "SessionMessage_PLANE_PCMDLASTTIME_Read", GAME_MEMBER(SessionMessage_PLANE_PCMDLASTTIME_Read)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SETSLOT_Construct_763140), "auto_network", "SessionMessage_AIRBASE_SETSLOT_Construct", GAME_MEMBER(SessionMessage_AIRBASE_SETSLOT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_LAUNCHSLOT_Construct), "auto_network", "SessionMessage_AIRBASE_LAUNCHSLOT_Construct", GAME_MEMBER(SessionMessage_AIRBASE_LAUNCHSLOT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_LAUNCHSLOT_IsType), "auto_network", "SessionMessage_AIRBASE_LAUNCHSLOT_IsType", GAME_STDCALL(SessionMessage_AIRBASE_LAUNCHSLOT_IsType)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_LAUNCHSLOT_Write), "auto_network", "SessionMessage_AIRBASE_LAUNCHSLOT_Write", GAME_MEMBER(SessionMessage_AIRBASE_LAUNCHSLOT_Write)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_LAUNCHSLOT_Read), "auto_network", "SessionMessage_AIRBASE_LAUNCHSLOT_Read", GAME_MEMBER(SessionMessage_AIRBASE_LAUNCHSLOT_Read)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_CHANGESLOTSTATUS_Construc), "auto_network", "SessionMessage_AIRBASE_CHANGESLOTSTATUS_Construct", GAME_MEMBER(SessionMessage_AIRBASE_CHANGESLOTSTATUS_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SLOTSTATUSSYNC_Construct), "auto_network", "SessionMessage_AIRBASE_SLOTSTATUSSYNC_Construct", GAME_MEMBER(SessionMessage_AIRBASE_SLOTSTATUSSYNC_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
