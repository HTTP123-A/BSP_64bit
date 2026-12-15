// xrender990e90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender990e90e {
#pragma pack(push, 1)
struct StdCtypeChar;
struct Vtable_D1D474;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct ShadowTargetExtents;
struct ShadowOwner;
struct Object_9;
struct Viewport;
struct Object_11;
struct Object_12;
struct ShadowCommand;
struct Scene;
struct Matrix;
struct Object_18;
struct Vector3f;
struct DirectionalShadow;
struct Object_19;
struct Transform;
struct Object_21;
struct Object_22;
struct ShadowJob;
struct Camera;

struct StdCtypeChar {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(StdCtypeChar) == 0x18);
struct Vtable_D1D474 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x1C];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Vtable_D1D474) == 0x30);
struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_4 {
    u8 unknown_0[0x10];
    Ref<Object_6> field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    u8 unknown_0[0x20];
    Ref<Ref<u8>> field_20;
    u8 unknown_24[0xC];
    Ref<s32> field_30;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct ShadowTargetExtents {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x2];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(ShadowTargetExtents) == 0x10);
struct ShadowOwner {
    u8 unknown_0[0x388];
    s32 field_388;
    s32 field_38C;
};
static_assert(sizeof(ShadowOwner) == 0x390);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_9) == 0x40);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct ShadowCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowCommand) == 0x4);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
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
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    Object_18 field_10;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    Matrix field_6C;
    Matrix field_AC;
};
static_assert(sizeof(Vector3f) == 0xEC);
struct DirectionalShadow {
    u8 unknown_0[0xC];
    Ref<Object_19> field_C;
    u8 unknown_10[0x10];
    Ref<Camera> camera_20;
    u8 unknown_24[0xC];
    Ref<Transform> transform_30;
    u8 unknown_34[0x4];
    float field_38;
    float field_3C;
    float field_40;
    Matrix field_44;
    u8 unknown_84[0xC0];
    Matrix field_144;
    u8 unknown_184[0xC0];
    Vector3f field_244;
    u8 unknown_330[0x60];
    float field_390;
    float field_394;
    float field_398;
    float field_39C;
    u8 unknown_3A0[0xC];
    float field_3AC;
    float field_3B0;
    float field_3B4;
    float field_3B8;
    float field_3BC;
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
    u8 unknown_3EC[0xC0];
    float field_4AC;
    float field_4B0;
    float field_4B4;
    float field_4B8;
};
static_assert(sizeof(DirectionalShadow) == 0x4BC);
struct Object_19 {
    u8 unknown_0[0x1E0];
    Vector3f field_1E0;
};
static_assert(sizeof(Object_19) == 0x2CC);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_21) == 0x40);
struct Object_22 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_22) == 0x40);
struct ShadowJob {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowJob) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
#pragma pack(pop)
}
