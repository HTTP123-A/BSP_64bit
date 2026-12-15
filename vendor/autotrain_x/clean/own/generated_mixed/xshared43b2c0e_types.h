// xshared43b2c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared43b2c0e {
#pragma pack(push, 1)
struct ScopedByteOverride;
struct Object_2;
struct Object_3;
struct Object_4;
struct CharacterString;
struct Logic_error_std;
struct ContentPackageList;
struct Object_9;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;

struct ScopedByteOverride {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(ScopedByteOverride) == 0x8);
struct Object_2 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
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
struct ContentPackageList {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(ContentPackageList) == 0xC);
struct Object_9 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x1];
    u8 field_12;
    u8 unknown_13[0x1];
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_8 {
    u8 items_0[1];
    u8 unknown_1[0xF];
    u8 items_10[1];
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
#pragma pack(pop)
}
