// xscripta6aa60_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta6aa60 {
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
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_20;
struct Object_19;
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
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_37;
struct Object_36;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;

struct Object_1 {
    u8 items_0[8];
    double field_8;
    u8 unknown_10[0x8];
    s32 field_18;
    Ref<Object_3> field_1C;
    Ref<Object_5> field_20;
    Ref<Object_1> field_24;
    s32 field_28;
    s32 field_2C;
    Ref<Object_2> field_30;
    s32 field_34;
};
static_assert(sizeof(Object_1) == 0x38);
struct Object_2 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x1];
    Ref<Object_3> field_8;
    s32 field_C;
    Ref<Object_14> field_10;
    Ref<Object_6> field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4C];
    Ref<Object_13> field_70;
    s32 field_74;
};
static_assert(sizeof(Object_2) == 0x78);
struct Object_3 {
    u8 unknown_0[0x1];
    u8 field_1;
    Object_1 field_2;
    u8 unknown_3A[0x2];
};
static_assert(sizeof(Object_3) == 0x3C);
struct Object_4 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 field_0;
    u8 unknown_1[0x3];
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    Ref<Object_9> field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<s32> field_14;
    u8 unknown_18[0x8];
    s32 field_20;
};
static_assert(sizeof(Object_9) == 0x24);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x3C];
    s32 field_44;
};
static_assert(sizeof(Object_13) == 0x48);
struct Object_14 {
    u8 unknown_0[0x34];
    u32 field_34;
    u8 unknown_38[0x20];
    s32 field_58;
};
static_assert(sizeof(Object_14) == 0x5C);
struct Object_15 {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u32 items_0[1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u32 items_0[1];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x8];
    Ref<Object_22> field_8;
    Ref<Object_19> field_C;
    Ref<Ref<Object_21>> field_10;
    u8 unknown_14[0x8];
    Ref<s32> field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x10];
    u8 field_48;
    u8 unknown_49[0x1];
    u8 field_4A;
    u8 field_4B;
};
static_assert(sizeof(Object_18) == 0x4C);
struct Object_20 {
    u32 field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_19 {
    Object_20 items_0[1];
    u32 items_4[1];
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_21 {
    u8 unknown_0[0x48];
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Object_21) == 0x4C);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0xD58DDC];
    u8 field_D58DDC;
    u8 unknown_D58DDD[0x3];
};
static_assert(sizeof(Object_23) == 0xD58DE0);
struct Object_24 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x14];
    Ref<Object_26> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    Ref<Object_28> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    Ref<Object_18> field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_29 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    u8 unknown_0[0xC];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    Ref<Object_30> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_31) == 0x14);
struct Object_32 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    u8 unknown_0[0xD583B0];
    u8 field_D583B0;
    u8 unknown_D583B1[0x3];
};
static_assert(sizeof(Object_34) == 0xD583B4);
struct Object_35 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 field_6;
    u8 field_7;
    s32 field_8;
    Ref<Object_36> field_C;
    u32 field_10;
    Ref<Object_40> field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
};
static_assert(sizeof(Object_35) == 0x20);
struct Object_37 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_36 {
    u8 items_0[1];
};
static_assert(sizeof(Object_36) == 0x1);
struct Object_38 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_38) == 0x20);
struct Object_39 {
    double field_0;
    s32 field_8;
    Ref<Object_40> field_C;
    u32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_39) == 0x28);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    Object_39 field_10;
};
static_assert(sizeof(Object_40) == 0x38);
struct Object_41 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_42) == 0x20);
struct Object_43 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_43) == 0x14);
#pragma pack(pop)
}
