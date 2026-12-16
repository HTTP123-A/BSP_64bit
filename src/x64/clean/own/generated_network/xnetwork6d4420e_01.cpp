// xnetwork6d4420e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6d4420e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork6d4420e {
namespace {
// 6D4420
void SessionMessage_AIRFIELD_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    auto* child_13C = self->field_13C.get();
    if (child_13C) {
        exe::free(child_13C);
        self->field_13C.address = 0;
    }
    self->field_110.field_0 = kTable_SessionMessage_;
    const s32 value_1C = self->field_110.field_1C;
    if (value_1C != 0) exe::free_BF65AC(value_1C);
    self->field_110.field_1C = 0;
    self->field_110.field_20 = 0;
    self->field_110.field_24 = 0;
    const s32 value_C = self->field_110.field_C;
    if (value_C != 0) exe::free_BF65AC(value_C);
    self->field_110.field_C = 0;
    self->field_110.field_10 = 0;
    self->field_110.field_14 = 0;
    exe::NetEntityCreateMessage_Destruct(self);
}

// 6D44B0
AirOpsStockSnapshot* SessionMessage_AIRFIELD_CREATE_StockSnapshot(SessionMessage* self) {
    return &self->field_110;
}

// 6D44D0
s32 SessionMessage_CREATE_IsType(s32 arg1) {
    if (arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 6D4770
s32 SessionMessage_AIRFIELD_CREATE_IsType(s32 arg1) {
    if (arg1 != 163 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 6D47A0
// to polish: 3 places without a name
void SessionMessage_AIRFIELD_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::AirOpsStockSnapshot_Write(&self->field_110, bitCursor);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_140, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_144, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_138, 3);
    const s32 value = 0;
    for (u32 i = 0u; i < self->field_138; ++i) {
        exe::BitCursor_WriteWordBits(bitCursor, at<u16>(self->field_13C, s32(i) * 6), 12);
        exe::BitCursor_WriteWordBits(bitCursor, at<u16>(self->field_13C, s32(i) * 6 + 2), 13);
        exe::BitCursor_WriteWordBits(bitCursor, at<u16>(self->field_13C, s32(i) * 6 + 4), 13);
    }
}

// 6D4C70
// to polish: 11 places without a name
SessionMessage* SessionMessage_AIRFIELD_CREATE_Construct(SessionMessage* self, Object_6* object, float x2, float x3) {
    exe::NetEntityCreateMessage_Construct(self, 163, object->field_538->field_70, object, 1);
    auto* airOpsStockSnapshot = &self->field_110;
    self->vtable = kTable_SessionMessage;
    airOpsStockSnapshot->field_0 = kTable_SessionMessage_;
    airOpsStockSnapshot->field_C = 0;
    airOpsStockSnapshot->field_10 = 0;
    airOpsStockSnapshot->field_14 = 0;
    airOpsStockSnapshot->field_1C = 0;
    airOpsStockSnapshot->field_20 = 0;
    airOpsStockSnapshot->field_24 = 0;
    exe::AirOpsStockSnapshot_Capture(airOpsStockSnapshot, &object->field_72C);
    self->field_140 = x2;
    self->field_144 = x3;
    const u32 value_834 = object->field_834;
    self->field_138 = value_834;
    self->field_13C.address = addressOf(exe::operator_new((highProductUnsigned(value_834, 6u) != 0u ? -1 : 0) | value_834 * 6));
    const s32 value = 0;
    const s32 value2 = 0;
    for (u32 i = 0u; i < self->field_138; ++i) {
        at<u16>(self->field_13C, s32(i) * 6) = at<u16>(pointer<u8>(at<s32>(object->field_830, s32(i) * 12)), 372);
        const s32 result = callVirtual<s32>(pointer<void>(at<s32>(object->field_830, s32(i) * 12 + 4)), 10);
        at<u16>(self->field_13C, s32(i) * 6 + 2) = u16(result);
        const s32 result2 = callVirtual<s32>(pointer<void>(at<s32>(object->field_830, s32(i) * 12 + 8)), 10);
        at<u16>(self->field_13C, s32(i) * 6 + 4) = u16(result2);
    }
    return self;
}

// 6D5130
// to polish: 2 places without a name
void SessionMessage_AIRFIELD_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    exe::AirOpsStockSnapshot_Read(&self->field_110, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_140, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_144, 0, 1, 0x7f7fffff, 32);
    auto* p = &self->field_138;
    exe::BitCursor_ReadUnsignedDword(bitCursor, p, 3);
    const u32 p2 = *p;
    auto* new_ = exe::operator_new((highProductUnsigned(p2, 6u) != 0u ? -1 : 0) | p2 * 6);
    const u32 p3 = *p;
    self->field_13C.address = addressOf(new_);
    if (p3 != 0u) {
        s32 value = 0;
        u32 value2 = 0u;
        do {
            exe::BitCursor_ReadWordBits(bitCursor, advance(self->field_13C.get(), value), 12);
            exe::BitCursor_ReadWordBits(bitCursor, advance(self->field_13C.get(), value + 2), 13);
            exe::BitCursor_ReadWordBits(bitCursor, &self->field_13C->items_4[value], 13);
            ++value2;
            value += 6;
        } while (value2 < *p);
    }
}

// 6DB2F0
void MarkerClasses_Clear() {
    auto* child_0 = g_E19978->field_0.get();
    Object_9 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0 = game::exe::var::data::data_E19974;
    for (;;) {
        auto* object_10 = g_E19978.get();
        if (child_0 == object_10) break;
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_6D7C10(&local);
        child_0 = local.field_4.get();
    }
    exe::MarkerClassRegistry_FullRootKeyDestruction(game::exe::var::data::data_E19974, g_E19978->field_4);
    auto* object_102 = g_E19978.get();
    object_102->field_4.address = addressOf(object_102);
    auto* object_103 = g_E19978.get();
    g_E1997C = 0;
    object_103->field_0.address = addressOf(object_103);
    auto* object_104 = g_E19978.get();
    object_104->field_8.address = addressOf(object_104);
}

// 6E0660
s32 SessionMessage_BOMB_CREATE_IsType(s32 arg1) {
    if (arg1 != 182 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 6E0690
void SessionMessage_BOMB_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_110, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_110.field_C, 0));
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->field_110.field_C, 2), 13);
}

// 6E06F0
void SessionMessage_BOMB_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_110, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_110.field_C);
    exe::BitCursor_ReadWordBits(bitCursor, advance(&self->field_110, 14), 13);
}

// 6E0D20
SessionMessage* SessionMessage_BOMB_CREATE_Construct(SessionMessage* self, s32 arg1, s32 arg2, Object_6* object) {
    exe::NetEntityCreateMessage_Construct(self, arg1, arg2, object, 0);
    self->vtable = kTable_SessionMessage__;
    part<u8>(self->field_110.field_C, 0) = object->field_458;
    self->field_110.field_0 = bitsOf(object->field_318);
    self->field_110.field_4 = object->field_31C;
    self->field_110.field_8 = object->field_320;
    auto* child_3D8 = object->field_3D8.get();
    if (!child_3D8) {
        part<u16>(self->field_110.field_C, 2) = 0;
        return self;
    }
    part<u16>(self->field_110.field_C, 2) = child_3D8->field_174;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_SessionMessage_AIRFIELD_CREATE_Destruct), "auto_network", "SessionMessage_AIRFIELD_CREATE_Destruct", GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_AIRFIELD_CREATE_StockSnapshot), "auto_network", "SessionMessage_AIRFIELD_CREATE_StockSnapshot", GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_StockSnapshot)},
    {EXE_ROW(fn::network::SessionMessage_CREATE_IsType), "auto_network", "SessionMessage_CREATE_IsType", GAME_STDCALL(SessionMessage_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_AIRFIELD_CREATE_IsType), "auto_network", "SessionMessage_AIRFIELD_CREATE_IsType", GAME_STDCALL(SessionMessage_AIRFIELD_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_AIRFIELD_CREATE_Write), "auto_network", "SessionMessage_AIRFIELD_CREATE_Write", GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_Write)},
    {EXE_ROW(fn::planes::BSP_SessionMessage_AIRFIELD_CREATE_Construct), "auto_network", "SessionMessage_AIRFIELD_CREATE_Construct", GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRFIELD_CREATE_Read), "auto_network", "SessionMessage_AIRFIELD_CREATE_Read", GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_Read)},
    {EXE_ROW(fn::other::BSP_MarkerClasses_Clear), "auto_network", "MarkerClasses_Clear", GAME_STDCALL(MarkerClasses_Clear)},
    {EXE_ROW(fn::network::SessionMessage_BOMB_CREATE_IsType), "auto_network", "SessionMessage_BOMB_CREATE_IsType", GAME_STDCALL(SessionMessage_BOMB_CREATE_IsType)},
    {EXE_ROW(fn::weapons::BSP_SessionMessage_BOMB_CREATE_Write), "auto_network", "SessionMessage_BOMB_CREATE_Write", GAME_MEMBER(SessionMessage_BOMB_CREATE_Write)},
    {EXE_ROW(fn::message::readBombCreate), "auto_network", "SessionMessage_BOMB_CREATE_Read", GAME_MEMBER(SessionMessage_BOMB_CREATE_Read)},
    {EXE_ROW(fn::weapons::BSP_SessionMessage_BOMB_CREATE_Construct), "auto_network", "SessionMessage_BOMB_CREATE_Construct", GAME_MEMBER(SessionMessage_BOMB_CREATE_Construct)},
};
extern "C" const x32::Fn k3a_006D4420 = GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_Destruct); extern "C" void k3_006D4420(x32::Cpu& c) { k3a_006D4420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D4C70 = GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_Construct); extern "C" void k3_006D4C70(x32::Cpu& c) { k3a_006D4C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006DB2F0 = GAME_STDCALL(MarkerClasses_Clear); extern "C" void k3_006DB2F0(x32::Cpu& c) { k3a_006DB2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E0690 = GAME_MEMBER(SessionMessage_BOMB_CREATE_Write); extern "C" void k3_006E0690(x32::Cpu& c) { k3a_006E0690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E06F0 = GAME_MEMBER(SessionMessage_BOMB_CREATE_Read); extern "C" void k3_006E06F0(x32::Cpu& c) { k3a_006E06F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E0D20 = GAME_MEMBER(SessionMessage_BOMB_CREATE_Construct); extern "C" void k3_006E0D20(x32::Cpu& c) { k3a_006E0D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
