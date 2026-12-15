// xmenu54b2e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu54b2e0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct MainMenuCommandBar;
struct Object_8;
struct GuiWidget;
struct Object_10;
struct Object_11;
struct Object_12;
struct GuiText;
struct Object_15;
struct HudHintsScreen;
struct GuiManager;
struct Object_17;
struct Object_18;
struct AwardTracker;
struct TutorialHint;
struct InputManager;
struct Game;
struct Object_23;
struct Object_24;
struct HudIdleCameraScreen;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct CameraMover;
struct Matrix;
struct BSP;
struct Transform;
struct Object_37;
struct Object_39;
struct Object_38;
struct Object_41;
struct Object_40;
struct Object_42;
struct Object_43;
struct EntityPose;
struct TextContext;
struct Object_46;
struct Object_47;
struct EntityRegistry;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct Object_6 {
    Ref<TextContext> textContext_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
    u8 active;
    u8 shown;
    u8 unknown_6[0x22];
    Ref<GuiWidget> moviePlayMovie;
    u8 unknown_2C[0x8];
    Ref<GuiText> commandTexts[5];
    Object_6 glyphs;
    u8 unknown_50[0xC];
    String commandSources[1];
    u8 unknown_64[0x20];
    Ref<GuiText> guiText_84[1];
    u8 unknown_88[0x10];
    Ref<GuiWidget> guiWidget_98[1];
};
static_assert(sizeof(MainMenuCommandBar) == 0x9C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    Ref<String> field_8;
    s32 field_C;
    Ref<MainMenuCommandBar> mainMenuCommandBar_10;
    Object_2 field_14;
    s32 field_20;
    String field_24;
    u32 field_2C;
    Ref<s32> field_30;
    s32 field_34;
    s32 field_38;
    String field_3C;
    Ref<Object_11> field_44;
    Ref<MainMenuCommandBar> mainMenuCommandBar_48;
    Object_1 field_4C;
    s32 field_54;
    u8 field_58;
    u8 unknown_59[0x3];
    String field_5C;
    String field_64;
    String field_6C;
    String field_74;
    String field_7C;
    String field_84;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
};
static_assert(sizeof(Object_8) == 0xAC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_10 {
    u8 items_0[1];
};
static_assert(sizeof(Object_10) == 0x1);
struct Object_11 {
    s32 field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GuiText {
    u8 unknown_0[0x114];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_15 {
    Ref<Object_17> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct HudHintsScreen {
    s32 vtable;
    u8 unknown_4[0x8];
    u32 samples;
    u8 unknown_10[0x4];
    Object_15 playing;
    Ref<GuiWidget> page;
    Ref<GuiWidget> largeGroup;
    Ref<GuiWidget> smallGroup;
    Ref<GuiWidget> largeTitle;
    Ref<GuiWidget> largeText;
    u8 unknown_30[0x4];
    Ref<GuiWidget> smallText;
    Ref<GuiWidget> buttonText;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    Ref<GuiWidget> guiWidget_44;
    Ref<GuiWidget> largeBack;
    Ref<GuiWidget> smallBack;
    u8 unknown_50[0x4];
    float timeLeft;
};
static_assert(sizeof(HudHintsScreen) == 0x58);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct TutorialHint {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x16];
    Ref<Object_46> field_20;
    u8 unknown_24[0x30];
    float field_54;
};
static_assert(sizeof(TutorialHint) == 0x58);
struct InputManager {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(InputManager) == 0x8);
struct Game {
    u8 unknown_0[0x634];
    u8 field_634;
    u8 unknown_635[0x1297];
    Ref<Object_47> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0xDC];
    Ref<EntityRegistry> world;
    u8 unknown_19D0[0x2C];
    Ref<Transform> camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct HudIdleCameraScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x4];
    Ref<BSP> bsp_1C;
    float field_20;
    s32 field_24;
};
static_assert(sizeof(HudIdleCameraScreen) == 0x28);
struct Object_26 {
    u8 unknown_0[0x18];
    u8 items_18[1];
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0xE1932C];
    Ref<Object_28> field_E1932C;
    s32 field_E19330;
    u8 unknown_E19334[0x78];
    Ref<Object_29> field_E193AC;
    s32 field_E193B0;
};
static_assert(sizeof(Object_27) == 0xE193B4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0xE1932C];
    Ref<Object_31> field_E1932C;
    s32 field_E19330;
    u8 unknown_E19334[0x78];
    Ref<Object_26> field_E193AC;
    s32 field_E193B0;
};
static_assert(sizeof(Object_30) == 0xE193B4);
struct Object_31 {
    u8 unknown_0[0x18];
    u8 items_18[1];
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_31) == 0x1C);
struct Object_32 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_32) == 0x40);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct BSP {
    u8 unknown_0[0x74];
    u8 items_74[1];
    u8 unknown_75[0x3];
};
static_assert(sizeof(BSP) == 0x78);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u8 world[1];
    u8 unknown_F1[0x3];
};
static_assert(sizeof(Transform) == 0xF4);
struct Object_37 {
    u8 unknown_0[0xE1932C];
    Ref<Object_38> field_E1932C;
    s32 field_E19330;
    u8 unknown_E19334[0x78];
    Ref<Object_40> field_E193AC;
    s32 field_E193B0;
};
static_assert(sizeof(Object_37) == 0xE193B4);
struct Object_39 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_38 {
    u8 items_0[1];
    u8 unknown_1[0x17];
    u8 items_18[1];
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_38) == 0x1C);
struct Object_41 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_40 {
    u8 items_0[1];
    u8 unknown_1[0x17];
    u8 items_18[1];
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_40) == 0x1C);
struct Object_42 {
    u8 unknown_0[0xE19328];
    Object_23 field_E19328;
    s32 field_E19330;
    u8 unknown_E19334[0x74];
    Object_23 field_E193A8;
    s32 field_E193B0;
};
static_assert(sizeof(Object_42) == 0xE193B4);
struct Object_43 {
    u8 unknown_0[0xBC];
    s32 field_BC;
};
static_assert(sizeof(Object_43) == 0xC0);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    u32 field_FC;
};
static_assert(sizeof(EntityPose) == 0x100);
struct TextContext {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextContext) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct Object_47 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_47) == 0x2C);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
#pragma pack(pop)
}
