// xnetwork71c7a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork71c7a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork71c7a0e {
namespace {
// 71C7A0
void SessionMessage93_Write(WeaponDirector* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->cruiseThrust.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, self->ownerUnit.field_0);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_24, 5);
}

// 71C7E0
void SessionMessage93_Read(WeaponDirector* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->cruiseThrust);
    exe::BitCursor_ReadBoolean(bitCursor, &self->ownerUnit);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_24, 5);
}

// 71C930
// to polish: 3 places without a name
void SessionMessage92_Write(GameUnitSetCommandMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20.field_0);
    exe::BitCursor_WriteByteBits(bitCursor, at<u8>(&self->field_20, 1), 8);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(self, 36));
    if (at<u8>(self, 36) != 0) exe::BitCursor_WriteWordBits(bitCursor, self->field_26, 13);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_25);
    if (self->field_25 != 0) {
        auto* p = &self->field_2C;
        Vec3 place{};
        place.x = self->field_2C.x;
        place.y = p->y;
        place.z = p->z;
        exe::BitCursor_WriteNumericFloatArray(bitCursor, &place, 3, 0, 1, s32(floatBits(2.2e+04f)), 24);
    }
    if (!(self->field_38 >= 1.0f)) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 1);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_38, 0, 1, 0x7f7fffff, 32);
}

// 71CA30
// to polish: 12 places without a name
void SessionMessage92_Read(GameUnitSetCommandMessage* self, s32 arg1) {
    struct { Object_2 part; u8 rest[3]; } local2_{};
    Object_2& local2 = local2_.part;
    at<s32>(&local2, 0) = arg1;
    const s32 value = at<s32>(&local2, 0);
    exe::SessionMessage_ReadExtendedHeader(self, value);
    BitCursor* bitCursor = pointer<BitCursor>(value + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
    exe::BitCursor_ReadUnsignedByte(bitCursor, advance(&self->field_20, 1), 8);
    exe::BitCursor_ReadBoolean(bitCursor, &local2);
    Object_5 local{};
    if (local2.field_0 != 0) {
        exe::BitCursor_ReadWordBits(bitCursor, advance(&local.field_2, 2), 13);
        const s32 value2 = at<u16>(&local.field_2, 2);
        at<u8>(self, 36) = 1;
        self->field_26 = u16(value2);
        self->field_28 = 0;
    }
    exe::BitCursor_ReadBoolean(bitCursor, &local.field_2);
    if (local.field_2.field_0 != 0) {
        exe::BitCursor_ReadNumericFloatArray(bitCursor, &local.field_8, 3, 0, 1, s32(floatBits(2.2e+04f)), 24);
        const float x_8 = local.field_8;
        self->field_25 = 1;
        self->field_2C.x = x_8;
        self->field_2C.y = local.field_C;
        self->field_2C.z = local.field_10;
    }
    exe::BitCursor_ReadBoolean(bitCursor, advance(&local.field_2, 1));
    if (at<u8>(&local.field_2, 1) != 0) {
        exe::BitCursor_ReadNumericFloat(bitCursor, advance(&local.field_2, 2), 0, 1, 0x7f7fffff, 32);
        self->field_38 = at<float>(&local.field_2, 2);
    }
}

// 71CB50
SessionMessage96* SessionMessage96_ConstructValue(SessionMessage96* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 96);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_20 = arg1;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage96;
    return self;
}

// 71CB80
s32 SessionMessage96_MatchesType(s32 t) {
    if (t != 96 && t != 89 && t != 73 && t != 70) return 0;
    return 1;
}

// 71CC20
SessionMessage95* SessionMessage95_ConstructValue(SessionMessage95* self, Vec3* to, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 95);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C.field_0 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage95;
    self->field_20.field_0 = to->x;
    self->field_24.field_0 = to->y;
    self->field_28.field_0 = to->z;
    self->field_2C.field_0 = u8(arg2);
    return self;
}

// 71CC70
s32 SessionMessage95_MatchesType(s32 t) {
    if (t != 95 && t != 89 && t != 73 && t != 70) return 0;
    return 1;
}

// 71CCA0
void SessionMessage95_Write(SessionMessage95* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_2C.field_0);
    if (self->field_2C.field_0 != 0) {
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20.field_0, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24.field_0, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28.field_0, 0, 1, 0x7f7fffff, 32);
    }
}

// 71CD30
void SessionMessage95_Read(SessionMessage95* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    auto* object = &self->field_2C;
    exe::BitCursor_ReadBoolean(bitCursor, object);
    if (object->field_0 != 0) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x7f7fffff, 32);
    }
}

// 7213B0
void function_7213B0(CommandControllerStateMessage* self, s32 arg1) {
    exe::CommandControllerStateMessage_WriteBody(self, arg1);
}

// 7213C0
void function_7213C0(CommandControllerStateMessage* self, s32 arg1) {
    exe::CommandControllerStateMessage_ReadBody(self, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage93_Write), "auto_network", "SessionMessage93_Write", GAME_MEMBER(SessionMessage93_Write)},
    {EXE_ROW(fn::network::SessionMessage93_Read), "auto_network", "SessionMessage93_Read", GAME_MEMBER(SessionMessage93_Read)},
    {EXE_ROW(fn::network::SessionMessage92_Write), "auto_network", "SessionMessage92_Write", GAME_MEMBER(SessionMessage92_Write)},
    {EXE_ROW(fn::network::SessionMessage92_Read), "auto_network", "SessionMessage92_Read", GAME_MEMBER(SessionMessage92_Read)},
    {EXE_ROW(fn::network::SessionMessage96_ConstructValue), "auto_network", "SessionMessage96_ConstructValue", GAME_MEMBER(SessionMessage96_ConstructValue)},
    {EXE_ROW(fn::network::SessionMessage96_MatchesType), "auto_network", "SessionMessage96_MatchesType", GAME_STDCALL(SessionMessage96_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage95_ConstructValue), "auto_network", "SessionMessage95_ConstructValue", GAME_MEMBER(SessionMessage95_ConstructValue)},
    {EXE_ROW(fn::network::SessionMessage95_MatchesType), "auto_network", "SessionMessage95_MatchesType", GAME_STDCALL(SessionMessage95_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage95_Write), "auto_network", "SessionMessage95_Write", GAME_MEMBER(SessionMessage95_Write)},
    {EXE_ROW(fn::network::SessionMessage95_Read), "auto_network", "SessionMessage95_Read", GAME_MEMBER(SessionMessage95_Read)},
    {EXE_ROW(fn::network::fn_7213B0), "auto_network", "function_7213B0", GAME_MEMBER(function_7213B0)},
    {EXE_ROW(fn::network::fn_7213C0), "auto_network", "function_7213C0", GAME_MEMBER(function_7213C0)},
};
extern "C" const x32::Fn k3a_007213B0 = GAME_MEMBER(function_7213B0); extern "C" void k3_007213B0(x32::Cpu& c) { k3a_007213B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007213C0 = GAME_MEMBER(function_7213C0); extern "C" void k3_007213C0(x32::Cpu& c) { k3a_007213C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
