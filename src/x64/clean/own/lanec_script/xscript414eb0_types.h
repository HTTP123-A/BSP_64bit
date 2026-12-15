// xscript414eb0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript414eb0 {
#pragma pack(push, 1)
struct Math;
struct Object_2;
struct UnitInstance;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct MeshObject;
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
struct ShipAi;
struct Object_31;
struct AmbientLight;
struct Geometry;
struct FrameTargets;
struct UnitController;

struct Math {
    s32 field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct UnitInstance {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x6DA];
    s32 field_738;
    u8 unknown_73C[0x244];
    float field_980;
    u8 unknown_984[0x40];
    u8 field_9C4;
    u8 unknown_9C5[0x1EF];
    Ref<Object_23> field_BB4;
    Ref<Object_22> field_BB8;
    Ref<Object_21> field_BBC;
    Ref<Object_24> field_BC0;
    Math field_BC4;
    u8 unknown_BC8[0x450];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(UnitInstance) == 0x101C);
struct Object_4 {
    u8 unknown_0[0x10];
    Ref<Object_7> field_10;
    u8 unknown_14[0xC];
    u32 field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x34];
    Ref<Object_5> field_68;
};
static_assert(sizeof(Object_4) == 0x6C);
struct Object_6 {
    Ref<Object_8> field_0;
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_5 {
    Ref<Object_5> field_0;
    u8 unknown_4[0x1];
    u8 field_5;
    u8 unknown_6[0x2];
    Ref<Object_6> field_8;
    u8 unknown_C[0x4];
    Object_6 field_10;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 field_15;
    u8 unknown_16[0x6];
    Ref<Object_5> field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_8 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0xE];
    Ref<Object_9> field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    u8 unknown_0[0x10];
    Ref<Object_8> field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    s32 field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<Ref<Object_12>> field_8;
    u8 unknown_C[0x8];
    Ref<Object_13> field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    u8 unknown_0[0x14];
    Ref<Object_13> field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    u8 unknown_0[0x10];
    Ref<Object_12> field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct Object_15 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 field_7;
};
static_assert(sizeof(Object_15) == 0x8);
struct MeshObject {
    u8 unknown_0[0x58];
    s32 surfaceCount;
};
static_assert(sizeof(MeshObject) == 0x5C);
struct Object_17 {
    u8 unknown_0[0x18];
    Ref<Object_18> field_18;
    u8 unknown_1C[0x1C];
    s32 field_38;
};
static_assert(sizeof(Object_17) == 0x3C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    s32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_26> field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<Object_26> field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    u16 field_C;
    u8 unknown_E[0x7];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_29) == 0x18);
struct ShipAi {
    u8 unknown_0[0x20];
    float value164;
    float classReference168;
    float flag3e8;
    float sectors;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x28];
    u8 field_68;
    u8 unknown_69[0x3];
};
static_assert(sizeof(ShipAi) == 0x6C);
struct Object_31 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct AmbientLight {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(AmbientLight) == 0xC);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct FrameTargets {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(FrameTargets) == 0x1C);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
#pragma pack(pop)
}
