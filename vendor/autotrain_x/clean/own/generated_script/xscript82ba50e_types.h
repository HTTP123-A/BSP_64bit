// xscript82ba50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript82ba50e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct Object_3;
struct Object_4;
struct Object_5;
struct SettingsRecord30;
struct Object_8;
struct Object_9;
struct Object_10;
struct SettingsKeyedString;
struct Object_12;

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
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SettingsRecord30 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    Ref<Object_8> field_24;
    Ref<Object_9> field_28;
    Ref<Object_10> field_2C;
};
static_assert(sizeof(SettingsRecord30) == 0x30);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct SettingsKeyedString {
    s32 field_0;
    String field_4;
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(SettingsKeyedString) == 0x14);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_12) == 0x14);
#pragma pack(pop)
}
