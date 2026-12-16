// xweapons428bb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons428bb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons428bb0e {
namespace {
// 428BB0
// to polish: 5 places without a name
u8 BitCursor_ReadBits(BitCursor* self, Object_2* object, u32 arg2) {
    s32 value = arg2 >> 3;
    u32 value2{};
    if (value <= 0) {
        value2 = arg2;
    }
    else {
        for (;;) {
            const s32 value3 = u8(self->bitCursor_8->field_0 >> s32(part<u8>(self->field_C, 0) & 0x1Fu));
            object->field_0 = u8(value3);
            self->bitCursor_8.address = addressOf(advance(self->bitCursor_8.get(), 1));
            const s32 value_C = self->field_C;
            auto* bitCursor_8 = self->bitCursor_8.get();
            if (value_C > 0) object->field_0 = u8(object->field_0 | u8(bitCursor_8->field_0 << s32((8 - value_C) & 0x1Fu)));
            value2 = arg2 - 8;
            if (arg2 != 8u) object = advance(object, 1);
            const s32 value4 = value - 1;
            if (value == 1) break;
            arg2 = value2;
            value = value4;
        }
    }
    const s32 value5 = value2 & 7;
    if (value5 != 0) {
        const s32 value6 = u8(255 >> s32((8 - value5) & 0x1Fu));
        const s32 value7 = u8(value6);
        const s32 value8 = u8(self->bitCursor_8->field_0 >> s32(part<u8>(self->field_C, 0) & 0x1Fu)) & u8(value6);
        object->field_0 = u8(value8);
        auto* bitCursor = advance(self->bitCursor_8.get(), 1);
        if (addressOf(bitCursor) < u32(self->field_4 + at<s32>(self, 0))) {
            const s32 value9 = u8(bitCursor->field_0 << s32((8 - self->field_C) & 0x1Fu)) & u8(value7);
            object->field_0 = u8(u8(value9) | u8(value8));
        }
        self->field_C += value5;
        const s32 value_C2 = self->field_C;
        if (value_C2 > 7) {
            self->bitCursor_8.address = addressOf(advance(self->bitCursor_8.get(), 1));
            self->field_C = value_C2 - 8;
        }
    }
    return u8(addressOf(self));
}

// 428F50
// to polish: 4 places without a name
BitCursor* BitCursor_WriteBits(BitCursor* self, Object_3* object, u32 arg2) {
    s32 value = arg2 >> 3;
    Object_3* object2{};
    if (value <= 0) {
        object2 = object;
    }
    else {
        for (;;) {
            auto* bitCursor_8 = self->bitCursor_8.get();
            object2 = advance(object, 1);
            const s32 value2 = bitCursor_8->field_0 | u8(object->field_0 << s32(self->field_C & 0x1Fu));
            bitCursor_8->field_0 = u8(value2);
            self->bitCursor_8.address = addressOf(advance(self->bitCursor_8.get(), 1));
            const s32 value3 = value - 1;
            const s32 value4 = u8(at<u8>(object2, -1) >> s32((8 - part<u8>(self->field_C, 0)) & 0x1Fu));
            self->bitCursor_8->field_0 = u8(value4);
            if (value == 1) break;
            object = object2;
            value = value3;
        }
    }
    const s32 value5 = arg2 & 7;
    if (value5 != 0) {
        const s32 value6 = u8(255 >> s32((8 - value5) & 0x1Fu)) & object2->field_0;
        auto* bitCursor_82 = self->bitCursor_8.get();
        const s32 value7 = bitCursor_82->field_0 | u8(u8(value6) << s32(self->field_C & 0x1Fu));
        bitCursor_82->field_0 = u8(value7);
        const u32 value8 = u8(8 - part<u8>(self->field_C, 0));
        self->field_C += value5;
        const s32 value9 = u8(u8(value6) >> s32(value8 & 0x1Fu));
        const s32 value_C = self->field_C;
        if (value_C > 7) {
            self->bitCursor_8.address = addressOf(advance(self->bitCursor_8.get(), 1));
            self->field_C = value_C - 8;
            auto* bitCursor_83 = self->bitCursor_8.get();
            bitCursor_83->field_0 = u8(value9);
            return bitCursor_83;
        }
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_ReadBits), "auto_weapons", "BitCursor_ReadBits", GAME_MEMBER(BitCursor_ReadBits)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteBits), "auto_weapons", "BitCursor_WriteBits", GAME_MEMBER(BitCursor_WriteBits)},
};
extern "C" const x32::Fn k3a_00428BB0 = GAME_MEMBER(BitCursor_ReadBits); extern "C" void k3_00428BB0(x32::Cpu& c) { k3a_00428BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428F50 = GAME_MEMBER(BitCursor_WriteBits); extern "C" void k3_00428F50(x32::Cpu& c) { k3a_00428F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
