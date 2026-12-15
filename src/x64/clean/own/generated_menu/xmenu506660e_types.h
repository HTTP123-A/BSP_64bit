// xmenu506660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu506660e {
#pragma pack(push, 1)
struct Simple3dScene;
struct GuiScroller;
struct TacticalLibraryScreen;
struct Object_4;
struct Object_6;
struct GuiWidget;
struct Object_8;
struct Object_9;
struct Object_10;
struct TacticalLibraryEntry;
struct Bad_alloc_std;
struct AwardRecord;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct GuiListbox;
struct RenderResources;
struct LuaGlobals;

struct Simple3dScene {
    s32 field_0;
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct TacticalLibraryScreen {
    s32 w;
    u8 unknown_4[0x4];
    Simple3dScene handle;
    u8 unknown_C[0x58];
    s32 field_64;
    s32 widgetHandler;
    s32 models;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    s32 viewMode;
    u8 unknown_94[0x24];
    Ref<GuiListbox> listbox;
    u8 unknown_BC[0x8];
    s32 field_C4;
    u8 unknown_C8[0x4];
    GuiScroller scroller;
    u8 unknown_D0[0x58];
    Ref<GuiWidget> guiWidget_128;
    Ref<GuiWidget> guiWidget_12C;
    Ref<GuiWidget> guiWidget_130;
    u8 unknown_134[0x1E4];
    u32 field_318;
    u8 unknown_31C[0x24];
    u32 field_340;
    u8 unknown_344[0x14];
    u32 field_358;
    u8 unknown_35C[0x64];
    s32 field_3C0;
    u8 unknown_3C4[0x4];
    s32 field_3C8;
    s32 field_3CC;
    s32 field_3D0;
    u8 unknown_3D4[0x4];
    Ref<Object_19> field_3D8;
    s32 field_3DC;
    s32 field_3E0;
    u8 unknown_3E4[0x4];
    s32 field_3E8;
    s32 field_3EC;
    s32 field_3F0;
    u8 unknown_3F4[0x4];
    s32 field_3F8;
    s32 field_3FC;
    s32 field_400;
    u8 unknown_404[0x4];
    s32 field_408;
    s32 field_40C;
    s32 field_410;
    u8 unknown_414[0x4];
    s32 field_418;
    s32 field_41C;
    s32 field_420;
    u8 unknown_424[0x4];
    s32 field_428;
    s32 field_42C;
    s32 field_430;
    s32 field_434;
    float field_438;
    u8 unknown_43C[0xC];
    s32 field_448;
    s32 field_44C;
    s32 field_450;
    u8 unknown_454[0xC];
    Ref<Object_6> field_460;
    s32 field_464;
    s32 field_468;
    u8 unknown_46C[0x4];
    s32 field_470;
    s32 field_474;
    s32 field_478;
    u8 unknown_47C[0x4];
    s32 field_480;
    s32 field_484;
    s32 field_488;
    u8 unknown_48C[0x8];
    s32 field_494;
    s32 field_498;
    s32 field_49C;
    u8 unknown_4A0[0x4];
    s32 field_4A4;
    s32 field_4A8;
    s32 field_4AC;
    u8 unknown_4B0[0x4];
    s32 field_4B4;
    s32 field_4B8;
    s32 field_4BC;
    u8 unknown_4C0[0xC];
    u8 field_4CC;
    u8 unknown_4CD[0x3B];
    s32 field_508;
    s32 field_50C;
    s32 field_510;
    u8 unknown_514[0x8];
    s32 field_51C;
    s32 field_520;
    s32 field_524;
    u8 unknown_528[0x78];
    s32 field_5A0;
    s32 field_5A4;
    s32 field_5A8;
    u8 unknown_5AC[0x18];
    s32 field_5C4;
    s32 field_5C8;
    s32 field_5CC;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5D0);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    String field_C;
    float field_14;
    float field_18;
    float field_1C;
    u32 field_20;
    u8 unknown_24[0x8];
    u32 field_2C;
    Ref<s32> field_30;
    s32 field_34;
    s32 field_38;
    u32 field_3C;
    Ref<s32> field_40;
    s32 field_44;
    s32 field_48;
    u32 field_4C;
    Ref<s32> field_50;
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Object_4) == 0x5C);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    s32 field_0;
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct TacticalLibraryEntry {
    u8 unknown_0[0x6C];
    u8 field_6C;
    u8 unknown_6D[0x3];
    Ref<Object_10> field_70;
};
static_assert(sizeof(TacticalLibraryEntry) == 0x74);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct AwardRecord {
    s32 text00;
    s32 field_4;
    Object_8 field_8;
    String field_14;
    String field_1C;
    u8 field_24;
    u8 unknown_25[0x17];
    s32 field_3C;
    s32 field_40;
    u32 values;
};
static_assert(sizeof(AwardRecord) == 0x48);
struct Object_14 {
    Ref<Object_18> field_0;
    Ref<Object_17> field_4;
    u8 unknown_8[0x4];
    Ref<Object_17> field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x6F4];
    Ref<Object_17> field_6F4;
};
static_assert(sizeof(Object_15) == 0x6F8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x45];
    u8 items_45[1];
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_19) == 0x48);
struct Object_20 {
    Ref<Object_10> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct RenderResources {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderResources) == 0x4);
struct LuaGlobals {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaGlobals) == 0x4);
#pragma pack(pop)
}
