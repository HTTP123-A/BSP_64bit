// xsounda7a710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7a710e {
#pragma pack(push, 1)
struct SoundChannel;
struct SoundConfiguredGroup;
struct Object_3;

struct SoundChannel {
    u8 unknown_0[0x54];
    s32 handle;
};
static_assert(sizeof(SoundChannel) == 0x58);
struct SoundConfiguredGroup {
    u8 unknown_0[0x8];
    s32 field_8;
    Ref<Object_3> field_C;
    s32 field_10;
};
static_assert(sizeof(SoundConfiguredGroup) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
