// xscript887560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript887560e {
#pragma pack(push, 1)
struct MissionLuaDeferredCall;
struct Object_2;

struct MissionLuaDeferredCall {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaDeferredCall) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
