// xnetwork7660d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7660d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7660d0e {
namespace {
// 7660D0
void SessionMessage24_Write(SessionMessage24* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->fallback00e17669);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_20, 32);
}

// 766110
void SessionMessage24_Read(SessionMessage24* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->fallback00e17669);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_20, 32);
}

// 766150
void SessionMessage24_Destroy(SessionMessage24* self) {
    self->slots = kTable_SessionMessage24;
    self->fallback00e17669.destroy();
    self->slots = kTable_SessionMessageRoot;
}

// 7661D0
SessionMessage09* SessionMessage09_Construct(SessionMessage09* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10 = 9;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->strings = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->strings = 0;
    }
    self->field_4 = 1;
    self->slots = kTable_SessionMessage09;
    self->empty00f1af25.length = 0;
    self->empty00f1af25.characters.address = 0;
    return self;
}

// 766230
bool SessionMessage09_IsType(s32 arg1) {
    return arg1 == 9;
}

// 766240
void SessionMessage09_Write(SessionMessage09* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 8);
    auto* characters = self->empty00f1af25.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F1AF25);
    exe::BitCursor_WriteByteLengthString(bitCursor, characters);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, u32(shiftRight(at<u64>(self, 40), 32)), 32);
}

// 7662A0
void SessionMessage09_Destroy(SessionMessage09* self) {
    self->slots = kTable_SessionMessage09;
    self->empty00f1af25.destroy();
    self->slots = kTable_SessionMessageRoot;
}

// 766300
s32 SessionMessage09_Read(SessionMessage09* self, u32 arg1) {
    u32 local2{};
    local2 = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local2 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 8);
    s32 local{};
    exe::BitCursor_AllocateByteLengthString(bitCursor, &local);
    const s32 local3 = local;
    auto* string = &self->empty00f1af25;
    s32 value{};
    if (local3 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(local3))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(local3), u32(string->length));
    exe::free(local);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local2, 32);
    self->field_28 = local2;
    self->field_2C = 0;
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local2, 32);
    const u64 value2 = u64(local2) * 0x100000000ull;
    const u32 value_28 = self->field_28;
    const u32 value3 = value_28 + u32(value2);
    self->field_28 = value3;
    self->field_2C = self->field_2C + s32(u32(value2 >> 32)) + (value3 < value_28);
    return u32(value2);
}

// 7663F0
SessionMessage* SessionMessage_COUNTDOWN_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 44;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    self->name.length = 0;
    self->name.characters.address = 0;
    return self;
}

// 766450
bool SessionMessage_COUNTDOWN_IsType(s32 type) {
    return type == 44;
}

// 766460
void SessionMessage_COUNTDOWN_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    if (self->field_28 != 0) {
        exe::BitCursor_WriteBoolean(bitCursor, 1);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 0);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->name);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->entries, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 7664E0
void SessionMessage_COUNTDOWN_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    auto* p = &self->field_28;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p == 0) {
        exe::BitCursor_ReadOwnedString(bitCursor, &self->name);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage24_Write), "auto_network", "SessionMessage24_Write", GAME_MEMBER(SessionMessage24_Write)},
    {EXE_ROW(fn::network::SessionMessage24_Read), "auto_network", "SessionMessage24_Read", GAME_MEMBER(SessionMessage24_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessage24_Destroy), "auto_network", "SessionMessage24_Destroy", GAME_MEMBER(SessionMessage24_Destroy)},
    {EXE_ROW(fn::network::SessionMessage09_Construct), "auto_network", "SessionMessage09_Construct", GAME_MEMBER(SessionMessage09_Construct)},
    {EXE_ROW(fn::network::SessionMessage09_IsType), "auto_network", "SessionMessage09_IsType", GAME_STDCALL(SessionMessage09_IsType)},
    {EXE_ROW(fn::network::SessionMessage09_Write), "auto_network", "SessionMessage09_Write", GAME_MEMBER(SessionMessage09_Write)},
    {EXE_ROW(fn::network::BSP_SessionMessage09_Destroy), "auto_network", "SessionMessage09_Destroy", GAME_MEMBER(SessionMessage09_Destroy)},
    {EXE_ROW(fn::network::SessionMessage09_Read), "auto_network", "SessionMessage09_Read", GAME_MEMBER(SessionMessage09_Read)},
    {EXE_ROW(fn::network::SessionMessage_COUNTDOWN_Construct), "auto_network", "SessionMessage_COUNTDOWN_Construct", GAME_MEMBER(SessionMessage_COUNTDOWN_Construct)},
    {EXE_ROW(fn::network::SessionMessage_COUNTDOWN_IsType), "auto_network", "SessionMessage_COUNTDOWN_IsType", GAME_STDCALL(SessionMessage_COUNTDOWN_IsType)},
    {EXE_ROW(fn::network::SessionMessage_COUNTDOWN_Write), "auto_network", "SessionMessage_COUNTDOWN_Write", GAME_MEMBER(SessionMessage_COUNTDOWN_Write)},
    {EXE_ROW(fn::network::SessionMessage_COUNTDOWN_Read), "auto_network", "SessionMessage_COUNTDOWN_Read", GAME_MEMBER(SessionMessage_COUNTDOWN_Read)},
};
extern "C" const x32::Fn k3a_00766150 = GAME_MEMBER(SessionMessage24_Destroy); extern "C" void k3_00766150(x32::Cpu& c) { k3a_00766150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007662A0 = GAME_MEMBER(SessionMessage09_Destroy); extern "C" void k3_007662A0(x32::Cpu& c) { k3a_007662A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
