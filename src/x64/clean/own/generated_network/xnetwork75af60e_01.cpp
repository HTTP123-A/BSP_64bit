// xnetwork75af60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75af60e_calls.h"

namespace game::xnetwork75af60e {
namespace {
// 75AF60
SessionMessage90* SessionMessage90_Construct(SessionMessage90* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_WeaponDirector;
    return self;
}

// 75AF90
SessionMessage91* SessionMessage91_Construct(SessionMessage91* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_LuaBinding;
    self->field_24 = 1;
    self->field_28 = 5;
    return self;
}

// 75AFF0
s32 SessionMessage91_MatchesType(s32 arg1) {
    if (arg1 != 91 && arg1 != 89 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75B030
SessionMessage93* SessionMessage93_Construct(SessionMessage93* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_WeaponDirector_;
    return self;
}

// 75B060
SessionMessage94* SessionMessage94_Construct(SessionMessage94* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_WeaponDirector__;
    return self;
}

// 75B090
s32 SessionMessage94_MatchesType(s32 t) {
    if (t != 94 && t != 89 && t != 73 && t != 70) return 0;
    return 1;
}

// 75B0D0
SessionMessage96* SessionMessage96_Construct(SessionMessage96* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage96;
    return self;
}

// 75B100
SessionMessage95* SessionMessage95_Construct(SessionMessage95* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage95;
    return self;
}

// 75B130
SessionMessage65* SessionMessage65_Construct(SessionMessage65* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage65;
    return self;
}

// 75B160
s32 SessionMessage65_MatchesType(SessionMessage65* self, s32 arg1) {
    if (arg1 != 65 && arg1 != self->field_10) return 0;
    return 1;
}

// 75B180
void SessionMessage65_Write(SessionMessage65* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_18, 11);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
}

// 75B1C0
void SessionMessage65_Read(SessionMessage65* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_18, 11);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage90_Construct), "auto_network", "SessionMessage90_Construct", GAME_MEMBER(SessionMessage90_Construct)},
    {EXE_ROW(fn::network::SessionMessage91_Construct), "auto_network", "SessionMessage91_Construct", GAME_MEMBER(SessionMessage91_Construct)},
    {EXE_ROW(fn::network::SessionMessage91_MatchesType), "auto_network", "SessionMessage91_MatchesType", GAME_STDCALL(SessionMessage91_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage93_Construct), "auto_network", "SessionMessage93_Construct", GAME_MEMBER(SessionMessage93_Construct)},
    {EXE_ROW(fn::network::SessionMessage94_Construct), "auto_network", "SessionMessage94_Construct", GAME_MEMBER(SessionMessage94_Construct)},
    {EXE_ROW(fn::network::SessionMessage94_MatchesType), "auto_network", "SessionMessage94_MatchesType", GAME_STDCALL(SessionMessage94_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage96_Construct), "auto_network", "SessionMessage96_Construct", GAME_MEMBER(SessionMessage96_Construct)},
    {EXE_ROW(fn::network::SessionMessage95_Construct), "auto_network", "SessionMessage95_Construct", GAME_MEMBER(SessionMessage95_Construct)},
    {EXE_ROW(fn::network::SessionMessage65_Construct), "auto_network", "SessionMessage65_Construct", GAME_MEMBER(SessionMessage65_Construct)},
    {EXE_ROW(fn::network::SessionMessage65_MatchesType), "auto_network", "SessionMessage65_MatchesType", GAME_MEMBER(SessionMessage65_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage65_Write), "auto_network", "SessionMessage65_Write", GAME_MEMBER(SessionMessage65_Write)},
    {EXE_ROW(fn::network::SessionMessage65_Read), "auto_network", "SessionMessage65_Read", GAME_MEMBER(SessionMessage65_Read)},
};
const bool installed = install(rows);
}  // namespace
}
