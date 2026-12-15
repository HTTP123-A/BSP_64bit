// xweapons43ebf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons43ebf0e {
#pragma pack(push, 1)
struct DeviceClassRegistry;
struct BSP;
struct Object_3;

struct DeviceClassRegistry {
    s32 field_0;
};
static_assert(sizeof(DeviceClassRegistry) == 0x4);
struct BSP {
    Ref<Object_3> model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
