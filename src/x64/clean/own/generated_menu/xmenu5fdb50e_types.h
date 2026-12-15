// xmenu5fdb50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5fdb50e {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct PooledStringList;
struct HudPauseScreen;
struct Object_6;
struct Object_5;
struct Object_7;
struct IdNamePair;
struct HintDefinition;
struct NamedValue;
struct RenderAliasList;
struct Object_13;
struct Object_14;
struct SizedStoragePool;
struct Length_error_std;
struct Object_17;
struct Object_18;
struct CharacterString;
struct Logic_error_std;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct GuiManager;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct HudPauseScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 widgetListenerVtable;
    s32 listListenerVtable;
    u8 unknown_10[0x4];
    s32 widgets;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x44];
    u32 objectiveList;
    Ref<Object_5> objectiveListHead;
    Ref<Object_5> objectiveListSize;
    Ref<Object_5> field_70;
    u8 unknown_74[0x1C];
    GuiScroller field_90;
    u8 unknown_94[0x88];
    Object_3 rowNames;
    PooledStringList stringList;
    s32 stringListSize;
};
static_assert(sizeof(HudPauseScreen) == 0x134);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<u8> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0xEC];
    Object_6 field_EC;
};
static_assert(sizeof(Object_5) == 0xF4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct IdNamePair {
    s32 field_0;
    String field_4;
};
static_assert(sizeof(IdNamePair) == 0xC);
struct HintDefinition {
    s32 title;
    s32 field_4;
    String type;
    String description;
    String luaCommand;
    String alliedTitle;
    String alliedLuaCommand;
    String alliedDescription;
    String japaneseTitle;
    String japaneseLuaCommand;
    String japaneseDescription;
    u8 field_50;
    u8 unknown_51[0x3];
    u32 titleDescList;
    u8 unknown_58[0xBC];
    u8 critical;
    u8 hidden;
    u8 missionSpecific;
    u8 unknown_117[0x1];
    String repeatMode;
    s32 cooldownTime;
    s32 duration;
};
static_assert(sizeof(HintDefinition) == 0x128);
struct NamedValue {
    s32 name;
    s32 value;
    HintDefinition field_8;
};
static_assert(sizeof(NamedValue) == 0x130);
struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(RenderAliasList) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    Ref<RenderAliasList> renderAliasList_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    u32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_17 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
    Ref<String> field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    String field_C;
    u32 field_14;
    u8 unknown_18[0x124];
    u8 field_13C;
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_18) == 0x140);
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
struct Object_21 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x5];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_24 {
    Ref<Object_22> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
#pragma pack(pop)
}
