// xnetwork75fe90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75fe90e_calls.h"

namespace game::xnetwork75fe90e {
namespace {
// 75FE90
SessionMessage* SessionMessage_T_GUN_TURN_SYNC_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 174;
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
    self->field_4 = 0;
    self->vtable = kTable_SessionMessage_;
    self->direction = 0;
    self->field_1D = 0;
    self->entries = 0.0f;
    self->field_24 = 0.0f;
    self->field_28 = 0.0f;
    self->position = 0.0f;
    self->field_30 = 0;
    self->field_40 = 0;
    return self;
}

// 75FF10
s32 SessionMessage_T_GUN_TURN_SYNC_IsType(s32 type) {
    if (type != 174 && type != 72 && type != 70) return 0;
    return 1;
}

// 75FF60
// to polish: 2 places without a name
SessionMessage* SessionMessage_VEHICLE_GUN_CONTROL_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 121;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->sender = 0;
        self->name = 0;
        self->field_1A = 0;
        self->field_4 = 0;
        self->vtable = kTable_SessionMessage__;
        return self;
    }
    const s32 value = at<s32>(object_2, value_18EC * 4 + 6348);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->sender = value;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 75FFD0
s32 SessionMessage_VEHICLE_GUN_CONTROL_IsType(s32 type) {
    if (type != 121 && type != 74 && type != 70) return 0;
    return 1;
}

// 7601A0
SessionMessage* SessionMessage_VEHICLE_UNIT_LAUNCH_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 123;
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
    self->vtable = kTable_MovieAction;
    return self;
}

// 760200
SessionMessage* SessionMessage_VEHICLE_ADD_LAUNCHED_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 124;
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
    self->vtable = kTable_SessionMessage___;
    return self;
}

// 760260
SessionMessage* SessionMessage_VEHICLE_SET_PARTY_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 127;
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
    self->field_4 = 1;
    self->vtable = kTable_LuaBinding;
    return self;
}

// 7602C0
s32 SessionMessage_VEHICLE_SET_PARTY_IsType(s32 type) {
    if (type != 127 && type != 70) return 0;
    return 1;
}

// 7602F0
void SessionMessage_VEHICLE_SET_PARTY_Write(LuaBinding* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->maximum00d7a248, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->items_1A[0]);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, part<s32>(self->items_1A, 2), 3);
}

// 760340
void SessionMessage_VEHICLE_SET_PARTY_Read(LuaBinding* self, s32 arg1) {
    s32 local{};
    local = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->maximum00d7a248, 12);
    exe::BitCursor_ReadBoolean(bitCursor, as<Object_4>(self->items_1A));
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 3);
    part<s32>(self->items_1A, 2) = local;
}

// 760390
SessionMessage* SessionMessage_VEHICLE_SET_RACE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 128;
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
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage____;
    return self;
}

// 7603F0
s32 SessionMessage_VEHICLE_SET_RACE_IsType(s32 type) {
    if (type != 128 && type != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_SessionMessage_T_GUN_TURN_SYNC_Construct), "auto_network", "SessionMessage_T_GUN_TURN_SYNC_Construct", GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_Construct)},
    {EXE_ROW(fn::network::SessionMessage_T_GUN_TURN_SYNC_IsType), "auto_network", "SessionMessage_T_GUN_TURN_SYNC_IsType", GAME_STDCALL(SessionMessage_T_GUN_TURN_SYNC_IsType)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_GUN_CONTROL_Construct), "auto_network", "SessionMessage_VEHICLE_GUN_CONTROL_Construct", GAME_MEMBER(SessionMessage_VEHICLE_GUN_CONTROL_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_GUN_CONTROL_IsType), "auto_network", "SessionMessage_VEHICLE_GUN_CONTROL_IsType", GAME_STDCALL(SessionMessage_VEHICLE_GUN_CONTROL_IsType)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_UNIT_LAUNCH_Construct), "auto_network", "SessionMessage_VEHICLE_UNIT_LAUNCH_Construct", GAME_MEMBER(SessionMessage_VEHICLE_UNIT_LAUNCH_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_ADD_LAUNCHED_Construct), "auto_network", "SessionMessage_VEHICLE_ADD_LAUNCHED_Construct", GAME_MEMBER(SessionMessage_VEHICLE_ADD_LAUNCHED_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_PARTY_Construct), "auto_network", "SessionMessage_VEHICLE_SET_PARTY_Construct", GAME_MEMBER(SessionMessage_VEHICLE_SET_PARTY_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_PARTY_IsType), "auto_network", "SessionMessage_VEHICLE_SET_PARTY_IsType", GAME_STDCALL(SessionMessage_VEHICLE_SET_PARTY_IsType)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_PARTY_Write), "auto_network", "SessionMessage_VEHICLE_SET_PARTY_Write", GAME_MEMBER(SessionMessage_VEHICLE_SET_PARTY_Write)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_PARTY_Read), "auto_network", "SessionMessage_VEHICLE_SET_PARTY_Read", GAME_MEMBER(SessionMessage_VEHICLE_SET_PARTY_Read)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_RACE_Construct), "auto_network", "SessionMessage_VEHICLE_SET_RACE_Construct", GAME_MEMBER(SessionMessage_VEHICLE_SET_RACE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SET_RACE_IsType), "auto_network", "SessionMessage_VEHICLE_SET_RACE_IsType", GAME_STDCALL(SessionMessage_VEHICLE_SET_RACE_IsType)},
};
const bool installed = install(rows);
}  // namespace
}
