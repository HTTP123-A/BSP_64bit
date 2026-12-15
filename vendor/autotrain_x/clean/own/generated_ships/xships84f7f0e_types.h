// xships84f7f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships84f7f0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;

struct Object_1 {
    u8 unknown_0[0x178];
    s32 field_178;
    float field_17C;
    float field_180;
    Ref<Object_3> field_184;
    float field_188;
    float field_18C;
    float field_190;
    s32 field_194;
    float field_198;
};
static_assert(sizeof(Object_1) == 0x19C);
struct Object_2 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x24];
    float field_48;
    float field_4C;
    s32 field_50;
    u8 unknown_54[0xE4];
    float field_138;
    Ref<Object_3> field_13C;
};
static_assert(sizeof(Object_2) == 0x140);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
