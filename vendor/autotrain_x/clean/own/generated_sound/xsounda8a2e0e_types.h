// xsounda8a2e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda8a2e0e {
#pragma pack(push, 1)
struct SpatialSoundChannel;

struct SpatialSoundChannel {
    s32 vtable;
    u8 unknown_4[0x58];
    float speed;
    float velocity68;
    float field_64;
    float position;
    float spatialDirty74;
    float distanceBand78;
    u8 moved;
    u8 unknown_75[0x3];
    s32 dsp80;
    s32 field_7C;
    s32 field_80;
};
static_assert(sizeof(SpatialSoundChannel) == 0x84);
#pragma pack(pop)
}
