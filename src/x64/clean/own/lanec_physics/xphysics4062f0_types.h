// xphysics4062f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics4062f0 {
#pragma pack(push, 1)
struct BoxShape_Dyn;
struct Object_3;
struct Object_4;
struct DYN;
struct Object_5;
struct cPoolAllocator__0BE__0IA;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_12;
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
struct Object_27;
struct Object_28;
struct Object_26;
struct Object_30;
struct Object_29;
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
struct Object_41;
struct Object_42;
struct Object_43;
struct ArchiveWriterRef;
struct Length_error_std;
struct Float;
struct Mat44;
struct Object_48;
struct Object_49;
struct Object_50;

struct BoxShape_Dyn {
    s32 field_0;
};
static_assert(sizeof(BoxShape_Dyn) == 0x4);
struct Object_3 {
    double field_0;
    double field_8;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct DYN {
    Object_4 items_0[2];
    Object_3 field_10;
    double field_20;
    double field_28;
    double field_30;
    u8 unknown_38[0x30];
    s32 field_68;
    u8 unknown_6C[0x4];
    double field_70;
    double field_78;
    double field_80;
    double field_88;
    double field_90;
    double field_98;
};
static_assert(sizeof(DYN) == 0xA0);
struct Object_5 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_5) == 0x18);
struct cPoolAllocator__0BE__0IA {
    u8 unknown_0[0x28];
    Ref<Object_7> field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(cPoolAllocator__0BE__0IA) == 0x38);
struct Object_7 {
    Ref<Object_8> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u32 field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x14];
    Object_9 field_14;
    u8 unknown_30[0xCD0];
    u16 field_D00;
    u8 unknown_D02[0x2];
};
static_assert(sizeof(Object_8) == 0xD04);
struct Object_10 {
    Ref<Object_11> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_13 {
    u8 unknown_0[0xC0];
    Ref<Object_13> field_C0;
    Ref<Object_13> field_C4;
    s32 field_C8;
    u8 unknown_CC[0x30C70];
    s32 field_30D3C;
};
static_assert(sizeof(Object_13) == 0x30D40);
struct Object_12 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_13> field_C;
    u8 unknown_10[0xC8];
    Object_13 field_D8;
};
static_assert(sizeof(Object_12) == 0x30E18);
struct Object_14 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0xC0];
    u32 field_C8;
};
static_assert(sizeof(Object_14) == 0xCC);
struct Object_15 {
    s32 field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    Ref<Object_20> field_0;
    Ref<u16> field_4;
    Ref<u16> field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    Ref<Object_21> field_0;
    Ref<u16> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 items_0[1];
};
static_assert(sizeof(Object_20) == 0x1);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_23> field_C;
    u32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    Ref<void> field_1C;
    u32 field_20;
    u8 unknown_24[0x4];
    Ref<void> field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_22) == 0x34);
struct Object_23 {
    u8 unknown_0[0x3E7C];
    s32 field_3E7C;
};
static_assert(sizeof(Object_23) == 0x3E80);
struct Object_24 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    Ref<s32> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_27 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_26 {
    Object_28 items_0[2];
    Object_27 field_10;
};
static_assert(sizeof(Object_26) == 0x20);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_29 {
    u8 unknown_0[0x4];
    Object_30 field_4;
};
static_assert(sizeof(Object_29) == 0x18);
struct Object_31 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 unknown_C[0x14];
    u32 field_20;
};
static_assert(sizeof(Object_31) == 0x24);
struct Object_32 {
    Ref<Object_34> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    s32 field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    Ref<s32> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    Ref<s32> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    Ref<Object_39> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    s32 field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    Ref<s32> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    Ref<s32> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_42) == 0xC);
struct Object_43 {
    Ref<s32> field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_43) == 0xC);
struct ArchiveWriterRef {
    u8 unknown_0[0x8];
    Ref<Object_50> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct Length_error_std {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Length_error_std) == 0x28);
struct Float {
    float field_0;
};
static_assert(sizeof(Float) == 0x4);
struct Mat44 {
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
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Mat44) == 0x40);
struct Object_48 {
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
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_48) == 0x40);
struct Object_49 {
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
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_49) == 0x40);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
#pragma pack(pop)
}
