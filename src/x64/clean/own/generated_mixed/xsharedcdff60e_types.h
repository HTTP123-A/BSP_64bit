// xsharedcdff60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedcdff60e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
