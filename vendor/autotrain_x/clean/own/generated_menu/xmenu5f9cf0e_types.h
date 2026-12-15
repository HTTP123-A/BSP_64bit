// xmenu5f9cf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5f9cf0e {
#pragma pack(push, 1)
struct Object_1;
struct Plane;
struct HudOrderScreen;
struct Object_4;
struct FrontEndManager;
struct Object_6;
struct Object_7;
struct Object_8;
struct SessionMessage;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct HintDefinition;
struct Object_23;
struct HudPauseScreen;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct GuiWidget;
struct HudLimboScreen;
struct Object_32;
struct GuiListbox;
struct WarningManager;

struct Object_1 {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_1) == 0x1C);
struct Plane {
    u8 unknown_0[0x738];
    Ref<Object_29> shipOrders;
};
static_assert(sizeof(Plane) == 0x73C);
struct HudOrderScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> page;
    Ref<Object_8> field_C;
    Ref<Object_8> field_10;
    Ref<Object_8> field_14;
    Ref<Object_8> field_18;
    Ref<Object_8> field_1C;
    Ref<Object_8> field_20;
    Ref<Object_8> field_24;
    Ref<Object_8> field_28;
    Ref<Object_8> field_2C;
    Ref<Object_8> field_30;
    Ref<Object_8> field_34;
    Ref<Object_8> field_38;
    Ref<Object_8> field_3C;
    Ref<Object_8> field_40;
    Ref<Object_8> pages;
    Ref<Object_8> field_48;
    Ref<Object_8> field_4C;
    Ref<Object_8> field_50;
    Ref<Object_8> field_54;
    Ref<Object_8> field_58;
    u8 unknown_5C[0x14];
    float field_70;
    u8 unknown_74[0x8];
    float field_7C;
    u8 field_80;
    u8 unknown_81[0x1];
    u8 field_82;
    u8 unknown_83[0x5];
    s32 field_88;
};
static_assert(sizeof(HudOrderScreen) == 0x8C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
    u8 unknown_3C[0x20];
    Ref<Object_6> field_5C;
    u8 unknown_60[0x84];
    Ref<Object_27> field_E4;
    Ref<HudLimboScreen> hudLimboScreen_E8;
};
static_assert(sizeof(FrontEndManager) == 0xEC);
struct Object_6 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x131];
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_12) == 0x140);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_13> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    s32 field_C;
    u8 unknown_10[0x9];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x4];
    u32 field_54;
    u8 unknown_58[0xC0];
    s32 field_118;
    s32 field_11C;
};
static_assert(sizeof(Object_20) == 0x120);
struct HintDefinition {
    s32 title;
    s32 field_4;
    String type;
    String description;
};
static_assert(sizeof(HintDefinition) == 0x18);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct HudPauseScreen {
    u8 unknown_0[0x8];
    u32 widgetListenerVtable;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Object_24> widgets;
    Ref<Object_32> field_18;
    u8 unknown_1C[0x10];
    Ref<GuiListbox> cheatList;
    u8 unknown_30[0x34];
    Object_23 objectiveList;
};
static_assert(sizeof(HudPauseScreen) == 0x70);
struct Object_24 {
    u32 table;
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x10];
    Ref<Object_24> field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_27) == 0x20);
struct Object_28 {
    u8 unknown_0[0x218C];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Object_28) == 0x2190);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct HudLimboScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudLimboScreen) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
