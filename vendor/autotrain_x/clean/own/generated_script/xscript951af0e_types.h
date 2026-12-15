// xscript951af0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript951af0e {
#pragma pack(push, 1)
struct VehicleClass;
struct Battleship;
struct Object_3;

struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
};
static_assert(sizeof(VehicleClass) == 0x70);
struct Battleship {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Battleship) == 0x4);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
#pragma pack(pop)
}
