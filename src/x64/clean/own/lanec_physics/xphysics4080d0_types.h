// xphysics4080d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics4080d0 {
#pragma pack(push, 1)
struct Object_2;
struct DYN;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_11;
struct Object_12;
struct Object_10;
struct Object_13;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_15;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_29;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct ConvexObject;
struct StructuredNode;
struct Object_54;
struct Object_55;
struct Object_56;
struct Object_57;
struct Object_58;
struct Object_59;
struct StructuredNodeHandle;
struct Object_61;
struct Object_62;
struct Object_63;
struct Object_64;
struct Object_65;
struct SizedStoragePool;
struct Object_67;
struct Object_68;
struct Object_69;
struct Object_70;
struct Bad_alloc_std;
struct Exception_std;
struct StreamReader;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct DYN {
    u16 field_0;
    u16 field_2;
    Object_2 field_4;
};
static_assert(sizeof(DYN) == 0xC);
struct Object_4 {
    u16 items_0[1];
    u8 unknown_2[0x2];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    u16 field_0;
    u16 field_2;
    Object_4 field_4;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_5 {
    Ref<Object_6> items_0[1];
    u8 unknown_4[0x1FC];
    s32 field_200;
};
static_assert(sizeof(Object_5) == 0x204);
struct Object_6 {
    u8 unknown_0[0x10];
    Ref<Object_6> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    u8 items_0[24];
    u8 unknown_18[0xBE8];
    u16 items_C00[1];
    u8 unknown_C02[0xFE];
    u16 field_D00;
    u8 unknown_D02[0x2];
};
static_assert(sizeof(Object_7) == 0xD04);
struct Object_9 {
    u16 items_0[1];
    u8 unknown_2[0x2];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_8 {
    s32 field_0;
    Object_9 field_4;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_11 {
    s32 field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_10 {
    u8 unknown_0[0x14];
    Object_11 field_14;
    u8 unknown_30[0xBD0];
    u8 items_C00[6];
    u8 unknown_C06[0xFA];
    u16 field_D00;
    u8 unknown_D02[0x2];
};
static_assert(sizeof(Object_10) == 0xD04);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
    Object_16 field_C;
    Object_17 field_18;
    Object_18 field_24;
    u8 unknown_30[0x4];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x4];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    Object_19 field_50;
    u8 unknown_5C[0x4];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    Object_20 field_6C;
    Object_21 field_78;
};
static_assert(sizeof(Object_15) == 0x84);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
    u8 unknown_C[0x19];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_22) == 0x28);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    u8 unknown_C[0x19];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_23) == 0x28);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Object_24> field_4;
    Ref<Object_24> field_8;
    u8 unknown_C[0x1D];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_24) == 0x2C);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_25) == 0x1C);
struct Object_26 {
    Ref<Object_26> field_0;
    Ref<Object_26> field_4;
    Ref<Object_26> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_26) == 0x20);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    u8 unknown_C[0x1D];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_27) == 0x2C);
struct Object_28 {
    Ref<Object_28> field_0;
    Ref<Object_28> field_4;
    Ref<Object_28> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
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
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_36) == 0x10);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    Object_30 field_C;
    Object_31 field_18;
    Object_32 field_24;
    Object_33 field_30;
    Object_34 field_40;
    Object_35 field_50;
    Object_36 field_5C;
    Object_37 field_6C;
    Object_38 field_78;
};
static_assert(sizeof(Object_29) == 0x84);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    u8 unknown_0[0x84];
    u32 field_84;
};
static_assert(sizeof(Object_41) == 0x88);
struct Object_42 {
    Ref<Object_40> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    float field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_43) == 0x28);
struct Object_44 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_44) == 0x24);
struct Object_45 {
    float field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_45) == 0x28);
struct Object_46 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_49) == 0x10);
struct Object_50 {
    Ref<Object_50> field_0;
};
static_assert(sizeof(Object_50) == 0x4);
struct Object_51 {
    Ref<Object_50> field_0;
};
static_assert(sizeof(Object_51) == 0x4);
struct ConvexObject {
    u8 unknown_0[0x8];
    s32 field_8;
    DYN field_C;
    float field_18;
    float field_1C;
};
static_assert(sizeof(ConvexObject) == 0x20);
struct StructuredNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredNode) == 0x4);
struct Object_54 {
    Ref<Object_55> field_0;
    s32 field_4;
    Ref<Object_56> field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_54) == 0x18);
struct Object_55 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_55) == 0x4);
struct Object_56 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_56) == 0x4);
struct Object_57 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_57) == 0x10);
struct Object_58 {
    u8 unknown_0[0x20];
    u32 field_20;
};
static_assert(sizeof(Object_58) == 0x24);
struct Object_59 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_59) == 0x4);
struct StructuredNodeHandle {
    Ref<Object_61> field_0;
};
static_assert(sizeof(StructuredNodeHandle) == 0x4);
struct Object_61 {
    u8 unknown_0[0x8];
    Ref<StreamReader> streamReader_8;
    u8 unknown_C[0x14];
    u32 field_20;
};
static_assert(sizeof(Object_61) == 0x24);
struct Object_62 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_62) == 0x8);
struct Object_63 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_63) == 0x10);
struct Object_64 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_64) == 0x18);
struct Object_65 {
    Ref<Object_62> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_65) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_67 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_67) == 0x8);
struct Object_68 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_68) == 0xC);
struct Object_69 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_69) == 0x8);
struct Object_70 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_70) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct StreamReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamReader) == 0x4);
#pragma pack(pop)
}
