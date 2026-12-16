// xnetwork428df0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork428df0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork428df0e {
namespace {
// 428DF0
void BitCursor_ReadByteLengthString(BitCursor* self, Object_2* object) {
    Object_4 local{};
    local.field_3.items_0[0] = 0;
    exe::BitCursor_ReadBits(self, &local.field_3, 8);
    const s32 value_0 = local.field_3.items_0[0];
    exe::BitCursor_ReadBits(self, object, value_0 * 8);
    object->items_0[value_0] = 0;
}

// 428E50
void BitCursor_ReadWordArray(BitCursor* self, Object_2* words, s32 count, s32 bits) {
    if (count != 0) {
        for (;;) {
            part<u16>(words->items_0, 0) = 0;
            exe::BitCursor_ReadBits(self, words, bits);
            words = advance(words, 2);
            const s32 value = count - 1;
            if (count == 1) break;
            count = value;
        }
    }
}

// 428E90
Object_5* BitCursor_ReadQword(BitCursor* self, Object_5* object) {
    Object_2 local{};
    exe::BitCursor_ReadBits(self, &local, 64);
    const s32 value = part<s32>(local.items_2, 2);
    object->field_0 = at<s32>(&local, 0);
    object->field_4 = value;
    return object;
}

// 428EC0
void BitCursor_CopyAbsoluteMsbSlice(BitCursor* self, Object_6* object, u32 arg2, s32 arg3) {
    s32 value = arg2 >> 3;
    s32 value2 = value * 8 - s32(arg2) + 7;
    s32 value3 = 7;
    while (arg3 != 0) {
        --arg3;
        if (value3 == 7) object->field_0 = 0;
        if ((self->field_0.get()[value] >> s32(value2 & 0x1Fu)) & 1) {
            object->field_0 = u8(object->field_0 + u8(1u << s32(value3 & 0x1Fu)));
        }
        if (value3 <= 0) {
            object = advance(object, 1);
            value3 = 7;
        }
        else {
            --value3;
        }
        if (value2 <= 0) {
            ++value;
            value2 = 7;
        }
        else {
            --value2;
        }
    }
}

// 428FF0
void BitCursor_WriteByteBits(BitCursor* self, Object_7* object, Object_7* object2) {
    Object_7& local = argumentObject<Object_7>(1);
    exe::BitCursor_WriteBits(self, &local, local.field_4);
}

// 4290D0
// to polish: 2 places without a name
void BitCursor_WriteByteLengthString(BitCursor* self, Object_7* object) {
    Object_7 local{};
    local.field_0.address = addressOf(object);
    auto* child_0 = local.field_0.get();
    const s32 value = u8(addressOf(advance(child_0, 1)));
    auto* object2 = child_0;
    Object_7* object3{};
    for (;;) {
        object3 = advance(object2, 1);
        if (part<u8>(object2->field_0, 0) == 0) break;
        object2 = object3;
    }
    const s32 value2 = u8(s32(addressOf(object3)) - value);
    part<u8>(local.field_0, 0) = u8(value2);
    exe::BitCursor_WriteBits(self, &local, 8);
    exe::BitCursor_WriteBits(self, child_0, u8(value2) * 8);
}

// 429140
void BitCursor_WriteWordArray(BitCursor* self, u16* to, Object_7* object, Object_7* object2) {
    Object_7& local = argumentObject<Object_7>(2);
    auto* child_0 = local.field_0.get();
    if (child_0) {
        auto* child_4 = local.field_4.get();
        u32 value = 0u;
        do {
            local.field_0.address = to[s32(value)];
            exe::BitCursor_WriteBits(self, &local, child_4);
            ++value;
        } while (value < addressOf(child_0));
    }
}

// 429180
void BitCursor_WriteQword(BitCursor* self, Object_7* object, Object_7* object2) {
    Object_7 local{};
    local.field_0.address = addressOf(object);
    local.field_4.address = addressOf(object2);
    exe::BitCursor_WriteBits(self, &local, 64);
}

// 429390
s32 function_429390(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 10u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 10)));
}

// 429540
BitCursor* BitCursor_AppendMsbPackedBits(BitCursor* self, Object_10* object, s32 arg2) {
    s32 value = 7;
    while (arg2 != 0) {
        auto* child_8 = self->field_8.get();
        --arg2;
        const s32 value2 = (object->field_0 >> s32(value & 0x1Fu)) & 1;
        const s32 value3 = child_8->field_0 | u8(u8(value2) << s32(self->field_C & 0x1Fu));
        child_8->field_0 = u8(value3);
        const u32 value4 = u8(8 - part<u8>(self->field_C, 0));
        ++self->field_C;
        const s32 value5 = u8(u8(value2) >> s32(value4 & 0x1Fu));
        const s32 value_C = self->field_C;
        if (value_C > 7) {
            self->field_8.address = addressOf(advance(self->field_8.get(), 1));
            self->field_C = value_C - 8;
            self->field_8->field_0 = u8(value5);
        }
        if (value <= 0) {
            object = advance(object, 1);
            value = 7;
        }
        else {
            --value;
        }
    }
    return self;
}

// 429AC0
void BitCursor_WriteOwnedString(BitCursor* self, Object_7* s) {
    Object_7 local{};
    local.field_0.address = addressOf(s);
    auto* child_0 = local.field_0.get();
    const s32 value = part<u8>(child_0->field_0, 0);
    part<u8>(local.field_0, 0) = u8(value);
    exe::BitCursor_WriteBits(self, &local, 8);
    auto* child_4 = child_0->field_4.get();
    if (!child_4) child_4 = pointer<Object_7>(game::exe::var::data::data_E17669);
    exe::BitCursor_WriteBits(self, child_4, u8(value) * 8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_ReadByteLengthString), "auto_network", "BitCursor_ReadByteLengthString", GAME_MEMBER(BitCursor_ReadByteLengthString)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadWordArray), "auto_network", "BitCursor_ReadWordArray", GAME_MEMBER(BitCursor_ReadWordArray)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadQword), "auto_network", "BitCursor_ReadQword", GAME_MEMBER(BitCursor_ReadQword)},
    {EXE_ROW(fn::other::BSP_BitCursor_CopyAbsoluteMsbSlice), "auto_network", "BitCursor_CopyAbsoluteMsbSlice", GAME_MEMBER(BitCursor_CopyAbsoluteMsbSlice)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteByteBits), "auto_network", "BitCursor_WriteByteBits", GAME_MEMBER(BitCursor_WriteByteBits)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteByteLengthString), "auto_network", "BitCursor_WriteByteLengthString", GAME_MEMBER(BitCursor_WriteByteLengthString)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteWordArray), "auto_network", "BitCursor_WriteWordArray", GAME_MEMBER(BitCursor_WriteWordArray)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteQword), "auto_network", "BitCursor_WriteQword", GAME_MEMBER(BitCursor_WriteQword)},
    {EXE_ROW(fn::network::fn_429390), "auto_network", "function_429390", GAME_MEMBER(function_429390)},
    {EXE_ROW(fn::other::BSP_BitCursor_AppendMsbPackedBits), "auto_network", "BitCursor_AppendMsbPackedBits", GAME_MEMBER(BitCursor_AppendMsbPackedBits)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteOwnedString), "auto_network", "BitCursor_WriteOwnedString", GAME_MEMBER(BitCursor_WriteOwnedString)},
};
extern "C" const x32::Fn k3a_00428DF0 = GAME_MEMBER(BitCursor_ReadByteLengthString); extern "C" void k3_00428DF0(x32::Cpu& c) { k3a_00428DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428E50 = GAME_MEMBER(BitCursor_ReadWordArray); extern "C" void k3_00428E50(x32::Cpu& c) { k3a_00428E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428E90 = GAME_MEMBER(BitCursor_ReadQword); extern "C" void k3_00428E90(x32::Cpu& c) { k3a_00428E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428FF0 = GAME_MEMBER(BitCursor_WriteByteBits); extern "C" void k3_00428FF0(x32::Cpu& c) { k3a_00428FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004290D0 = GAME_MEMBER(BitCursor_WriteByteLengthString); extern "C" void k3_004290D0(x32::Cpu& c) { k3a_004290D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429140 = GAME_MEMBER(BitCursor_WriteWordArray); extern "C" void k3_00429140(x32::Cpu& c) { k3a_00429140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429180 = GAME_MEMBER(BitCursor_WriteQword); extern "C" void k3_00429180(x32::Cpu& c) { k3a_00429180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429390 = GAME_MEMBER(function_429390); extern "C" void k3_00429390(x32::Cpu& c) { k3a_00429390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429AC0 = GAME_MEMBER(BitCursor_WriteOwnedString); extern "C" void k3_00429AC0(x32::Cpu& c) { k3a_00429AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428EC0 = GAME_MEMBER(BitCursor_CopyAbsoluteMsbSlice); extern "C" void k3_00428EC0(x32::Cpu& c) { k3a_00428EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429540 = GAME_MEMBER(BitCursor_AppendMsbPackedBits); extern "C" void k3_00429540(x32::Cpu& c) { k3a_00429540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
