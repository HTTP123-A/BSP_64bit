// xmenu682150e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu682150e {
#pragma pack(push, 1)
struct Object_2;
struct HudWarningScreen;
struct Object_3;
struct Object_5;
struct Object_6;
struct Unknown;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct GuiWidget;
struct GuiManager;
struct AwardTracker;
struct GuiScroller;
struct Object_16;
struct Object_17;
struct Object_18;
struct SoundSampleCache;

struct Object_2 {
    Ref<Object_3> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudWarningScreen {
    u8 unknown_0[0x18];
    float field_18;
    float field_1C;
    u8 unknown_20[0x4];
    float field_24;
    u8 unknown_28[0x4];
    u8 keepWidgets;
    u8 unknown_2D[0x13];
    Object_2 sounds;
    u8 unknown_48[0x8];
    Ref<GuiWidget> guiWidget_50;
    Ref<GuiWidget> guiWidget_54;
    Ref<GuiWidget> guiWidget_58;
    u8 unknown_5C[0x4];
    Ref<GuiWidget> guiWidget_60;
    Ref<GuiWidget> guiWidget_64;
    Ref<GuiWidget> sign;
    float field_6C;
    Ref<GuiWidget> guiWidget_70;
    u8 unknown_74[0x4];
    float frameSeconds;
};
static_assert(sizeof(HudWarningScreen) == 0x7C);
struct Object_3 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x24];
    u8 items_28[5];
    u8 unknown_2D[0x3];
    Object_6 field_30;
    u8 unknown_38[0x8];
    u32 field_40;
    u8 unknown_44[0xC];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0x14];
    s32 field_74;
};
static_assert(sizeof(Unknown) == 0x78);
struct Object_7 {
    Ref<Object_10> field_0;
    Ref<s32> field_4;
    Ref<Unknown> unknown_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x14];
    s32 field_20;
    float field_24;
    Ref<Object_18> field_28;
    u8 unknown_2C[0x1C];
    u8 dragging;
    u8 unknown_49[0xF];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(GuiScroller) == 0x5C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
