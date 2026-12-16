// xnetwork75fe70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75fe70_calls.h"

namespace game::xnetwork75fe70 {
namespace {
// 75FE70
SessionMessage86* SessionMessage86_ScalarDelete(SessionMessage86* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75FF40
SessionMessage* function_75FF40(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75FFF0
// to polish: 4 places without a name
void SessionMessage_VEHICLE_GUN_CONTROL_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->field_1A, 2), 3);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->position, 0, 1, s32(floatBits(6.3f)), 18);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_30, 0, 1, s32(floatBits(6.3f)), 18);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_34.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_34, 1));
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_34, 2));
    if (at<u8>(&self->field_34, 2) != 0) exe::BitCursor_WriteWordBits(bitCursor, self->field_38, 12);
}

// 7600D0
// to polish: 3 places without a name
void SessionMessage_VEHICLE_GUN_CONTROL_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadUnsignedDword(bitCursor, advance(&self->field_1A, 2), 3);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->position, 0, 1, s32(floatBits(6.3f)), 18);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_30, 0, 1, s32(floatBits(6.3f)), 18);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_34);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_34, 1));
    auto* object = advance(&self->field_34, 2);
    exe::BitCursor_ReadBoolean(bitCursor, object);
    if (object->field_0 != 0) exe::BitCursor_ReadWordBits(bitCursor, &self->field_38, 12);
}

// 760550
void SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->entries.field_0);
}

// 7605A0
void SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->entries);
}

// 7605F0
SessionMessage* function_7605F0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 760610
LuaBinding* CG_scalar_deleting_dtor_760610(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 760630
SessionMessage* function_760630(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 760650
SessionMessage* CG_scalar_deleting_dtor_760650(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 760790
SessionMessage* function_760790(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7608C0
SessionMessage* function_7608C0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 760BD0
LuaBinding* RepairAddDamageMessage_ScalarDelete(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 760BF0
SessionMessage* CG_scalar_deleting_dtor_760BF0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761060
// to polish: 2 places without a name
void SessionMessage_SHIP_TORPEDOGENERATE_HACK_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->position, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->entries, 0), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, at<s32>(&self->field_1A, 2), 2);
}

// 7617C0
ShipUnit* SessionMessage106_ScalarDelete(ShipUnit* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761990
ShipUnit* SessionMessage107_ScalarDelete(ShipUnit* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761A60
ShipMessage* SessionMessage108_ScalarDelete(ShipMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761B30
SessionMessage109* SessionMessage109_ScalarDelete(SessionMessage109* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761C00
SessionMessage110* SessionMessage110_ScalarDelete(SessionMessage110* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761CB0
UnitMessage* delete_native_session_message111(UnitMessage* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 761FF0
void SessionMessage_SHIP_LEAK_Write(UnitMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->unitId, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->isFromGuest);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C, 6);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x7f7fffff, 32);
}

// 762500
SessionMessage* CG_scalar_deleting_dtor_762500(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762540
SessionMessage* function_762540(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762560
SessionMessage* function_762560(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage86_ScalarDelete), "lanec_network", "SessionMessage86_ScalarDelete", GAME_MEMBER(SessionMessage86_ScalarDelete)},
    {EXE_ROW(fn::network::function_75FF40), "lanec_network", "function_75FF40", GAME_MEMBER(function_75FF40)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_GUN_CONTROL_Write), "lanec_network", "SessionMessage_VEHICLE_GUN_CONTROL_Write", GAME_MEMBER(SessionMessage_VEHICLE_GUN_CONTROL_Write)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_GUN_CONTROL_Read), "lanec_network", "SessionMessage_VEHICLE_GUN_CONTROL_Read", GAME_MEMBER(SessionMessage_VEHICLE_GUN_CONTROL_Read)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Write), "lanec_network", "SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Write", GAME_MEMBER(SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Write)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Read), "lanec_network", "SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Read", GAME_MEMBER(SessionMessage_VEHICLE_SHIPYARD_LAUNCH_Read)},
    {EXE_ROW(fn::network::function_7605F0), "lanec_network", "function_7605F0", GAME_MEMBER(function_7605F0)},
    {EXE_ROW(fn::network::CG_scalar_deleting_dtor_760610), "lanec_network", "CG_scalar_deleting_dtor_760610", GAME_MEMBER(CG_scalar_deleting_dtor_760610)},
    {EXE_ROW(fn::network::function_760630), "lanec_network", "function_760630", GAME_MEMBER(function_760630)},
    {EXE_ROW(fn::network::CG_scalar_deleting_dtor_760650), "lanec_network", "CG_scalar_deleting_dtor_760650", GAME_MEMBER(CG_scalar_deleting_dtor_760650)},
    {EXE_ROW(fn::network::function_760790), "lanec_network", "function_760790", GAME_MEMBER(function_760790)},
    {EXE_ROW(fn::network::function_7608C0), "lanec_network", "function_7608C0", GAME_MEMBER(function_7608C0)},
    {EXE_ROW(fn::network::RepairAddDamageMessage_ScalarDelete), "lanec_network", "RepairAddDamageMessage_ScalarDelete", GAME_MEMBER(RepairAddDamageMessage_ScalarDelete)},
    {EXE_ROW(fn::network::CG_scalar_deleting_dtor_760BF0), "lanec_network", "CG_scalar_deleting_dtor_760BF0", GAME_MEMBER(CG_scalar_deleting_dtor_760BF0)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_TORPEDOGENERATE_HACK_Write), "lanec_network", "SessionMessage_SHIP_TORPEDOGENERATE_HACK_Write", GAME_MEMBER(SessionMessage_SHIP_TORPEDOGENERATE_HACK_Write)},
    {EXE_ROW(fn::network::SessionMessage106_ScalarDelete), "lanec_network", "SessionMessage106_ScalarDelete", GAME_MEMBER(SessionMessage106_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage107_ScalarDelete), "lanec_network", "SessionMessage107_ScalarDelete", GAME_MEMBER(SessionMessage107_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage108_ScalarDelete), "lanec_network", "SessionMessage108_ScalarDelete", GAME_MEMBER(SessionMessage108_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage109_ScalarDelete), "lanec_network", "SessionMessage109_ScalarDelete", GAME_MEMBER(SessionMessage109_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage110_ScalarDelete), "lanec_network", "SessionMessage110_ScalarDelete", GAME_MEMBER(SessionMessage110_ScalarDelete)},
    {EXE_ROW(fn::network::delete_native_session_message111), "lanec_network", "delete_native_session_message111", GAME_MEMBER(delete_native_session_message111)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LEAK_Write), "lanec_network", "SessionMessage_SHIP_LEAK_Write", GAME_MEMBER(SessionMessage_SHIP_LEAK_Write)},
    {EXE_ROW(fn::network::CG_scalar_deleting_dtor_762500), "lanec_network", "CG_scalar_deleting_dtor_762500", GAME_MEMBER(CG_scalar_deleting_dtor_762500)},
    {EXE_ROW(fn::network::function_762540), "lanec_network", "function_762540", GAME_MEMBER(function_762540)},
    {EXE_ROW(fn::network::function_762560), "lanec_network", "function_762560", GAME_MEMBER(function_762560)},
};
const bool installed = install(rows);
}  // namespace
}
