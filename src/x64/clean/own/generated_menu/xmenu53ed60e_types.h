// xmenu53ed60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu53ed60e {
#pragma pack(push, 1)
struct Object_1;
struct FreeCameraEffectRecord;
struct Bad_alloc_std;
struct CallbackOwner;
struct HudFreeCameraScreen;
struct GuiManager;
struct Object_7;
struct Object_8;
struct GuiWidget;
struct Object_11;
struct DebugTextList;
struct GuiText;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct MainMenuTextLayout;
struct LegacySboString;
struct Object_20;
struct Object_22;
struct Object_23;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<FreeCameraEffectRecord> freeCameraEffectRecord_4;
    Ref<FreeCameraEffectRecord> freeCameraEffectRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct FreeCameraEffectRecord {
    u8 items_0[96];
};
static_assert(sizeof(FreeCameraEffectRecord) == 0x60);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct HudFreeCameraScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    Ref<GuiWidget> guiWidget_1C;
    Ref<Object_11> field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0x8];
    float field_54;
    float field_58;
    float field_5C;
    Ref<Object_8> field_60;
};
static_assert(sizeof(HudFreeCameraScreen) == 0x64);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_7 {
    Ref<Object_1> field_0;
    Ref<void> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 field_0;
    u8 unknown_1[0x1B];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_8) == 0x20);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct DebugTextList {
    u8 unknown_0[0x4];
    s32 shownRows;
    u8 unknown_8[0x4];
    Ref<Object_15> lines;
    s32 lineCount;
    u8 unknown_14[0x4];
    Ref<Object_23> field_18;
    u8 unknown_1C[0x4];
    Ref<Object_14> selected;
    s32 firstShown;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    u32 field_30;
    u8 unknown_34[0xC];
    u32 field_40;
};
static_assert(sizeof(DebugTextList) == 0x44);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_14 {
    Ref<GuiText> guiText_0[1];
    Ref<Object_16> items_4[1];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_18) == 0x8);
struct MainMenuTextLayout {
    u8 unknown_0[0x4];
    s32 group08;
    Ref<GuiWidget> text0c;
    Ref<Object_11> field_C;
    u8 unknown_10[0x10];
    s32 field_20;
    u8 color38;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 color48;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(MainMenuTextLayout) == 0x58);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_20 {
    u8 field_0;
    u8 unknown_1[0x3];
    LegacySboString field_4;
    s32 field_20;
};
static_assert(sizeof(Object_20) == 0x24);
struct Object_22 {
    u8 field_0;
    u8 unknown_1[0x3];
    u32 field_4;
    u8 unknown_8[0x18];
    s32 field_20;
};
static_assert(sizeof(Object_22) == 0x24);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
