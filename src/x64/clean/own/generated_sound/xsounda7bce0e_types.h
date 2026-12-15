// xsounda7bce0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7bce0e {
#pragma pack(push, 1)
struct SoundListener;

struct SoundListener {
    s32 nativeVtable00;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(SoundListener) == 0x10);
#pragma pack(pop)
}
