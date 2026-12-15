// xmenu543bb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu543bb0e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct LegacySboString;
struct Object_3;
struct Object_5;
struct Object_7;
struct DebugTextList;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Bad_alloc_std;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct CallbackOwner;
struct HudWeaponGroupArray;
struct HudWeaponGroupEntryA;
struct HudScreen2E;
struct Object_22;
struct Object_23;
struct GuiWidget;
struct GuiManager;
struct HudWeaponGroupEntryB;
struct Object_28;
struct MainMenuCommandOwner;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;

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
struct LegacySboString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LegacySboString) == 0x4);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    LegacySboString field_4;
    u8 unknown_8[0x18];
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_5 {
    u32 field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_5) == 0x28);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct DebugTextList {
    u8 unknown_0[0x4];
    s32 shownRows;
    u8 unknown_8[0x4];
    u32 lines;
    Object_7 lineCount;
    u8 unknown_1C[0x4];
    Ref<Ref<Object_8>> selected;
};
static_assert(sizeof(DebugTextList) == 0x24);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_12) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct HudWeaponGroupArray {
    Ref<HudWeaponGroupEntryB> hudWeaponGroupEntryB_0;
};
static_assert(sizeof(HudWeaponGroupArray) == 0x4);
struct HudWeaponGroupEntryA {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupEntryA) == 0x4);
struct HudScreen2E {
    s32 field_0;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    u8 unknown_C[0x14];
    HudWeaponGroupArray field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    HudWeaponGroupEntryA field_2C;
    u8 unknown_30[0x10];
    s32 field_40;
    u8 unknown_44[0x14];
    Ref<Object_46> field_58;
    u8 unknown_5C[0x78];
    u8 field_D4;
    u8 unknown_D5[0x7];
    Ref<Object_46> field_DC;
    u8 unknown_E0[0x4];
    Ref<s32> field_E4;
    s32 field_E8;
    u8 unknown_EC[0x4];
    Ref<Ref<Object_23>> field_F0;
};
static_assert(sizeof(HudScreen2E) == 0xF4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct HudWeaponGroupEntryB {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(HudWeaponGroupEntryB) == 0x18);
struct Object_28 {
    Ref<Object_29> field_0;
    u32 field_4;
    u8 unknown_8[0x48];
    Ref<Object_29> field_50;
};
static_assert(sizeof(Object_28) == 0x54);
struct MainMenuCommandOwner {
    u8 unknown_0[0x2C];
    Object_28 field_2C;
};
static_assert(sizeof(MainMenuCommandOwner) == 0x80);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x58];
    Ref<Object_32> field_58;
    u8 unknown_5C[0x4];
    Ref<Object_35> field_60;
    u8 unknown_64[0x4];
    Ref<Object_36> field_68;
    Ref<Object_34> field_6C;
    Ref<Object_33> field_70;
};
static_assert(sizeof(Object_30) == 0x74);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3B];
    Object_31 field_40;
};
static_assert(sizeof(Object_32) == 0x44);
struct Object_33 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x63];
    Object_31 field_68;
};
static_assert(sizeof(Object_33) == 0x6C);
struct Object_34 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Object_31 field_C;
};
static_assert(sizeof(Object_34) == 0x10);
struct Object_35 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Object_31 field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Object_36 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    Object_31 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    u8 unknown_0[0x40];
    Ref<Object_38> field_40;
    Ref<Object_38> field_44;
    Ref<Object_38> field_48;
    Ref<Object_38> field_4C;
};
static_assert(sizeof(Object_37) == 0x50);
struct Object_38 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_39> field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0xD8];
    Ref<Object_41> field_D8;
    u8 unknown_DC[0x4];
    Ref<Object_41> field_E0;
    Ref<Object_41> field_E4;
};
static_assert(sizeof(Object_40) == 0xE8);
struct Object_41 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_43> field_C;
};
static_assert(sizeof(Object_41) == 0x10);
struct Object_42 {
    u8 unknown_0[0x40];
    Ref<Object_41> field_40;
    Ref<Object_44> field_44;
    Ref<Object_44> field_48;
};
static_assert(sizeof(Object_42) == 0x4C);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_45> field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
#pragma pack(pop)
}
