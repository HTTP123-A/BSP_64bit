#pragma once
#include "../auto/auto_support.h"

namespace game::menu_movie_camera_keyframe_evaluate_position {
#pragma pack(push, 1)
struct Vector3f;
struct MovieCameraKeyframe;
struct Object_3;
struct Matrix;
struct Vector3;
struct EntityPose;
struct Object_7;
struct Object_8;
struct Object_9;
struct Transform;
struct Object_11;
struct World;

struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct MovieCameraKeyframe {
    u8 unknown_0[0x4];
    Ref<Object_9> idDa;
    u8 unknown_8[0x14];
    Ref<EntityPose> entityPose_1C;
    u8 unknown_20[0x4];
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 unknown_27[0x5];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    float field_3C;
    Vector3f field_40;
    Vector3f field_4C;
    u8 unknown_58[0xC];
    Vector3f field_64;
    float field_70;
    float field_74;
    float field_78;
    u8 unknown_7C[0x5D];
    u8 field_D9;
    u8 unknown_DA[0xE];
    u8 field_E8;
    u8 unknown_E9[0x3];
};
static_assert(sizeof(MovieCameraKeyframe) == 0xEC);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float forward;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    Vector3f place;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Vector3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2F8];
    Ref<Transform> transform_3C8;
    Ref<Transform> transform_3CC;
    u8 unknown_3D0[0x168];
    Ref<Object_7> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_7 {
    u8 unknown_0[0xA8];
    float field_A8;
};
static_assert(sizeof(Object_7) == 0xAC);
struct Object_8 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x74];
    s32 field_74;
};
static_assert(sizeof(Object_9) == 0x78);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct Object_11 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
};
static_assert(sizeof(Object_11) == 0x19D0);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
