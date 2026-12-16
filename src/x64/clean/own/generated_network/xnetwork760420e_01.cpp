// xnetwork760420e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork760420e_calls.h"

namespace game::xnetwork760420e {
namespace {
// 760420
// to polish: 2 places without a name
void SessionMessage_VEHICLE_SET_RACE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, at<u16>(&self->name, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->name, 2));
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->direction.field_0, 4);
}

// 760470
void SessionMessage_VEHICLE_SET_RACE_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->direction, 4);
}

// 7604C0
// to polish: 3 places without a name
SessionMessage* SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 122;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    at<u16>(&self->name, 0) = 0;
    at<u8>(&self->name, 2) = 0;
    part<u8>(self->direction.field_0, 0) = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 760520
s32 SessionMessage_VEHICLE_SHIPYARD_LAUNCH_IsType(s32 type) {
    if (type != 122 && type != 73 && type != 70) return 0;
    return 1;
}

// 760680
// to polish: 3 places without a name
SessionMessage* SessionMessage_HITMARKER_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 229;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->sender = 0;
        self->field_4 = 0;
        self->name.field_0 = 0;
        at<u8>(&self->name, 1) = 0;
        self->vtable = kTable_SessionMessage__;
        return self;
    }
    const s32 value = at<s32>(object_5, value_18EC * 4 + 6348);
    self->field_4 = 0;
    self->name.field_0 = 0;
    at<u8>(&self->name, 1) = 0;
    self->sender = value;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 7606F0
s32 SessionMessage_HITMARKER_IsType(SessionMessage* self, s32 arg1) {
    if (arg1 != 229 && arg1 != self->kind) return 0;
    return 1;
}

// 760710
void SessionMessage_HITMARKER_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->name.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->name, 1));
}

// 760750
void SessionMessage_HITMARKER_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->name);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 1));
}

// 7607B0
// to polish: 4 places without a name
SessionMessage* SessionMessage_HITWARNING_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 230;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->sender = 0;
        self->field_4 = 0;
        self->vtable = kTable_SessionMessage___;
        at<s32>(&self->name, 0) = 3;
        return self;
    }
    const s32 value = at<s32>(object_5, value_18EC * 4 + 6348);
    self->field_4 = 0;
    self->sender = value;
    self->vtable = kTable_SessionMessage___;
    at<s32>(&self->name, 0) = 3;
    return self;
}

// 760830
s32 SessionMessage_HITWARNING_IsType(SessionMessage* self, s32 arg1) {
    if (arg1 != 230 && arg1 != self->kind) return 0;
    return 1;
}

// 760850
void SessionMessage_HITWARNING_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->name, 0), 3);
}

// 760880
void SessionMessage_HITWARNING_Read(SessionMessage* self, s32 arg1) {
    Object_3 local{};
    local.field_0 = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local.field_0 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 3);
    at<s32>(&self->name, 0) = local.field_0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_RACE_Write), "auto_network", "SessionMessage_VEHICLE_SET_RACE_Write", GAME_MEMBER(SessionMessage_VEHICLE_SET_RACE_Write)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_RACE_Read), "auto_network", "SessionMessage_VEHICLE_SET_RACE_Read", GAME_MEMBER(SessionMessage_VEHICLE_SET_RACE_Read)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Construct), "auto_network", "SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Construct", GAME_MEMBER(SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SHIPYARD_LAUNCH_IsType), "auto_network", "SessionMessage_VEHICLE_SHIPYARD_LAUNCH_IsType", GAME_STDCALL(SessionMessage_VEHICLE_SHIPYARD_LAUNCH_IsType)},
    {EXE_ROW(fn::network::SessionMessage_HITMARKER_Construct), "auto_network", "SessionMessage_HITMARKER_Construct", GAME_MEMBER(SessionMessage_HITMARKER_Construct)},
    {EXE_ROW(fn::network::SessionMessage_HITMARKER_IsType), "auto_network", "SessionMessage_HITMARKER_IsType", GAME_MEMBER(SessionMessage_HITMARKER_IsType)},
    {EXE_ROW(fn::network::SessionMessage_HITMARKER_Write), "auto_network", "SessionMessage_HITMARKER_Write", GAME_MEMBER(SessionMessage_HITMARKER_Write)},
    {EXE_ROW(fn::network::SessionMessage_HITMARKER_Read), "auto_network", "SessionMessage_HITMARKER_Read", GAME_MEMBER(SessionMessage_HITMARKER_Read)},
    {EXE_ROW(fn::network::SessionMessage_HITWARNING_Construct), "auto_network", "SessionMessage_HITWARNING_Construct", GAME_MEMBER(SessionMessage_HITWARNING_Construct)},
    {EXE_ROW(fn::network::SessionMessage_HITWARNING_IsType), "auto_network", "SessionMessage_HITWARNING_IsType", GAME_MEMBER(SessionMessage_HITWARNING_IsType)},
    {EXE_ROW(fn::network::SessionMessage_HITWARNING_Write), "auto_network", "SessionMessage_HITWARNING_Write", GAME_MEMBER(SessionMessage_HITWARNING_Write)},
    {EXE_ROW(fn::network::SessionMessage_HITWARNING_Read), "auto_network", "SessionMessage_HITWARNING_Read", GAME_MEMBER(SessionMessage_HITWARNING_Read)},
};
const bool installed = install(rows);
}  // namespace
}
