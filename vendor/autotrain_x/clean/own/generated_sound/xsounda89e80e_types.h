// xsounda89e80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda89e80e {
#pragma pack(push, 1)
struct SpatialSoundEvent;

struct SpatialSoundEvent {
    u8 unknown_0[0x6C];
    float field_6C;
    float velocity78;
    float field_74;
};
static_assert(sizeof(SpatialSoundEvent) == 0x78);
#pragma pack(pop)
}
