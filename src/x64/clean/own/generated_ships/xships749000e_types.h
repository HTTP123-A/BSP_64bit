// xships749000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships749000e {
#pragma pack(push, 1)
struct VehicleClass;

struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
    u8 unknown_70[0xCC];
    s32 length;
    u8 unknown_140[0x4];
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    u8 unknown_150[0x4];
    s32 field_154;
    s32 field_158;
    s32 field_15C;
    s32 field_160;
};
static_assert(sizeof(VehicleClass) == 0x164);
#pragma pack(pop)
}
