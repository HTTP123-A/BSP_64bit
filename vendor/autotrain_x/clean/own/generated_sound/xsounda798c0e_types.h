// xsounda798c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda798c0e {
#pragma pack(push, 1)
struct Sound;
struct SoundSystem;

struct Sound {
    u8 unknown_0[0x38];
    u8 field_38;
    u8 unknown_39[0x3];
    float field_3C;
};
static_assert(sizeof(Sound) == 0x40);
struct SoundSystem {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(SoundSystem) == 0x58);
#pragma pack(pop)
}
