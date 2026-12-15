// xscripta69580_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta69580 {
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
struct Object_17;
struct Object_16;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct Object_21;
struct Object_24;
struct Object_23;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_31;
struct MaterialDiagnosticsRecord;
struct MaterialRecordVector;
struct MaterialDiagnostics;
struct Effect;
struct Object_36;
struct MaterialPass;
struct Material;

struct Object_1 {
    u8 unknown_0[0x7];
    u8 field_7;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_1) == 0x14);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 items_4[1];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x4];
    double field_10;
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    u8 unknown_0[0xC];
    Ref<Object_19> field_C;
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(Object_4) == 0x20);
struct Object_5 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x10];
    Ref<Object_8> field_10;
    u8 unknown_14[0x20];
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Object_7) == 0x38);
struct Object_8 {
    u8 unknown_0[0x40];
    u32 field_40;
    u32 field_44;
};
static_assert(sizeof(Object_8) == 0x48);
struct Object_9 {
    u8 unknown_0[0x8];
    Ref<Object_15> field_8;
    u8 unknown_C[0x4];
    Ref<Object_14> field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    Ref<Object_16> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 field_0;
};
static_assert(sizeof(Object_11) == 0x1);
struct Object_12 {
    double field_0;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0xBC];
    s32 items_BC[2];
};
static_assert(sizeof(Object_14) == 0xC4);
struct Object_15 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_16 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
    Ref<Object_13> field_8;
    s32 field_C;
    u8 items_10[1];
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x7];
    u8 field_7;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_22 {
    s32 field_0;
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_21 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 field_7;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x4];
    Object_22 items_14[1];
};
static_assert(sizeof(Object_21) == 0x18);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<Object_24> field_10;
    Ref<Object_24> field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Object_23 {
    u8 unknown_0[0x10];
    Ref<Object_25> field_10;
    u8 unknown_14[0x54];
    Object_24 field_68;
};
static_assert(sizeof(Object_23) == 0x80);
struct Object_25 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x63];
    Object_24 field_78;
};
static_assert(sizeof(Object_25) == 0x90);
struct Object_26 {
    Ref<Object_28> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    Ref<Object_28> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_31 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x30];
    s32 field_38;
    u8 unknown_3C[0x34];
    s32 field_70;
    u8 unknown_74[0x34];
    s32 field_A8;
};
static_assert(sizeof(Object_31) == 0xAC);
struct MaterialDiagnosticsRecord {
    s32 field_0;
    u8 unknown_4[0x38];
    Object_31 field_3C;
    u8 unknown_E8[0x34];
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
};
static_assert(sizeof(MaterialDiagnosticsRecord) == 0x12C);
struct MaterialRecordVector {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
    Ref<Object_36> field_8;
};
static_assert(sizeof(MaterialRecordVector) == 0xC);
struct MaterialDiagnostics {
    u8 unknown_0[0x681];
    u8 field_681;
    u8 unknown_682[0x2];
    String field_684;
    MaterialRecordVector field_68C;
};
static_assert(sizeof(MaterialDiagnostics) == 0x698);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
struct Object_36 {
    Ref<Effect> effect_0;
    s32 items_4[70];
    String field_11C;
    String field_124;
    u32 field_12C;
};
static_assert(sizeof(Object_36) == 0x130);
struct MaterialPass {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(MaterialPass) == 0x18);
struct Material {
    u8 unknown_0[0x104];
    s32 field_104;
};
static_assert(sizeof(Material) == 0x108);
#pragma pack(pop)
}
