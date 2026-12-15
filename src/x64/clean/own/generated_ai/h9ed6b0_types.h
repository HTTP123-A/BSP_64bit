#pragma once
#include "../auto/auto_support.h"

namespace game::h9ed6b0 {
#pragma pack(push, 1)
struct Object_2;
struct Geometry;
struct Math;
struct ShipAi;
struct Vector2f;
struct Object_6;
struct Object_7;
struct Unit;
struct ShipClass;
struct ShipAiPathPlan;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct LinkedList;
struct Object_15;
struct UnitController;

struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Math {
    float field_0;
    float field_4;
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 field_B;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Math) == 0x1C);
struct ShipAi {
    u8 unknown_0[0x184];
    Object_2 field_184;
    u8 unknown_18C[0x10];
    Geometry field_19C;
    u8 unknown_1A0[0x24];
    s32 field_1C4;
    s32 field_1C8;
    s32 field_1CC;
    float field_1D0;
    u8 unknown_1D4[0x4];
    float field_1D8;
    float field_1DC;
    float field_1E0;
    u8 field_1E4;
    u8 unknown_1E5[0xB];
    float field_1F0;
    u8 unknown_1F4[0x100];
    Ref<ShipAiPathPlan> shipAiPathPlan_2F4;
    u8 unknown_2F8[0x4];
    u8 field_2FC;
    u8 field_2FD;
    u8 field_2FE;
    u8 unknown_2FF[0x1];
    float field_300;
    s32 field_304;
    u8 unknown_308[0x4];
    s32 field_30C;
    s32 field_310;
    u8 unknown_314[0x10];
    float field_324;
    float field_328;
    float field_32C;
    float field_330;
    float field_334;
    u8 field_338;
    u8 unknown_339[0x7];
    float field_340;
    float field_344;
    u8 unknown_348[0xC];
    float field_354;
    u8 field_358;
    u8 unknown_359[0x3];
    s32 field_35C;
    float field_360;
    u8 field_364;
    u8 unknown_365[0x3];
    float field_368;
    u8 field_36C;
    u8 unknown_36D[0x7];
    float field_374;
    u8 unknown_378[0xC];
    float field_384;
    u8 field_388;
    u8 field_389;
    u8 field_38A;
    u8 unknown_38B[0x1];
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    Math field_39C;
    u8 unknown_3B8[0xC];
    float field_3C4;
    Math field_3C8;
    u8 unknown_3E4[0x11];
    u8 field_3F5;
    u8 unknown_3F6[0x6];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x204];
    s32 field_604;
    u8 unknown_608[0x488];
    u8 field_A90;
    u8 unknown_A91[0x3];
    float field_A94;
    float field_A98;
    float field_A9C;
};
static_assert(sizeof(ShipAi) == 0xAA0);
struct Vector2f {
    double field_0;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Ref<Object_11> field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Unit {
    u8 unknown_0[0x538];
    Ref<ShipClass> unitClass;
    u8 unknown_53C[0x200];
    Ref<Object_12> navigator;
    u8 unknown_740[0x288];
    Math length;
    u8 unknown_9E4[0x15C];
    s32 field_B40;
    u8 unknown_B44[0x4D4];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(Unit) == 0x101C);
struct ShipClass {
    u8 unknown_0[0x508];
    float field_508;
};
static_assert(sizeof(ShipClass) == 0x50C);
struct ShipAiPathPlan {
    u8 unknown_0[0x8];
    Math roomRight;
};
static_assert(sizeof(ShipAiPathPlan) == 0x24);
struct Object_11 {
    u8 unknown_0[0x20];
    float field_20;
};
static_assert(sizeof(Object_11) == 0x24);
struct Object_12 {
    u8 unknown_0[0x21];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_12) == 0x24);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x19CC];
    Ref<Object_15> field_19CC;
};
static_assert(sizeof(Object_14) == 0x19D0);
struct LinkedList {
    s32 field_0;
};
static_assert(sizeof(LinkedList) == 0x4);
struct Object_15 {
    u8 unknown_0[0x60];
    LinkedList field_60;
};
static_assert(sizeof(Object_15) == 0x64);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
#pragma pack(pop)
}
