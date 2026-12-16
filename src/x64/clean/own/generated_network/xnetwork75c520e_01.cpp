// xnetwork75c520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75c520e_calls.h"

namespace game::xnetwork75c520e {
namespace {
// 75C520
void SessionMessage101_Write(SessionMessage101* self, BitCursor* bitCursor) {
    exe::SessionScalar98_Write(self, bitCursor);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 2);
}

// 75C540
void SessionMessage101_Read(SessionMessage101* self, s32 arg1) {
    exe::SessionScalar98_Read(self, arg1);
    exe::BitCursor_ReadUnsignedDword(arg1 + 4, &self->field_24, 2);
}

// 75C570
SessionMessage102* SessionMessage102_Construct(SessionMessage102* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 102;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage102;
    return self;
}

// 75C5F0
s32 SessionMessage102_MatchesType(s32 arg1) {
    if (arg1 != 102 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75C640
void SessionMessage103_Write(SessionMessage103* self, BitCursor* bitCursor) {
    exe::SessionScalar98_Write(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_24.field_0);
}

// 75C660
void SessionMessage103_Read(SessionMessage103* self, s32 arg1) {
    exe::SessionScalar98_Read(self, arg1);
    exe::BitCursor_ReadBoolean(arg1 + 4, &self->field_24);
}

// 75C680
// to polish: 4 places without a name
SessionMessage* SessionMessage_PLAYERINFO_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 227;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    self->field_24 = -1;
    at<s32>(&self->name, 0) = 0;
    at<s32>(&self->direction, 0) = 0;
    at<s32>(&self->entries, 0) = 0;
    return self;
}

// 75C700
void SessionMessage97_Write(SessionMessage97* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_18.field_0, 12);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_18, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 3);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 3);
}

// 75C760
void SessionMessage97_Read(SessionMessage97* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_18, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 3);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 3);
}

// 75C7C0
void SessionMessage_FORMATION_JOIN_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name.field_0, 12);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->name, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->direction.field_0);
    exe::BitCursor_WriteWordBits(bitCursor, self->entries.field_0, 12);
}

// 75C810
void SessionMessage_FORMATION_JOIN_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
}

// 75C900
void SessionMessage82_Write(SessionMessage82* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_18, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage101_Write), "auto_network", "SessionMessage101_Write", GAME_MEMBER(SessionMessage101_Write)},
    {EXE_ROW(fn::network::SessionMessage101_Read), "auto_network", "SessionMessage101_Read", GAME_MEMBER(SessionMessage101_Read)},
    {EXE_ROW(fn::network::SessionMessage102_Construct), "auto_network", "SessionMessage102_Construct", GAME_MEMBER(SessionMessage102_Construct)},
    {EXE_ROW(fn::network::SessionMessage102_MatchesType), "auto_network", "SessionMessage102_MatchesType", GAME_STDCALL(SessionMessage102_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage103_Write), "auto_network", "SessionMessage103_Write", GAME_MEMBER(SessionMessage103_Write)},
    {EXE_ROW(fn::network::SessionMessage103_Read), "auto_network", "SessionMessage103_Read", GAME_MEMBER(SessionMessage103_Read)},
    {EXE_ROW(fn::network::SessionMessage_PLAYERINFO_Construct), "auto_network", "SessionMessage_PLAYERINFO_Construct", GAME_MEMBER(SessionMessage_PLAYERINFO_Construct)},
    {EXE_ROW(fn::network::SessionMessage97_Write), "auto_network", "SessionMessage97_Write", GAME_MEMBER(SessionMessage97_Write)},
    {EXE_ROW(fn::network::SessionMessage97_Read), "auto_network", "SessionMessage97_Read", GAME_MEMBER(SessionMessage97_Read)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_JOIN_Write), "auto_network", "SessionMessage_FORMATION_JOIN_Write", GAME_MEMBER(SessionMessage_FORMATION_JOIN_Write)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_JOIN_Read), "auto_network", "SessionMessage_FORMATION_JOIN_Read", GAME_MEMBER(SessionMessage_FORMATION_JOIN_Read)},
    {EXE_ROW(fn::network::SessionMessage82_Write), "auto_network", "SessionMessage82_Write", GAME_MEMBER(SessionMessage82_Write)},
};
const bool installed = install(rows);
}  // namespace
}
