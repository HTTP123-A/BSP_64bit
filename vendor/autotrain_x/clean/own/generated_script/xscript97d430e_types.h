// xscript97d430e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript97d430e {
#pragma pack(push, 1)
struct Object_3;
struct RawStringTree;
struct HpEventSubscription;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct RawStringTree {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(RawStringTree) == 0xC);
struct HpEventSubscription {
    s32 vtable;
    String values;
    u8 unknown_C[0x4];
    Object_3 field_10;
    u8 unknown_1C[0x4];
    RawStringTree field_20;
};
static_assert(sizeof(HpEventSubscription) == 0x2C);
#pragma pack(pop)
}
