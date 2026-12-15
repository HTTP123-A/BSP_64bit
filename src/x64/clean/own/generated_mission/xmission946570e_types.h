// xmission946570e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission946570e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct CharacterString;
struct Logic_error_std;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Bad_alloc_std;
struct SpawnManager;
struct Object_17;
struct Object_18;

struct Object_2 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0xB0];
    float field_B0;
};
static_assert(sizeof(Object_3) == 0xB4);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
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
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    Ref<Object_11> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0xB0];
    float field_B0;
};
static_assert(sizeof(Object_11) == 0xB4);
struct Object_12 {
    s32 field_0;
    String field_4;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(SpawnManager) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_18>> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
#pragma pack(pop)
}
