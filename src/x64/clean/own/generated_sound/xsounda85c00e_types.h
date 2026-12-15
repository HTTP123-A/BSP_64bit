// xsounda85c00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda85c00e {
#pragma pack(push, 1)
struct SoundStream;

struct SoundStream {
    u8 unknown_0[0xA];
    u8 field_A;
    u8 field_B;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
    u8 unknown_18[0x8];
    u32 field_20;
};
static_assert(sizeof(SoundStream) == 0x24);
#pragma pack(pop)
}
