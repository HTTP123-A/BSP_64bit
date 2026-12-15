// xships4ac990e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4ac990e {
#pragma pack(push, 1)
struct ShipPartClass;
struct Object_2;
struct Object_3;
struct ShipPart;
struct Object_5;
struct Object_6;

struct ShipPartClass {
    s32 field_0;
    u8 unknown_4[0x50];
    Ref<Object_3> field_54;
    Ref<Object_2> field_58;
};
static_assert(sizeof(ShipPartClass) == 0x5C);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct ShipPart {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipPart) == 0x4);
struct Object_5 {
    Ref<Object_6> items_0[1];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
