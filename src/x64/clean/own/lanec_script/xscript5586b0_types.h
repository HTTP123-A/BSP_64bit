// xscript5586b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript5586b0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct SizedStoragePool;
struct Bad_alloc_std;
struct Exception_std;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct CharacterString;
struct Logic_error_std;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct StringVector;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;

struct Object_1 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_1) == 0x14);
struct Object_3 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
    u8 unknown_8[0x8];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    Ref<Object_5> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    s32 field_0;
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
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
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    Ref<Object_14> field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    Ref<Object_23> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    String field_4;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x5];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_29) == 0x1C);
struct Object_30 {
    Ref<Object_26> field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct StringVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringVector) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_34) == 0x10);
struct Object_35 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_37) == 0x10);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    Ref<Object_37> field_14;
};
static_assert(sizeof(Object_38) == 0x18);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_42) == 0x10);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_43) == 0x10);
#pragma pack(pop)
}
