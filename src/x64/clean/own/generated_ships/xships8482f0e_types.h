// xships8482f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8482f0e {
#pragma pack(push, 1)
struct VehicleClass;
struct Shipyard;
struct Unit;
struct Object_4;
struct Object_5;

struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Shipyard {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Shipyard) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
#pragma pack(pop)
}
