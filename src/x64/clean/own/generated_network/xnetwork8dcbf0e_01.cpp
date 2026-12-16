// xnetwork8dcbf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8dcbf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork8dcbf0e {
namespace {
// 8DCBF0
s32 SessionMessage59_MatchesType(SessionMessage59* self, s32 arg1) {
    if (arg1 != 59 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DCC20
void SessionMessage59_Write(SessionMessage59* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_20, 3, 0, 1, 0x7f7fffff, 32);
}

// 8DCC70
void SessionMessage59_Read(SessionMessage59* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_20, 3, 0, 1, 0x7f7fffff, 32);
}

// 8DCCC0
void SessionMessage59_Destroy(SessionMessage59* self) {
    self->field_0 = kTable_SessionMessage59;
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 8DCD40
SessionMessage60* SessionMessage60_Construct(SessionMessage60* self) {
    exe::SessionMessage_ConstructBase(self, 60);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage60;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    return self;
}

// 8DCD70
s32 SessionMessage60_MatchesType(SessionMessage60* self, s32 arg1) {
    if (arg1 != 60 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DCE40
void SessionMessage60_Destroy(SessionMessage60* self) {
    self->field_0 = kTable_SessionMessage60;
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 8DCEC0
SessionMessage61* SessionMessage61_Construct(SessionMessage61* self) {
    exe::SessionMessage_ConstructBase(self, 61);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage61;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    self->field_20.length = 0;
    self->field_20.characters.address = 0;
    return self;
}

// 8DCEF0
s32 SessionMessage61_MatchesType(SessionMessage61* self, s32 arg1) {
    if (arg1 != 61 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DCF20
void SessionMessage61_Write(SessionMessage61* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
}

// 8DCF60
void SessionMessage61_Read(SessionMessage61* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
}

// 8DCFA0
void SessionMessage61_Destroy(SessionMessage61* self) {
    self->field_0 = kTable_SessionMessage61;
    self->field_20.destroy();
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage59_MatchesType), "auto_network", "SessionMessage59_MatchesType", GAME_MEMBER(SessionMessage59_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage59_Write), "auto_network", "SessionMessage59_Write", GAME_MEMBER(SessionMessage59_Write)},
    {EXE_ROW(fn::network::SessionMessage59_Read), "auto_network", "SessionMessage59_Read", GAME_MEMBER(SessionMessage59_Read)},
    {EXE_ROW(fn::mission::messageAddPlaceEnd), "auto_network", "SessionMessage59_Destroy", GAME_MEMBER(SessionMessage59_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionMessage60_Construct), "auto_network", "SessionMessage60_Construct", GAME_MEMBER(SessionMessage60_Construct)},
    {EXE_ROW(fn::network::SessionMessage60_MatchesType), "auto_network", "SessionMessage60_MatchesType", GAME_MEMBER(SessionMessage60_MatchesType)},
    {EXE_ROW(fn::mission::messageRemovePlaceEnd), "auto_network", "SessionMessage60_Destroy", GAME_MEMBER(SessionMessage60_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionMessage61_Construct), "auto_network", "SessionMessage61_Construct", GAME_MEMBER(SessionMessage61_Construct)},
    {EXE_ROW(fn::network::SessionMessage61_MatchesType), "auto_network", "SessionMessage61_MatchesType", GAME_MEMBER(SessionMessage61_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage61_Write), "auto_network", "SessionMessage61_Write", GAME_MEMBER(SessionMessage61_Write)},
    {EXE_ROW(fn::network::SessionMessage61_Read), "auto_network", "SessionMessage61_Read", GAME_MEMBER(SessionMessage61_Read)},
    {EXE_ROW(fn::mission::messageCompletedEnd), "auto_network", "SessionMessage61_Destroy", GAME_MEMBER(SessionMessage61_Destroy)},
};
extern "C" const x32::Fn k3a_008DCD40 = GAME_MEMBER(SessionMessage60_Construct); extern "C" void k3_008DCD40(x32::Cpu& c) { k3a_008DCD40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DCEC0 = GAME_MEMBER(SessionMessage61_Construct); extern "C" void k3_008DCEC0(x32::Cpu& c) { k3a_008DCEC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
