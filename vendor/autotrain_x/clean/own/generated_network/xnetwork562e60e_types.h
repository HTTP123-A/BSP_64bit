// xnetwork562e60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork562e60e {
#pragma pack(push, 1)
struct LeaderboardRow;
struct LeaderboardRowVector;
struct Bad_alloc_std;
struct Object_5;
struct GuiScroller;
struct LeaderboardsScreen;
struct GuiManager;
struct GuiListbox;
struct Object_9;
struct GuiText;

struct LeaderboardRow {
    u8 unknown_0[0x40];
    Ref<LeaderboardRow> leaderboardRow_40;
    Ref<LeaderboardRowVector> leaderboardRowVector_44;
};
static_assert(sizeof(LeaderboardRow) == 0x48);
struct LeaderboardRowVector {
    u8 unknown_0[0x4];
    Ref<LeaderboardRow> leaderboardRow_4;
    Ref<LeaderboardRow> leaderboardRow_8;
    s32 field_C;
};
static_assert(sizeof(LeaderboardRowVector) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct LeaderboardsScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    Object_5 field_10;
    u8 unknown_20[0x4];
    s32 field_24;
    u8 unknown_28[0x8];
    s32 field_30;
    GuiScroller field_34;
    u8 unknown_38[0x5C];
    Ref<GuiListbox> upperArrows;
    u8 unknown_98[0x20];
    u32 field_B8;
    GuiScroller field_BC;
    u8 unknown_C0[0x5C];
    Ref<GuiListbox> lowerList;
    u8 unknown_120[0x18];
    Ref<GuiText> guiText_138;
    u8 unknown_13C[0xC];
    s32 field_148;
    u8 unknown_14C[0x8];
    s32 field_154;
};
static_assert(sizeof(LeaderboardsScreen) == 0x158);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
#pragma pack(pop)
}
