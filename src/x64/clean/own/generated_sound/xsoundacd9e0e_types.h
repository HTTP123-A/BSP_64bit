// xsoundacd9e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsoundacd9e0e {
#pragma pack(push, 1)
struct GuiSound;
struct Object_2;

struct GuiSound {
    Ref<Object_2> field_0;
    u8 unknown_4[0xE8];
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    s32 field_100;
    s32 field_104;
};
static_assert(sizeof(GuiSound) == 0x108);
struct Object_2 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
