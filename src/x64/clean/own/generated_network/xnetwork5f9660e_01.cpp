// xnetwork5f9660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5f9660e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5f9660e {
namespace {
// 5F9660
SessionMessage81* SessionMessage81_Construct(SessionMessage81* self) {
    exe::SessionMessage_ConstructBase(self, 81);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage81;
    return self;
}

// 5F9690
s32 SessionMessage81_MatchesType(s32 arg1) {
    if (arg1 != 81 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 5F97A0
s32 SessionMessage188_IsType(s32 type) {
    if (type != 188 && type != 73 && type != 70) return 0;
    return 1;
}

// 6052B0
s32 SessionMessage196_IsType(s32 arg1) {
    if (arg1 != 196 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 64A770
SessionMessage160* SessionMessage160_Construct(SessionMessage160* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 160);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = arg1;
    self->vtable = 1;
    self->type = kTable_SessionMessage160;
    return self;
}

// 64A7A0
s32 SessionMessage160_IsType(s32 arg1) {
    if (arg1 != 160 && arg1 != 70) return 0;
    return 1;
}

// 64A7C0
void SessionMessage160_Write(SessionMessage160* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_1C, 4);
}

// 64A7E0
void SessionMessage160_Read(SessionMessage160* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    exe::BitCursor_ReadSignedDword(arg1 + 4, &self->field_1C, 4);
}

// 64A820
SessionMessage148* SessionMessage148_Construct(SessionMessage148* self) {
    exe::SessionMessage_ConstructBase(self, 148);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage148;
    return self;
}

// 64A850
s32 SessionMessage148_IsType(s32 arg1) {
    if (arg1 != 148 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 650310
SessionMessage161* SessionMessage161_Construct(SessionMessage161* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 161);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_20 = u8(arg1);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage161;
    return self;
}

// 650360
s32 SessionMessage161_IsType(s32 arg1) {
    if (arg1 != 161 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage81_Construct), "auto_network", "SessionMessage81_Construct", GAME_MEMBER(SessionMessage81_Construct)},
    {EXE_ROW(fn::network::SessionMessage81_MatchesType), "auto_network", "SessionMessage81_MatchesType", GAME_STDCALL(SessionMessage81_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage188_IsType), "auto_network", "SessionMessage188_IsType", GAME_STDCALL(SessionMessage188_IsType)},
    {EXE_ROW(fn::network::SessionMessage196_IsType), "auto_network", "SessionMessage196_IsType", GAME_STDCALL(SessionMessage196_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage160_Construct), "auto_network", "SessionMessage160_Construct", GAME_MEMBER(SessionMessage160_Construct)},
    {EXE_ROW(fn::network::SessionMessage160_IsType), "auto_network", "SessionMessage160_IsType", GAME_STDCALL(SessionMessage160_IsType)},
    {EXE_ROW(fn::network::SessionMessage160_Write), "auto_network", "SessionMessage160_Write", GAME_MEMBER(SessionMessage160_Write)},
    {EXE_ROW(fn::network::SessionMessage160_Read), "auto_network", "SessionMessage160_Read", GAME_MEMBER(SessionMessage160_Read)},
    {EXE_ROW(fn::sessionMessage148::construct), "auto_network", "SessionMessage148_Construct", GAME_MEMBER(SessionMessage148_Construct)},
    {EXE_ROW(fn::network::SessionMessage148_IsType), "auto_network", "SessionMessage148_IsType", GAME_STDCALL(SessionMessage148_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage161_Construct), "auto_network", "SessionMessage161_Construct", GAME_MEMBER(SessionMessage161_Construct)},
    {EXE_ROW(fn::network::SessionMessage161_IsType), "auto_network", "SessionMessage161_IsType", GAME_STDCALL(SessionMessage161_IsType)},
};
extern "C" const x32::Fn k3a_0064A820 = GAME_MEMBER(SessionMessage148_Construct); extern "C" void k3_0064A820(x32::Cpu& c) { k3a_0064A820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00650310 = GAME_MEMBER(SessionMessage161_Construct); extern "C" void k3_00650310(x32::Cpu& c) { k3a_00650310(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
