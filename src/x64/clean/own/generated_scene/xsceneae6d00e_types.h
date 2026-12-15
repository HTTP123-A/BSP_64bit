// xsceneae6d00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneae6d00e {
#pragma pack(push, 1)
struct FoliageTypeRecord;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Bad_alloc_std;
struct FoliageTypeGroup;
struct Object_9;

struct FoliageTypeRecord {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x3];
    Ref<Object_2> field_34;
};
static_assert(sizeof(FoliageTypeRecord) == 0x38);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<FoliageTypeRecord> foliageTypeRecord_4;
    Ref<FoliageTypeRecord> foliageTypeRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<FoliageTypeRecord> foliageTypeRecord_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    s32 field_0;
    Ref<FoliageTypeRecord> foliageTypeRecord_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<FoliageTypeRecord> foliageTypeRecord_4;
    Ref<FoliageTypeRecord> foliageTypeRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct FoliageTypeGroup {
    s32 field_0;
    s32 field_4;
    Object_5 field_8;
};
static_assert(sizeof(FoliageTypeGroup) == 0x18);
struct Object_9 {
    Ref<Object_2> field_0;
    Ref<FoliageTypeRecord> foliageTypeRecord_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
