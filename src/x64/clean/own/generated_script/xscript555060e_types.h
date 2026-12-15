// xscript555060e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript555060e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Bad_alloc_std;
struct Object_7;
struct Object_6;
struct Object_8;
struct MissionTree;
struct MissionRecord;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_1) == 0x14);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    Ref<Object_6> field_8;
    u8 unknown_C[0x4];
    Object_7 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_8 {
    u8 unknown_0[0x5F0];
    u8 field_5F0;
    u8 unknown_5F1[0x3];
};
static_assert(sizeof(Object_8) == 0x5F4);
struct MissionTree {
    u8 field_0;
    u8 unknown_1[0x3];
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u8 unknown_18[0xC];
    u32 field_24;
    u8 unknown_28[0xC];
    u32 field_34;
    u8 unknown_38[0xC];
    u32 field_44;
    u8 unknown_48[0xC];
    u32 field_54;
    u8 unknown_58[0xC];
    u32 field_64;
    u8 unknown_68[0xC];
    u32 field_74;
    u8 unknown_78[0xC];
    u32 field_84;
    u8 unknown_88[0xC];
    u32 field_94;
    u8 unknown_98[0xC];
    u32 field_A4;
    u8 unknown_A8[0xC];
    u32 field_B4;
    u8 unknown_B8[0xC];
    u32 field_C4;
    u8 unknown_C8[0xC];
    u32 field_D4;
    u8 unknown_D8[0xC];
    u32 field_E4;
    u8 unknown_E8[0xC];
    u32 field_F4;
    u8 unknown_F8[0xC];
    u32 field_104;
    u8 unknown_108[0xC];
    u32 field_114;
    u8 unknown_118[0xC];
    u32 field_124;
    u8 unknown_128[0xC];
    u32 field_134;
    u8 unknown_138[0xC];
    u32 field_144;
};
static_assert(sizeof(MissionTree) == 0x148);
struct MissionRecord {
    u8 unknown_0[0x434];
    u32 field_434;
};
static_assert(sizeof(MissionRecord) == 0x438);
#pragma pack(pop)
}
