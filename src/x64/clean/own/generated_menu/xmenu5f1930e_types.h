// xmenu5f1930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5f1930e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_5;
struct GameSettings;
struct Object_7;
struct OptionsScreen;
struct GuiManager;
struct GuiWidget;
struct FrontEndFrame;
struct Object_11;
struct Object_12;
struct MainMenuCommandOwner;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct ControlBindingScreen;
struct Object_19;
struct OptionPage;
struct CharacterString;
struct Logic_error_std;
struct ControlLayout;

struct Object_1 {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_5 {
    u32 table;
};
static_assert(sizeof(Object_5) == 0x4);
struct GameSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameSettings) == 0x4);
struct Object_7 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_7) == 0x2);
struct OptionsScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    Object_5 listListener;
    s32 widgetListener;
    u8 unknown_10[0x6C];
    Ref<GuiWidget> children;
    Ref<GuiWidget> guiWidget_80;
    Ref<GuiWidget> listB;
    Ref<GuiWidget> list;
    Ref<GuiWidget> guiWidget_8C;
    Ref<GuiWidget> guiWidget_90;
    Ref<GuiWidget> guiWidget_94;
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiWidget> effectsTest;
    Ref<GuiWidget> speechTest;
    s32 field_A8;
    s32 field_AC;
    u8 unknown_B0[0x14];
    s32 field_C4;
    u8 unknown_C8[0x4];
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    GameSettings field_D8;
    u8 unknown_DC[0x1A];
    u8 field_F6;
    u8 unknown_F7[0x21];
    u8 field_118;
    u8 field_119;
    u8 field_11A;
    Object_7 field_11B;
    u8 unknown_11D[0xF];
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x4];
    u8 field_138;
    u8 unknown_139[0x3];
    float field_13C;
    s32 field_140;
    u8 field_144;
    u8 unknown_145[0x7];
    u8 field_14C;
    u8 unknown_14D[0x3];
    s32 field_150;
    u8 unknown_154[0x8];
    u8 field_15C;
    u8 unknown_15D[0x1];
    u8 field_15E;
    u8 unknown_15F[0x6];
    u8 field_165;
    u8 unknown_166[0x2];
    s32 field_168;
    u8 unknown_16C[0x1C];
    u8 field_188;
    u8 unknown_189[0xB];
    GameSettings field_194;
    u8 unknown_198[0xB8];
    u8 field_250;
    u8 field_251;
    u8 unknown_252[0x2];
    Ref<GuiWidget> guiWidget_254;
    Ref<GuiWidget> guiWidget_258;
    u8 unknown_25C[0x10];
    s32 field_26C;
};
static_assert(sizeof(OptionsScreen) == 0x270);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0x60];
    s32 field_D8;
    u8 unknown_DC[0x24];
    Ref<Object_12> secondPair;
    s32 field_104;
    u8 unknown_108[0x4];
    Ref<Object_12> field_10C;
    u8 unknown_110[0x18];
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    u8 unknown_138[0x12];
    u8 field_14A;
    u8 unknown_14B[0x1];
};
static_assert(sizeof(GuiWidget) == 0x14C);
struct FrontEndFrame {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndFrame) == 0x4);
struct Object_11 {
    u8 unknown_0[0x61F];
    u8 field_61F;
};
static_assert(sizeof(Object_11) == 0x620);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct MainMenuCommandOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandOwner) == 0x4);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_16) == 0x78);
struct Object_17 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_17) == 0x78);
struct ControlBindingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlBindingScreen) == 0x4);
struct Object_19 {
    u8 unknown_0[0x44];
    Ref<ControlLayout> controlLayout_44;
};
static_assert(sizeof(Object_19) == 0x48);
struct OptionPage {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(OptionPage) == 0x20);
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
struct ControlLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlLayout) == 0x4);
#pragma pack(pop)
}
