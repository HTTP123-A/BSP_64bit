// xmenu466020e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu466020e {
#pragma pack(push, 1)
struct MovieAction;
struct Object_3;
struct Object_4;
struct HudNarrativeScreen;

struct MovieAction {
    s32 vtable;
    u8 unknown_4[0xC];
    s32 type;
    u8 unknown_14[0xC];
    s32 num;
    s32 field_24;
};
static_assert(sizeof(MovieAction) == 0x28);
struct Object_3 {
    u8 unknown_0[0xA4];
    Ref<HudNarrativeScreen> hudNarrativeScreen_A4;
};
static_assert(sizeof(Object_3) == 0xA8);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct HudNarrativeScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudNarrativeScreen) == 0x4);
#pragma pack(pop)
}
