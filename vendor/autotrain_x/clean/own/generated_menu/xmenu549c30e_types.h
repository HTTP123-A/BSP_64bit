// xmenu549c30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu549c30e {
#pragma pack(push, 1)
struct CallbackOwner;
struct Object_3;
struct MainMenuCommandOwner;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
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
struct Object_21;
struct GuiManager;
struct CharacterString;
struct Logic_error_std;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Bad_alloc_std;
struct Object_31;

struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_3 {
    Ref<Object_4> field_0;
    u32 field_4;
    u8 unknown_8[0x48];
    Ref<Object_4> field_50;
};
static_assert(sizeof(Object_3) == 0x54);
struct MainMenuCommandOwner {
    s32 field_0;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    Object_3 field_2C;
};
static_assert(sizeof(MainMenuCommandOwner) == 0x80);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x58];
    Ref<Object_7> field_58;
    u8 unknown_5C[0x4];
    Ref<Object_10> field_60;
    u8 unknown_64[0x4];
    Ref<Object_11> field_68;
    Ref<Object_9> field_6C;
    Ref<Object_8> field_70;
};
static_assert(sizeof(Object_5) == 0x74);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3B];
    Object_6 field_40;
};
static_assert(sizeof(Object_7) == 0x44);
struct Object_8 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x63];
    Object_6 field_68;
};
static_assert(sizeof(Object_8) == 0x6C);
struct Object_9 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Object_6 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Object_6 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    Object_6 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x40];
    Ref<Object_13> field_40;
    Ref<Object_13> field_44;
    Ref<Object_13> field_48;
    Ref<Object_13> field_4C;
};
static_assert(sizeof(Object_12) == 0x50);
struct Object_13 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_14> field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_18> field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0x40];
    Ref<Object_15> field_40;
    Ref<Object_15> field_44;
    Ref<Object_15> field_48;
};
static_assert(sizeof(Object_16) == 0x4C);
struct Object_17 {
    u8 unknown_0[0xD8];
    Ref<Object_15> field_D8;
    u8 unknown_DC[0x4];
    Ref<Object_15> field_E0;
    Ref<Object_15> field_E4;
};
static_assert(sizeof(Object_17) == 0xE8);
struct Object_18 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    Ref<Object_31> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 field_0;
};
static_assert(sizeof(Object_21) == 0x1);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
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
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    Ref<Object_20> field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    Ref<Object_28> field_0;
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    Ref<Object_28> field_0;
};
static_assert(sizeof(Object_29) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
#pragma pack(pop)
}
