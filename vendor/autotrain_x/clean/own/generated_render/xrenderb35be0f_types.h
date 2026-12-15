// xrenderb35be0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb35be0f {
#pragma pack(push, 1)
struct PointerArray;
struct ShaderBuilder;
struct ShaderField;

struct PointerArray {
    s32 block;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(PointerArray) == 0xC);
struct ShaderBuilder {
    u8 unknown_0[0x10];
    PointerArray field_10;
};
static_assert(sizeof(ShaderBuilder) == 0x1C);
struct ShaderField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderField) == 0x4);
#pragma pack(pop)
}
