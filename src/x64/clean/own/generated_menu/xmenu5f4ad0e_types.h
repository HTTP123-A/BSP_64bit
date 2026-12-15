// xmenu5f4ad0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5f4ad0e {
#pragma pack(push, 1)
struct Object_2;
struct OptionsSettings;
struct GameSettings;
struct OptionsScreen;
struct ControlBindingScreen;
struct InputConfiguration;
struct Game;
struct FrontEndManager;
struct ControlLayout;
struct GuiText;
struct Object_12;
struct Object_13;
struct GuiListbox;
struct Object_15;
struct Object_17;
struct OptionRow;
struct MenuPromptScreen;
struct HardwareInfo;
struct MetricsSystem;
struct GuiManager;
struct Object_22;
struct Object_23;
struct InputManager;
struct GuiWidget;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct MainMenuCommandOwner;
struct XenonSystemManager;
struct Object_32;

struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct OptionsSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionsSettings) == 0x4);
struct GameSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameSettings) == 0x4);
struct OptionsScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 listListener;
    s32 widgetListener;
    u8 unknown_10[0x60];
    s32 field_70;
    u8 unknown_74[0x4];
    u8 field_78;
    u8 unknown_79[0x3];
    Ref<GuiWidget> children;
    u8 unknown_80[0x4];
    Ref<GuiListbox> listB;
    Ref<Object_22> list;
    Ref<GuiWidget> guiWidget_8C;
    u8 unknown_90[0x10];
    Ref<Object_26> effectsTest;
    Ref<Object_27> speechTest;
    s32 field_A8;
    u8 unknown_AC[0x18];
    Object_2 field_C4;
    s32 field_D0;
    s32 field_D4;
    OptionsSettings field_D8;
    u8 unknown_DC[0x24];
    float field_100;
    float field_104;
    float field_108;
    u8 unknown_10C[0xC];
    u32 field_118;
    u8 unknown_11C[0x34];
    s32 field_150;
    u8 unknown_154[0x11];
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
    u8 field_252;
    u8 unknown_253[0x1];
    Ref<Object_28> field_254;
    Ref<Object_29> field_258;
    u8 field_25C;
    u8 unknown_25D[0x3];
    float field_260;
    u8 field_264;
    u8 field_265;
    u8 unknown_266[0x6];
    s32 field_26C;
};
static_assert(sizeof(OptionsScreen) == 0x270);
struct ControlBindingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlBindingScreen) == 0x4);
struct InputConfiguration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputConfiguration) == 0x4);
struct Game {
    u8 unknown_0[0x3C];
    InputConfiguration inputConfiguration;
    u8 unknown_40[0x5DF];
    u8 hudOff;
};
static_assert(sizeof(Game) == 0x620);
struct FrontEndManager {
    u8 unknown_0[0x44];
    Ref<ControlLayout> controlLayout_44;
};
static_assert(sizeof(FrontEndManager) == 0x48);
struct ControlLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlLayout) == 0x4);
struct GuiText {
    u32 table;
    u8 unknown_4[0xD4];
    u32 field_D8;
};
static_assert(sizeof(GuiText) == 0xDC);
struct Object_12 {
    u8 unknown_0[0x74];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(Object_12) == 0x78);
struct Object_13 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_15 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_15) == 0x78);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<OptionRow> optionRow_4;
    Ref<OptionRow> optionRow_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct OptionRow {
    u8 unknown_0[0x10];
    String field_10;
    Object_17 field_18;
    String field_28;
    String field_30;
    u8 unknown_38[0x10];
    char field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(OptionRow) == 0x4C);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct HardwareInfo {
    u8 unknown_0[0x4];
    s32 memoryMb2c;
    s32 cpuMhz30;
    s32 cpuName34;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x14];
    char field_34;
    u8 unknown_35[0x3];
};
static_assert(sizeof(HardwareInfo) == 0x38);
struct MetricsSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MetricsSystem) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_22 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_22) == 0x78);
struct Object_23 {
    Ref<Object_2> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct MainMenuCommandOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandOwner) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
