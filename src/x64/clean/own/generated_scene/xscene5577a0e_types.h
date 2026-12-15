// xscene5577a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene5577a0e {
#pragma pack(push, 1)
struct Object_2;
struct Bad_alloc_std;
struct Out_of_range_std;
struct Object_5;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct LoadingProgress;
struct MissionTree;
struct Object_21;
struct Object_20;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_5 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    String field_C;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
    u8 field_28;
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_6) == 0x2C);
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
struct Object_9 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct LoadingProgress {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LoadingProgress) == 0x4);
struct MissionTree {
    u8 unknown_0[0x18];
    Ref<Object_20> groups;
};
static_assert(sizeof(MissionTree) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_20 {
    u8 unknown_0[0xF4];
    Object_21 field_F4;
};
static_assert(sizeof(Object_20) == 0x100);
#pragma pack(pop)
}
