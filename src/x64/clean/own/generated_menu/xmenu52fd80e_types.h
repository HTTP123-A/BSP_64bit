// xmenu52fd80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu52fd80e {
#pragma pack(push, 1)
struct Object_2;
struct CreditsScreen;
struct GuiManager;
struct LuaObject;
struct GuiWidget;
struct Object_7;
struct Bad_alloc_std;
struct Exception_std;
struct MenuPromptScreen;
struct Object_11;
struct FrontEndScreen;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct SizedStoragePool;
struct WideString;
struct TextContext;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct MenuPromptRecord;
struct Object_26;
struct Object_28;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<char> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct CreditsScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    Ref<GuiWidget> guiWidget_C;
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    u8 unknown_20[0x4];
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x8];
    u32 field_3C;
    u32 field_40;
    u32 field_44;
    u8 unknown_48[0x4];
    Object_2 field_4C;
};
static_assert(sizeof(CreditsScreen) == 0x5C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    u32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct GuiWidget {
    u8 unknown_0[0x1B4];
    u8 field_1B4;
    u8 unknown_1B5[0x3];
    float field_1B8;
    float field_1BC;
};
static_assert(sizeof(GuiWidget) == 0x1C0);
struct Object_7 {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(Object_7) == 0x40);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x10];
    u32 listener;
    Ref<GuiWidget> page;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> text;
    Ref<GuiWidget> buttonList;
    Ref<GuiWidget> buttons;
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    u8 wanted;
    u8 unknown_3D[0x23];
    u8 slots[72];
    u8 unknown_A8[0x1B0];
    s32 slot;
    u8 field_25C;
    u8 unknown_25D[0x7];
    s32 buttonCount;
    u8 unknown_268[0x1C];
    s32 field_284;
    u8 field_288;
    u8 unknown_289[0x3];
};
static_assert(sizeof(MenuPromptScreen) == 0x28C);
struct Object_11 {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(Object_11) == 0x40);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x36];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(FrontEndScreen) == 0x40);
struct Object_13 {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x17];
    Ref<Object_22> field_54;
};
static_assert(sizeof(Object_13) == 0x58);
struct Object_14 {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(Object_14) == 0x40);
struct Object_15 {
    u8 unknown_0[0x70];
    Ref<Object_17> field_70;
};
static_assert(sizeof(Object_15) == 0x74);
struct Object_16 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
};
static_assert(sizeof(Object_16) == 0x5D8);
struct Object_17 {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(Object_17) == 0xDC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct WideString {
    Ref<SizedStoragePool> length;
    Ref<char> text;
};
static_assert(sizeof(WideString) == 0x8);
struct TextContext {
    u8 unknown_0[0x1A4];
    WideString field_1A4;
    Ref<void> field_1AC;
    Ref<GuiWidget> guiWidget_1B0;
};
static_assert(sizeof(TextContext) == 0x1B4);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    s32 field_0;
    Ref<Object_28> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct MenuPromptRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptRecord) == 0x4);
struct Object_26 {
    Ref<Object_28> field_0;
    Ref<Ref<Object_28>> field_4;
    MenuPromptRecord field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_28>> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
#pragma pack(pop)
}
