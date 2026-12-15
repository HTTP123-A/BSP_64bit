// xweapons443490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons443490e {
#pragma pack(push, 1)
struct DeviceClass;
struct Object_2;

struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
struct Object_2 {
    u8 unknown_0[0x44];
    u8 field_44;
    u8 unknown_45[0x3];
};
static_assert(sizeof(Object_2) == 0x48);
#pragma pack(pop)
}
