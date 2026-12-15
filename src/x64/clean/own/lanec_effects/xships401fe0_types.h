// xships401fe0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships401fe0 {
#pragma pack(push, 1)
struct CloudPuff;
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
struct Bad_alloc_std;
struct LightningStrandVector;
struct Object_14;
struct Mat33;
struct Object_16;
struct Dyn;
struct Object_18;
struct Object_19;
struct SAPRadixBroadPhaseManager_Dyn;
struct Object_21;
struct SAPBroadPhaseManager_Dyn;
struct DYN;
struct Object_25;
struct Object_26;
struct Object_24;
struct Object_27;
struct Object_28;
struct TriangleShape_Dyn;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct TerrainShape_Dyn;
struct SphereShape_Dyn;
struct Shape_Dyn;
struct CylinderShape_Dyn;

struct CloudPuff {
    u8 unknown_0[0x34];
    float field_34;
};
static_assert(sizeof(CloudPuff) == 0x38);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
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
static_assert(sizeof(Object_3) == 0x20);
struct Object_4 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u32 field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    u32 field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct LightningStrandVector {
    Ref<Object_14> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LightningStrandVector) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Mat33 {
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
static_assert(sizeof(Mat33) == 0x24);
struct Object_16 {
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
static_assert(sizeof(Object_16) == 0x24);
struct Dyn {
    u8 unknown_0[0x8];
    Ref<Object_19> field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Dyn) == 0x18);
struct Object_18 {
    Ref<Object_19> field_0;
    u8 unknown_4[0xEA68];
    s32 field_EA6C;
    s32 field_EA70;
    s32 field_EA74;
    s32 field_EA78;
};
static_assert(sizeof(Object_18) == 0xEA7C);
struct Object_19 {
    u8 unknown_0[0x44C];
    s32 field_44C;
};
static_assert(sizeof(Object_19) == 0x450);
struct SAPRadixBroadPhaseManager_Dyn {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(SAPRadixBroadPhaseManager_Dyn) == 0x20);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(Object_21) == 0x20);
struct SAPBroadPhaseManager_Dyn {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x20];
    Ref<s32> field_28;
    u32 field_2C;
    u8 unknown_30[0x2C];
    Ref<s32> field_5C;
    u32 field_60;
    u8 unknown_64[0x94];
    Ref<s32> field_F8;
    u32 field_FC;
    u8 unknown_100[0x94];
    s32 field_194;
};
static_assert(sizeof(SAPBroadPhaseManager_Dyn) == 0x198);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_25 {
    u8 unknown_0[0x98];
    double field_98;
    double field_A0;
    double field_A8;
    u8 unknown_B0[0x48];
    double field_F8;
    double field_100;
    double field_108;
    u8 unknown_110[0x48];
    double field_158;
    double field_160;
    double field_168;
};
static_assert(sizeof(Object_25) == 0x170);
struct Object_26 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_24 {
    u8 items_0[8];
    u8 unknown_8[0x78];
    double field_80;
    double field_88;
    double field_90;
    Object_26 items_98[2];
    u8 unknown_C8[0x30];
    double field_F8;
    double field_100;
    double field_108;
    double field_110;
    double field_118;
    double field_120;
    u8 unknown_128[0x30];
    double field_158;
    double field_160;
    double field_168;
    double field_170;
    double field_178;
    double field_180;
    u8 unknown_188[0x30];
    s32 field_1B8;
};
static_assert(sizeof(Object_24) == 0x1BC);
struct Object_27 {
    u8 unknown_0[0x8];
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    u8 unknown_0[0x98];
    double field_98;
    double field_A0;
    double field_A8;
    u8 unknown_B0[0x48];
    double field_F8;
    double field_100;
    double field_108;
    u8 unknown_110[0x48];
    double field_158;
    double field_160;
    double field_168;
};
static_assert(sizeof(Object_28) == 0x170);
struct TriangleShape_Dyn {
    u8 items_0[4];
    float items_4[1];
    u8 unknown_8[0x208];
    float field_210;
    float field_214;
    float field_218;
    float field_21C;
    float field_220;
    float field_224;
    float field_228;
    float field_22C;
    float field_230;
};
static_assert(sizeof(TriangleShape_Dyn) == 0x234);
struct Object_30 {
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
static_assert(sizeof(Object_30) == 0x30);
struct Object_31 {
    float items_0[3];
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_32) == 0x18);
struct Object_33 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_33) == 0x18);
struct Object_34 {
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
static_assert(sizeof(Object_34) == 0x30);
struct Object_35 {
    float items_0[3];
};
static_assert(sizeof(Object_35) == 0xC);
struct TerrainShape_Dyn {
    s32 field_0;
};
static_assert(sizeof(TerrainShape_Dyn) == 0x4);
struct SphereShape_Dyn {
    s32 field_0;
};
static_assert(sizeof(SphereShape_Dyn) == 0x4);
struct Shape_Dyn {
    s32 field_0;
};
static_assert(sizeof(Shape_Dyn) == 0x4);
struct CylinderShape_Dyn {
    s32 field_0;
};
static_assert(sizeof(CylinderShape_Dyn) == 0x4);
#pragma pack(pop)
}
