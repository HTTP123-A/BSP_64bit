// xsound682800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound682800e {
#pragma pack(push, 1)
struct HudWarningScreen;
struct Object_2;
struct SoundManager;
struct Object_5;

struct HudWarningScreen {
    u8 unknown_0[0x30];
    s32 items_30[4];
    Ref<Object_5> sounds[1];
};
static_assert(sizeof(HudWarningScreen) == 0x44);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
