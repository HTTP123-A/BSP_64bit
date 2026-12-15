// xships876cc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships876cc0e {
#pragma pack(push, 1)
struct Object_1;
struct DamageableSection;
struct Object_3;
struct Object_4;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct DamageableSection {
    u8 unknown_0[0x4];
    s32 words0420;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    Ref<Object_4> field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(DamageableSection) == 0x30);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    Ref<Object_4> field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
