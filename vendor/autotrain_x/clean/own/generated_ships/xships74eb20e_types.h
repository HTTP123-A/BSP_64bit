// xships74eb20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships74eb20e {
#pragma pack(push, 1)
struct SessionMessage;
struct BitCursor;
struct VehicleClass;

struct SessionMessage {
    u8 unknown_0[0x1C];
    u32 direction;
    float entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
