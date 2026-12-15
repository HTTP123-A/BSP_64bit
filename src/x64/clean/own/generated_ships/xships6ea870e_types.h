// xships6ea870e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6ea870e {
#pragma pack(push, 1)
struct DummySubmarineClass;
struct Object764;
struct Object_3;
struct Math;

struct DummySubmarineClass {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0xC8];
    s32 field_D4;
};
static_assert(sizeof(DummySubmarineClass) == 0xD8);
struct Object764 {
    u8 unknown_0[0x764];
    Ref<Object_3> field_764;
};
static_assert(sizeof(Object764) == 0x768);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Math {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Math) == 0x4);
#pragma pack(pop)
}
