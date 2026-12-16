// xnetwork743d90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork743d90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork743d90e {
namespace {
// 743D90
SessionMessage* function_743D90(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 743DB0
SessionMessage* SessionMessage_LANDFORT_CREATE_Construct(SessionMessage* self, s32 arg1, s32 arg2) {
    exe::NetEntityCreateMessage_Construct(self, 208, arg1, arg2, 1);
    auto* bsp = &self->field_110;
    self->vtable = kText_t;
    bsp->model = kTable_SessionMessage;
    const s32 value = arg2 == 0 ? 0 : arg2 + 1836;
    exe::CreateMessageStoreCarrierType(bsp, value);
    return self;
}

// 743E30
void SessionMessage_LANDFORT_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kText_t;
    self->field_110.model = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(self);
}

// 7447C0
s32 SessionMessage_LANDFORT_CREATE_IsType(s32 type) {
    if (type != 208 && type != 71 && type != 70) return 0;
    return 1;
}

// 7447F0
void SessionMessage_LANDFORT_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_114);
    if (self->field_114 != 0) exe::BitCursor_WriteWordBits(bitCursor, self->field_116, 13);
}

// 744830
void SessionMessage_LANDFORT_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    auto* p = &self->field_114;
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p != 0) exe::BitCursor_ReadWordBits(bitCursor, &self->field_116, 13);
}

// 744870
SessionMessage* SessionMessage_LANDFORT_EFFECT_Construct(SessionMessage* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 209);
    self->name = 0;
    self->field_1A = 0;
    self->field_28 = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    self->direction = arg1;
    self->entries = arg2;
    return self;
}

// 7448B0
SessionMessage* SessionMessage_LANDFORT_EFFECT_ConstructWithPoint(SessionMessage* self, s32 arg1, float x2) {
    exe::SessionMessage_ConstructBase(self, 209);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_28 = 1;
    self->vtable = kTable_SessionMessage_;
    self->direction = arg1;
    self->field_24 = x2;
    return self;
}

// 744900
s32 SessionMessage_LANDFORT_EFFECT_IsType(s32 arg1) {
    if (arg1 != 209 && arg1 != 70) return 0;
    return 1;
}

// 744920
void SessionMessage_LANDFORT_EFFECT_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->direction, 3);
    if (self->field_28 == 0) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 3);
        return;
    }
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 744990
void SessionMessage_LANDFORT_EFFECT_Read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    auto* p = &self->field_28;
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, p);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->direction, 3);
    if (*p == 0) {
        exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 3);
        return;
    }
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::function_743D90), "auto_network", "function_743D90", GAME_MEMBER(function_743D90)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_Construct), "auto_network", "SessionMessage_LANDFORT_CREATE_Construct", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_Destruct), "auto_network", "SessionMessage_LANDFORT_CREATE_Destruct", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_IsType), "auto_network", "SessionMessage_LANDFORT_CREATE_IsType", GAME_STDCALL(SessionMessage_LANDFORT_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_Write), "auto_network", "SessionMessage_LANDFORT_CREATE_Write", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_Read), "auto_network", "SessionMessage_LANDFORT_CREATE_Read", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_Read)},
    {EXE_ROW(fn::sessionMessage::landforteffectConstruct), "auto_network", "SessionMessage_LANDFORT_EFFECT_Construct", GAME_MEMBER(SessionMessage_LANDFORT_EFFECT_Construct)},
    {EXE_ROW(fn::network::BSP_SessionMessage_LANDFORT_EFFECT_ConstructWith), "auto_network", "SessionMessage_LANDFORT_EFFECT_ConstructWithPoint", GAME_MEMBER(SessionMessage_LANDFORT_EFFECT_ConstructWithPoint)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_EFFECT_IsType), "auto_network", "SessionMessage_LANDFORT_EFFECT_IsType", GAME_STDCALL(SessionMessage_LANDFORT_EFFECT_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_EFFECT_Write), "auto_network", "SessionMessage_LANDFORT_EFFECT_Write", GAME_MEMBER(SessionMessage_LANDFORT_EFFECT_Write)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_EFFECT_Read), "auto_network", "SessionMessage_LANDFORT_EFFECT_Read", GAME_MEMBER(SessionMessage_LANDFORT_EFFECT_Read)},
};
extern "C" const x32::Fn k3a_007448B0 = GAME_MEMBER(SessionMessage_LANDFORT_EFFECT_ConstructWithPoint); extern "C" void k3_007448B0(x32::Cpu& c) { k3a_007448B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
