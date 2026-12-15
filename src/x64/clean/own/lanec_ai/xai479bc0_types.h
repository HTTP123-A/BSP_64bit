// xai479bc0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai479bc0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Matrix;
struct AirOpsHolder;
struct Vector3f;
struct Object_6;
struct Object_7;
struct TracerParameterCurve;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Bad_alloc_std;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Math;
struct SessionMessage;
struct Object_26;
struct Object_27;
struct ProjectileShot;
struct UnitTickElement;
struct Bullet;
struct Unit;
struct Object_32;
struct EntityPose;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Shipyard;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct MaterialSamplerRows;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct TaggedLeaf;
struct BotTaskStrafe;
struct Object_55;
struct Object_56;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct AirOpsHolder {
    u8 unknown_0[0x48];
    Matrix field_48;
    u8 unknown_88[0x2C];
    float field_B4;
};
static_assert(sizeof(AirOpsHolder) == 0xB8);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x8];
    float field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<Shipyard> shipyard_8;
    u8 unknown_C[0x94];
    float field_A0;
    float field_A4;
};
static_assert(sizeof(Object_7) == 0xA8);
struct TracerParameterCurve {
    s32 vtable;
    s32 value;
    s32 slope;
};
static_assert(sizeof(TracerParameterCurve) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 items_0[2];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u16 field_0;
};
static_assert(sizeof(Object_13) == 0x2);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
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
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    float field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_18) == 0x28);
struct Object_19 {
    float field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_19) == 0x28);
struct Object_20 {
    float field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_20) == 0x28);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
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
static_assert(sizeof(Object_22) == 0x24);
struct Object_23 {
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
static_assert(sizeof(Object_23) == 0x24);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    Math entries;
    Math field_24;
    s32 field_28;
    u8 position;
    u8 unknown_2D[0x3];
    float field_30;
    float field_34;
    u16 field_38;
    u8 field_3A;
    u8 unknown_3B[0x1];
    float field_3C;
};
static_assert(sizeof(SessionMessage) == 0x40);
struct Object_26 {
    u8 unknown_0[0x3B4];
    Ref<Object_27> field_3B4;
    u8 unknown_3B8[0xD0];
    float field_488;
    float field_48C;
};
static_assert(sizeof(Object_26) == 0x490);
struct Object_27 {
    u8 unknown_0[0x4];
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_27) == 0x8);
struct ProjectileShot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProjectileShot) == 0x4);
struct UnitTickElement {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitTickElement) == 0x4);
struct Bullet {
    u8 unknown_0[0x170];
    ProjectileShot field_170;
    u8 unknown_174[0xD0];
    UnitTickElement field_244;
};
static_assert(sizeof(Bullet) == 0x248);
struct Unit {
    u8 unknown_0[0x48];
    Ref<Object_32> firstChild;
};
static_assert(sizeof(Unit) == 0x4C);
struct Object_32 {
    u8 unknown_0[0x44];
    Ref<Object_32> field_44;
};
static_assert(sizeof(Object_32) == 0x48);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_10C[0x42C];
    Ref<Object_7> field_538;
    u8 unknown_53C[0xBF4];
    s32 field_1130;
};
static_assert(sizeof(EntityPose) == 0x1134);
struct Object_34 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_37>> field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    Vector3f field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    Ref<EntityPose> entityPose_28;
    Vector3f field_2C;
    float field_30;
    float field_34;
    Object_6 field_38;
    Vector3f field_50;
    float field_54;
    float field_58;
    Object_6 field_5C;
    u32 field_74;
    u8 unknown_78[0x3C];
    u32 field_B4;
};
static_assert(sizeof(Object_34) == 0xB8);
struct Object_35 {
    u8 unknown_0[0x19CC];
    Ref<Object_36> field_19CC;
};
static_assert(sizeof(Object_35) == 0x19D0);
struct Object_36 {
    u8 unknown_0[0x364];
    Ref<Object_7> field_364;
};
static_assert(sizeof(Object_36) == 0x368);
struct Object_37 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_150[0x3E8];
    Ref<Object_7> field_538;
};
static_assert(sizeof(Object_37) == 0x53C);
struct Shipyard {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Shipyard) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x40];
    u32 field_48;
};
static_assert(sizeof(Object_40) == 0x4C);
struct Object_41 {
    Ref<Object_41> field_0;
    Ref<Object_41> field_4;
    Ref<Object_41> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x41];
    u8 field_55;
    u8 unknown_56[0x2];
};
static_assert(sizeof(Object_41) == 0x58);
struct Object_42 {
    Ref<Object_39> field_0;
    Ref<Object_41> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_43) == 0x2C);
struct MaterialSamplerRows {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialSamplerRows) == 0xC);
struct Object_45 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_46) == 0xC);
struct Object_47 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_49 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct Object_50 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_50) == 0xC);
struct Object_51 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct TaggedLeaf {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(TaggedLeaf) == 0x18);
struct BotTaskStrafe {
    u8 unknown_0[0x310];
    Ref<Object_55> field_310;
};
static_assert(sizeof(BotTaskStrafe) == 0x314);
struct Object_55 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_55) == 0x4);
struct Object_56 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_56) == 0x8);
#pragma pack(pop)
}
