// xnetwork75ed30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75ed30e_calls.h"

namespace game::xnetwork75ed30e {
namespace {
// 75ED30
bool SessionMessage_MOVCAM_HANDMODETARGETED_IsType(s32 type) {
    return type == 45;
}

// 75ED40
void SessionMessage_MOVCAM_HANDMODETARGETED_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1A.field_0, 0));
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1A.field_0, 1));
}

// 75ED90
void SessionMessage_MOVCAM_HANDMODETARGETED_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 1));
}

// 75EDF0
SessionMessage* SessionMessage_MOVCAM_REFPOSMODEPOLAR_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 46;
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

// 75EE70
bool SessionMessage_MOVCAM_REFPOSMODEPOLAR_IsType(s32 type) {
    return type == 46;
}

// 75EE80
void SessionMessage_MOVCAM_REFPOSMODEPOLAR_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->entries.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_28.field_0, 0));
    exe::BitCursor_WriteNumericFloat(bitCursor, self->position.field_0, 0, 1, 0x7f7fffff, 32);
}

// 75EF30
void SessionMessage_MOVCAM_REFPOSMODEPOLAR_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->position, 0, 1, 0x7f7fffff, 32);
}

// 75F000
SessionMessage* SessionMessage_MOVCAM_REFPOSMODERADIUS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 47;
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

// 75F080
bool SessionMessage_MOVCAM_REFPOSMODERADIUS_IsType(s32 type) {
    return type == 47;
}

// 75F090
void SessionMessage_MOVCAM_REFPOSMODERADIUS_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->entries.field_0, 0));
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24.field_0, 0, 1, 0x7f7fffff, 32);
}

// 75F110
void SessionMessage_MOVCAM_REFPOSMODERADIUS_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->entries);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 75F1A0
SessionMessage* SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 48;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_SessionMessage___;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage___;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_HANDMODETARGETED_IsType), "auto_network", "SessionMessage_MOVCAM_HANDMODETARGETED_IsType", GAME_STDCALL(SessionMessage_MOVCAM_HANDMODETARGETED_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_HANDMODETARGETED_Write), "auto_network", "SessionMessage_MOVCAM_HANDMODETARGETED_Write", GAME_MEMBER(SessionMessage_MOVCAM_HANDMODETARGETED_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_HANDMODETARGETED_Read), "auto_network", "SessionMessage_MOVCAM_HANDMODETARGETED_Read", GAME_MEMBER(SessionMessage_MOVCAM_HANDMODETARGETED_Read)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODEPOLAR_Construct), "auto_network", "SessionMessage_MOVCAM_REFPOSMODEPOLAR_Construct", GAME_MEMBER(SessionMessage_MOVCAM_REFPOSMODEPOLAR_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODEPOLAR_IsType), "auto_network", "SessionMessage_MOVCAM_REFPOSMODEPOLAR_IsType", GAME_STDCALL(SessionMessage_MOVCAM_REFPOSMODEPOLAR_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODEPOLAR_Write), "auto_network", "SessionMessage_MOVCAM_REFPOSMODEPOLAR_Write", GAME_MEMBER(SessionMessage_MOVCAM_REFPOSMODEPOLAR_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODEPOLAR_Read), "auto_network", "SessionMessage_MOVCAM_REFPOSMODEPOLAR_Read", GAME_MEMBER(SessionMessage_MOVCAM_REFPOSMODEPOLAR_Read)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODERADIUS_Construct), "auto_network", "SessionMessage_MOVCAM_REFPOSMODERADIUS_Construct", GAME_MEMBER(SessionMessage_MOVCAM_REFPOSMODERADIUS_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODERADIUS_IsType), "auto_network", "SessionMessage_MOVCAM_REFPOSMODERADIUS_IsType", GAME_STDCALL(SessionMessage_MOVCAM_REFPOSMODERADIUS_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODERADIUS_Write), "auto_network", "SessionMessage_MOVCAM_REFPOSMODERADIUS_Write", GAME_MEMBER(SessionMessage_MOVCAM_REFPOSMODERADIUS_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_REFPOSMODERADIUS_Read), "auto_network", "SessionMessage_MOVCAM_REFPOSMODERADIUS_Read", GAME_MEMBER(SessionMessage_MOVCAM_REFPOSMODERADIUS_Read)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP), "auto_network", "SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Construct", GAME_MEMBER(SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
