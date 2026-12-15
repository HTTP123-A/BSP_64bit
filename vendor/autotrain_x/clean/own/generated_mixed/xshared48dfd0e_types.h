// xshared48dfd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared48dfd0e {
#pragma pack(push, 1)
struct PodPointerArray;
struct Unknown;
struct Object_3;
struct NamedBuffer;
struct EnumTable;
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
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct SoldierType;

struct PodPointerArray {
    Ref<Ref<Object_3>> data;
};
static_assert(sizeof(PodPointerArray) == 0x4);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x44];
    PodPointerArray field_48;
    s32 field_4C;
    u8 unknown_50[0x64];
    u32 field_B4;
};
static_assert(sizeof(Unknown) == 0xB8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct NamedBuffer {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(NamedBuffer) == 0x14);
struct EnumTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumTable) == 0x4);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u32 field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_12> field_0;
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
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_18) == 0x18);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    Ref<Object_25> field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_32) == 0x10);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_36) == 0x10);
struct Object_37 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    Ref<Object_12> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_41) == 0x10);
struct Object_42 {
    u8 unknown_0[0x4];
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
struct SoldierType {
    u8 unknown_0[0x3C];
    Object_40 field_3C;
    Object_41 field_4C;
    Object_42 field_5C;
    Object_43 field_6C;
};
static_assert(sizeof(SoldierType) == 0x7C);
#pragma pack(pop)
}
