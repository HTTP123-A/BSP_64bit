// xscript885a30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript885a30e {
#pragma pack(push, 1)
struct MissionLuaResultSink;

struct MissionLuaResultSink {
    u8 unknown_0[0x8];
    s32 variants;
    s32 field_C;
};
static_assert(sizeof(MissionLuaResultSink) == 0x10);
#pragma pack(pop)
}
