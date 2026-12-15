// xweapons4307f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons4307f0e {
#pragma pack(push, 1)
struct Matrix;
struct Object_3;
struct BombViewCamera;
struct Observer;
struct Object_5;
struct Object_6;
struct Transform;
struct TargetObserver;
struct TorpedoViewCamera;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct BombViewCamera {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x4C];
    Matrix field_74;
    u8 unknown_78[0xC];
    float field_84;
    float field_88;
    float field_8C;
    u8 unknown_90[0x4];
    float field_94;
    float field_98;
    float field_9C;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0xC0];
    s32 field_170;
    u8 unknown_174[0x210];
    Object_3 field_384;
    float field_39C;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    float field_3AC;
    float field_3B0;
    u8 unknown_3B4[0xC];
    float field_3C0;
    float field_3C4;
    float field_3C8;
    float field_3CC;
    float field_3D0;
    float field_3D4;
    float field_3D8;
    float field_3DC;
    float field_3E0;
    float field_3E4;
    float field_3E8;
    float field_3EC;
    float field_3F0;
    float field_3F4;
};
static_assert(sizeof(BombViewCamera) == 0x3F8);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x19FC];
    Ref<Transform> transform_19FC;
};
static_assert(sizeof(Object_6) == 0x1A00);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct TorpedoViewCamera {
    u8 unknown_0[0x384];
    TargetObserver field_384;
};
static_assert(sizeof(TorpedoViewCamera) == 0x388);
#pragma pack(pop)
}
