// xnetwork721550e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork721550e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork721550e {
namespace {
// 721550
void ControllerSnapshot_Write(ControllerSnapshot* self, BitCursor* writer) {
    exe::CommandControllerStateMessage_WriteBody(self, writer);
    exe::BitCursor_WriteBoolean(writer, self->field_40);
    exe::BitCursor_WriteBoolean(writer, self->field_41);
    exe::BitCursor_WriteBoolean(writer, self->field_42);
    exe::BitCursor_WriteBoolean(writer, self->field_43);
    exe::BitCursor_WriteBoolean(writer, self->field_44);
    exe::BitCursor_WriteBoolean(writer, self->field_45);
    exe::BitCursor_WriteBoolean(writer, self->field_46);
    exe::BitCursor_WriteBoolean(writer, self->field_47);
    const float x = self->field_47 == 0 ? 1.0f : 3.1415927f;
    exe::BitCursor_WriteNumericFloat(writer, self->field_48, 1, 1, x, 10);
    exe::BitCursor_WriteNumericFloat(writer, self->field_4C, 1, 1, 1.0f, 10);
}

// 721610
void ControllerSnapshot_Read(ControllerSnapshot* self, s32 arg1) {
    exe::CommandControllerStateMessage_ReadBody(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_40);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_41);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_42);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_43);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_44);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_45);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_46);
    auto* p = &self->field_47;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    s32* p2{};
    s32 value{};
    if (*p == 0) {
        p2 = &self->field_48;
        value = 0x3f800000;
    }
    else {
        p2 = &self->field_48;
        value = 0x40490fdb;
    }
    exe::BitCursor_ReadNumericFloat(bitCursor, p2, 1, 1, value, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_4C, 1, 1, 1.0f, 10);
}

// 728B80
void SessionMessage_GUN_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(self);
}

// 728BB0
s32 SessionMessage_GUN_CREATE_IsType(s32 arg1) {
    if (arg1 != 171 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 728BE0
void SessionMessage_GUN_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_111, 8);
    exe::BitCursor_WriteWordArray(bitCursor, &self->field_112, 2, 16);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_110, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_116);
    if (self->field_116 != 0) {
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_118, 0, 1, 0x40490fdb, 16);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_11C, 0, 1, 0x40490fdb, 16);
    }
    exe::BitCursor_WriteBoolean(bitCursor, self->field_120);
}

// 728C90
void SessionMessage_GUN_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_111, 8);
    exe::BitCursor_ReadWordArray(bitCursor, &self->field_112, 2, 16);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_110, 8);
    auto* p = &self->field_116;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p != 0) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_118, 0, 1, 0x40490fdb, 16);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_11C, 0, 1, 0x40490fdb, 16);
    }
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_120);
}

// 728DB0
s32 SessionMessage_GUN_SET_FIRE_MODE_IsType(s32 arg1) {
    if (arg1 != 172 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 728DE0
void SessionMessage_GUN_SET_FIRE_MODE_Write(Gun* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->paletteModelsRemaining);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 2);
}

// 728E90
s32 SessionMessage_R_T_GUN_SET_CONTFIRING_IsType(s32 arg1) {
    if (arg1 != 175 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 728F20
SessionMessage104* SessionMessage104_Construct(SessionMessage104* self) {
    exe::SessionMessage_ConstructBase(self, 104);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage104;
    return self;
}

// 728F70
s32 SessionMessage104_MatchesType(s32 arg1) {
    if (arg1 != 104 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 728FA0
SessionMessage105* SessionMessage105_Construct(SessionMessage105* self) {
    exe::SessionMessage_ConstructBase(self, 105);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage105;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ControllerSnapshot_Write), "auto_network", "ControllerSnapshot_Write", GAME_MEMBER(ControllerSnapshot_Write)},
    {EXE_ROW(fn::other::BSP_ControllerSnapshot_Read), "auto_network", "ControllerSnapshot_Read", GAME_MEMBER(ControllerSnapshot_Read)},
    {EXE_ROW(fn::network::SessionMessage_GUN_CREATE_Destruct), "auto_network", "SessionMessage_GUN_CREATE_Destruct", GAME_MEMBER(SessionMessage_GUN_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_GUN_CREATE_IsType), "auto_network", "SessionMessage_GUN_CREATE_IsType", GAME_STDCALL(SessionMessage_GUN_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_GUN_CREATE_Write), "auto_network", "SessionMessage_GUN_CREATE_Write", GAME_MEMBER(SessionMessage_GUN_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_GUN_CREATE_Read), "auto_network", "SessionMessage_GUN_CREATE_Read", GAME_MEMBER(SessionMessage_GUN_CREATE_Read)},
    {EXE_ROW(fn::network::SessionMessage_GUN_SET_FIRE_MODE_IsType), "auto_network", "SessionMessage_GUN_SET_FIRE_MODE_IsType", GAME_STDCALL(SessionMessage_GUN_SET_FIRE_MODE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_GUN_SET_FIRE_MODE_Write), "auto_network", "SessionMessage_GUN_SET_FIRE_MODE_Write", GAME_MEMBER(SessionMessage_GUN_SET_FIRE_MODE_Write)},
    {EXE_ROW(fn::network::SessionMessage_R_T_GUN_SET_CONTFIRING_IsType), "auto_network", "SessionMessage_R_T_GUN_SET_CONTFIRING_IsType", GAME_STDCALL(SessionMessage_R_T_GUN_SET_CONTFIRING_IsType)},
    {EXE_ROW(fn::network::SessionMessage104_Construct), "auto_network", "SessionMessage104_Construct", GAME_MEMBER(SessionMessage104_Construct)},
    {EXE_ROW(fn::network::SessionMessage104_MatchesType), "auto_network", "SessionMessage104_MatchesType", GAME_STDCALL(SessionMessage104_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage105_Construct), "auto_network", "SessionMessage105_Construct", GAME_MEMBER(SessionMessage105_Construct)},
};
extern "C" const x32::Fn k3a_00721550 = GAME_MEMBER(ControllerSnapshot_Write); extern "C" void k3_00721550(x32::Cpu& c) { k3a_00721550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721610 = GAME_MEMBER(ControllerSnapshot_Read); extern "C" void k3_00721610(x32::Cpu& c) { k3a_00721610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
