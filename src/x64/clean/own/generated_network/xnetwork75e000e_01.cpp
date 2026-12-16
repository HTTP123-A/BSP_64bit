// xnetwork75e000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75e000e_calls.h"

namespace game::xnetwork75e000e {
namespace {
// 75E000
SessionMessage23* SessionMessage23_Construct(SessionMessage23* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10.field_0 = 23;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage23;
    self->field_18.field_0 = 0;
    self->field_18.field_4.field_0 = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    return self;
}

// 75E090
bool SessionMessage23_IsType(s32 arg1) {
    return arg1 == 23;
}

// 75E0A0
void SessionMessage23_Write(SessionMessage23* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10.field_0, 8);
    auto* object = &self->field_18;
    s32 value = 14;
    for (;;) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, object->field_0, 4);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 75E0E0
void SessionMessage23_Read(SessionMessage23* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    auto* object = &self->field_18;
    s32 value = 14;
    for (;;) {
        exe::BitCursor_ReadUnsignedDword(bitCursor, object, 4);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 75E140
SessionMessage30* SessionMessage30_Construct(SessionMessage30* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 30;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_Session;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_Session;
    return self;
}

// 75E1C0
bool SessionMessage30_IsType(s32 arg1) {
    return arg1 == 30;
}

// 75E1D0
void SessionMessage30_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248.field_0, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->nonce268.field_0, 6);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->nonce268.field_4.field_0, 0));
}

// 75E210
void SessionMessage30_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->nonce268, 6);
    exe::BitCursor_ReadBoolean(bitCursor, &self->nonce268.field_4);
}

// 75E270
SessionMessage31* SessionMessage31_Construct(SessionMessage31* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10.field_0 = 31;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage31;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage31;
    return self;
}

// 75E2F0
bool SessionMessage31_IsType(s32 arg1) {
    return arg1 == 31;
}

// 75E300
void SessionMessage31_Write(SessionMessage31* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10.field_0, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_18.field_0, 6);
    exe::BitCursor_WriteByteBits(bitCursor, part<u8>(self->field_18.field_4.field_0, 0), 3);
}

// 75E340
// to polish: 4 places without a name
s32 SessionMessage31_Read(SessionMessage31* self, s32 arg1) {
    struct { Object_2 part; u8 rest[3]; } local_{};
    Object_2& local = local_.part;
    at<s32>(&local, 0) = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(at<s32>(&local, 0) + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_18, 6);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &local, 3);
    const s32 value_0 = local.field_0;
    self->field_18.field_4.field_0 = value_0;
    return value_0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage23_Construct), "auto_network", "SessionMessage23_Construct", GAME_MEMBER(SessionMessage23_Construct)},
    {EXE_ROW(fn::network::SessionMessage23_IsType), "auto_network", "SessionMessage23_IsType", GAME_STDCALL(SessionMessage23_IsType)},
    {EXE_ROW(fn::network::SessionMessage23_Write), "auto_network", "SessionMessage23_Write", GAME_MEMBER(SessionMessage23_Write)},
    {EXE_ROW(fn::network::SessionMessage23_Read), "auto_network", "SessionMessage23_Read", GAME_MEMBER(SessionMessage23_Read)},
    {EXE_ROW(fn::network::SessionMessage30_Construct), "auto_network", "SessionMessage30_Construct", GAME_MEMBER(SessionMessage30_Construct)},
    {EXE_ROW(fn::network::SessionMessage30_IsType), "auto_network", "SessionMessage30_IsType", GAME_STDCALL(SessionMessage30_IsType)},
    {EXE_ROW(fn::network::SessionMessage30_Write), "auto_network", "SessionMessage30_Write", GAME_MEMBER(SessionMessage30_Write)},
    {EXE_ROW(fn::network::SessionMessage30_Read), "auto_network", "SessionMessage30_Read", GAME_MEMBER(SessionMessage30_Read)},
    {EXE_ROW(fn::network::SessionMessage31_Construct), "auto_network", "SessionMessage31_Construct", GAME_MEMBER(SessionMessage31_Construct)},
    {EXE_ROW(fn::network::SessionMessage31_IsType), "auto_network", "SessionMessage31_IsType", GAME_STDCALL(SessionMessage31_IsType)},
    {EXE_ROW(fn::network::SessionMessage31_Write), "auto_network", "SessionMessage31_Write", GAME_MEMBER(SessionMessage31_Write)},
    {EXE_ROW(fn::network::SessionMessage31_Read), "auto_network", "SessionMessage31_Read", GAME_MEMBER(SessionMessage31_Read)},
};
const bool installed = install(rows);
}  // namespace
}
