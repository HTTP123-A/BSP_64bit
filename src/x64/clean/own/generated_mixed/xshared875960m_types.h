// xshared875960m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared875960m {
#pragma pack(push, 1)
struct TickSubList;
struct Object_2;
struct Object_3;
struct Object_4;

struct TickSubList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubList) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
#pragma pack(pop)
}
