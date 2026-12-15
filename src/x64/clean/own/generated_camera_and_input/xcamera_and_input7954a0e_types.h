// xcamera_and_input7954a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input7954a0e {
#pragma pack(push, 1)
struct CameraPosition;
struct Vector3f;
struct Object_3;
struct EntityPose;
struct Matrix;
struct CameraRef;
struct CallbackOwner;
struct Object_9;
struct Object_11;
struct MovCam;
struct Observer;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct PathPoints;
struct SceneNode;
struct Object_19;
struct Object_20;
struct GameCameraModifier;
struct Object_22;
struct Object_23;
struct AirfieldCamera;
struct CameraMover;
struct Object_26;
struct Object_27;
struct ShipCaptainCamera;
struct SubmarineCamera;
struct Object_30;
struct Object_31;
struct LuaVariantVector;
struct Vector2f;
struct Vector3;
struct LuaArgsHolder;
struct CameraPath;
struct Object_37;
struct Object_38;
struct MissionLuaHost;

struct CameraPosition {
    u8 unknown_0[0x394];
    Vec3 field_394;
    u8 unknown_3A0[0x24];
    float field_3C4;
    float field_3C8;
    u8 unknown_3CC[0x98];
    Ref<CameraPath> cameraPath_464;
    float field_468;
    float field_46C;
    u8 unknown_470[0x4];
    Ref<PathPoints> pathPoints_474;
    u8 unknown_478[0x4];
    Ref<s32> field_47C;
    s32 field_480;
    u8 unknown_484[0x4C];
    Ref<Object_37> field_4D0;
    u8 unknown_4D4[0x28];
    float field_4FC;
};
static_assert(sizeof(CameraPosition) == 0x500);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_3 {
    u8 unknown_0[0x14];
    Ref<EntityPose> entityPose_14;
    Vector3f field_18;
    Ref<Observer> observer_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    s32 field_48;
};
static_assert(sizeof(Object_3) == 0x4C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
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
struct CameraRef {
    u8 unknown_0[0x14];
    Ref<Vec3> entity;
    float offset;
    float field_1C;
    float field_20;
};
static_assert(sizeof(CameraRef) == 0x24);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct MovCam {
    s32 heading;
    u8 unknown_4[0xC];
    s32 currentPos394;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x20];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x8];
    s32 deviationFactor;
    u8 unknown_58[0x1C];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x63];
    s32 field_170;
    u8 unknown_174[0x48];
    Ref<Object_38> field_1BC;
    u8 unknown_1C0[0x1C4];
    s32 field_384;
    u32 field_388;
    Ref<Observer> observer_38C;
    Ref<Observer> observer_390;
    float field_394;
    float field_398;
    float field_39C;
    u8 unknown_3A0[0x24];
    float field_3C4;
    float field_3C8;
    u8 unknown_3CC[0x18];
    Ref<Observer> observer_3E4;
    u8 unknown_3E8[0x8];
    CallbackOwner field_3F0;
    u8 unknown_3F4[0x80];
    s32 field_474;
    Object_9 field_478;
    s32 field_484;
    u8 unknown_488[0x14];
    String field_49C;
    String field_4A4;
    Ref<LuaVariantVector> luaVariantVector_4AC;
    Ref<LuaVariantVector> luaVariantVector_4B0;
    u8 unknown_4B4[0x1C];
    Ref<MovCam> movCam_4D0;
    Object_11 field_4D4;
    u8 unknown_4E0[0xC];
    float field_4EC;
    float field_4F0;
};
static_assert(sizeof(MovCam) == 0x4F4);
struct Observer {
    u8 unknown_0[0x3D0];
    Ref<Observer> observer_3D0;
};
static_assert(sizeof(Observer) == 0x3D4);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct PathPoints {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(PathPoints) == 0x1C);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_19 {
    Ref<Object_20> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct GameCameraModifier {
    u8 unknown_0[0x4];
    Ref<Object_22> camera8;
    Ref<CameraMover> lastTimeC;
    float thetaLinear10;
    u8 unknown_10[0x68];
    u8 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(GameCameraModifier) == 0x7C);
struct Object_22 {
    u8 unknown_0[0x1C];
    Ref<Object_23> field_1C;
};
static_assert(sizeof(Object_22) == 0x20);
struct Object_23 {
    u8 unknown_0[0x3D0];
    Ref<Object_23> field_3D0;
    u8 unknown_3D4[0xD0];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_27> field_538;
    u8 unknown_53C[0xCD8];
    s32 field_1214;
    float field_1218;
    float field_121C;
    float field_1220;
};
static_assert(sizeof(Object_23) == 0x1224);
struct AirfieldCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirfieldCamera) == 0x4);
struct CameraMover {
    u8 unknown_0[0x380];
    u8 field_380;
    u8 unknown_381[0x3];
    float yaw;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    u8 unknown_39C[0x4C];
    s32 field_3E8;
};
static_assert(sizeof(CameraMover) == 0x3EC);
struct Object_26 {
    u8 unknown_0[0x19FC];
    s32 field_19FC;
    u8 unknown_1A00[0x8];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_26) == 0x1A0C);
struct Object_27 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_27) == 0xA4);
struct ShipCaptainCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipCaptainCamera) == 0x4);
struct SubmarineCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SubmarineCamera) == 0x4);
struct Object_30 {
    u8 unknown_0[0x3B8];
    s32 field_3B8;
};
static_assert(sizeof(Object_30) == 0x3BC);
struct Object_31 {
    Ref<Object_31> field_0;
    Ref<Object_31> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct LuaVariantVector {
    s32 data;
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct Vector2f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector2f) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct LuaArgsHolder {
    Ref<Observer> observer_0;
    float field_4;
};
static_assert(sizeof(LuaArgsHolder) == 0x8);
struct CameraPath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraPath) == 0x4);
struct Object_37 {
    u8 unknown_0[0x34];
    float field_34;
};
static_assert(sizeof(Object_37) == 0x38);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
