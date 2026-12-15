// xsound778690e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound778690e {
#pragma pack(push, 1)
struct Object_2;
struct VoiceMuteTable;

struct Object_2 {
    u8 field_0;
    u8 unknown_1[0x7];
    u32 field_8;
    u8 unknown_C[0x74];
    u8 field_80;
    u8 unknown_81[0x3];
};
static_assert(sizeof(Object_2) == 0x84);
struct VoiceMuteTable {
    u8 muted[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
#pragma pack(pop)
}
