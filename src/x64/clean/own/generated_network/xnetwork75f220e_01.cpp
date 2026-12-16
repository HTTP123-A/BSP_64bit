// xnetwork75f220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75f220e_calls.h"

namespace game::xnetwork75f220e {
namespace {
// 75F220
bool SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_IsType(s32 type) {
    return type == 48;
}

// 75F230
void SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->name, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_28.field_0, 0));
    exe::BitCursor_WriteNumericFloat(bitCursor, self->position.field_0, 0, 1, 0x7f7fffff, 32);
}

// 75F2B0
void SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->name, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->position, 0, 1, 0x7f7fffff, 32);
}

// 75F350
SessionMessage* SessionMessage_MOVCAM_ADDINTERPOLATOR_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 49;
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

// 75F3D0
bool SessionMessage_MOVCAM_ADDINTERPOLATOR_IsType(s32 type) {
    return type == 49;
}

// 75F3E0
void SessionMessage_MOVCAM_ADDINTERPOLATOR_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->name.field_0, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->direction.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->entries.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28.field_0, 0, 1, 0x7f7fffff, 32);
}

// 75F480
void SessionMessage_MOVCAM_ADDINTERPOLATOR_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->name, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->direction, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x7f7fffff, 32);
}

// 75F540
SessionMessage* SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 50;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_SessionMessage__;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 75F5C0
bool SessionMessage_MOVCAM_SETDEVIATIONFACTOR_IsType(s32 type) {
    return type == 50;
}

// 75F5D0
void SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->name.field_0, 0, 1, 0x7f7fffff, 32);
}

// 75F610
void SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->name, 0, 1, 0x7f7fffff, 32);
}

// 75F670
SessionMessage38* SessionMessage38_Construct(SessionMessage38* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 38;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage38;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage38;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_75F220), "auto_network", "SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_IsType", GAME_STDCALL(SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_75F230), "auto_network", "SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Write", GAME_MEMBER(SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_75F2B0), "auto_network", "SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Read", GAME_MEMBER(SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Read)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_ADDINTERPOLATOR_Construct), "auto_network", "SessionMessage_MOVCAM_ADDINTERPOLATOR_Construct", GAME_MEMBER(SessionMessage_MOVCAM_ADDINTERPOLATOR_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_ADDINTERPOLATOR_IsType), "auto_network", "SessionMessage_MOVCAM_ADDINTERPOLATOR_IsType", GAME_STDCALL(SessionMessage_MOVCAM_ADDINTERPOLATOR_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_ADDINTERPOLATOR_Write), "auto_network", "SessionMessage_MOVCAM_ADDINTERPOLATOR_Write", GAME_MEMBER(SessionMessage_MOVCAM_ADDINTERPOLATOR_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_ADDINTERPOLATOR_Read), "auto_network", "SessionMessage_MOVCAM_ADDINTERPOLATOR_Read", GAME_MEMBER(SessionMessage_MOVCAM_ADDINTERPOLATOR_Read)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Constru), "auto_network", "SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Construct", GAME_MEMBER(SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_SETDEVIATIONFACTOR_IsType), "auto_network", "SessionMessage_MOVCAM_SETDEVIATIONFACTOR_IsType", GAME_STDCALL(SessionMessage_MOVCAM_SETDEVIATIONFACTOR_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Write), "auto_network", "SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Write", GAME_MEMBER(SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Read), "auto_network", "SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Read", GAME_MEMBER(SessionMessage_MOVCAM_SETDEVIATIONFACTOR_Read)},
    {EXE_ROW(fn::network::SessionMessage38_Construct), "auto_network", "SessionMessage38_Construct", GAME_MEMBER(SessionMessage38_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
