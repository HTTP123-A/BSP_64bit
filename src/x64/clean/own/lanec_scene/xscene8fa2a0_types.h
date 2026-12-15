// xscene8fa2a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8fa2a0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Bad_alloc_std;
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
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Vtable_D65570;
struct Object_20;
struct Object_21;
struct Object_22;

struct Object_1 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_10> field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Vtable_D65570 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    s32 field_C;
    u32 field_10;
    u32 field_14;
    s32 field_18;
    Ref<Object_20> field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u16 field_30;
    u16 field_32;
};
static_assert(sizeof(Vtable_D65570) == 0x34);
struct Object_20 {
    Ref<Vtable_D65570> vtable_D65570_0;
    s32 field_4;
    Ref<Object_21> field_8;
    s32 field_C;
    Ref<Object_21> field_10;
    u32 field_14;
    s32 field_18;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    Ref<Object_22> field_3C;
    u8 unknown_40[0x4];
    s32 field_44;
    u32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x10];
    s32 field_64;
    u8 unknown_68[0x4];
    s32 field_6C;
    u8 unknown_70[0xC];
    s32 field_7C;
    s32 field_80;
    u8 unknown_84[0x160C];
    Ref<void> field_1690;
    u32 field_1694;
    u8 unknown_1698[0x4];
    Ref<void> field_169C;
};
static_assert(sizeof(Object_20) == 0x16A0);
struct Object_21 {
    u8 items_0[2];
};
static_assert(sizeof(Object_21) == 0x2);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
