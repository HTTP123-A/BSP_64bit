// xnetwork758b90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork758b90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork758b90e {
namespace {
// 758B90
SessionMessage* SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs(SessionMessage* self, Object_3* object, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 135);
    const bool yes = object != nullptr;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage;
    self->field_23 = yes;
    self->field_22 = u8(arg2);
    if (!yes) {
        self->entries = 0;
        return self;
    }
    self->entries = object->field_174;
    return self;
}

// 758BF0
s32 SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_IsType(s32 type) {
    if (type != 135 && type != 73 && type != 70) return 0;
    return 1;
}

// 758C20
void SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_22);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_23);
    if (self->field_23 != 0) exe::BitCursor_WriteWordBits(bitCursor, self->entries, 12);
}

// 758C70
void SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_22);
    auto* p = &self->field_23;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p == 0) {
        self->entries = 0;
        return;
    }
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
}

// 758CF0
// to polish: 2 places without a name
s32 SessionMessage_ResolveUnitHandle20(SessionMessage* self) {
    if (self->field_23 == 0) return 0;
    const s32 entries = self->entries;
    if (entries >= g_F89A10) return at<s32>(g_F89AA8, (entries - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (entries - g_F89A0C) * 16 + 12);
}

// 759020
void SessionMessage_MOTHERSHIP_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage_;
    self->field_12C.field_0 = kTable_SessionMessage__;
    const s32 value_1C = self->field_12C.field_1C;
    if (value_1C != 0) exe::free(value_1C);
    self->field_12C.field_1C = 0;
    self->field_12C.field_20 = 0;
    self->field_12C.field_24 = 0;
    const s32 value_C = self->field_12C.field_C;
    if (value_C != 0) exe::free(value_C);
    self->field_12C.field_C = 0;
    self->field_12C.field_10 = 0;
    self->field_12C.field_14 = 0;
    exe::SessionMessage_SHIP_CREATE_Destruct(self);
}

// 7590B0
s32 SessionMessage_MOTHERSHIP_CREATE_IsType(s32 arg1) {
    if (arg1 != 139 && arg1 != 138 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 7590E0
void SessionMessage_MOTHERSHIP_CREATE_Write(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_SHIP_CREATE_Write(self, arg1);
    exe::AirOpsStockSnapshot_Write(&self->field_12C, arg1);
}

// 7592A0
SessionMessage* SessionMessage_MOTHERSHIP_CREATE_Construct(SessionMessage* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_SHIP_CREATE_Construct(self, arg1, arg2, 139);
    auto* airOpsStockSnapshot = &self->field_12C;
    self->vtable = kTable_SessionMessage_;
    airOpsStockSnapshot->field_0 = kTable_SessionMessage__;
    airOpsStockSnapshot->field_C = 0;
    airOpsStockSnapshot->field_10 = 0;
    airOpsStockSnapshot->field_14 = 0;
    airOpsStockSnapshot->field_1C = 0;
    airOpsStockSnapshot->field_20 = 0;
    airOpsStockSnapshot->field_24 = 0;
    const s32 value = arg2 == 0 ? 0 : arg2 + 4488;
    exe::AirOpsStockSnapshot_Capture(airOpsStockSnapshot, value);
    return self;
}

// 759920
SessionMessage* SessionMessage_LANDINGSHIP_CREATE_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_SHIP_CREATE_ConstructForRead(self);
    part<u16>(self->field_12C.field_0, 0) = 0;
    part<u16>(self->field_12C.field_0, 2) = 0;
    self->vtable = kTable_SessionMessage___;
    return self;
}

// 759E00
s32 SessionMessage_CONTROL_IsType(s32 type) {
    if (type != 74 && type != 70) return 0;
    return 1;
}

// 759E40
SessionMessage75* SessionMessage75_Construct(SessionMessage75* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage75;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Cons), "auto_network", "SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs", GAME_MEMBER(SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_IsType), "auto_network", "SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_IsType", GAME_STDCALL(SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Write), "auto_network", "SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Write", GAME_MEMBER(SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Read), "auto_network", "SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Read", GAME_MEMBER(SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Read)},
    {EXE_ROW(fn::deck::planeOfNote), "auto_network", "SessionMessage_ResolveUnitHandle20", GAME_MEMBER(SessionMessage_ResolveUnitHandle20)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_MOTHERSHIP_CREATE_Destruct), "auto_network", "SessionMessage_MOTHERSHIP_CREATE_Destruct", GAME_MEMBER(SessionMessage_MOTHERSHIP_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_CREATE_IsType), "auto_network", "SessionMessage_MOTHERSHIP_CREATE_IsType", GAME_STDCALL(SessionMessage_MOTHERSHIP_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_CREATE_Write), "auto_network", "SessionMessage_MOTHERSHIP_CREATE_Write", GAME_MEMBER(SessionMessage_MOTHERSHIP_CREATE_Write)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_MOTHERSHIP_CREATE_Construct), "auto_network", "SessionMessage_MOTHERSHIP_CREATE_Construct", GAME_MEMBER(SessionMessage_MOTHERSHIP_CREATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_LANDINGSHIP_CREATE_ConstructForRe), "auto_network", "SessionMessage_LANDINGSHIP_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_LANDINGSHIP_CREATE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_CONTROL_IsType), "auto_network", "SessionMessage_CONTROL_IsType", GAME_STDCALL(SessionMessage_CONTROL_IsType)},
    {EXE_ROW(fn::network::SessionMessage75_Construct), "auto_network", "SessionMessage75_Construct", GAME_MEMBER(SessionMessage75_Construct)},
};
extern "C" const x32::Fn k3a_007592A0 = GAME_MEMBER(SessionMessage_MOTHERSHIP_CREATE_Construct); extern "C" void k3_007592A0(x32::Cpu& c) { k3a_007592A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00758B90 = GAME_MEMBER(SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs); extern "C" void k3_00758B90(x32::Cpu& c) { k3a_00758B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00759020 = GAME_MEMBER(SessionMessage_MOTHERSHIP_CREATE_Destruct); extern "C" void k3_00759020(x32::Cpu& c) { k3a_00759020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
