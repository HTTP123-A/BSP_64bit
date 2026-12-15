// xscript8875a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8875a0e {
#pragma pack(push, 1)
struct MissionLuaResultSink;

struct MissionLuaResultSink {
    s32 vtable;
    s32 luaMachine;
    s32 variants;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(MissionLuaResultSink) == 0x14);
#pragma pack(pop)
}
