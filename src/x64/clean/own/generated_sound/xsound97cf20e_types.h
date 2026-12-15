// xsound97cf20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound97cf20e {
#pragma pack(push, 1)
struct Object_2;
struct MusicOverSubscription;
struct Object_3;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct MusicOverSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 conditions;
    Object_2 field_10;
};
static_assert(sizeof(MusicOverSubscription) == 0x1C);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_3) == 0x18);
#pragma pack(pop)
}
