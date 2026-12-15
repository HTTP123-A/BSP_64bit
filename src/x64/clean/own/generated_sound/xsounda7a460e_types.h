// xsounda7a460e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7a460e {
#pragma pack(push, 1)
struct SoundManager;

struct SoundManager {
    u8 unknown_0[0x50];
    u8 field_50;
    u8 unknown_51[0x3];
};
static_assert(sizeof(SoundManager) == 0x54);
#pragma pack(pop)
}
