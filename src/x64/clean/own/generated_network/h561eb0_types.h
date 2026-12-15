#pragma once
#include "../auto/auto_support.h"

namespace game::h561eb0 {
#pragma pack(push, 1)
struct GuiScroller;
struct LeaderboardsScreen;
struct LeaderboardRow;
struct GuiWidget;
struct GuiText;
struct GuiListbox;
struct Object_8;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct LeaderboardRow {
    u8 unknown_0[0x4];
    s32 rank;
    u8 unknown_8[0x4];
    Ref<u16> name;
    s32 value;
    u8 unknown_14[0x4C];
};
static_assert(sizeof(LeaderboardRow) == 0x60);
struct LeaderboardsScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u32 field_C;
    u8 unknown_10[0x4];
    Ref<LeaderboardRow> first, last;
    u8 unknown_1C[0x10];
    s32 field_2C;
    u8 unknown_30[0x5D];
    u8 field_8D;
    u8 unknown_8E[0x6];
    Ref<GuiListbox> upperArrows;
    u8 unknown_98[0x20];
    s32 field_B8;
    GuiScroller field_BC;
    u8 unknown_C0[0x55];
    u8 field_115;
    u8 unknown_116[0x2];
    Ref<GuiWidget> lowerArrows;
    Ref<GuiListbox> lowerList;
    Ref<GuiWidget> guiWidget_120;
    u8 unknown_124[0x24];
    s32 field_148;
    s32 field_14C;
    u8 unknown_150[0x4];
    s32 field_154;
    u8 unknown_158[0xC];
    s32 field_164;
};
static_assert(sizeof(LeaderboardsScreen) == 0x168);
struct GuiWidget {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(GuiWidget) == 0xDC);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x7E];
    s32 rowCount;
    u8 unknown_108[0x24];
    Vec3 field_12C;
    u8 field_138;
    u8 unknown_139[0x10];
    u8 field_149;
    u8 field_14A;
    u8 unknown_14B[0x1];
};
static_assert(sizeof(GuiListbox) == 0x14C);
struct Object_8 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
