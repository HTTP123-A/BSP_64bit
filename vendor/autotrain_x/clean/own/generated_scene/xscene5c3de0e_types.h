// xscene5c3de0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene5c3de0e {
#pragma pack(push, 1)
struct MissionTree;
struct Object_2;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct CharacterString;
struct Logic_error_std;
struct Object_14;
struct Bad_alloc_std;
struct Object_16;
struct Object_17;
struct Object_18;
struct MissionRecord;
struct Object_20;
struct MissionProgress;

struct MissionTree {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 groups;
    s32 field_1C;
};
static_assert(sizeof(MissionTree) == 0x20);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x6B4];
    Ref<MissionProgress> missionProgress_6B4;
    String field_6B8;
};
static_assert(sizeof(Object_3) == 0x6C0);
struct Object_5 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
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
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_18> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_16> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct MissionRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionRecord) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<MissionRecord> missionRecord_4;
    Ref<MissionRecord> missionRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct MissionProgress {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionProgress) == 0x4);
#pragma pack(pop)
}
