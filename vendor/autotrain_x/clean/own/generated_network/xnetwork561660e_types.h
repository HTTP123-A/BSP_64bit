// xnetwork561660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork561660e {
#pragma pack(push, 1)
struct GuiScroller;
struct LeaderboardsScreen;
struct GuiListbox;
struct LeaderboardRow;
struct GuiWidget;
struct Object_7;
struct Object_8;
struct Object_9;
struct GuiText;
struct Object_11;
struct Object_12;
struct SizedStoragePool;
struct CharacterString;
struct Logic_error_std;
struct MainMenuCommandBar;

struct GuiScroller {
    s32 field_0;
    u8 unknown_4[0x1C];
    s32 field_20;
    u8 unknown_24[0x24];
    u8 dragging;
    u8 unknown_49[0x3];
};
static_assert(sizeof(GuiScroller) == 0x4C);
struct LeaderboardsScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u32 field_C;
    u8 unknown_10[0x10];
    s32 field_20;
    u8 unknown_24[0x8];
    u8 items_2C[73];
    u8 unknown_75[0x13];
    Ref<GuiWidget> guiWidget_88;
    Ref<GuiListbox> guiListbox_8C;
    Ref<GuiWidget> guiWidget_90;
    Ref<GuiListbox> upperArrows;
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiText> guiText_9C;
    u8 unknown_A0[0x10];
    s32 lowerScroller;
    u8 items_B4[73];
    u8 unknown_FD[0x13];
    Ref<GuiWidget> guiWidget_110;
    u8 unknown_114[0x1];
    u8 field_115;
    u8 unknown_116[0x2];
    Ref<GuiWidget> lowerArrows;
    Ref<GuiListbox> lowerList;
    u8 unknown_120[0x14];
    Ref<GuiText> guiText_134;
    u8 unknown_138[0x4];
    Ref<GuiText> guiText_13C;
    s32 field_140;
    u8 items_144[73];
    u8 unknown_18D[0x3];
};
static_assert(sizeof(LeaderboardsScreen) == 0x190);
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
struct LeaderboardRow {
    s32 field_0;
    String field_4;
    String field_C;
    String field_14;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(LeaderboardRow) == 0x40);
struct GuiWidget {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
    u8 unknown_20[0xB8];
    s32 field_D8;
};
static_assert(sizeof(GuiWidget) == 0xDC);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u32 field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_11 {
    s32 field_0;
    u8 unknown_4[0x8];
    String field_C;
    String field_14;
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_11) == 0x24);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0x8];
    String field_C;
    String field_14;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_12) == 0x40);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
#pragma pack(pop)
}
