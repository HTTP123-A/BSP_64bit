// xweapons6ea4c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6ea4c0e {
#pragma pack(push, 1)
struct FlakBulletClass;
struct TorpedoClass;
struct Object_3;

struct FlakBulletClass {
    s32 field_0;
};
static_assert(sizeof(FlakBulletClass) == 0x4);
struct TorpedoClass {
    u8 unknown_0[0xD8];
    Ref<Object_3> field_D8;
};
static_assert(sizeof(TorpedoClass) == 0xDC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
