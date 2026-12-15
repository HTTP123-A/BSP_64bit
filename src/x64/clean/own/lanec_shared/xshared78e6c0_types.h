// xshared78e6c0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared78e6c0 {
#pragma pack(push, 1)
struct BSP;
struct Bad_alloc_std;
struct Exception_std;
struct ShipyardCamera;
struct Camera;
struct Vector3f;
struct Matrix;
struct Object_8;
struct DebugDraw;
struct CameraModifier;
struct GoAroundModifier;
struct BitCursor;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct ReconList;
struct Object_19;

struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct ShipyardCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipyardCamera) == 0x4);
struct Camera {
    float vtable;
    float references;
    float bounds;
};
static_assert(sizeof(Camera) == 0xC);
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
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Camera field_20;
    s32 field_2C;
    s32 field_30;
    float field_34;
    float field_38;
    float field_3C;
    Camera field_40;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    Camera field_64;
    Camera field_70;
    Camera field_7C;
    Camera field_88;
    Camera field_94;
    Camera field_A0;
};
static_assert(sizeof(DebugDraw) == 0xAC);
struct CameraModifier {
    s32 field_0;
};
static_assert(sizeof(CameraModifier) == 0x4);
struct GoAroundModifier {
    u8 unknown_0[0x8];
    s32 thetaLinearC;
    s32 rhoLinear10;
    s32 field_10;
    u8 unknown_14[0x4];
    Ref<Object_13> field_18;
    s32 field_1C;
    u8 unknown_20[0x8];
    Ref<Object_14> field_28;
    s32 field_2C;
    u8 unknown_30[0x8];
    Ref<Object_15> field_38;
    s32 field_3C;
    u8 unknown_40[0x8];
    Ref<Object_16> field_48;
    s32 field_4C;
    u8 unknown_50[0x8];
    Ref<Object_17> field_58;
    s32 field_5C;
};
static_assert(sizeof(GoAroundModifier) == 0x60);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct ReconList {
    u8 unknown_0[0x4];
    Ref<Object_19> head;
};
static_assert(sizeof(ReconList) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
#pragma pack(pop)
}
