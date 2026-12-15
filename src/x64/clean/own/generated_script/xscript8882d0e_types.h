// xscript8882d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8882d0e {
#pragma pack(push, 1)
struct Object_2;
struct MissionLuaHost;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct MissionLuaHost {
    s32 vptr;
    s32 luaMachine;
    Object_2 deferredCalls;
};
static_assert(sizeof(MissionLuaHost) == 0x14);
#pragma pack(pop)
}
