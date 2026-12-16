// xnetwork767810e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork767810e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork767810e {
namespace {
// 767810
void SessionMessage_PLANE_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->field_110, 0), 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_114, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_118, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_11C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_120, 4);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_124, 4);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_128, 4);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_129, 3);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_12A);
    if (self->field_12C < 0) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 1);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_12C, 8);
}

// 7679D0
SessionMessage* SessionMessage_AIRFIELD_CREATE_ConstructForRead(SessionMessage* self) {
    exe::NetEntityCreateMessage_ConstructForRead(self);
    self->vtable = kTable_SessionMessage;
    self->field_110 = kTable_SessionMessage_;
    self->field_11C = 0;
    self->field_120 = 0;
    self->field_124 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    self->field_134 = 0;
    self->field_138 = 0;
    self->field_13C = 0;
    return self;
}

// 767A70
SessionMessage* SessionMessage_LANDFORT_CREATE_ConstructForRead(SessionMessage* self) {
    exe::NetEntityCreateMessage_ConstructForRead(self);
    self->vtable = kText_t;
    self->field_110 = kTable_SessionMessage__;
    return self;
}

// 767AA0
s32 SessionMessage_TORPEDO_CREATE_IsType(s32 arg1) {
    if (arg1 != 184 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 767AD0
void SessionMessage_TORPEDO_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_BOMB_CREATE_Write(self, bitCursor);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_124, 0, 1, 1e+02f, 12);
    exe::BitCursor_WriteWordBits(bitCursor, at<u16>(self, 296), 12);
}

// 767C00
s32 SessionMessage_PARATROOPER_CREATE_IsType(s32 arg1) {
    if (arg1 != 185 && arg1 != 182 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 767C30
void SessionMessage_PARATROOPER_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_BOMB_CREATE_Write(self, bitCursor);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_120, 3, 0, 1, 0x7f7fffff, 32);
}

// 767D40
s32 SessionMessage_MNETTABLESYNCENTITY_CREATE_IsType(s32 arg1) {
    if (arg1 != 223 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 7683C0
SessionMessage* SessionMessage_MNETTABLESYNCENTITY_SYNC_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    auto* object = &self->direction;
    self->vtable = kTable_SessionMessage___;
    auto* allocateLinkRecord = exe::MissionLuaVariant_AllocateLinkRecord();
    object->field_4.address = addressOf(allocateLinkRecord);
    allocateLinkRecord->field_31 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_28 = 0;
    self->position = 0;
    return self;
}

// 768440
s32 SessionMessage_MNETTABLESYNCENTITY_SYNC_IsType(s32 type) {
    if (type != 224 && type != 72 && type != 70) return 0;
    return 1;
}

// 76A6F0
void function_76A6F0(Object_5* self, s32 a, s32 b) {
    exe::MNetworkClient_ClearHostsAndBeginLanSearch(self->mNetworkClient_18C, a, b);
}

// 76A700
void function_76A700(Object_6* self) {
    exe::MNetworkClient_TailEndLanSearch(self->mNetworkClient_18C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PLANE_CREATE_Write), "auto_network", "SessionMessage_PLANE_CREATE_Write", GAME_MEMBER(SessionMessage_PLANE_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_AIRFIELD_CREATE_ConstructForRead), "auto_network", "SessionMessage_AIRFIELD_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_AIRFIELD_CREATE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_ConstructForRead), "auto_network", "SessionMessage_LANDFORT_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_TORPEDO_CREATE_IsType), "auto_network", "SessionMessage_TORPEDO_CREATE_IsType", GAME_STDCALL(SessionMessage_TORPEDO_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_TORPEDO_CREATE_Write), "auto_network", "SessionMessage_TORPEDO_CREATE_Write", GAME_MEMBER(SessionMessage_TORPEDO_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_PARATROOPER_CREATE_IsType), "auto_network", "SessionMessage_PARATROOPER_CREATE_IsType", GAME_STDCALL(SessionMessage_PARATROOPER_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PARATROOPER_CREATE_Write), "auto_network", "SessionMessage_PARATROOPER_CREATE_Write", GAME_MEMBER(SessionMessage_PARATROOPER_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_MNETTABLESYNCENTITY_CREATE_IsType), "auto_network", "SessionMessage_MNETTABLESYNCENTITY_CREATE_IsType", GAME_STDCALL(SessionMessage_MNETTABLESYNCENTITY_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MNETTABLESYNCENTITY_SYNC_Construc), "auto_network", "SessionMessage_MNETTABLESYNCENTITY_SYNC_ConstructForRead", GAME_MEMBER(SessionMessage_MNETTABLESYNCENTITY_SYNC_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_MNETTABLESYNCENTITY_SYNC_IsType), "auto_network", "SessionMessage_MNETTABLESYNCENTITY_SYNC_IsType", GAME_STDCALL(SessionMessage_MNETTABLESYNCENTITY_SYNC_IsType)},
    {EXE_ROW(fn::network::fn_76A6F0), "auto_network", "function_76A6F0", GAME_MEMBER(function_76A6F0)},
    {EXE_ROW(fn::network::fn_76A700), "auto_network", "function_76A700", GAME_MEMBER(function_76A700)},
};
extern "C" const x32::Fn k3a_0076A6F0 = GAME_MEMBER(function_76A6F0); extern "C" void k3_0076A6F0(x32::Cpu& c) { k3a_0076A6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A700 = GAME_MEMBER(function_76A700); extern "C" void k3_0076A700(x32::Cpu& c) { k3a_0076A700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
