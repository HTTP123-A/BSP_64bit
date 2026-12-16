// xnetwork75d660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75d660e_calls.h"

namespace game::xnetwork75d660e {
namespace {
// 75D660
void SessionMessage04_Write(SessionMessage04* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteQword(bitCursor, self->field_20, self->field_24);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_18.field_0, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_54, 2);
    exe::BitCursor_WriteByteLengthString(bitCursor, &self->field_28);
    exe::BitCursor_WriteByteLengthString(bitCursor, &self->field_48);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_58);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_5C, 32);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_9E);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_60, 5);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_61, 2);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_50, 32);
    u32 value = 0u;
    do {
        exe::BitCursor_WriteByteBits(bitCursor, self->items_62[s32(value)], 8);
        ++value;
    } while (value < 36u);
    u32 value2 = 0u;
    do {
        exe::BitCursor_WriteByteBits(bitCursor, self->items_62[s32(value2) + 36], 8);
        ++value2;
    } while (value2 < 16u);
    u32 value3 = 0u;
    do {
        exe::BitCursor_WriteByteBits(bitCursor, self->items_62[s32(value3) + 52], 8);
        ++value3;
    } while (value3 < 8u);
    auto* object = &self->field_A0;
    s32 value4 = 3;
    for (;;) {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, object->field_0, 32);
        object = advance(object, 4);
        const s32 value5 = value4 - 1;
        if (value4 == 1) break;
        value4 = value5;
    }
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_B0, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, u32(shiftRight(at<u64>(self, 176), 32)), 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_B8, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_BC, 32);
}

// 75D7E0
void SessionMessage04_Read(SessionMessage04* self, u32 arg1) {
    u32 local{};
    local = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadQword(bitCursor, &self->field_20);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_18, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_54, 2);
    exe::BitCursor_ReadByteLengthString(bitCursor, &self->field_28);
    exe::BitCursor_ReadByteLengthString(bitCursor, &self->field_48);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_58);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_5C, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_9E);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_60, 5);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_61, 2);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_50, 32);
    u32 value = 0u;
    do {
        exe::BitCursor_ReadUnsignedByte(bitCursor, &self->items_62[s32(value)], 8);
        ++value;
    } while (value < 36u);
    u32 value2 = 0u;
    do {
        exe::BitCursor_ReadUnsignedByte(bitCursor, &self->items_62[s32(value2)] + 36, 8);
        ++value2;
    } while (value2 < 16u);
    u32 value3 = 0u;
    do {
        exe::BitCursor_ReadUnsignedByte(bitCursor, &self->items_62[s32(value3)] + 52, 8);
        ++value3;
    } while (value3 < 8u);
    auto* object = &self->field_A0;
    s32 value4 = 3;
    s32 value5{};
    for (;;) {
        exe::BitCursor_ReadSignedDword(bitCursor, object, 32);
        object = advance(object, 4);
        value5 = value4 - 1;
        if (value4 == 1) break;
        value4 = value5;
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 32);
    self->field_B0 = local;
    self->field_B4 = value5;
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 32);
    const u64 value6 = wide(local, value5) * wide(value5, 1u);
    const u32 value_B0 = self->field_B0;
    const u32 value7 = value_B0 + u32(value6);
    self->field_B0 = value7;
    self->field_B4 = self->field_B4 + s32(u32(value6 >> 32)) + (value7 < value_B0);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_B8, 32);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_BC, 32);
}

// 75D990
SessionMessage06* SessionMessage06_Construct(SessionMessage06* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 6;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage06;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage06;
    return self;
}

// 75DA10
bool SessionMessage06_IsType(s32 arg1) {
    return arg1 == 6;
}

// 75DA20
void SessionMessage06_Write(SessionMessage06* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_18.field_0, 6);
}

// 75DA50
void SessionMessage06_Read(SessionMessage06* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_18, 6);
}

// 75DAA0
SessionMessage25* SessionMessage25_Construct(SessionMessage25* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, arg1);
    self->field_4 = 1;
    self->field_0 = kTable_Session;
    return self;
}

// 75DAC0
bool SessionMessage25_IsType(s32 arg1) {
    return arg1 == 25;
}

// 75DAD0
void SessionMessage25_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->nonce268.field_0, 6);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, at<s32>(&self->nonce268.field_4, 0), 6);
}

// 75DB10
void SessionMessage25_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->nonce268, 6);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->nonce268.field_4, 6);
}

// 75DB70
SessionMessage26* SessionMessage26_Construct(SessionMessage26* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 26;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage26;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage26;
    return self;
}

// 75DBF0
bool SessionMessage26_IsType(s32 arg1) {
    return arg1 == 26;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage04_Write), "auto_network", "SessionMessage04_Write", GAME_MEMBER(SessionMessage04_Write)},
    {EXE_ROW(fn::network::SessionMessage04_Read), "auto_network", "SessionMessage04_Read", GAME_MEMBER(SessionMessage04_Read)},
    {EXE_ROW(fn::network::SessionMessage06_Construct), "auto_network", "SessionMessage06_Construct", GAME_MEMBER(SessionMessage06_Construct)},
    {EXE_ROW(fn::network::SessionMessage06_IsType), "auto_network", "SessionMessage06_IsType", GAME_STDCALL(SessionMessage06_IsType)},
    {EXE_ROW(fn::network::SessionMessage06_Write), "auto_network", "SessionMessage06_Write", GAME_MEMBER(SessionMessage06_Write)},
    {EXE_ROW(fn::network::SessionMessage06_Read), "auto_network", "SessionMessage06_Read", GAME_MEMBER(SessionMessage06_Read)},
    {EXE_ROW(fn::network::SessionMessage25_Construct), "auto_network", "SessionMessage25_Construct", GAME_MEMBER(SessionMessage25_Construct)},
    {EXE_ROW(fn::network::SessionMessage25_IsType), "auto_network", "SessionMessage25_IsType", GAME_STDCALL(SessionMessage25_IsType)},
    {EXE_ROW(fn::network::SessionMessage25_Write), "auto_network", "SessionMessage25_Write", GAME_MEMBER(SessionMessage25_Write)},
    {EXE_ROW(fn::network::SessionMessage25_Read), "auto_network", "SessionMessage25_Read", GAME_MEMBER(SessionMessage25_Read)},
    {EXE_ROW(fn::network::SessionMessage26_Construct), "auto_network", "SessionMessage26_Construct", GAME_MEMBER(SessionMessage26_Construct)},
    {EXE_ROW(fn::network::SessionMessage26_IsType), "auto_network", "SessionMessage26_IsType", GAME_STDCALL(SessionMessage26_IsType)},
};
const bool installed = install(rows);
}  // namespace
}
