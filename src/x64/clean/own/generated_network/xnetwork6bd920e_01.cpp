// xnetwork6bd920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6bd920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork6bd920e {
namespace {
// 6BD920
void airbase_set_slot_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 10);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_28, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->position, 4);
}

// 6BD9A0
void airbase_stock_item_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries.field_0, 10);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24.field_0, 8);
}

// 6BD9E0
SessionMessage* SessionMessage_AIRBASE_STOCKITEM_Construct(SessionMessage* self, VehicleClass* vehicleClass, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 133);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage;
    self->entries.field_0 = exe::VehicleClass_GetRegistryId(vehicleClass);
    self->field_24.field_0 = arg2;
    return self;
}

// 6BDA50
s32 SessionMessage_AIRBASE_STOCKITEM_IsType(s32 arg1) {
    if (arg1 != 133 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6BDA80
void airbase_stock_item_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 10);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 8);
}

// 6BDAC0
SessionMessage* SessionMessage_AIRBASE_APPEARREADYPLANE_Construct(SessionMessage* self, Object_5* object) {
    exe::SessionMessage_ConstructBase(self, 134);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    part<u16>(self->entries.field_0, 0) = object->field_174;
    return self;
}

// 6BDB00
s32 airbase_type86_is_type(s32 arg1) {
    if (arg1 != 134 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6BDB30
void airbase_type86_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->entries.field_0, 0), 12);
}

// 6BDB60
void airbase_type86_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
}

// 6BDB90
// to polish: 2 places without a name
bool airbase_type86_has_entity_bits(SessionMessage* self) {
    const s32 value = part<u16>(self->entries.field_0, 0);
    if (value >= g_F89A10) {
        const bool yes = at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12) != 0;
        return yes;
    }
    const bool yes2 = at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12) != 0;
    return yes2;
}

// 6BDBF0
// to polish: 2 places without a name
s32 UnitHandle_Resolve20(UnitHandle* self) {
    const s32 value_20 = self->field_20;
    if (value_20 >= g_F89A10) return at<s32>(g_F89AA8, (value_20 - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value_20 - g_F89A0C) * 16 + 12);
}

// 6BDCB0
s32 SessionMessage_AIRBASE_SETORDERS_IsType(s32 arg1) {
    if (arg1 != 136 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::airbase_set_slot_read), "auto_network", "airbase_set_slot_read", GAME_MEMBER(airbase_set_slot_read)},
    {EXE_ROW(fn::network::airbase_stock_item_write), "auto_network", "airbase_stock_item_write", GAME_MEMBER(airbase_stock_item_write)},
    {EXE_ROW(fn::planes::stockMessage), "auto_network", "SessionMessage_AIRBASE_STOCKITEM_Construct", GAME_MEMBER(SessionMessage_AIRBASE_STOCKITEM_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_STOCKITEM_IsType), "auto_network", "SessionMessage_AIRBASE_STOCKITEM_IsType", GAME_STDCALL(SessionMessage_AIRBASE_STOCKITEM_IsType)},
    {EXE_ROW(fn::network::airbase_stock_item_read), "auto_network", "airbase_stock_item_read", GAME_MEMBER(airbase_stock_item_read)},
    {EXE_ROW(fn::planes::readyMessage), "auto_network", "SessionMessage_AIRBASE_APPEARREADYPLANE_Construct", GAME_MEMBER(SessionMessage_AIRBASE_APPEARREADYPLANE_Construct)},
    {EXE_ROW(fn::network::airbase_type86_is_type), "auto_network", "airbase_type86_is_type", GAME_STDCALL(airbase_type86_is_type)},
    {EXE_ROW(fn::network::airbase_type86_write), "auto_network", "airbase_type86_write", GAME_MEMBER(airbase_type86_write)},
    {EXE_ROW(fn::network::airbase_type86_read), "auto_network", "airbase_type86_read", GAME_MEMBER(airbase_type86_read)},
    {EXE_ROW(fn::network::airbase_type86_has_entity_bits), "auto_network", "airbase_type86_has_entity_bits", GAME_MEMBER(airbase_type86_has_entity_bits)},
    {EXE_ROW(fn::other::BSP_UnitHandle_Resolve20_006bdbf0), "auto_network", "UnitHandle_Resolve20", GAME_MEMBER(UnitHandle_Resolve20)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SETORDERS_IsType), "auto_network", "SessionMessage_AIRBASE_SETORDERS_IsType", GAME_STDCALL(SessionMessage_AIRBASE_SETORDERS_IsType)},
};
extern "C" const x32::Fn k3a_006BDBF0 = GAME_MEMBER(UnitHandle_Resolve20); extern "C" void k3_006BDBF0(x32::Cpu& c) { k3a_006BDBF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
