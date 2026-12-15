// xnetwork568cb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork568cb0e {
#pragma pack(push, 1)
struct Object_1;
struct SessionSearchResult;
struct Object_3;
struct Object_5;
struct MultiSessionBrowserScreen;
struct Object_6;
struct Object_7;
struct Singleton00F8894C;
struct Object_9;
struct Object_11;
struct Object_10;
struct SessionRecord;
struct Object_14;
struct Object_13;
struct Object_16;
struct Object_15;
struct GuiListbox;
struct InputManager;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_23;
struct Object_22;
struct GuiScroller;
struct GuiWidget;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct MultiMenu;
struct Object_32;

struct Object_1 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_1) == 0x1FE8);
struct SessionSearchResult {
    s32 sessionId04;
    s32 field_4;
    s32 key0c;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 hostAddress1c;
    u32 field_1C;
    u8 unknown_20[0x20];
    u32 field_40;
    u8 unknown_44[0x24];
    u32 field_68;
};
static_assert(sizeof(SessionSearchResult) == 0x6C);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
    u8 unknown_20[0x20];
    u32 field_40;
    u8 unknown_44[0x24];
    u32 field_68;
};
static_assert(sizeof(Object_3) == 0x6C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x2C];
    Ref<Object_7> field_2C;
    Ref<GuiListbox> sessionTab;
    u8 unknown_34[0x8];
    Ref<Object_28> field_3C;
    Ref<Object_29> field_40;
    u8 unknown_44[0x8];
    Ref<Object_30> field_4C;
    u8 field_50;
    u8 field_51;
    u8 unknown_52[0x24E];
    Object_5 field_2A0;
    u8 unknown_2AC[0x18];
    s32 field_2C4;
    s32 field_2C8;
    s32 field_2CC;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2D0);
struct Object_6 {
    u8 unknown_0[0x98];
    u64 field_98;
};
static_assert(sizeof(Object_6) == 0xA0);
struct Object_7 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_7) == 0x88);
struct Singleton00F8894C {
    s32 field_0;
};
static_assert(sizeof(Singleton00F8894C) == 0x4);
struct Object_9 {
    Ref<Object_10> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_11 {
    Ref<Object_11> field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    Object_11 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_10) == 0x1C);
struct SessionRecord {
    s32 kind04;
};
static_assert(sizeof(SessionRecord) == 0x4);
struct Object_14 {
    Ref<Object_14> field_0;
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_13 {
    u8 unknown_0[0xC];
    Object_14 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    u32 field_34;
    u8 unknown_38[0x1C];
    u32 field_54;
};
static_assert(sizeof(Object_13) == 0x58);
struct Object_16 {
    Ref<Object_16> field_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_15 {
    u8 unknown_0[0xC];
    Object_16 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    u32 field_34;
    u8 unknown_38[0x1C];
    u32 field_54;
};
static_assert(sizeof(Object_15) == 0x58);
struct GuiListbox {
    u8 unknown_0[0x104];
    s32 rowCount;
};
static_assert(sizeof(GuiListbox) == 0x108);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_19 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_23 {
    u16 items_0[1];
};
static_assert(sizeof(Object_23) == 0x2);
struct Object_22 {
    u8 unknown_0[0x4];
    Object_23 field_4;
    u8 unknown_6[0xE];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_22) == 0x1C);
struct GuiScroller {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x24];
    u8 dragging;
    u8 unknown_49[0x3];
};
static_assert(sizeof(GuiScroller) == 0x4C);
struct GuiWidget {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
};
static_assert(sizeof(GuiWidget) == 0x20);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
