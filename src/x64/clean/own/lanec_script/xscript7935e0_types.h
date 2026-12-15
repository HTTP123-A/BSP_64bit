// xscript7935e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript7935e0 {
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
struct Observer;
struct Object_16;
struct FrontEndManager;
struct Object_19;
struct EntityObserver;
struct Object_21;
struct MovieCameraTrack;
struct GameCameraModifier;
struct Bad_alloc_std;
struct MovCam;
struct Object_25;
struct Camera;
struct EntityPose;
struct Object_28;
struct VehicleCameraArray;
struct Object_30;
struct ModifierCurve;
struct GoAroundModifier;
struct Object_33;
struct BitCursor;
struct Object_35;
struct Object_36;
struct MovieCamPos;
struct MParatrooper;
struct BombProjectile;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_14 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct FrontEndManager {
    s32 vtable;
    s32 currentInterface;
    s32 firstObserver;
    s32 observerWords;
    u8 unknown_10[0x8];
    u32 observerEnabled;
};
static_assert(sizeof(FrontEndManager) == 0x1C);
struct Object_19 {
    u8 field_0;
};
static_assert(sizeof(Object_19) == 0x1);
struct EntityObserver {
    s32 active10;
    u8 unknown_4[0x14];
    Object_19 field_18;
    u8 unknown_19[0x3];
    Ref<FrontEndManager> frontEndManager_1C;
};
static_assert(sizeof(EntityObserver) == 0x20);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct MovieCameraTrack {
    s32 field_0;
    u8 unknown_4[0x60];
    u8 field_64;
    u8 unknown_65[0x3];
    Object_21 field_68;
    s32 field_74;
    float field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
};
static_assert(sizeof(MovieCameraTrack) == 0x84);
struct GameCameraModifier {
    u8 unknown_0[0x8];
    s32 lastTimeC;
};
static_assert(sizeof(GameCameraModifier) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct MovCam {
    u8 unknown_0[0x38C];
    Ref<EntityPose> entityPose_38C;
};
static_assert(sizeof(MovCam) == 0x390);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Camera world;
    u8 unknown_D0[0x468];
    Ref<Object_28> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_28 {
    u8 unknown_0[0xBC];
    Ref<VehicleCameraArray> vehicleCameraArray_BC;
};
static_assert(sizeof(Object_28) == 0xC0);
struct VehicleCameraArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(VehicleCameraArray) == 0x8);
struct Object_30 {
    u8 unknown_0[0x38];
    u32 field_38;
    u8 unknown_3C[0xC];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_30) == 0x58);
struct ModifierCurve {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ModifierCurve) == 0x4);
struct GoAroundModifier {
    u8 unknown_0[0x8];
    float thetaLinearC;
    float rhoLinear10;
    float field_10;
    ModifierCurve field_14;
    u8 unknown_18[0xC];
    ModifierCurve field_24;
    u8 unknown_28[0xC];
    ModifierCurve field_34;
    u8 unknown_38[0xC];
    ModifierCurve field_44;
    u8 unknown_48[0xC];
    ModifierCurve field_54;
};
static_assert(sizeof(GoAroundModifier) == 0x58);
struct Object_33 {
    u32 field_0;
    Ref<GoAroundModifier> goAroundModifier_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_35 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_36) == 0x24);
struct MovieCamPos {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(MovieCamPos) == 0x5C);
struct MParatrooper {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MParatrooper) == 0x4);
struct BombProjectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BombProjectile) == 0x4);
#pragma pack(pop)
}
