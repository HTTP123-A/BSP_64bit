// xweapons472990e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons472990e {
#pragma pack(push, 1)
struct BulletVisualClassRegistry;
struct Object_2;
struct Object_3;
struct Object_4;

struct BulletVisualClassRegistry {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(BulletVisualClassRegistry) == 0x8);
struct Object_2 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    Ref<BulletVisualClassRegistry> bulletVisualClassRegistry_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
