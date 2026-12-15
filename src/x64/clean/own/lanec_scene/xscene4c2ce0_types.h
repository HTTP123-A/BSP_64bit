// xscene4c2ce0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4c2ce0 {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_5;
struct Object_4;
struct Object_3;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct CharacterString;
struct Logic_error_std;
struct Object_16;
struct Object_15;
struct Object_17;
struct SceneLinkList;
struct Object_19;
struct Object_20;
struct Object_21;
struct Out_of_range_std;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_27;
struct Object_26;
struct Object_28;
struct DebugFeatureRecordArray;
struct Object_30;
struct SizedStoragePool;
struct Object_33;
struct DebugFeatureOwner;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct BSP;
struct Object_40;
struct Object_41;

struct Object_2 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_1 {
    u8 field_0;
    Object_2 field_1;
    u8 field_5;
    u8 field_6;
    u8 field_7;
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    u32 field_10;
};
static_assert(sizeof(Object_1) == 0x14);
struct Object_5 {
    u32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_4 {
    u8 unknown_0[0xC];
    Object_5 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_3 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x7];
    Object_4 field_C;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x8C];
    u32 field_8C;
    u8 unknown_90[0x3FC];
    u16 field_48C;
    u8 unknown_48E[0x4F2];
    u32 field_980;
    u8 unknown_984[0xF0];
    u32 field_A74;
    u8 unknown_A78[0x98];
    Ref<void> field_B10;
    u8 unknown_B14[0x4];
    s32 field_B18;
    Ref<void> field_B1C;
    u8 unknown_B20[0x4];
    s32 field_B24;
    Ref<void> field_B28;
    u8 unknown_B2C[0x4];
    s32 field_B30;
    u8 unknown_B34[0xB64];
    s32 field_1698;
    u8 unknown_169C[0x4];
    s32 field_16A0;
    s32 field_16A4;
    s32 field_16A8;
    s32 field_16AC;
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_6) == 0x16B8);
struct Object_7 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x1694];
    s32 field_16AC;
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_10) == 0x16B8);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x1694];
    s32 field_16AC;
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_11) == 0x16B8);
struct Object_12 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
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
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    u8 unknown_C[0x4];
    Object_16 field_10;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_15) == 0x24);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct SceneLinkList {
    s32 field_0;
    Ref<Object_19> field_4;
    Ref<Object_20> field_8;
};
static_assert(sizeof(SceneLinkList) == 0xC);
struct Object_19 {
    Ref<Object_20> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_21> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_21) == 0x24);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_23 {
    s32 field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_27 field_10;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_28 {
    Ref<Object_28> field_0;
    u8 unknown_4[0x4];
    Ref<Object_28> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_28) == 0x24);
struct DebugFeatureRecordArray {
    Ref<Object_30> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(DebugFeatureRecordArray) == 0xC);
struct Object_30 {
    u8 items_0[136];
};
static_assert(sizeof(Object_30) == 0x88);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct DebugFeatureOwner {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    String field_10;
    DebugFeatureRecordArray field_18;
};
static_assert(sizeof(DebugFeatureOwner) == 0x24);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    Ref<Object_35> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    Ref<Object_37> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct BSP {
    u8 unknown_0[0x4];
    s32 order;
};
static_assert(sizeof(BSP) == 0x8);
struct Object_40 {
    Ref<BSP> bsp_0;
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    Ref<BSP> bsp_0;
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
#pragma pack(pop)
}
