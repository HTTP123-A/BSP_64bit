// xships82e280e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82e280e {
#pragma pack(push, 1)
struct Object_2;
struct ShipIdleRecord;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct ShipIdleRecord {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    Object_2 field_C;
};
static_assert(sizeof(ShipIdleRecord) == 0x18);
#pragma pack(pop)
}
