#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_camera_position_aim_delta_to_target {
#pragma pack(push, 1)
struct Vector3f;
struct CameraPosition;
struct Camera;
struct EntityPose;
struct Object_5;
struct Vector3;

struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct CameraPosition {
    u8 unknown_0[0x94];
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x3B0];
    float field_460;
    u8 unknown_464[0x50];
    u8 field_4B4;
    u8 unknown_4B5[0x3];
    Vector3f field_4B8;
    u8 unknown_4BC[0x14];
    Ref<Object_5> field_4D0;
};
static_assert(sizeof(CameraPosition) == 0x4D4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x1C];
    float field_EC;
    float field_F0;
    float field_F4;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_5 {
    u8 unknown_0[0x54];
    float field_54;
};
static_assert(sizeof(Object_5) == 0x58);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
#pragma pack(pop)
}
