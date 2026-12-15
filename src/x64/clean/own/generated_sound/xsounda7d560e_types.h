// xsounda7d560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7d560e {
#pragma pack(push, 1)
struct SoundChannel;

struct SoundChannel {
    s32 vtable;
    u8 unknown_4[0x50];
    s32 handle;
    u8 wasSilent;
    u8 silent;
    u8 ended;
    u8 unknown_5B[0x1];
};
static_assert(sizeof(SoundChannel) == 0x5C);
#pragma pack(pop)
}
