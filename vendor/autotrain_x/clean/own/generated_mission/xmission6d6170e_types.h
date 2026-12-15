// xmission6d6170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission6d6170e {
#pragma pack(push, 1)
struct Object_1;
struct Length_error_std;
struct Object_3;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;
struct MarkerManager;
struct Object_18;
struct Object_19;
struct Object_20;

struct Object_1 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    Object_1 field_C;
    u32 field_18;
    u8 unknown_1C[0x9];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    Object_1 field_C;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_5) == 0x24);
struct Object_4 {
    s32 field_0;
    Object_5 field_4;
};
static_assert(sizeof(Object_4) == 0x28);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_5 field_10;
};
static_assert(sizeof(Object_6) == 0x34);
struct Object_7 {
    float field_0;
    u8 unknown_4[0x8];
    Object_5 field_C;
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    Object_5 field_18;
};
static_assert(sizeof(Object_8) == 0x3C);
struct Object_9 {
    s32 field_0;
    Ref<Object_3> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    Ref<Object_3> field_4;
    Ref<Object_1> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u32 field_C;
    Object_14 field_10;
    u8 unknown_18[0x5];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    Ref<Object_12> field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct MarkerManager {
    u8 unknown_0[0x14];
    Object_12 lists;
};
static_assert(sizeof(MarkerManager) == 0x1C);
struct Object_18 {
    Ref<Object_14> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Object_20) == 0x18);
#pragma pack(pop)
}
