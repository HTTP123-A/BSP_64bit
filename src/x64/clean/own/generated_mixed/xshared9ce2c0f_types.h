// xshared9ce2c0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared9ce2c0f {
#pragma pack(push, 1)
struct TakeoffTask;
struct Object_2;
struct Vector3f;
struct Vector3;
struct Matrix;
struct Object_7;
struct EntityPose;
struct PlaneClass;
struct AirOpsHolder;
struct Object_10;
struct Object_11;
struct PilotPlan;
struct Object_13;
struct GameTuning;
struct Object_15;
struct Object_16;
struct UnitController;

struct TakeoffTask {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
};
static_assert(sizeof(TakeoffTask) == 0x20);
struct Object_2 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_7 {
    u32 table;
};
static_assert(sizeof(Object_7) == 0x4);
struct EntityPose {
    float field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    Ref<PilotPlan> pilotPlan_18;
    u8 unknown_1C[0x1C];
    s32 field_38;
    Ref<Object_16> parent;
    u8 unknown_40[0x1D];
    u8 field_5D;
    u8 unknown_5E[0x1E];
    s32 field_7C;
    u8 unknown_80[0x14];
    float field_94;
    u8 unknown_98[0x4];
    float field_9C;
    u8 unknown_A0[0x4];
    float field_A4;
    u8 unknown_A8[0x20];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    Vector3f field_FC;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x9C];
    float field_1B0;
    u8 unknown_1B4[0x384];
    Ref<PlaneClass> planeClass_538;
    u8 unknown_53C[0x1F0];
    Object_7 field_72C;
    u8 unknown_730[0x1D4];
    u8 field_904;
    u8 unknown_905[0x3];
    float field_908;
    u8 unknown_90C[0x20C];
    float field_B18;
    u8 unknown_B1C[0xD8];
    s32 field_BF4;
    u8 field_BF8;
    u8 unknown_BF9[0x6B];
    float field_C64;
    float field_C68;
    u8 unknown_C6C[0x3AC];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(EntityPose) == 0x101C);
struct PlaneClass {
    u8 unknown_0[0xA4];
    float field_A4;
    u8 unknown_A8[0xF0];
    float hookOrWheels;
    u8 unknown_19C[0x50];
    s32 field_1EC;
};
static_assert(sizeof(PlaneClass) == 0x1F0);
struct AirOpsHolder {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xA8];
    float field_B0;
    float field_B4;
};
static_assert(sizeof(AirOpsHolder) == 0xB8);
struct Object_10 {
    u8 unknown_0[0x19CC];
    Ref<Object_11> field_19CC;
};
static_assert(sizeof(Object_10) == 0x19D0);
struct Object_11 {
    u8 unknown_0[0x64];
    s32 field_64;
};
static_assert(sizeof(Object_11) == 0x68);
struct PilotPlan {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x7];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x1F];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
};
static_assert(sizeof(PilotPlan) == 0x2DC);
struct Object_13 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct GameTuning {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameTuning) == 0x4);
struct Object_15 {
    u8 unknown_0[0x184];
    s32 field_184;
    float field_188;
    u8 unknown_18C[0x11C];
    float field_2A8;
    float field_2AC;
    float field_2B0;
};
static_assert(sizeof(Object_15) == 0x2B4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
#pragma pack(pop)
}
