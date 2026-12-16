// xnetwork75be60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75be60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork75be60e {
namespace {
// 75BE60
void SessionMessage78_Read(SessionMessage78* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 4);
}

// 75BEC0
void SessionMessage79_Write(SessionMessage79* self, BitCursor* c) {
    exe::BitCursor_WriteByteBits(c, self->field_10, 8);
    exe::BitCursor_WriteWordBits(c, self->field_18, 12);
    exe::BitCursor_WriteBoolean(c, self->field_1A);
    exe::BitCursor_WriteBoolean(c, self->field_1C);
    exe::BitCursor_WriteUnsignedDwordBits(c, self->field_20, 4);
}

// 75BF10
void SessionMessage79_Read(SessionMessage79* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 4);
}

// 75BFB0
void SessionMessage80_Read(PlaneSquadron* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_20, 4);
}

// 75C020
// to polish: 2 places without a name
SessionMessage85* SessionMessage85_Construct(SessionMessage85* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 85;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->field_14 = 0;
        self->field_4 = 0;
        self->field_0 = kTable_SessionMessage85;
        return self;
    }
    const s32 value = at<s32>(object_6, value_18EC * 4 + 6348);
    self->field_4 = 0;
    self->field_14 = value;
    self->field_0 = kTable_SessionMessage85;
    return self;
}

// 75C080
bool SessionMessage85_MatchesType(s32 t) {
    return t == 85;
}

// 75C090
void SessionMessage85_Read(SessionMessage85* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_18, 0, 1, s32(floatBits(2.4e+04f)), 16);
    auto* p = &self->field_1C;
    exe::BitCursor_ReadNumericFloat(bitCursor, p, 0, 0, 8e+03f, 16);
    *p -= 2e+03f;
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, s32(floatBits(2.4e+04f)), 16);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_2C, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_30, 0, 0, 0x3fc90fdb, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_34);
}

// 75C190
void SessionMessage85_Write(SessionMessage85* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    float x_18 = self->field_18;
    if (-2.4e+04f > x_18) {
        x_18 = -2.4e+04f;
    }
    else if (x_18 > 2.4e+04f) x_18 = 2.4e+04f;
    exe::BitCursor_WriteNumericFloat(bitCursor, x_18, 0, 1, s32(floatBits(2.4e+04f)), 16);
    float x = self->field_1C + 2e+03f;
    if (0.0f > x) {
        x = 0.0f;
    }
    else if (x > 8e+03f) x = 8e+03f;
    exe::BitCursor_WriteNumericFloat(bitCursor, x, 0, 0, 8e+03f, 16);
    float x_20 = self->field_20;
    if (-2.4e+04f > x_20) {
        x_20 = -2.4e+04f;
    }
    else if (x_20 > 2.4e+04f) x_20 = 2.4e+04f;
    exe::BitCursor_WriteNumericFloat(bitCursor, x_20, 0, 1, s32(floatBits(2.4e+04f)), 16);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_2C, 0, 1, 0x40490fdb, 10);
    float x_30 = self->field_30;
    if (!(1.5f > x_30)) x_30 = 1.5f;
    exe::BitCursor_WriteNumericFloat(bitCursor, x_30, 0, 0, 0x3fc90fdb, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_34);
}

// 75C380
SessionMessage99* SessionMessage99_Construct(SessionMessage99* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 99;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage99;
    self->field_20 = -1.0f;
    return self;
}

// 75C400
s32 SessionMessage99_MatchesType(s32 arg1) {
    if (arg1 != 99 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75C450
SessionMessage100* SessionMessage100_Construct(SessionMessage100* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 100;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage100;
    return self;
}

// 75C4D0
s32 SessionMessage100_MatchesType(s32 arg1) {
    if (arg1 != 100 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage78_Read), "auto_network", "SessionMessage78_Read", GAME_MEMBER(SessionMessage78_Read)},
    {EXE_ROW(fn::network::SessionMessage79_Write), "auto_network", "SessionMessage79_Write", GAME_MEMBER(SessionMessage79_Write)},
    {EXE_ROW(fn::network::SessionMessage79_Read), "auto_network", "SessionMessage79_Read", GAME_MEMBER(SessionMessage79_Read)},
    {EXE_ROW(fn::network::SessionMessage80_Read), "auto_network", "SessionMessage80_Read", GAME_MEMBER(SessionMessage80_Read)},
    {EXE_ROW(fn::network::SessionMessage85_Construct), "auto_network", "SessionMessage85_Construct", GAME_MEMBER(SessionMessage85_Construct)},
    {EXE_ROW(fn::network::SessionMessage85_MatchesType), "auto_network", "SessionMessage85_MatchesType", GAME_STDCALL(SessionMessage85_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage85_Read), "auto_network", "SessionMessage85_Read", GAME_MEMBER(SessionMessage85_Read)},
    {EXE_ROW(fn::network::SessionMessage85_Write), "auto_network", "SessionMessage85_Write", GAME_MEMBER(SessionMessage85_Write)},
    {EXE_ROW(fn::network::SessionMessage99_Construct), "auto_network", "SessionMessage99_Construct", GAME_MEMBER(SessionMessage99_Construct)},
    {EXE_ROW(fn::network::SessionMessage99_MatchesType), "auto_network", "SessionMessage99_MatchesType", GAME_STDCALL(SessionMessage99_MatchesType)},
    {EXE_ROW(fn::network::BSP_SessionMessage100_Construct), "auto_network", "SessionMessage100_Construct", GAME_MEMBER(SessionMessage100_Construct)},
    {EXE_ROW(fn::network::SessionMessage100_MatchesType), "auto_network", "SessionMessage100_MatchesType", GAME_STDCALL(SessionMessage100_MatchesType)},
};
extern "C" const x32::Fn k3a_0075C450 = GAME_MEMBER(SessionMessage100_Construct); extern "C" void k3_0075C450(x32::Cpu& c) { k3a_0075C450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
