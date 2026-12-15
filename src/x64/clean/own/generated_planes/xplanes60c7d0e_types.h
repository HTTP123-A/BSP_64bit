// xplanes60c7d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes60c7d0e {
#pragma pack(push, 1)
struct HudScreenSlot40;
struct Object_2;
struct HudPlaneSpawnScreen;
struct Plane;
struct Object_5;
struct Object_6;
struct Observer;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Matrix;
struct PlaneSpawnCamera;
struct Vector3f;
struct AirOps;
struct Object_16;
struct EntityPose;
struct Object_18;
struct GuiManager;
struct InGameHudRoot;
struct HudWarningScreen;
struct Object_23;

struct HudScreenSlot40 {
    u8 unknown_0[0x14];
    s32 field_14;
    s32 field_18;
    Ref<Object_2> field_1C;
};
static_assert(sizeof(HudScreenSlot40) == 0x20);
struct Object_2 {
    u8 unknown_0[0x7C];
    s32 field_7C;
};
static_assert(sizeof(Object_2) == 0x80);
struct HudPlaneSpawnScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    Ref<Observer> observer_1C;
    Ref<Plane> plane_20;
    Ref<Object_6> field_24;
    s32 field_28;
};
static_assert(sizeof(HudPlaneSpawnScreen) == 0x2C);
struct Plane {
    u8 unknown_0[0x538];
    Ref<Object_8> field_538;
    u8 unknown_53C[0x3C8];
    u8 field_904;
    u8 unknown_905[0xCF];
    Ref<Object_9> squadron;
    u8 unknown_9D8[0x21C];
    Ref<Object_10> base;
};
static_assert(sizeof(Plane) == 0xBF8);
struct Object_5 {
    u8 unknown_0[0x40];
    Ref<InGameHudRoot> inGameHudRoot_40;
    u8 unknown_44[0x80];
    Ref<HudWarningScreen> hudWarningScreen_C4;
};
static_assert(sizeof(Object_5) == 0xC8);
struct Object_6 {
    u8 unknown_0[0x7C];
    Ref<Observer> observer_7C;
};
static_assert(sizeof(Object_6) == 0x80);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_8 {
    u8 unknown_0[0x198];
    float field_198;
};
static_assert(sizeof(Object_8) == 0x19C);
struct Object_9 {
    u8 unknown_0[0x404];
    s32 field_404;
};
static_assert(sizeof(Object_9) == 0x408);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x7C];
    s32 field_7C;
};
static_assert(sizeof(Object_11) == 0x80);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct PlaneSpawnCamera {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x60];
    Matrix field_74;
    u8 unknown_78[0x30C];
    Ref<AirOps> airOps_384;
    Ref<EntityPose> entityPose_388;
    Matrix field_38C;
    u8 unknown_390[0x2C];
    float field_3BC;
    float field_3C0;
    float field_3C4;
};
static_assert(sizeof(PlaneSpawnCamera) == 0x3C8);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct AirOps {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 unknown_C[0x14];
    float field_20;
    u8 unknown_24[0x4];
    float field_28;
    u8 unknown_2C[0x10];
    Ref<Object_23> field_3C;
    u8 unknown_40[0x4F8];
    Ref<Object_16> field_538;
};
static_assert(sizeof(AirOps) == 0x53C);
struct Object_16 {
    u8 unknown_0[0x808];
    float field_808;
};
static_assert(sizeof(Object_16) == 0x80C);
struct EntityPose {
    u8 unknown_0[0x3C];
    Ref<AirOps> parent;
    u8 unknown_40[0x1C];
    u8 field_5C;
    u8 unknown_5D[0x47];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x18];
    u8 worldValid;
    u8 unknown_C9[0x3];
    AirOps world;
    u8 unknown_608[0x2F8];
    s32 field_900;
};
static_assert(sizeof(EntityPose) == 0x904);
struct Object_18 {
    u8 unknown_0[0x7C];
    float field_7C;
};
static_assert(sizeof(Object_18) == 0x80);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct HudWarningScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWarningScreen) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
