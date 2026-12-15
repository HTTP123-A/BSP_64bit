// xscene499700_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene499700 {
#pragma pack(push, 1)
struct PodPointerArray;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct MBombPlatform;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;
struct ReferencePointerRange;
struct ParentList;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Bad_alloc_std;
struct Exception_std;
struct Object_25;
struct LegacySboString;
struct Object_26;
struct Object_27;
struct Plane;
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
struct OceanPtrVector;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;

struct PodPointerArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(PodPointerArray) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<s32> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_4> field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct MBombPlatform {
    u8 unknown_0[0x48];
    Ref<Object_8> field_48;
    u8 unknown_4C[0x3A4];
    Ref<Object_45> field_3F0;
    u8 unknown_3F4[0x4];
    Ref<Object_9> field_3F8;
};
static_assert(sizeof(MBombPlatform) == 0x3FC);
struct Object_8 {
    u8 unknown_0[0x44];
    Ref<Object_8> field_44;
};
static_assert(sizeof(Object_8) == 0x48);
struct Object_9 {
    u8 unknown_0[0x34];
    Ref<Object_46> field_34;
};
static_assert(sizeof(Object_9) == 0x38);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_12 {
    u8 items_0[1];
};
static_assert(sizeof(Object_12) == 0x1);
struct Object_11 {
    u8 unknown_0[0x4];
    Object_12 field_4;
    u8 unknown_5[0xF];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(ReferencePointerRange) == 0x10);
struct ParentList {
    s32 field_0;
    Ref<Object_15> field_4;
    Ref<Object_16> field_8;
};
static_assert(sizeof(ParentList) == 0xC);
struct Object_15 {
    Ref<Object_16> field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_25 {
    s32 field_0;
};
static_assert(sizeof(Object_25) == 0x4);
struct LegacySboString {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    Object_25 field_1C;
    Ref<Object_21> field_20;
};
static_assert(sizeof(LegacySboString) == 0x24);
struct Object_26 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
    Ref<LegacySboString> legacySboString_2C;
    Ref<LegacySboString> legacySboString_30;
    Ref<LegacySboString> legacySboString_34;
    Ref<Object_27> field_38;
};
static_assert(sizeof(Object_26) == 0x3C);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_27) == 0x1C);
struct Plane {
    u8 unknown_0[0x5D];
    u8 dead;
    u8 unknown_5E[0x976];
    Ref<Object_30> squadron;
    u8 unknown_9D8[0xC8];
    float field_AA0;
    u8 unknown_AA4[0x168];
    u8 field_C0C;
    u8 unknown_C0D[0x1DF];
    s32 field_DEC;
};
static_assert(sizeof(Plane) == 0xDF0);
struct Object_29 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x3B0];
    u8 field_3B0;
    u8 unknown_3B1[0x3];
};
static_assert(sizeof(Object_30) == 0x3B4);
struct Object_31 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    Ref<Object_31> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    Ref<Object_31> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    Ref<Object_31> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_35) == 0x18);
struct Object_36 {
    u32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_37) == 0x18);
struct Object_38 {
    Ref<Object_36> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct OceanPtrVector {
    Ref<Object_42> field_0;
    s32 field_4;
};
static_assert(sizeof(OceanPtrVector) == 0x8);
struct Object_42 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    Ref<Object_43> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
#pragma pack(pop)
}
