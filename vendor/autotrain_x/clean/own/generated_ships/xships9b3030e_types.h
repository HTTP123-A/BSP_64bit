// xships9b3030e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships9b3030e {
#pragma pack(push, 1)
struct BotApproachLand;
struct Recon;
struct Object_3;
struct Object_4;

struct BotApproachLand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachLand) == 0x4);
struct Recon {
    u8 unknown_0[0xE0C];
    Ref<Object_3> field_E0C;
};
static_assert(sizeof(Recon) == 0xE10);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
