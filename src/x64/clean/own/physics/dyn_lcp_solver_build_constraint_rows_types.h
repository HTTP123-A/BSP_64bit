#pragma once
#include "../auto/auto_support.h"

namespace game::physics_dyn_lcp_solver_build_constraint_rows {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;

struct Object_1 {
    Ref<Object_14> field_0;
    s32 field_4;
    Ref<Object_12> items_8[1];
    u8 unknown_C[0xEA5C];
    Ref<Object_4> field_EA68;
    u8 unknown_EA6C[0x10];
    Ref<Object_6> field_EA7C;
    Ref<Object_9> field_EA80;
    Ref<Object_18> field_EA84;
    Ref<Object_16> field_EA88;
    Ref<Object_17> field_EA8C;
    Ref<float> field_EA90;
    Ref<float> field_EA94;
    Ref<Object_15> field_EA98;
    Ref<float> field_EA9C;
    u8 unknown_EAA0[0x4];
    s32 field_EAA4;
    s32 field_EAA8;
};
static_assert(sizeof(Object_1) == 0xEAAC);
struct Object_2 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    Ref<Object_8> field_10;
    float field_14;
    Ref<Object_5> field_18;
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_2) == 0x2C);
struct Object_3 {
    u32 items_0[83];
};
static_assert(sizeof(Object_3) == 0x14C);
struct Object_4 {
    Ref<Ref<Object_11>> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_6 {
    u8 items_0[1];
    u8 unknown_1[0xB];
    u8 items_C[1];
    u8 unknown_D[0xB];
    u8 items_18[1];
    u8 unknown_19[0xB];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_6) == 0x28);
struct Object_8 {
    float field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x8];
    Object_5 field_14;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Object_9 {
    u8 items_0[1];
    u8 unknown_1[0xB];
    u8 items_C[1];
    u8 unknown_D[0xB];
    u8 items_18[1];
    u8 unknown_19[0xB];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_9) == 0x28);
struct Object_11 {
    float field_0;
    float field_4;
    Object_8 field_8;
    u8 unknown_38[0x90];
    s32 field_C8;
    Ref<Object_12> field_CC;
    Ref<Object_12> field_D0;
};
static_assert(sizeof(Object_11) == 0xD4);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x18];
    u8 field_50;
    u8 unknown_51[0x7];
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_12) == 0x60);
struct Object_13 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x38];
    float field_50;
    u8 unknown_54[0xC];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
};
static_assert(sizeof(Object_13) == 0x84);
struct Object_14 {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    u8 unknown_24[0x4];
    float field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_14) == 0x30);
struct Object_15 {
    float items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    float items_0[1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    float items_0[1];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
