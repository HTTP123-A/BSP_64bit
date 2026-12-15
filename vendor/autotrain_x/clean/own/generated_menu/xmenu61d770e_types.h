// xmenu61d770e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu61d770e {
#pragma pack(push, 1)
struct Object_2;
struct GuiScroller;
struct Object_4;
struct RewardsScreen;
struct Object_5;
struct XenonSystemManager;
struct GuiListbox;
struct Object_8;
struct Object_9;
struct Profile;
struct RewardsScoreRow;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct SoundManager;
struct Object_18;
struct Object_19;
struct Object_20;
struct LuaStateOwner;
struct Object_21;
struct Object_23;
struct Object_24;
struct Object_25;
struct MainMenuCommandBar;
struct LuaObject;
struct Object_28;
struct Object_29;
struct Object_30;
struct MissionPlayerRecords;
struct Object_32;
struct SoundSampleCache;

struct Object_2 {
    Ref<Object_30> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct RewardsScreen {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xB];
    Ref<Object_16> field_10;
    Ref<Object_25> field_14;
    u8 unknown_18[0x5];
    u8 field_1D;
    u8 unknown_1E[0x22];
    Object_2 field_40;
    u8 unknown_48[0x8];
    s32 field_50;
    u8 unknown_54[0x8];
    GuiScroller previousArrow;
    u8 unknown_60[0x58];
    Ref<Object_5> field_B8;
    Ref<Object_5> field_BC;
    Ref<Object_5> field_C0;
    u8 unknown_C4[0x8];
    s32 field_CC;
    u8 unknown_D0[0x4];
    Ref<GuiListbox> guiListbox_D4;
    u8 unknown_D8[0x24];
    Ref<Object_23> field_FC;
    Ref<Object_23> field_100;
    u8 unknown_104[0xC];
    Ref<Object_5> field_110;
    Ref<Object_5> field_114;
    Ref<Object_5> field_118;
    GuiScroller field_11C;
    u8 unknown_120[0x64];
    Ref<Object_5> field_184;
    Ref<Object_5> field_188;
    Ref<Object_5> field_18C;
    GuiScroller field_190;
    u8 unknown_194[0x9C];
    u8 items_230[8];
    Object_4 field_238;
    u8 unknown_244[0x14];
    u8 field_258;
    u8 unknown_259[0x3];
};
static_assert(sizeof(RewardsScreen) == 0x25C);
struct Object_5 {
    u8 unknown_0[0xD4];
    u8 field_D4;
    u8 unknown_D5[0x3];
};
static_assert(sizeof(Object_5) == 0xD8);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Profile {
    u8 unknown_0[0xC0];
    s32 field_C0;
    s32 field_C4;
};
static_assert(sizeof(Profile) == 0xC8);
struct RewardsScoreRow {
    s32 id0;
    s32 id4;
    String name;
    String clan;
    s32 side;
    u8 unknown_1C[0x4];
    u32 field_20;
    u8 unknown_24[0x34];
    s32 rank;
    u8 field_5C;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(RewardsScoreRow) == 0x60);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    String field_8;
    String field_10;
    s32 field_18;
    u8 unknown_1C[0x4];
    u32 field_20;
    u8 unknown_24[0x34];
    s32 field_58;
    u8 field_5C;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Object_13) == 0x60);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct Object_18 {
    u8 unknown_0[0x60];
    Ref<Object_19> field_60;
};
static_assert(sizeof(Object_18) == 0x64);
struct Object_19 {
    u8 unknown_0[0x10];
    s32 field_10;
    Ref<Object_20> field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_21 {
    u8 unknown_0[0x610];
    u8 field_610;
    u8 unknown_611[0x13FB];
    LuaStateOwner field_1A0C;
    u8 unknown_1A10[0x790];
    Ref<MissionPlayerRecords> missionPlayerRecords_21A0;
};
static_assert(sizeof(Object_21) == 0x21A4);
struct Object_23 {
    s32 items_0[1];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct LuaObject {
    u8 unknown_0[0x14];
    Ref<RewardsScreen> owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    String field_8;
    String field_10;
    s32 field_18;
    u8 unknown_1C[0x4];
    u32 field_20;
    u8 unknown_24[0x34];
    s32 field_58;
    u8 field_5C;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Object_29) == 0x60);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct MissionPlayerRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionPlayerRecords) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
