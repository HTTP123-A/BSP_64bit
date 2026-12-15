// xshared574370_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared574370 {
#pragma pack(push, 1)
struct LoadingScreen;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Bad_alloc_std;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_12;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_21;
struct Object_20;
struct Object_23;
struct Object_22;
struct Object_24;
struct Object_25;
struct Object_26;

struct LoadingScreen {
    u8 unknown_0[0xC];
    u32 page;
};
static_assert(sizeof(LoadingScreen) == 0x10);
struct Object_2 {
    u8 unknown_0[0x8];
    Ref<Object_2> field_8;
    u8 unknown_C[0x291];
    u8 field_29D;
    u8 unknown_29E[0x2];
};
static_assert(sizeof(Object_2) == 0x2A0);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_10 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_11) == 0x20);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_13 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_12) == 0x20);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_15 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_14) == 0x20);
struct Object_16 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_17) == 0x20);
struct Object_18 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_19) == 0x20);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_21 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_23 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_22) == 0x20);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
#pragma pack(pop)
}
