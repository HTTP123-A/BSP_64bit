// xmenu61fbe0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu61fbe0f {
#pragma pack(push, 1)
struct GuiScroller;
struct RewardsScreen;
struct Object_4;
struct Object_5;
struct SizedStoragePool;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct RewardsScreen {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x10];
    s32 page;
    u8 unknown_24[0x1C];
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x4];
    s32 previousArrow;
    s32 nextArrow;
    u8 unknown_64[0x4];
    GuiScroller field_68;
    u8 unknown_6C[0x58];
    s32 field_C4;
    s32 field_C8;
    s32 field_CC;
    float field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    u8 unknown_F8[0x10];
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    GuiScroller field_128;
    u8 unknown_12C[0x58];
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    s32 field_190;
    s32 field_194;
    s32 field_198;
    GuiScroller field_19C;
    u8 unknown_1A0[0x58];
    s32 field_1F8;
    s32 field_1FC;
    s32 field_200;
    s32 field_204;
    s32 field_208;
    s32 field_20C;
    s32 pulsing;
    s32 field_214;
    u8 unknown_218[0x44];
    s32 field_25C;
};
static_assert(sizeof(RewardsScreen) == 0x260);
struct Object_4 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
