// xaia27250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia27250e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Bad_alloc_std;
struct Object_17;
struct Object_16;
struct Object_15;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct TickRegistration;
struct AiController;
struct Ai;
struct Object_27;
struct Object_28;

struct Object_1 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    float field_30;
};
static_assert(sizeof(Object_1) == 0x34);
struct Object_2 {
    u8 items_0[20];
    u32 field_14;
    u8 unknown_18[0xC];
    float field_24;
};
static_assert(sizeof(Object_2) == 0x28);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x8];
    u32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    Ref<Object_3> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x8];
    u32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_9) == 0x20);
struct Object_10 {
    Ref<Object_7> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32 field_20;
    u8 unknown_24[0xC];
    float field_30;
};
static_assert(sizeof(Object_12) == 0x34);
struct Object_13 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x8];
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
    Ref<Object_11> field_38;
};
static_assert(sizeof(Object_13) == 0x3C);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_17 {
    u8 unknown_0[0x1];
    u8 field_1;
};
static_assert(sizeof(Object_17) == 0x2);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    Object_17 field_C;
    u8 unknown_E[0x2];
    s32 field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    float field_20;
    u8 unknown_24[0x4];
    Ref<Object_19> field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
struct Object_15 {
    Ref<Object_15> field_0;
    u8 unknown_4[0x4];
    Ref<Object_15> field_8;
    u8 unknown_C[0x18];
    Object_16 field_24;
};
static_assert(sizeof(Object_15) == 0x54);
struct Object_18 {
    u8 unknown_0[0x8];
    s32 field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    Ref<Object_11> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1D];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_22) == 0x34);
struct Object_23 {
    Ref<Object_21> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct TickRegistration {
    s32 field_0;
};
static_assert(sizeof(TickRegistration) == 0x4);
struct AiController {
    s32 vtable;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    TickRegistration field_170;
    u8 unknown_174[0x30];
    s32 field_1A4;
};
static_assert(sizeof(AiController) == 0x1A8);
struct Ai {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x7];
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 field_1D;
    u8 field_1E;
    u8 unknown_1F[0x1];
};
static_assert(sizeof(Ai) == 0x20);
struct Object_27 {
    u8 items_0[32];
};
static_assert(sizeof(Object_27) == 0x20);
struct Object_28 {
    u8 items_0[32];
};
static_assert(sizeof(Object_28) == 0x20);
#pragma pack(pop)
}
