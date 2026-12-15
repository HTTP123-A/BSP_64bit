// xships808d20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships808d20e {
#pragma pack(push, 1)
struct SensorClassTable;
struct SensorClassRegistry;

struct SensorClassTable {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(SensorClassTable) == 0xC);
struct SensorClassRegistry {
    s32 data;
    s32 count;
};
static_assert(sizeof(SensorClassRegistry) == 0x8);
#pragma pack(pop)
}
