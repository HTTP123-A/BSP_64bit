// xmixedaf0990r_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmixedaf0990r {
#pragma pack(push, 1)
struct Object_1;
struct SingletonLifetime;
struct Object_3;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_3> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
#pragma pack(pop)
}
