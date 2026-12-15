// xmenu549590_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu549590 {
#pragma pack(push, 1)
struct PointerSlot;
struct HudHintsScreen;
struct Object_3;
struct GuiRect;
struct Object_5;
struct Color;
struct Object_7;
struct Object_8;
struct HudLimboScreen;
struct SessionSearchResult;
struct Object_11;
struct Object_12;
struct Math;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_27;
struct Object_26;
struct Object_29;
struct Object_28;

struct PointerSlot {
    s32 field_0;
};
static_assert(sizeof(PointerSlot) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x1C];
    u32 page;
};
static_assert(sizeof(HudHintsScreen) == 0x20);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct GuiRect {
    float rect;
    float y;
};
static_assert(sizeof(GuiRect) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Color {
    s32 field_0;
};
static_assert(sizeof(Color) == 0x4);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct HudLimboScreen {
    u8 unknown_0[0x8];
    u32 page;
};
static_assert(sizeof(HudLimboScreen) == 0xC);
struct SessionSearchResult {
    s32 sessionId04;
};
static_assert(sizeof(SessionSearchResult) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_14 {
    Ref<Object_15> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_16> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_18> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    Ref<Object_20> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_22> field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    Ref<Object_22> field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
    s32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_25) == 0x18);
struct Object_27 {
    u8 items_0[2];
};
static_assert(sizeof(Object_27) == 0x2);
struct Object_26 {
    u8 unknown_0[0x4];
    Object_27 field_4;
    u8 unknown_6[0x12];
    u32 field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_29 {
    u8 items_0[1];
};
static_assert(sizeof(Object_29) == 0x1);
struct Object_28 {
    u8 unknown_0[0x4];
    Object_29 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_28) == 0x1C);
#pragma pack(pop)
}
