// xshared51ed40_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared51ed40 {
#pragma pack(push, 1)
struct HudBinocularsScreen;
struct CheatMenuScreen;
struct HudScreenSlot2F;
struct SessionMessage87;
struct BitCursor;
struct Object_6;

struct HudBinocularsScreen {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(HudBinocularsScreen) == 0x20);
struct CheatMenuScreen {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(CheatMenuScreen) == 0x20);
struct HudScreenSlot2F {
    u8 unknown_0[0x14];
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
};
static_assert(sizeof(HudScreenSlot2F) == 0x24);
struct SessionMessage87 {
    s32 field_0;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage87) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
