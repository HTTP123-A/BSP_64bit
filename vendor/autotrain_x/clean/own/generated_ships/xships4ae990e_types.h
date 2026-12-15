// xships4ae990e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4ae990e {
#pragma pack(push, 1)
struct Object_2;
struct ShipPartClassRegistry;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct ShipPartClassRegistry {
    s32 field_0;
    Object_2 field_4;
};
static_assert(sizeof(ShipPartClassRegistry) == 0x10);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x8];
    Ref<Object_6> field_14;
    u8 unknown_18[0x1];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    Ref<Object_2> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
