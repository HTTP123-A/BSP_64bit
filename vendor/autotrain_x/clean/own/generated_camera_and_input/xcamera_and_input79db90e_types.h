// xcamera_and_input79db90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input79db90e {
#pragma pack(push, 1)
struct GoAroundModifier;
struct ModifierCurve;
struct TargetObserver;
struct GameCameraModifier;
struct MissionEntity;
struct CharacterString;
struct Logic_error_std;
struct VehicleCameraArray;
struct Object_9;
struct Object_10;
struct Length_error_std;
struct MovCam;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_17;
struct EntityPose;
struct Object_18;
struct Object_19;
struct Camera;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_25;
struct Math;
struct OrbitInputModifier;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct BitCursor;

struct GoAroundModifier {
    s32 owner4;
    u8 unknown_4[0x14];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(GoAroundModifier) == 0x64);
struct ModifierCurve {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ModifierCurve) == 0x4);
struct TargetObserver {
    s32 vtable;
};
static_assert(sizeof(TargetObserver) == 0x4);
struct GameCameraModifier {
    s32 owner4;
    s32 camera8;
    Ref<MissionEntity> lastTimeC;
    float thetaLinear10;
    float rhoLinear14;
    float thetaEntities58;
    ModifierCurve field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    ModifierCurve field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    TargetObserver target4c;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    u32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    u8 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(GameCameraModifier) == 0x7C);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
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
struct VehicleCameraArray {
    u32 table;
    Ref<Object_19> field_4;
    u8 unknown_8[0x530];
    Ref<Object_9> field_538;
};
static_assert(sizeof(VehicleCameraArray) == 0x53C);
struct Object_9 {
    u8 unknown_0[0xBC];
    Ref<Object_10> field_BC;
};
static_assert(sizeof(Object_9) == 0xC0);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct MovCam {
    u8 unknown_0[0x388];
    s32 field_388;
    Ref<EntityPose> entityPose_38C;
    u8 unknown_390[0x34];
    float field_3C4;
    float field_3C8;
    u8 unknown_3CC[0x104];
    Ref<MovCam> movCam_4D0;
    Length_error_std field_4D4;
    Ref<Object_13> field_4D8;
    u8 unknown_4DC[0x28];
    float field_504;
    float field_508;
};
static_assert(sizeof(MovCam) == 0x50C);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_14>> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_17 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_17 world;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x430];
    Ref<Object_21> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_18 {
    u8 field_0;
};
static_assert(sizeof(Object_18) == 0x1);
struct Object_19 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x24];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_19) == 0x3C);
struct Camera {
    float vtable;
    float references;
    float bounds;
    float key;
    float x;
    float constructor;
    float fov1c4;
};
static_assert(sizeof(Camera) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x64];
    Ref<VehicleCameraArray> vehicleCameraArray_BC;
};
static_assert(sizeof(Object_21) == 0xC0);
struct Object_23 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_22 {
    u8 unknown_0[0x18];
    u8 items_18[1];
    u8 unknown_19[0x1F];
    u8 items_38[1];
    u8 unknown_39[0xF];
    u8 items_48[1];
    u8 unknown_49[0x3];
};
static_assert(sizeof(Object_22) == 0x4C);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct OrbitInputModifier {
    u8 unknown_0[0x4];
    Ref<Object_29> yaw8;
    Math yawRateC;
    float pitch10;
    Math pitchRate14;
    float distance18;
    float distanceRate1c;
    float lastTime20;
    float deckIndex24;
    s32 deckCount28;
    s32 field_28;
};
static_assert(sizeof(OrbitInputModifier) == 0x2C);
struct Object_28 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
    float field_8;
    float field_C;
    u8 unknown_10[0x8];
    float field_18;
};
static_assert(sizeof(Object_28) == 0x1C);
struct Object_29 {
    u8 unknown_0[0x1C];
    Ref<Object_30> field_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    u8 unknown_30[0x4];
    Vec3 field_34;
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0xC];
    Vec3 field_58;
};
static_assert(sizeof(Object_29) == 0x64);
struct Object_30 {
    u8 unknown_0[0x538];
    Ref<Object_31> field_538;
};
static_assert(sizeof(Object_30) == 0x53C);
struct Object_31 {
    u8 unknown_0[0xBC];
    Ref<VehicleCameraArray> vehicleCameraArray_BC;
};
static_assert(sizeof(Object_31) == 0xC0);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    Ref<Object_34> field_0;
    Ref<Object_34> field_4;
    Ref<Object_34> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_34) == 0x18);
struct Object_35 {
    Ref<Object_32> field_0;
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u32 field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
