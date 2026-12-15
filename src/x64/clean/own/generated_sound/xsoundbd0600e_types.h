// xsoundbd0600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsoundbd0600e {
#pragma pack(push, 1)
struct PointerVector;
struct SingletonLifetime;
struct Object_3;
struct Object_4;
struct Object_5;

struct PointerVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(PointerVector) == 0x10);
struct SingletonLifetime {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_3 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
