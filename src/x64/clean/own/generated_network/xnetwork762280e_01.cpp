// xnetwork762280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork762280e_calls.h"

namespace game::xnetwork762280e {
namespace {
// 762280
s32 SessionMessage_SHIP_ADDTORQUE_IsType(s32 type) {
    if (type != 147 && type != 70) return 0;
    return 1;
}

// 7622B0
void SessionMessage_SHIP_ADDTORQUE_Write(UnitMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->unitId.items_0, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->unitId.items_0, 2));
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_1C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 762340
void SessionMessage_SHIP_ADDTORQUE_Read(UnitMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->unitId, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->unitId, 2));
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_1C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 7623D0
SessionMessage* SessionMessage_SHIP_AVOIDSIDE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 143;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    part<u16>(self->name.items_0, 0) = 0;
    part<u8>(self->name.items_0, 2) = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 762430
s32 SessionMessage_SHIP_AVOIDSIDE_IsType(s32 type) {
    if (type != 143 && type != 70) return 0;
    return 1;
}

// 762460
void SessionMessage_SHIP_AVOIDSIDE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->name.items_0, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->name.items_0, 2));
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->direction.items_0, 0), 12);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->entries, 3);
}

// 7624B0
void SessionMessage_SHIP_AVOIDSIDE_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadWordBits(bitCursor, &self->direction, 12);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->entries, 3);
}

// 7626E0
// to polish: 2 places without a name
SessionMessage* SessionMessage_PLANE_SYNC_ACK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 194;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->sender = 0;
        self->field_4 = 0;
        self->name.items_0[0] = 0u;
        self->vtable = kText_v;
        return self;
    }
    const s32 value = at<s32>(object_5, value_18EC * 4 + 6348);
    self->field_4 = 0;
    self->name.items_0[0] = 0u;
    self->sender = value;
    self->vtable = kText_v;
    return self;
}

// 762750
s32 SessionMessage_PLANE_SYNC_ACK_IsType(SessionMessage* self, s32 arg1) {
    if (arg1 != 194 && arg1 != self->kind) return 0;
    return 1;
}

// 762770
void SessionMessage_PLANE_SYNC_ACK_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    auto* global_F87288 = g_F87288.get();
    u32 value{};
    if (!global_F87288) {
        value = 0u;
    }
    else {
        value = g_F8728C - s32(addressOf(global_F87288)) >> 2;
        if (value > 127u) value = 127u;
    }
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 7);
    for (u32 i = 0u; i < value; ++i) {
        auto* global_F872882 = g_F87288.get();
        if (!global_F872882 || i >= u32(g_F8728C - s32(addressOf(global_F872882)) >> 2)) global_F872882 = g_F87288.get();
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, global_F872882[i], 12);
    }
}

// 762800
void SessionMessage_PLANE_SYNC_ACK_Read(SessionMessage* self, u32 arg1) {
    Object_2 local{};
    local.items_0[0] = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local.items_0[0] + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    auto* object = &self->name;
    exe::BitCursor_ReadUnsignedDword(bitCursor, object, 7);
    auto* object2 = &self->direction;
    for (u32 i = 0u; i < object->items_0[0]; ++i) {
        exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 12);
        object2->items_0[i] = local.items_0[0];
    }
}

// 762880
SessionMessage* SessionMessage_PLANE_CHANGE_STATE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 195;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    part<u16>(self->name.items_0, 0) = 0;
    part<u8>(self->name.items_0, 2) = 0;
    part<u8>(self->direction.items_0, 0) = 0;
    self->field_4 = 1;
    self->vtable = kText_v_;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_SHIP_ADDTORQUE_IsType), "auto_network", "SessionMessage_SHIP_ADDTORQUE_IsType", GAME_STDCALL(SessionMessage_SHIP_ADDTORQUE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_ADDTORQUE_Write), "auto_network", "SessionMessage_SHIP_ADDTORQUE_Write", GAME_MEMBER(SessionMessage_SHIP_ADDTORQUE_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_ADDTORQUE_Read), "auto_network", "SessionMessage_SHIP_ADDTORQUE_Read", GAME_MEMBER(SessionMessage_SHIP_ADDTORQUE_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_AVOIDSIDE_Construct), "auto_network", "SessionMessage_SHIP_AVOIDSIDE_Construct", GAME_MEMBER(SessionMessage_SHIP_AVOIDSIDE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_AVOIDSIDE_IsType), "auto_network", "SessionMessage_SHIP_AVOIDSIDE_IsType", GAME_STDCALL(SessionMessage_SHIP_AVOIDSIDE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_AVOIDSIDE_Write), "auto_network", "SessionMessage_SHIP_AVOIDSIDE_Write", GAME_MEMBER(SessionMessage_SHIP_AVOIDSIDE_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_AVOIDSIDE_Read), "auto_network", "SessionMessage_SHIP_AVOIDSIDE_Read", GAME_MEMBER(SessionMessage_SHIP_AVOIDSIDE_Read)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_ACK_Construct), "auto_network", "SessionMessage_PLANE_SYNC_ACK_Construct", GAME_MEMBER(SessionMessage_PLANE_SYNC_ACK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_ACK_IsType), "auto_network", "SessionMessage_PLANE_SYNC_ACK_IsType", GAME_MEMBER(SessionMessage_PLANE_SYNC_ACK_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_ACK_Write), "auto_network", "SessionMessage_PLANE_SYNC_ACK_Write", GAME_MEMBER(SessionMessage_PLANE_SYNC_ACK_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_ACK_Read), "auto_network", "SessionMessage_PLANE_SYNC_ACK_Read", GAME_MEMBER(SessionMessage_PLANE_SYNC_ACK_Read)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CHANGE_STATE_Construct), "auto_network", "SessionMessage_PLANE_CHANGE_STATE_Construct", GAME_MEMBER(SessionMessage_PLANE_CHANGE_STATE_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
