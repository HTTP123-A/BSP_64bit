// xsounda77d00_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda77d00 {
#pragma pack(push, 1)
struct StreamedDialogPhysicalPair;
struct SoundChannel;
struct SoundResource;
struct Object_4;
struct Object_5;
struct SoundEvent;
struct ShadowMath;
struct Vector4f;
struct Object_9;
struct Matrix;
struct Object_11;
struct DirectionalShadow;
struct Vector3f;
struct Object_15;
struct Camera;
struct RenderCommandQueue;
struct SystemShadowTarget;
struct InputBinding;
struct Object_20;

struct StreamedDialogPhysicalPair {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(StreamedDialogPhysicalPair) == 0x8);
struct SoundChannel {
    u8 unknown_0[0x54];
    s32 handle;
};
static_assert(sizeof(SoundChannel) == 0x58);
struct SoundResource {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(SoundResource) == 0x2C);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SoundEvent {
    u8 unknown_0[0x54];
    s32 handle;
};
static_assert(sizeof(SoundEvent) == 0x58);
struct ShadowMath {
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
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(ShadowMath) == 0x60);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4f) == 0x10);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_9) == 0x10);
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
    u8 unknown_40[0x40];
    ShadowMath field_80;
    u8 unknown_E0[0x20];
    ShadowMath field_100;
};
static_assert(sizeof(Matrix) == 0x160);
struct Object_11 {
    u8 unknown_0[0x44];
    Matrix field_44;
    u8 unknown_1A4[0xA0];
    Matrix field_244;
};
static_assert(sizeof(Object_11) == 0x3A4);
struct DirectionalShadow {
    u8 items_0[64];
    u8 unknown_40[0x360];
    u8 items_3A0[1];
    u8 unknown_3A1[0x14F];
    s32 items_4F0[1];
};
static_assert(sizeof(DirectionalShadow) == 0x4F4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_15 {
    Ref<char> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Camera {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    float direction;
    u8 unknown_114[0x4];
    float priority;
    u8 unknown_11C[0x4];
    float position;
    float field_124;
    float field_128;
    u8 unknown_12C[0x98];
    float field_1C4;
};
static_assert(sizeof(Camera) == 0x1C8);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct SystemShadowTarget {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(SystemShadowTarget) == 0x14);
struct InputBinding {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
    u8 unknown_28[0x8];
    float field_30;
};
static_assert(sizeof(InputBinding) == 0x34);
struct Object_20 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
    u8 unknown_28[0x8];
    float field_30;
};
static_assert(sizeof(Object_20) == 0x34);
#pragma pack(pop)
}
