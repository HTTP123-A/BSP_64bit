// xnetwork75c950e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75c950e_calls.h"

namespace game::xnetwork75c950e {
namespace {
// 75C950
void SessionMessage82_Read(SessionMessage82* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_18, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 75C9A0
SessionMessage83* SessionMessage83_Construct(SessionMessage83* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 83;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage83;
    return self;
}

// 75CAA0
// to polish: 2 places without a name
SessionMessage15* SessionMessage15_Construct(SessionMessage15* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->bytes = kTable_SessionMessage;
    self->field_10.field_0 = 15;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->field_14 = 0;
        self->field_4 = 0;
        self->field_18 = 0;
        self->bytes = kTable_SessionMessage15;
        return self;
    }
    const s32 value = at<s32>(object_5, value_18EC * 4 + 6348);
    self->field_4 = 0;
    self->field_18 = 0;
    self->field_14 = value;
    self->bytes = kTable_SessionMessage15;
    return self;
}

// 75CB00
bool SessionMessage15_IsType(s32 arg1) {
    return arg1 == 15;
}

// 75CB10
void SessionMessage15_Write(SessionMessage15* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10.field_0, 8);
    exe::BitCursor_WriteSignedWordBits(bitCursor, self->field_18, 16);
    if (self->field_18 != 0) {
        s32 value = 0;
        do {
            exe::BitCursor_WriteByteBits(bitCursor, 33, 8);
            ++value;
        } while (value < self->field_18);
    }
}

// 75CB60
// to polish: 4 places without a name
void SessionMessage15_Read(SessionMessage15* self, s32 arg1) {
    struct { Object_2 part; u8 rest[3]; } local_{};
    Object_2& local = local_.part;
    at<s32>(&local, 0) = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(at<s32>(&local, 0) + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    auto* p = &self->field_18;
    exe::BitCursor_ReadUnsignedWord(bitCursor, p, 16);
    if (*p != 0) {
        s32 value = 0;
        do {
            exe::BitCursor_ReadUnsignedByte(bitCursor, &local, 8);
            ++value;
        } while (value < *p);
    }
}

// 75CBC0
SessionMessage16* SessionMessage16_Construct(SessionMessage16* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10 = 16;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->numeric = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->numeric = 0;
    }
    self->slots = kTable_SessionMessage16;
    self->field_18.field_0 = 0.0f;
    self->field_18.field_4 = 0.0f;
    self->field_18.field_8 = 1.0f;
    self->field_18.field_C = 0.0f;
    self->field_28 = 0.0f;
    self->field_2C = 1.0f;
    self->field_30 = 0.0f;
    self->field_34 = 0.0f;
    self->field_38 = 1.0f;
    self->field_3C = 0.0f;
    self->field_40 = 0.0f;
    self->field_44 = 1.0f;
    self->field_48 = 0.0f;
    self->field_4C = 0.0f;
    self->field_50 = 1.0f;
    self->field_54 = 0.0f;
    self->field_58 = 0.0f;
    self->field_5C = 1.0f;
    self->field_60 = 0.0f;
    self->field_64 = 0.0f;
    self->field_68 = 1.0f;
    self->field_6C = 0.0f;
    self->field_70 = 0.0f;
    self->field_74 = 1.0f;
    self->field_4 = 0;
    return self;
}

// 75CD30
bool SessionMessage16_IsType(s32 arg1) {
    return arg1 == 16;
}

// 75CD40
void SessionMessage16_Write(SessionMessage16* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    auto* object = &self->field_18;
    s32 value = 8;
    for (;;) {
        exe::BitCursor_WriteNumericFloat(bitCursor, object->field_0, 0, 0, 1.0f, 10);
        exe::BitCursor_WriteNumericFloat(bitCursor, object->field_4, 0, 0, 1.0f, 10);
        object = advance(object, 12);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 75CE80
// to polish: 2 places without a name
SessionMessage03* SessionMessage03_Construct(SessionMessage03* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10.field_0 = 3;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->numeric = 0;
        self->field_4 = 0;
        self->slots = kTable_SessionMessage03;
        return self;
    }
    const s32 value = at<s32>(object_5, value_18EC * 4 + 6348);
    self->field_4 = 0;
    self->numeric = value;
    self->slots = kTable_SessionMessage03;
    return self;
}

// 75CEF0
void SessionMessage03_Write(SessionMessage03* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10.field_0, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->maximumFloat00d7a248, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_1C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20, 0, 1, 0x7f7fffff, 32);
}

// 75CF70
void SessionMessage03_Read(SessionMessage03* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->maximumFloat00d7a248, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_1C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage82_Read), "auto_network", "SessionMessage82_Read", GAME_MEMBER(SessionMessage82_Read)},
    {EXE_ROW(fn::network::SessionMessage83_Construct), "auto_network", "SessionMessage83_Construct", GAME_MEMBER(SessionMessage83_Construct)},
    {EXE_ROW(fn::network::SessionMessage15_Construct), "auto_network", "SessionMessage15_Construct", GAME_MEMBER(SessionMessage15_Construct)},
    {EXE_ROW(fn::network::SessionMessage15_IsType), "auto_network", "SessionMessage15_IsType", GAME_STDCALL(SessionMessage15_IsType)},
    {EXE_ROW(fn::network::SessionMessage15_Write), "auto_network", "SessionMessage15_Write", GAME_MEMBER(SessionMessage15_Write)},
    {EXE_ROW(fn::network::SessionMessage15_Read), "auto_network", "SessionMessage15_Read", GAME_MEMBER(SessionMessage15_Read)},
    {EXE_ROW(fn::network::SessionMessage16_Construct), "auto_network", "SessionMessage16_Construct", GAME_MEMBER(SessionMessage16_Construct)},
    {EXE_ROW(fn::network::SessionMessage16_IsType), "auto_network", "SessionMessage16_IsType", GAME_STDCALL(SessionMessage16_IsType)},
    {EXE_ROW(fn::network::SessionMessage16_Write), "auto_network", "SessionMessage16_Write", GAME_MEMBER(SessionMessage16_Write)},
    {EXE_ROW(fn::network::SessionMessage03_Construct), "auto_network", "SessionMessage03_Construct", GAME_MEMBER(SessionMessage03_Construct)},
    {EXE_ROW(fn::network::SessionMessage03_Write), "auto_network", "SessionMessage03_Write", GAME_MEMBER(SessionMessage03_Write)},
    {EXE_ROW(fn::network::SessionMessage03_Read), "auto_network", "SessionMessage03_Read", GAME_MEMBER(SessionMessage03_Read)},
};
const bool installed = install(rows);
}  // namespace
}
