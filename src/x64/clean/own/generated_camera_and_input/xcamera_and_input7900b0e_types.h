// xcamera_and_input7900b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input7900b0e {
#pragma pack(push, 1)
struct MovCamInterpolator;
struct Math;
struct MovCam;
struct CameraRef;
struct Object_6;
struct Observer;
struct OrbitInputModifier;
struct Matrix;
struct Object_10;
struct Vector3f;
struct EntityPose;
struct Object_13;
struct Object_14;
struct Object_16;
struct GameCameraModifier;
struct Object_17;
struct Object_18;
struct Object_19;
struct BitCursor;
struct Object_21;
struct World;

struct MovCamInterpolator {
    s32 id0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(MovCamInterpolator) == 0x18);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct MovCam {
    s32 heading;
    float submode388;
    float pitch;
    float lookTarget390;
    float currentPos394;
    float field_14;
    u8 unknown_18[0x18];
    Ref<World> world_30;
    u8 unknown_34[0x1F0];
    float field_224;
    float field_228;
    float field_22C;
    u8 unknown_230[0x24];
    float field_254;
    float field_258;
    u8 unknown_25C[0x1C];
    float field_278;
    u8 unknown_27C[0x74];
    float field_2F0;
    u8 unknown_2F4[0x4];
    float field_2F8;
    u8 unknown_2FC[0x74];
    float field_370;
    float field_374;
    float field_378;
    float field_37C;
    float field_380;
    float field_384;
    float field_388;
    float field_38C;
    u8 unknown_390[0x4];
    u32 field_394;
    float field_398;
    u8 unknown_39C[0x28];
    Math field_3C4;
    Math field_3C8;
    u8 unknown_3CC[0x104];
    Ref<MovCam> movCam_4D0;
    u8 unknown_4D4[0x30];
    float field_504;
    float field_508;
    float field_50C;
    float field_510;
    float field_514;
};
static_assert(sizeof(MovCam) == 0x518);
struct CameraRef {
    u8 unknown_0[0x14];
    Ref<Observer> entity;
    float offset;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(CameraRef) == 0x28);
struct Object_6 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_6) == 0x28);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct OrbitInputModifier {
    u8 unknown_0[0x4];
    Ref<Object_10> yaw8;
    float yawRateC;
    u8 unknown_C[0x4];
    float pitchRate14;
    u8 unknown_14[0x4];
    float distanceRate1c;
    float lastTime20;
    u8 unknown_20[0x8];
    s32 field_28;
};
static_assert(sizeof(OrbitInputModifier) == 0x2C);
struct Matrix {
    u8 unknown_0[0x30];
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<EntityPose> entityPose_14;
    u8 unknown_18[0x4];
    Ref<EntityPose> entityPose_1C;
    u8 unknown_20[0x14];
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_10) == 0x40);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    Vector3f field_FC;
    u8 unknown_100[0xC];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_14C[0x3EC];
    Ref<Object_13> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_13 {
    u8 unknown_0[0xBC];
    Ref<Object_14> field_BC;
};
static_assert(sizeof(Object_13) == 0xC0);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct GameCameraModifier {
    u8 unknown_0[0x4];
    Ref<Object_19> camera8;
    u8 unknown_8[0x8];
    s32 rhoLinear14;
    s32 thetaEntities58;
    u8 unknown_18[0x4];
    Ref<Object_18> field_1C;
    s32 field_20;
    u8 unknown_24[0x8];
    Ref<Object_21> field_2C;
    s32 field_30;
    u8 unknown_34[0x24];
    Object_16 field_58;
};
static_assert(sizeof(GameCameraModifier) == 0x64);
struct Object_17 {
    double field_0;
    float field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x1C];
    Ref<EntityPose> entityPose_1C;
};
static_assert(sizeof(Object_19) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
