// xships963db0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships963db0e {
#pragma pack(push, 1)
struct VehicleClass;

struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
    u8 unknown_70[0x79C];
    s32 field_80C;
};
static_assert(sizeof(VehicleClass) == 0x810);
#pragma pack(pop)
}
