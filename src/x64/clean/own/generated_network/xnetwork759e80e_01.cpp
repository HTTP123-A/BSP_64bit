// xnetwork759e80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork759e80e_calls.h"

namespace game::xnetwork759e80e {
namespace {
// 759E80
s32 SessionMessage75_MatchesType(s32 t) {
    if (t != 75 && t != 73 && t != 70) return 0;
    return 1;
}

// 759EC0
SessionMessage76* SessionMessage76_Construct(SessionMessage76* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage76;
    return self;
}

// 759F00
s32 SessionMessage76_MatchesType(s32 t) {
    if (t != 76 && t != 73 && t != 70) return 0;
    return 1;
}

// 759F40
SessionMessage77* SessionMessage77_Construct(SessionMessage77* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage77;
    return self;
}

// 759F70
s32 SessionMessage77_IsType(SessionMessage77* self, s32 arg1) {
    if (arg1 != 77 && arg1 != self->field_10) return 0;
    return 1;
}

// 759F90
void SessionMessage77_Write(SessionMessage77* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_18, 32);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_1C, 12);
}

// 759FD0
void SessionMessage77_Read(SessionMessage77* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_18, 32);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_1C, 12);
}

// 75A030
SessionMessage79* SessionMessage79_Construct(SessionMessage79* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage79;
    return self;
}

// 75A070
s32 SessionMessage79_MatchesType(s32 arg1) {
    if (arg1 != 79 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A0B0
SessionMessage80* SessionMessage80_Construct(SessionMessage80* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_PlaneSquadron;
    return self;
}

// 75A0E0
s32 SessionMessage80_MatchesType(s32 arg1) {
    if (arg1 != 80 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A150
SessionMessage101* SessionMessage101_Construct(SessionMessage101* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage101;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage75_MatchesType), "auto_network", "SessionMessage75_MatchesType", GAME_STDCALL(SessionMessage75_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage76_Construct), "auto_network", "SessionMessage76_Construct", GAME_MEMBER(SessionMessage76_Construct)},
    {EXE_ROW(fn::network::SessionMessage76_MatchesType), "auto_network", "SessionMessage76_MatchesType", GAME_STDCALL(SessionMessage76_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage77_Construct), "auto_network", "SessionMessage77_Construct", GAME_MEMBER(SessionMessage77_Construct)},
    {EXE_ROW(fn::network::SessionMessage77_IsType), "auto_network", "SessionMessage77_IsType", GAME_MEMBER(SessionMessage77_IsType)},
    {EXE_ROW(fn::network::SessionMessage77_Write), "auto_network", "SessionMessage77_Write", GAME_MEMBER(SessionMessage77_Write)},
    {EXE_ROW(fn::network::SessionMessage77_Read), "auto_network", "SessionMessage77_Read", GAME_MEMBER(SessionMessage77_Read)},
    {EXE_ROW(fn::network::SessionMessage79_Construct), "auto_network", "SessionMessage79_Construct", GAME_MEMBER(SessionMessage79_Construct)},
    {EXE_ROW(fn::network::SessionMessage79_MatchesType), "auto_network", "SessionMessage79_MatchesType", GAME_STDCALL(SessionMessage79_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage80_Construct), "auto_network", "SessionMessage80_Construct", GAME_MEMBER(SessionMessage80_Construct)},
    {EXE_ROW(fn::network::SessionMessage80_MatchesType), "auto_network", "SessionMessage80_MatchesType", GAME_STDCALL(SessionMessage80_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage101_Construct), "auto_network", "SessionMessage101_Construct", GAME_MEMBER(SessionMessage101_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
