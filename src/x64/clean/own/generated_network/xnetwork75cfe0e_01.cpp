// xnetwork75cfe0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75cfe0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork75cfe0e {
namespace {
// 75CFE0
bool SessionMessage03_IsType(s32 arg1) {
    return arg1 == 3;
}

// 75D010
SessionMessage05* SessionMessage05_Construct(SessionMessage05* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10 = 5;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->numeric = at<s32>(object_3, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->slots = kTable_SessionMessage05;
        return self;
    }
    self->numeric = 0;
    self->field_4 = 1;
    self->slots = kTable_SessionMessage05;
    return self;
}

// 75D0D0
bool SessionMessage05_IsType(s32 arg1) {
    return arg1 == 5;
}

// 75D0E0
void SessionMessage05_Write(SessionMessage05* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedByteBits(bitCursor, self->field_18, 5);
    exe::BitCursor_WriteSignedByteBits(bitCursor, self->field_19, 5);
    exe::BitCursor_WriteByteLengthString(bitCursor, &self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_3B);
    exe::BitCursor_WriteSignedByteBits(bitCursor, self->field_3C, 5);
    exe::BitCursor_WriteSignedByteBits(bitCursor, self->field_3D, 5);
    exe::BitCursor_WriteSignedByteBits(bitCursor, self->field_44, 6);
    exe::BitCursor_WriteSignedByteBits(bitCursor, self->field_45, 6);
    auto* object = &self->field_50;
    s32 value = 13;
    s32 value2{};
    for (;;) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, object->field_0, 4);
        object = advance(object, 4);
        value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_40, value2, value2, 1.0f, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_48, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, u32(shiftRight(at<u64>(self, 72), 32)), 32);
}

// 75D1D0
s32 SessionMessage05_Read(SessionMessage05* self, u32 arg1) {
    Object_2 local{};
    local.field_0 = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local.field_0 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadSignedByte(bitCursor, &self->field_18, 5);
    exe::BitCursor_ReadSignedByte(bitCursor, &self->field_19, 5);
    exe::BitCursor_ReadByteLengthString(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_3B);
    exe::BitCursor_ReadSignedByte(bitCursor, &self->field_3C, 5);
    exe::BitCursor_ReadSignedByte(bitCursor, &self->field_3D, 5);
    exe::BitCursor_ReadSignedByte(bitCursor, &self->field_44, 6);
    exe::BitCursor_ReadSignedByte(bitCursor, &self->field_45, 6);
    auto* object = &self->field_50;
    s32 value = 13;
    s32 value2{};
    for (;;) {
        exe::BitCursor_ReadUnsignedDword(bitCursor, object, 4);
        object = advance(object, 4);
        value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_40, value2, value2, 1.0f, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 32);
    self->field_48 = local.field_0;
    self->field_4C = value2;
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 32);
    const u64 value3 = wide(local.field_0, value2) * wide(value2, 1u);
    const u32 value_48 = self->field_48;
    const u32 value4 = value_48 + u32(value3);
    self->field_48 = value4;
    self->field_4C = self->field_4C + s32(u32(value3 >> 32)) + (value4 < value_48);
    return u32(value3);
}

// 75D2E0
SessionMessage14* SessionMessage14_Construct(SessionMessage14* self, s32 arg1) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 14;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_Session;
    self->field_18 = u8(arg1);
    return self;
}

// 75D350
s32 SessionMessage14_IsType(Session* self, s32 arg1) {
    if (arg1 != 14 && arg1 != self->phase248) return 0;
    return 1;
}

// 75D3F0
SessionMessage17* SessionMessage17_Construct(SessionMessage17* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 17;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_3, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage17;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage17;
    return self;
}

// 75D470
s32 SessionMessage17_IsType(SessionMessage17* self, s32 arg1) {
    if (arg1 != 17 && arg1 != self->field_10) return 0;
    return 1;
}

// 75D4B0
SessionMessage13* SessionMessage13_Construct(SessionMessage13* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 13;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_3, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_Session_;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_Session_;
    return self;
}

// 75D530
s32 SessionMessage13_IsType(Session* self, s32 arg1) {
    if (arg1 != 13 && arg1 != self->phase248) return 0;
    return 1;
}

// 75D5D0
SessionMessage04* SessionMessage04_Construct(SessionMessage04* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 4;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_3, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage04;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage04;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage03_IsType), "auto_network", "SessionMessage03_IsType", GAME_STDCALL(SessionMessage03_IsType)},
    {EXE_ROW(fn::network::SessionMessage05_Construct), "auto_network", "SessionMessage05_Construct", GAME_MEMBER(SessionMessage05_Construct)},
    {EXE_ROW(fn::network::SessionMessage05_IsType), "auto_network", "SessionMessage05_IsType", GAME_STDCALL(SessionMessage05_IsType)},
    {EXE_ROW(fn::network::SessionMessage05_Write), "auto_network", "SessionMessage05_Write", GAME_MEMBER(SessionMessage05_Write)},
    {EXE_ROW(fn::network::SessionMessage05_Read), "auto_network", "SessionMessage05_Read", GAME_MEMBER(SessionMessage05_Read)},
    {EXE_ROW(fn::network::SessionMessage14_Construct), "auto_network", "SessionMessage14_Construct", GAME_MEMBER(SessionMessage14_Construct)},
    {EXE_ROW(fn::network::SessionMessage14_IsType), "auto_network", "SessionMessage14_IsType", GAME_MEMBER(SessionMessage14_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage17_Construct), "auto_network", "SessionMessage17_Construct", GAME_MEMBER(SessionMessage17_Construct)},
    {EXE_ROW(fn::network::SessionMessage17_IsType), "auto_network", "SessionMessage17_IsType", GAME_MEMBER(SessionMessage17_IsType)},
    {EXE_ROW(fn::network::SessionMessage13_Construct), "auto_network", "SessionMessage13_Construct", GAME_MEMBER(SessionMessage13_Construct)},
    {EXE_ROW(fn::network::SessionMessage13_IsType), "auto_network", "SessionMessage13_IsType", GAME_MEMBER(SessionMessage13_IsType)},
    {EXE_ROW(fn::network::SessionMessage04_Construct), "auto_network", "SessionMessage04_Construct", GAME_MEMBER(SessionMessage04_Construct)},
};
extern "C" const x32::Fn k3a_0075D3F0 = GAME_MEMBER(SessionMessage17_Construct); extern "C" void k3_0075D3F0(x32::Cpu& c) { k3a_0075D3F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
