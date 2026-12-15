// xships90f170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships90f170e {
#pragma pack(push, 1)
struct MissionScoring;
struct Object_2;
struct Object_3;

struct MissionScoring {
    u8 unknown_0[0x34];
    u8 items_34[644];
};
static_assert(sizeof(MissionScoring) == 0x2B8);
struct Object_2 {
    u8 unknown_0[0xB8];
    Ref<Object_3> field_B8;
};
static_assert(sizeof(Object_2) == 0xBC);
struct Object_3 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_3) == 0x18);
#pragma pack(pop)
}
