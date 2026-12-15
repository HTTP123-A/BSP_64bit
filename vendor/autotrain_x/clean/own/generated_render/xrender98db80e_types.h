// xrender98db80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender98db80e {
#pragma pack(push, 1)
struct Facet_locale_std;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct LegacySboString;
struct Vtable_D1D46C;
struct CharacterString;
struct StdCtypeChar;
struct Object_11;

struct Facet_locale_std {
    s32 field_0;
};
static_assert(sizeof(Facet_locale_std) == 0x4);
struct Object_2 {
    u8 unknown_0[0x24];
    Ref<Ref<Object_3>> field_24;
};
static_assert(sizeof(Object_2) == 0x28);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x20];
    Ref<Ref<Object_5>> field_20;
    u8 unknown_24[0xC];
    Ref<s32> field_30;
};
static_assert(sizeof(Object_4) == 0x34);
struct Object_5 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0xF];
    s32 field_18;
    u32 field_1C;
    u8 unknown_20[0x4];
    u8 field_24;
    u8 unknown_25[0xF];
    s32 field_34;
    u32 field_38;
    u8 unknown_3C[0x4];
    u8 field_40;
    u8 unknown_41[0xF];
    s32 field_50;
    u32 field_54;
    u8 unknown_58[0x4];
    u8 field_5C;
    u8 unknown_5D[0xF];
    s32 field_6C;
    u32 field_70;
};
static_assert(sizeof(Object_6) == 0x74);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Vtable_D1D46C {
    s32 field_0;
    u8 unknown_4[0x8];
    LegacySboString field_C;
};
static_assert(sizeof(Vtable_D1D46C) == 0x28);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
    Vtable_D1D46C field_1C;
};
static_assert(sizeof(CharacterString) == 0x44);
struct StdCtypeChar {
    u32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(StdCtypeChar) == 0x18);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
#pragma pack(pop)
}
