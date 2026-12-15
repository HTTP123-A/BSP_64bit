// xsound65f6b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound65f6b0e {
#pragma pack(push, 1)
struct SupportManager;
struct Object_3;
struct SoundManager;

struct SupportManager {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(SupportManager) == 0x2C);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
#pragma pack(pop)
}
