// xnetwork760d00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork760d00e_calls.h"

namespace game::xnetwork760d00e {
namespace {
// 760D00
// to polish: 2 places without a name
void SessionMessage_SHIP_HELMSMAN_CONTROL_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1A.field_0, 0));
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_1A, 6), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_38);
}

// 760D80
// to polish: 3 places without a name, block left with break
void SessionMessage_SHIP_HELMSMAN_CONTROL_Read(SessionMessage* self, s32 arg1) {
    Object_2 local2{};
    local2.field_0 = floatOf(arg1);
    Object_2 local{};
    float x_0{};
    BitCursor* bitCursor{};
    do {
        bitCursor = pointer<BitCursor>(s32(bitsOf(local2.field_0)) + 4);
        exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
        exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
        exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
        exe::BitCursor_ReadNumericFloat(bitCursor, &local, 0, 1, 0x7f7fffff, 32);
        local.field_4 = self->position.field_0;
        const float x_02 = local.field_0;
        if (!(local.field_4 > x_02)) {
            local.field_4 = self->field_24.field_4;
            if (!(x_02 > local.field_4)) {
                x_0 = local.field_0;
                break;
            }
        }
        x_0 = local.field_4;
    } while (false);
    at<float>(&self->field_1A, 2) = x_0;
    exe::BitCursor_ReadNumericFloat(bitCursor, &local, 0, 1, 0x7f7fffff, 32);
    local.field_4 = self->field_34;
    const float x_03 = local.field_0;
    float x_04{};
    if (!(local.field_4 > x_03)) {
        local.field_4 = self->position.field_4;
        if (!(x_03 > local.field_4)) {
            x_04 = local.field_0;
            at<float>(&self->field_1A, 6) = x_04;
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            self->field_38 = part<u8>(local2.field_0, 0);
            return;
        }
    }
    x_04 = local.field_4;
    at<float>(&self->field_1A, 6) = x_04;
    exe::BitCursor_ReadBoolean(bitCursor, &local2);
    self->field_38 = part<u8>(local2.field_0, 0);
}

// 760E90
SessionMessage* SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 149;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    part<u8>(self->field_1A.field_0, 0) = 0;
    self->field_4 = 1;
    self->vtable = kText_v;
    return self;
}

// 760EF0
s32 SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_IsType(s32 type) {
    if (type != 149 && type != 70) return 0;
    return 1;
}

// 760F20
void SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1A.field_0, 0));
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
}

// 760F80
void SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
}

// 761030
s32 SessionMessage_SHIP_TORPEDOGENERATE_HACK_IsType(s32 type) {
    if (type != 157 && type != 70) return 0;
    return 1;
}

// 761120
// to polish: 2 places without a name
void SessionMessage_SHIP_TORPEDOGENERATE_HACK_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24.field_4, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->position, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_1A, 6), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadSignedDword(bitCursor, advance(&self->field_1A, 2), 2);
}

// 7611D0
SessionMessage* SessionMessage_SHIP_SET_TORPEDOSTOCK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 150;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    part<u8>(self->field_1A.field_0, 0) = 0;
    part<u8>(self->field_1A.field_0, 2) = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 761230
s32 SessionMessage_SHIP_SET_TORPEDOSTOCK_IsType(s32 type) {
    if (type != 150 && type != 73 && type != 70) return 0;
    return 1;
}

// 761270
void SessionMessage_SHIP_SET_TORPEDOSTOCK_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1A.field_0, 0));
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1A.field_0, 2));
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->field_1A, 6), 32);
}

// 7612C0
// to polish: 2 places without a name
void SessionMessage_SHIP_SET_TORPEDOSTOCK_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadUnsignedDword(bitCursor, advance(&self->field_1A, 6), 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_SHIP_HELMSMAN_CONTROL_Write), "auto_network", "SessionMessage_SHIP_HELMSMAN_CONTROL_Write", GAME_MEMBER(SessionMessage_SHIP_HELMSMAN_CONTROL_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_HELMSMAN_CONTROL_Read), "auto_network", "SessionMessage_SHIP_HELMSMAN_CONTROL_Read", GAME_MEMBER(SessionMessage_SHIP_HELMSMAN_CONTROL_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Constru), "auto_network", "SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Construct", GAME_MEMBER(SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_IsType), "auto_network", "SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_IsType", GAME_STDCALL(SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Write), "auto_network", "SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Write", GAME_MEMBER(SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Read), "auto_network", "SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Read", GAME_MEMBER(SessionMessage_SHIP_LANDINGSHIPSLAUNCHED_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_TORPEDOGENERATE_HACK_IsType), "auto_network", "SessionMessage_SHIP_TORPEDOGENERATE_HACK_IsType", GAME_STDCALL(SessionMessage_SHIP_TORPEDOGENERATE_HACK_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_TORPEDOGENERATE_HACK_Read), "auto_network", "SessionMessage_SHIP_TORPEDOGENERATE_HACK_Read", GAME_MEMBER(SessionMessage_SHIP_TORPEDOGENERATE_HACK_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SET_TORPEDOSTOCK_Construct), "auto_network", "SessionMessage_SHIP_SET_TORPEDOSTOCK_Construct", GAME_MEMBER(SessionMessage_SHIP_SET_TORPEDOSTOCK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SET_TORPEDOSTOCK_IsType), "auto_network", "SessionMessage_SHIP_SET_TORPEDOSTOCK_IsType", GAME_STDCALL(SessionMessage_SHIP_SET_TORPEDOSTOCK_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SET_TORPEDOSTOCK_Write), "auto_network", "SessionMessage_SHIP_SET_TORPEDOSTOCK_Write", GAME_MEMBER(SessionMessage_SHIP_SET_TORPEDOSTOCK_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SET_TORPEDOSTOCK_Read), "auto_network", "SessionMessage_SHIP_SET_TORPEDOSTOCK_Read", GAME_MEMBER(SessionMessage_SHIP_SET_TORPEDOSTOCK_Read)},
};
const bool installed = install(rows);
}  // namespace
}
