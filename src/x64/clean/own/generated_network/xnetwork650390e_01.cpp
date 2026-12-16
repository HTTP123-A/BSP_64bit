// xnetwork650390e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork650390e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork650390e {
namespace {
// 650390
void SessionMessage161_Write(SessionMessage161* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20.field_0);
}

// 6503C0
void SessionMessage161_Read(SessionMessage161* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 652A40
u8 function_652A40(Object_4* self, s32 flag) {
    const s32 value = u8(flag);
    self->field_9 = u8(value);
    return u8(value);
}

// 656280
SessionMessage130* SessionMessage130_Construct(SessionMessage130* self, u32, s32 arg2, s32 arg3, Object_6* object, s32 arg5) {
    exe::SessionMessage_ConstructBase(self, 130);
    self->field_20 = arg2;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C.field_0 = 0;
    self->field_0 = kText_de;
    self->field_24 = arg3;
    const s32 value = !object ? 0 : object->field_174;
    self->field_28 = u16(value);
    self->field_2C = arg5;
    return self;
}

// 6562F0
s32 SessionMessage130_IsType(s32 arg1) {
    if (arg1 != 130 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 656320
void SessionMessage130_Write(SessionMessage130* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 3);
    const bool yes = self->field_28 != 0;
    exe::BitCursor_WriteBoolean(bitCursor, (addressOf(bitCursor) & 0xFFFFFF00u) | yes);
    if (yes) exe::BitCursor_WriteWordBits(bitCursor, self->field_28, 12);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_2C, 4);
}

// 6563A0
// to polish: 3 places without a name
s32 SessionMessage130_Read(SessionMessage130* self, s32 arg1) {
    struct { Object_2 part; u8 rest[3]; } local2_{};
    Object_2& local2 = local2_.part;
    at<s32>(&local2, 0) = arg1;
    const s32 value = at<s32>(&local2, 0);
    exe::SessionMessage_ReadExtendedHeader(self, value);
    BitCursor* bitCursor = pointer<BitCursor>(value + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 3);
    exe::BitCursor_ReadBoolean(bitCursor, &local2);
    if (local2.field_0 == 0) {
        self->field_28 = 0;
    }
    else {
        exe::BitCursor_ReadWordBits(bitCursor, &self->field_28, 12);
    }
    s32 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 4);
    const s32 local3 = local;
    self->field_2C = local3;
    return local3;
}

// 6564C0
s32 SessionMessage167_IsType(s32 arg1) {
    if (arg1 != 167 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6564F0
void SessionMessage167_Write(SessionMessage167* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 2);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_24.field_0);
}

// 656530
void SessionMessage167_Read(SessionMessage167* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 2);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_24);
}

// 656570
SessionMessageA8* SessionMessageA8_Construct(SessionMessageA8* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 168);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_20 = arg1;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessageA8;
    self->field_24 = u8(arg2);
    return self;
}

// 6565C0
s32 SessionMessage168_IsType(s32 arg1) {
    if (arg1 != 168 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage161_Write), "auto_network", "SessionMessage161_Write", GAME_MEMBER(SessionMessage161_Write)},
    {EXE_ROW(fn::network::SessionMessage161_Read), "auto_network", "SessionMessage161_Read", GAME_MEMBER(SessionMessage161_Read)},
    {EXE_ROW(fn::network::fn_652A40), "auto_network", "function_652A40", GAME_MEMBER(function_652A40)},
    {EXE_ROW(fn::network::BSP_SessionMessage130_Construct), "auto_network", "SessionMessage130_Construct", GAME_MEMBER(SessionMessage130_Construct)},
    {EXE_ROW(fn::network::SessionMessage130_IsType), "auto_network", "SessionMessage130_IsType", GAME_STDCALL(SessionMessage130_IsType)},
    {EXE_ROW(fn::network::SessionMessage130_Write), "auto_network", "SessionMessage130_Write", GAME_MEMBER(SessionMessage130_Write)},
    {EXE_ROW(fn::network::SessionMessage130_Read), "auto_network", "SessionMessage130_Read", GAME_MEMBER(SessionMessage130_Read)},
    {EXE_ROW(fn::network::SessionMessage167_IsType), "auto_network", "SessionMessage167_IsType", GAME_STDCALL(SessionMessage167_IsType)},
    {EXE_ROW(fn::network::SessionMessage167_Write), "auto_network", "SessionMessage167_Write", GAME_MEMBER(SessionMessage167_Write)},
    {EXE_ROW(fn::network::SessionMessage167_Read), "auto_network", "SessionMessage167_Read", GAME_MEMBER(SessionMessage167_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessageA8_Construct), "auto_network", "SessionMessageA8_Construct", GAME_MEMBER(SessionMessageA8_Construct)},
    {EXE_ROW(fn::network::SessionMessage168_IsType), "auto_network", "SessionMessage168_IsType", GAME_STDCALL(SessionMessage168_IsType)},
};
extern "C" const x32::Fn k3a_00656280 = GAME_MEMBER(SessionMessage130_Construct); extern "C" void k3_00656280(x32::Cpu& c) { k3a_00656280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00656570 = GAME_MEMBER(SessionMessageA8_Construct); extern "C" void k3_00656570(x32::Cpu& c) { k3a_00656570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00652A40 = GAME_MEMBER(function_652A40); extern "C" void k3_00652A40(x32::Cpu& c) { k3a_00652A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
