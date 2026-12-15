// xsoundacd520e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsoundacd520e {
#pragma pack(push, 1)
struct GuiSoundPool;
struct GuiSound;
struct Object_3;
struct Object_4;

struct GuiSoundPool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiSoundPool) == 0x4);
struct GuiSound {
    u8 unknown_0[0xFC];
    s32 field_FC;
    u8 unknown_100[0x4];
    s32 field_104;
};
static_assert(sizeof(GuiSound) == 0x108);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
