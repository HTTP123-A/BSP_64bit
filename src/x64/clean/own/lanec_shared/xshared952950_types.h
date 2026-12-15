// xshared952950_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared952950 {
#pragma pack(push, 1)
struct Matrix;
struct Object_2;
struct PlaneTorpedoBomberUnit;
struct PlaneUnitInstance;
struct PlaneDiveBomberUnit;
struct PlaneKamikazeUnit;
struct SessionScalar98Message7D;
struct Object_9;
struct Unit;
struct EffectReference;
struct DummyTargetVehicle;
struct Object_12;
struct Object_13;
struct PointEffect;
struct Object_15;
struct GunCategoryList;
struct Object_18;
struct Object_19;
struct Object_17;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Weapon;
struct Object_25;
struct Math;
struct Object_26;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Gun;
struct Object_33;
struct Object_34;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_2 {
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
static_assert(sizeof(Object_2) == 0x40);
struct PlaneTorpedoBomberUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneTorpedoBomberUnit) == 0x4);
struct PlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneUnitInstance) == 0x4);
struct PlaneDiveBomberUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneDiveBomberUnit) == 0x4);
struct PlaneKamikazeUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneKamikazeUnit) == 0x4);
struct SessionScalar98Message7D {
    s32 field_0;
};
static_assert(sizeof(SessionScalar98Message7D) == 0x4);
struct Object_9 {
    u8 unknown_0[0x398];
    float field_398;
};
static_assert(sizeof(Object_9) == 0x39C);
struct Unit {
    u8 vtable[4];
    u8 unknown_4[0x390];
    s32 guns[1];
    u8 unknown_398[0x98];
    float rangeOf[1];
    u8 unknown_434[0x60];
    float longestRange;
};
static_assert(sizeof(Unit) == 0x498);
struct EffectReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(EffectReference) == 0x4);
struct DummyTargetVehicle {
    u8 unknown_0[0x4];
    s32 openState730;
    u8 unknown_8[0x49C];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_15> field_538;
    u8 unknown_53C[0x134];
    EffectReference field_670;
};
static_assert(sizeof(DummyTargetVehicle) == 0x674);
struct Object_12 {
    u32 table;
    Ref<Object_13> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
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
static_assert(sizeof(Object_13) == 0x40);
struct PointEffect {
    Ref<Object_12> field_0;
    u8 unknown_4[0x5];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_15 {
    u8 unknown_0[0xEC];
    Ref<DummyTargetVehicle> dummyTargetVehicle_EC;
};
static_assert(sizeof(Object_15) == 0xF0);
struct GunCategoryList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunCategoryList) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    Ref<Object_20> field_C;
    Ref<Object_21> field_10;
    Ref<Object_22> field_14;
    Ref<Object_23> field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    Ref<Weapon> weapon_34;
    Ref<Object_25> field_38;
    Object_18 field_3C;
};
static_assert(sizeof(Object_19) == 0x44);
struct Object_17 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    Ref<Object_20> field_C;
    Ref<Object_21> field_10;
    Ref<Object_22> field_14;
    Ref<Object_23> field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    Ref<Weapon> weapon_34;
    Ref<Object_25> field_38;
    Object_18 field_3C;
    u8 unknown_44[0x4];
    Object_19 field_48;
};
static_assert(sizeof(Object_17) == 0x8C);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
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
struct Weapon {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x54];
    float field_60;
    u8 unknown_64[0x48];
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
};
static_assert(sizeof(Weapon) == 0xC8);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct Object_26 {
    float field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    Math field_14;
    u8 unknown_20[0x8];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    u8 field_3C;
    u8 field_3D;
    u8 field_3E;
    u8 field_3F;
    u8 field_40;
    u8 field_41;
    u8 unknown_42[0x2];
};
static_assert(sizeof(Object_26) == 0x44);
struct Object_28 {
    float field_0;
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    float field_0;
    Ref<Unit> unit_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x3AC];
    float field_3AC;
    float field_3B0;
};
static_assert(sizeof(Object_31) == 0x3B4);
struct Gun {
    u8 unknown_0[0x354];
    Ref<Object_33> field_354;
    u8 unknown_358[0x60];
    u8 destroyed;
    u8 unknown_3B9[0x3B];
    Ref<Object_34> gunClass;
    u8 unknown_3F8[0x50];
    s32 barrelCount;
};
static_assert(sizeof(Gun) == 0x44C);
struct Object_33 {
    u8 unknown_0[0x74];
    Ref<Object_17> field_74;
};
static_assert(sizeof(Object_33) == 0x78);
struct Object_34 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_34) == 0x84);
#pragma pack(pop)
}
