// xshared7416b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7416b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared7416b0e {
namespace {
// 7416B0
SessionMessage* function_7416B0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->field_128);
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 741D40
void LandConvoy_SendCreateMessage(LandConvoy* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[8]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::SessionMessage_LANDCONVOY_CREATE_Construct(&sessionMessage, 0, self);
    exe::Entity_SendMessageToPeer(self, arg1, &sessionMessage);
    sessionMessage.vtable = kTable_SessionMessage;
    exe::free(sessionMessage.field_128);
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 743E60
SessionMessage* function_743E60(SessionMessage* self, u32 arg1) {
    self->vtable = kText_t;
    self->field_110 = kTable_SessionMessage_;
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 743F30
s32 function_743F30(LandFort* self) {
    return self->field_74C;
}

// 749050
VehicleClass* VehicleClass_ConstructBase(VehicleClass* self) {
    exe::DamageableClass_ConstructBase(self);
    self->field_6C = kTable_VehicleClass;
    self->vtable = kTable_VehicleClass_;
    self->field_6C = kTable_VehicleClass__;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    self->field_B4 = 0;
    self->field_DC = 0;
    self->field_E0 = 0;
    self->field_E4 = 0;
    self->field_E8 = 0;
    self->field_EC = 0;
    self->field_F0 = 0;
    self->field_F4 = 0;
    self->field_F8 = 0;
    self->field_FC = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    self->field_108 = 0;
    self->field_10C = 0;
    self->field_114 = 0;
    self->field_118 = 0;
    self->field_11C = 0;
    self->field_120 = 0;
    self->field_128 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    self->field_80 = 0;
    return self;
}

// 749E10
void land_at_pad_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteWordBits(bitCursor, self->direction, 13);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_1E, 12);
}

// 749E40
void land_at_pad_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->direction, 13);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_1E, 12);
}

// 74BDA0
LandingShip* function_74BDA0(LandingShip* self, u32 arg1) {
    const s32 value_1198 = self->field_1198;
    if (value_1198 != 0) exe::free(value_1198);
    self->field_1198 = 0;
    self->field_119C = 0;
    self->field_11A0 = 0;
    exe::UnitVehicleBase_Destruct(self);
    if (arg1 & 1) exe::free_BF6989(self);
    return self;
}

// 74CCB0
void land_vehicle_create_read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
}

// 74CCC0
SessionMessage* function_74CCC0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage__;
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 74CD90
bool land_vehicle_handle_message(LandVehicle* self, s32 extra, s32 arg1) {
    return exe::Unit_HandleMessage(self, extra, arg1);
}

// 74CDB0
void LandVehicle_SendCreateMessage(LandVehicle* self, s32 arg1) {
    struct { NetEntityCreateMessage part; u8 rest[268]; } netEntityCreateMessage_{};
    NetEntityCreateMessage& netEntityCreateMessage = netEntityCreateMessage_.part;
    exe::NetEntityCreateMessage_Construct(&netEntityCreateMessage, 205, self->field_538->field_70, self, 1);
    netEntityCreateMessage.field_0 = kTable_SessionMessage__;
    exe::Entity_SendMessageToPeer(self, arg1, &netEntityCreateMessage);
    netEntityCreateMessage.field_0 = kTable_SessionMessage__;
    exe::NetEntityCreateMessage_Destruct(&netEntityCreateMessage);
}

// ---- functions whose arguments come in registers
void enter_74CD90(Cpu& c) { enterPrivate(c, 1, [&] { return land_vehicle_handle_message(incoming<LandVehicle*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_7416B0), "auto_mixed", "function_7416B0", GAME_MEMBER(function_7416B0)},
    {EXE_ROW(fn::mixed::LandConvoy_SendCreateMessage), "auto_mixed", "LandConvoy_SendCreateMessage", GAME_MEMBER(LandConvoy_SendCreateMessage)},
    {EXE_ROW(fn::mixed::function_743E60), "auto_mixed", "function_743E60", GAME_MEMBER(function_743E60)},
    {EXE_ROW(fn::mixed::function_743F30), "auto_mixed", "function_743F30", GAME_MEMBER(function_743F30)},
    {EXE_ROW(fn::other::BSP_VehicleClass_ConstructBase), "auto_mixed", "VehicleClass_ConstructBase", GAME_MEMBER(VehicleClass_ConstructBase)},
    {EXE_ROW(fn::mixed::land_at_pad_write), "auto_mixed", "land_at_pad_write", GAME_MEMBER(land_at_pad_write)},
    {EXE_ROW(fn::mixed::land_at_pad_read), "auto_mixed", "land_at_pad_read", GAME_MEMBER(land_at_pad_read)},
    {EXE_ROW(fn::mixed::function_74BDA0), "auto_mixed", "function_74BDA0", GAME_MEMBER(function_74BDA0)},
    {EXE_ROW(fn::mixed::land_vehicle_create_read), "auto_mixed", "land_vehicle_create_read", GAME_MEMBER(land_vehicle_create_read)},
    {EXE_ROW(fn::mixed::function_74CCC0), "auto_mixed", "function_74CCC0", GAME_MEMBER(function_74CCC0)},
    {s32(game::exe::fn::other::BSP_land_vehicle_handle_message_0074cd90), "auto_mixed", "land_vehicle_handle_message", enter_74CD90},
    {EXE_ROW(fn::mixed::LandVehicle_SendCreateMessage), "auto_mixed", "LandVehicle_SendCreateMessage", GAME_MEMBER(LandVehicle_SendCreateMessage)},
};
extern "C" const x32::Fn k3a_00749050 = GAME_MEMBER(VehicleClass_ConstructBase); extern "C" void k3_00749050(x32::Cpu& c) { k3a_00749050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
