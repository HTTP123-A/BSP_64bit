// xnetwork761370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork761370e_calls.h"

namespace game::xnetwork761370e {
namespace {
// 761370
s32 SessionMessage_SHIP_WRECKED_IsType(s32 type) {
    if (type != 152 && type != 73 && type != 70) return 0;
    return 1;
}

// 7613B0
SessionMessage* SessionMessage_SHIP_EXPLODETOPARTS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 154;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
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

// 761410
s32 SessionMessage_SHIP_EXPLODETOPARTS_IsType(s32 type) {
    if (type != 154 && type != 73 && type != 70) return 0;
    return 1;
}

// 761450
SessionMessage* SessionMessage_SHIP_EXPLODEONEPART_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 153;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 7614B0
s32 SessionMessage_SHIP_EXPLODEONEPART_IsType(s32 type) {
    if (type != 153 && type != 73 && type != 70) return 0;
    return 1;
}

// 7614F0
void SessionMessage_SHIP_EXPLODEONEPART_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 5);
}

// 761540
void SessionMessage_SHIP_EXPLODEONEPART_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 5);
}

// 761590
SessionMessage* SessionMessage_SHIP_SECTIONFAILUREEFX_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 155;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kText_v;
    return self;
}

// 7615F0
s32 SessionMessage_SHIP_SECTIONFAILUREEFX_IsType(s32 type) {
    if (type != 155 && type != 73 && type != 70) return 0;
    return 1;
}

// 761630
void SessionMessage_SHIP_SECTIONFAILUREEFX_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 5);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 5);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
}

// 7616A0
void SessionMessage_SHIP_SECTIONFAILUREEFX_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 5);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 5);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
}

// 761710
SessionMessage106* SessionMessage106_Construct(SessionMessage106* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 106;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_ShipUnit;
    return self;
}

x32::Rep rows[] = {
    {0x761370, "auto_network", "SessionMessage_SHIP_WRECKED_IsType", GAME_STDCALL(SessionMessage_SHIP_WRECKED_IsType)},
    {0x7613B0, "auto_network", "SessionMessage_SHIP_EXPLODETOPARTS_Construct", GAME_MEMBER(SessionMessage_SHIP_EXPLODETOPARTS_Construct)},
    {0x761410, "auto_network", "SessionMessage_SHIP_EXPLODETOPARTS_IsType", GAME_STDCALL(SessionMessage_SHIP_EXPLODETOPARTS_IsType)},
    {0x761450, "auto_network", "SessionMessage_SHIP_EXPLODEONEPART_Construct", GAME_MEMBER(SessionMessage_SHIP_EXPLODEONEPART_Construct)},
    {0x7614B0, "auto_network", "SessionMessage_SHIP_EXPLODEONEPART_IsType", GAME_STDCALL(SessionMessage_SHIP_EXPLODEONEPART_IsType)},
    {0x7614F0, "auto_network", "SessionMessage_SHIP_EXPLODEONEPART_Write", GAME_MEMBER(SessionMessage_SHIP_EXPLODEONEPART_Write)},
    {0x761540, "auto_network", "SessionMessage_SHIP_EXPLODEONEPART_Read", GAME_MEMBER(SessionMessage_SHIP_EXPLODEONEPART_Read)},
    {0x761590, "auto_network", "SessionMessage_SHIP_SECTIONFAILUREEFX_Construct", GAME_MEMBER(SessionMessage_SHIP_SECTIONFAILUREEFX_Construct)},
    {0x7615F0, "auto_network", "SessionMessage_SHIP_SECTIONFAILUREEFX_IsType", GAME_STDCALL(SessionMessage_SHIP_SECTIONFAILUREEFX_IsType)},
    {0x761630, "auto_network", "SessionMessage_SHIP_SECTIONFAILUREEFX_Write", GAME_MEMBER(SessionMessage_SHIP_SECTIONFAILUREEFX_Write)},
    {0x7616A0, "auto_network", "SessionMessage_SHIP_SECTIONFAILUREEFX_Read", GAME_MEMBER(SessionMessage_SHIP_SECTIONFAILUREEFX_Read)},
    {0x761710, "auto_network", "SessionMessage106_Construct", GAME_MEMBER(SessionMessage106_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
