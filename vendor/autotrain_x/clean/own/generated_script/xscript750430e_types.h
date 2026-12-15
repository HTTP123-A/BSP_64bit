// xscript750430e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript750430e {
#pragma pack(push, 1)
struct CallbackOwner;
struct LineOfSightTrigger;

struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct LineOfSightTrigger {
    u8 unknown_0[0x30];
    CallbackOwner field_30;
};
static_assert(sizeof(LineOfSightTrigger) == 0x34);
#pragma pack(pop)
}
