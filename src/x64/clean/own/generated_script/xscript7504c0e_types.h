// xscript7504c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript7504c0e {
#pragma pack(push, 1)
struct SquadOrdnanceTrigger;
struct TickSubnode;

struct SquadOrdnanceTrigger {
    s32 field_0;
    u8 unknown_4[0x2C];
    s32 field_30;
};
static_assert(sizeof(SquadOrdnanceTrigger) == 0x34);
struct TickSubnode {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(TickSubnode) == 0x2C);
#pragma pack(pop)
}
