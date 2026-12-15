// xcamera_and_input793730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input793730e {
#pragma pack(push, 1)
struct Vector3f;
struct Vector2f;
struct CameraRef;
struct Matrix;
struct Observer;
struct Object_6;
struct EntityPose;
struct CameraPosition;
struct MovCam;
struct Object_10;
struct Object_11;

struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3f) == 0x18);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct CameraRef {
    s32 vtable;
    s32 callbacks;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> entity;
    Vector3f offset;
};
static_assert(sizeof(CameraRef) == 0x30);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
};
static_assert(sizeof(Matrix) == 0x1C);
struct Observer {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x69];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_E8[0x14];
    Vector3f field_FC;
};
static_assert(sizeof(Observer) == 0x114);
struct Object_6 {
    u8 unknown_0[0x1ED4];
    Ref<EntityPose> entityPose_1ED4;
};
static_assert(sizeof(Object_6) == 0x1ED8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 field_FC;
};
static_assert(sizeof(EntityPose) == 0x108);
struct CameraPosition {
    u8 unknown_0[0x394];
    float field_394;
    float field_398;
    float field_39C;
    u8 unknown_3A0[0x24];
    float field_3C4;
    float field_3C8;
};
static_assert(sizeof(CameraPosition) == 0x3CC);
struct MovCam {
    u8 unknown_0[0x74];
    Matrix field_74;
    u8 unknown_90[0x14];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x2E4];
    float field_394;
    float field_398;
    float field_39C;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    Vector3f field_3AC;
    float field_3C4;
    float field_3C8;
    float field_3CC;
    float field_3D0;
    Vector3f field_3D4;
    float field_3EC;
    u8 unknown_3F0[0xE0];
    Ref<Object_10> field_4D0;
    u8 unknown_4D4[0x24];
    float field_4F8;
};
static_assert(sizeof(MovCam) == 0x4FC);
struct Object_10 {
    u8 unknown_0[0x34];
    float field_34;
    float field_38;
    u8 unknown_3C[0x10];
    float field_4C;
    float field_50;
    s32 field_54;
};
static_assert(sizeof(Object_10) == 0x58);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
#pragma pack(pop)
}
