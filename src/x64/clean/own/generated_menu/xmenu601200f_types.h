// xmenu601200f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu601200f {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct HudPauseScreen;
struct Object_5;
struct Object_8;
struct HintDefinition;
struct PooledStringList;
struct GuiListbox;
struct Object_11;
struct AwardTracker;
struct Object_12;
struct Object_14;
struct GuiWidget;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;

struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct HudPauseScreen {
    u8 unknown_0[0x2C];
    Ref<GuiListbox> cheatList;
    u8 unknown_30[0x8];
    Ref<GuiWidget> guiWidget_38;
    Ref<GuiWidget> guiWidget_3C;
    u8 unknown_40[0x40];
    Ref<GuiWidget> scrollThumb;
    float fullThumbHeight;
    u8 unknown_88[0xC];
    Object_2 thumbSize;
    u8 unknown_9C[0x80];
    Object_3 rowNames;
    Object_4 stringList;
};
static_assert(sizeof(HudPauseScreen) == 0x130);
struct Object_5 {
    Ref<AwardTracker> awardTracker_0;
    Ref<AwardTracker> awardTracker_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_8 {
    Ref<AwardTracker> awardTracker_0;
    Ref<AwardTracker> awardTracker_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct HintDefinition {
    s32 title;
    s32 field_4;
};
static_assert(sizeof(HintDefinition) == 0x8);
struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    Ref<HudPauseScreen> hudPauseScreen_C;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    String field_30;
    Ref<GuiWidget> guiWidget_38;
    String field_3C;
    String field_44;
    String field_4C;
    u8 unknown_54[0x4];
    Ref<AwardTracker> awardTracker_58;
    u8 unknown_5C[0x4];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    String field_70;
    Object_8 field_78;
    Object_8 field_80;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    u32 field_98;
    u8 unknown_9C[0x4];
    HintDefinition field_A0;
    u8 unknown_A8[0x18];
    HintDefinition field_C0;
    u8 unknown_C8[0x10];
    HintDefinition field_D8;
};
static_assert(sizeof(PooledStringList) == 0xE0);
struct GuiListbox {
    u8 unknown_0[0x154];
    s32 itemCount;
};
static_assert(sizeof(GuiListbox) == 0x158);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct AwardTracker {
    Ref<AwardTracker> vtable;
    Ref<AwardTracker> blocks;
    HintDefinition blockCount;
};
static_assert(sizeof(AwardTracker) == 0x10);
struct Object_12 {
    u8 unknown_0[0x30];
    u32 field_30;
    u8 unknown_34[0x48];
    AwardTracker field_7C;
    u8 unknown_8C[0x8];
    AwardTracker field_94;
    u8 unknown_A4[0x4];
};
static_assert(sizeof(Object_12) == 0xA8);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct GuiWidget {
    u8 unknown_0[0x30];
    float hitOffset;
    float field_34;
    u8 unknown_38[0xC4];
    u8 field_FC;
    u8 unknown_FD[0xF3];
    u8 field_1F0;
    u8 unknown_1F1[0x3];
};
static_assert(sizeof(GuiWidget) == 0x1F4);
struct Object_16 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_16) == 0x2C);
struct Object_17 {
    u8 unknown_0[0x18CC];
    Ref<Object_16> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_17) == 0x18F0);
struct Object_18 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_19> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
#pragma pack(pop)
}
