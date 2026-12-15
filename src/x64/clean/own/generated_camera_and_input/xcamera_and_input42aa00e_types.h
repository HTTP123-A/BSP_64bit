// xcamera_and_input42aa00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input42aa00e {
#pragma pack(push, 1)
struct Camera;
struct Vector3f;
struct Matrix;
struct Object_4;
struct Object_6;
struct Object_7;
struct CameraMover;
struct EntityPose;
struct Object_9;
struct Object_10;
struct Observer;

struct Camera {
    u8 unknown_0[0x384];
    float field_384;
    Ref<Object_9> field_388;
    float field_38C;
    u8 unknown_390[0x4];
    float field_394;
    float field_398;
    u8 unknown_39C[0x4];
    float field_3A0;
    u8 unknown_3A4[0x4];
    float field_3A8;
    u8 unknown_3AC[0xC];
    float field_3B8;
};
static_assert(sizeof(Camera) == 0x3BC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct CameraMover {
    u8 unknown_0[0x10];
    Object_6 field_10;
    u8 unknown_28[0x198];
    float field_1C0;
    float field_1C4;
    u8 unknown_1C8[0x8];
    float field_1D0;
    float field_1D4;
    float field_1D8;
    float field_1DC;
    float field_1E0;
    float field_1E4;
    u8 unknown_1E8[0x18];
    Object_7 field_200;
    u8 unknown_214[0xA4];
    Matrix field_2B8;
    u8 unknown_2BC[0x1C];
    float field_2D8;
    float field_2DC;
    float field_2E0;
    u8 unknown_2E4[0x4];
    float field_2E8;
    float field_2EC;
    float field_2F0;
    u8 unknown_2F4[0x90];
    float yaw;
    float field_388;
    float field_38C;
    u8 unknown_390[0x1C];
    Ref<EntityPose> entityPose_3AC;
    Object_6 field_3B0;
    u8 unknown_3C8[0xC];
    float field_3D4;
    u8 field_3D8;
    u8 unknown_3D9[0x13];
    float field_3EC;
    float field_3F0;
    u8 unknown_3F4[0xC];
    u8 field_400;
    u8 unknown_401[0x3];
};
static_assert(sizeof(CameraMover) == 0x404);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_9 {
    u8 unknown_0[0x538];
    Ref<Object_10> field_538;
};
static_assert(sizeof(Object_9) == 0x53C);
struct Object_10 {
    u8 unknown_0[0x168];
    float field_168;
    float field_16C;
};
static_assert(sizeof(Object_10) == 0x170);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
