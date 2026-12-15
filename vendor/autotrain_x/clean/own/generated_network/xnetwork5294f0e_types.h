// xnetwork5294f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5294f0e {
#pragma pack(push, 1)
struct Object_2;
struct WordArray;
struct HudCounters;
struct BitCursor;
struct SessionMessage35;
struct SessionMessageFormation;
struct Bad_alloc_std;
struct Exception_std;
struct LeaderboardsScreen;
struct GuiListbox;
struct Object_12;
struct Game;

struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct WordArray {
    Ref<u16> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(WordArray) == 0xC);
struct HudCounters {
    u8 unknown_0[0x10];
    u8 ringFull;
    u8 unknown_11[0x7];
    Object_2 launches;
    Object_2 field_1C;
    Object_2 maxWaitUs;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
    u32 field_28;
    u8 unknown_2C[0x4];
    u32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    WordArray field_40;
    u32 field_4C;
};
static_assert(sizeof(HudCounters) == 0x50);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage35 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x18];
    s32 field_20;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
    String field_28;
    String field_30;
    u8 unknown_38[0x8];
    WordArray field_40;
    String field_4C;
};
static_assert(sizeof(SessionMessage35) == 0x54);
struct SessionMessageFormation {
    s32 field_0;
    u8 unknown_4[0x24];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(SessionMessageFormation) == 0x30);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct LeaderboardsScreen {
    u8 unknown_0[0x94];
    Ref<GuiListbox> upperArrows;
    u8 unknown_98[0x20];
    s32 field_B8;
};
static_assert(sizeof(LeaderboardsScreen) == 0xBC);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
