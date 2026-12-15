// xmenu625a50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu625a50e {
#pragma pack(push, 1)
struct Object_1;
struct GuiScroller;
struct Object_5;
struct RewardsScreen;
struct Object_6;
struct Object_7;
struct Object_8;
struct ProfileBonusRecord;
struct GuiManager;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct RewardsScoreRow;
struct Object_18;
struct SessionFilter;
struct Game;
struct Object_21;
struct SizedStoragePool;
struct Object_23;
struct Object_24;
struct Object_26;
struct Object_25;
struct Object_27;
struct Object_28;
struct GuiText;
struct Object_30;
struct Object_31;
struct XenonSystemManager;
struct CallbackOwner;
struct HudSceneInitScreen;
struct Object_35;
struct AutoTest;
struct Object_37;
struct FrontEndScreen;
struct GuiWidget;
struct IconAtlas;
struct Object_41;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct RewardsScreen {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_12> field_10;
    Ref<Object_11> field_14;
    u8 unknown_18[0x8];
    Ref<GuiWidget> page;
    u8 unknown_24[0x4];
    String field_28;
    String field_30;
    u8 unknown_38[0x14];
    s32 field_4C;
    Ref<Object_31> field_50;
    Ref<Object_31> field_54;
    u8 unknown_58[0x4];
    GuiScroller previousArrow;
    u8 unknown_60[0x8];
    GuiScroller field_68;
    u8 unknown_6C[0x4C];
    Ref<Object_31> field_B8;
    Ref<Object_31> field_BC;
    Ref<Object_31> field_C0;
    u8 unknown_C4[0x38];
    s32 field_FC;
    s32 field_100;
    s32 field_104;
    u8 unknown_108[0x8];
    Ref<Object_31> field_110;
    Ref<Object_31> field_114;
    Ref<Object_31> field_118;
    GuiScroller field_11C;
    u8 unknown_120[0x8];
    GuiScroller field_128;
    u8 unknown_12C[0x58];
    Ref<Object_31> field_184;
    Ref<Object_31> field_188;
    Ref<Object_31> field_18C;
    GuiScroller field_190;
    u8 unknown_194[0x8];
    GuiScroller field_19C;
    u8 unknown_1A0[0x80];
    Object_5 field_220;
    s32 field_22C;
    u8 unknown_230[0x8];
    Object_1 field_238;
    Object_1 field_248;
    u8 unknown_258[0x4];
    Ref<GuiWidget> guiWidget_25C;
};
static_assert(sizeof(RewardsScreen) == 0x260);
struct Object_6 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<ProfileBonusRecord> profileBonusRecord_4;
    Ref<ProfileBonusRecord> profileBonusRecord_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_7> field_0;
    Ref<ProfileBonusRecord> profileBonusRecord_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct ProfileBonusRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileBonusRecord) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_13> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_26> field_0;
    Ref<Object_27> field_4;
    s32 field_8;
    Ref<Object_25> field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct RewardsScoreRow {
    u8 unknown_0[0x8];
    s32 name;
    s32 field_C;
    s32 clan;
    s32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 score;
};
static_assert(sizeof(RewardsScoreRow) == 0x54);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct SessionFilter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionFilter) == 0x4);
struct Game {
    u8 unknown_0[0x64C];
    float clock;
    SessionFilter profile;
    u8 unknown_654[0x1278];
    Ref<Object_23> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x6F4];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x13];
    s32 scoring;
};
static_assert(sizeof(Game) == 0x21A4);
struct Object_21 {
    u8 field_0;
};
static_assert(sizeof(Object_21) == 0x1);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_23 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x15];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x28];
    u32 field_58;
    u8 unknown_5C[0x1C];
    Object_21 field_78;
    u8 unknown_79[0x7];
    s32 field_80;
    s32 field_84;
    u8 unknown_88[0x8];
    u8 field_90;
    u8 unknown_91[0x3];
};
static_assert(sizeof(Object_23) == 0x94);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_25 {
    u8 unknown_0[0x6C];
    Object_26 field_6C;
    u8 unknown_74[0x16C];
    s32 field_1E0;
};
static_assert(sizeof(Object_25) == 0x1E4);
struct Object_27 {
    Ref<Object_27> field_0;
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct GuiText {
    u8 unknown_0[0x114];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_30 {
    u8 unknown_0[0x70];
    Ref<IconAtlas> iconAtlas_70;
};
static_assert(sizeof(Object_30) == 0x74);
struct Object_31 {
    u8 unknown_0[0xF0];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_31) == 0xF4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct HudSceneInitScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    u8 unknown_C[0x10];
    Ref<GuiWidget> page;
    Ref<GuiText> message;
    s32 messageColour;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(HudSceneInitScreen) == 0x34);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct IconAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(IconAtlas) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
#pragma pack(pop)
}
