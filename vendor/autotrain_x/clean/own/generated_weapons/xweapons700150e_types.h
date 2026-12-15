// xweapons700150e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons700150e {
#pragma pack(push, 1)
struct DummyTargetClass;
struct Object_2;

struct DummyTargetClass {
    u8 unknown_0[0xE0];
    Ref<Object_2> field_E0;
};
static_assert(sizeof(DummyTargetClass) == 0xE4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
