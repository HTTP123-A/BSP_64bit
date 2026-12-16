// xnetwork765c40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork765c40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork765c40e {
namespace {
// 765C40
bool SessionMessage33_IsType(s32 arg1) {
    return arg1 == 33;
}

// 765C50
void SessionMessage33_Destroy(SessionMessage33* self) {
    self->field_0 = kTable_SessionMessage33;
    self->field_30.destroy();
    self->field_28.destroy();
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 765D20
SessionMessage34* SessionMessage34_Construct(SessionMessage34* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 34;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage34;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    return self;
}

// 765D80
bool SessionMessage34_IsType(s32 arg1) {
    return arg1 == 34;
}

// 765D90
void SessionMessage34_Destroy(SessionMessage34* self) {
    self->field_0 = kTable_SessionMessage34;
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 765E10
SessionMessage08* SessionMessage08_Construct(SessionMessage08* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 8;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kText_v;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    self->field_20.length = 0;
    self->field_20.characters.address = 0;
    return self;
}

// 765E70
bool SessionMessage08_IsType(s32 arg1) {
    return arg1 == 8;
}

// 765E80
void SessionMessage08_Write(SessionMessage34* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_28, 10);
    auto* characters = self->field_18.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F1AF25);
    exe::BitCursor_WriteByteLengthString(bitCursor, characters);
    auto* characters2 = self->field_20.characters.get();
    if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_F1AF25);
    exe::BitCursor_WriteByteLengthString(bitCursor, characters2);
}

// 765ED0
void SessionMessage08_Destroy(SessionMessage08* self) {
    self->field_0 = kText_v;
    self->field_20.destroy();
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 765F50
void SessionMessage08_Read(SessionMessage34* self, s32 arg1) {
    s32 local{};
    local = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_28, 10);
    exe::BitCursor_AllocateByteLengthString(bitCursor, &local);
    const s32 local2 = local;
    auto* string = &self->field_18;
    s32 value{};
    if (local2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(local2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(local2), u32(string->length));
    exe::free(local);
    exe::BitCursor_AllocateByteLengthString(bitCursor, &local);
    const s32 local3 = local;
    auto* string2 = &self->field_20;
    s32 value2{};
    if (local3 == 0) {
        value2 = 0;
    }
    else {
        value2 = s32(std::strlen(as<char>(pointer<void>(local3))));
    }
    exe::NativeString_Resize(string2, value2, 0);
    auto* characters2 = string2->characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(local3), u32(string2->length));
    exe::free(local);
}

// 766060
SessionMessage24* SessionMessage24_Construct(SessionMessage24* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10 = 24;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->strings = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->strings = 0;
    }
    self->field_4 = 1;
    self->slots = kTable_SessionMessage24;
    self->fallback00e17669 = 0;
    self->field_1C = 0;
    return self;
}

// 7660C0
bool SessionMessage24_IsType(s32 arg1) {
    return arg1 == 24;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage33_IsType), "auto_network", "SessionMessage33_IsType", GAME_STDCALL(SessionMessage33_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage33_Destroy), "auto_network", "SessionMessage33_Destroy", GAME_MEMBER(SessionMessage33_Destroy)},
    {EXE_ROW(fn::network::SessionMessage34_Construct), "auto_network", "SessionMessage34_Construct", GAME_MEMBER(SessionMessage34_Construct)},
    {EXE_ROW(fn::network::SessionMessage34_IsType), "auto_network", "SessionMessage34_IsType", GAME_STDCALL(SessionMessage34_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage34_Destroy), "auto_network", "SessionMessage34_Destroy", GAME_MEMBER(SessionMessage34_Destroy)},
    {EXE_ROW(fn::network::SessionMessage08_Construct), "auto_network", "SessionMessage08_Construct", GAME_MEMBER(SessionMessage08_Construct)},
    {EXE_ROW(fn::network::SessionMessage08_IsType), "auto_network", "SessionMessage08_IsType", GAME_STDCALL(SessionMessage08_IsType)},
    {EXE_ROW(fn::network::SessionMessage08_Write), "auto_network", "SessionMessage08_Write", GAME_MEMBER(SessionMessage08_Write)},
    {EXE_ROW(fn::network::BSP_SessionMessage08_Destroy), "auto_network", "SessionMessage08_Destroy", GAME_MEMBER(SessionMessage08_Destroy)},
    {EXE_ROW(fn::network::SessionMessage08_Read), "auto_network", "SessionMessage08_Read", GAME_MEMBER(SessionMessage08_Read)},
    {EXE_ROW(fn::network::SessionMessage24_Construct), "auto_network", "SessionMessage24_Construct", GAME_MEMBER(SessionMessage24_Construct)},
    {EXE_ROW(fn::network::SessionMessage24_IsType), "auto_network", "SessionMessage24_IsType", GAME_STDCALL(SessionMessage24_IsType)},
};
extern "C" const x32::Fn k3a_00765C50 = GAME_MEMBER(SessionMessage33_Destroy); extern "C" void k3_00765C50(x32::Cpu& c) { k3a_00765C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00765D90 = GAME_MEMBER(SessionMessage34_Destroy); extern "C" void k3_00765D90(x32::Cpu& c) { k3a_00765D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00765ED0 = GAME_MEMBER(SessionMessage08_Destroy); extern "C" void k3_00765ED0(x32::Cpu& c) { k3a_00765ED0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
