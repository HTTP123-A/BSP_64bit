// xscene427eb0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene427eb0 {
#pragma pack(push, 1)
struct Transform;
struct RandomState;
struct RandomThreads;
struct Matrix;
struct Camera;
struct GunPlatform;
struct Object_7;
struct D3D9Renderer;
struct Object_9;
struct Random;
struct Object_11;
struct Object_12;
struct Object_16;
struct Object_15;
struct Object_14;
struct Object_13;
struct Object_19;
struct Object_18;
struct Object_17;
struct Plane;
struct Object_21;
struct Vector4f;
struct Object_23;
struct EntityPose;
struct RenderCommandQueue;
struct LogicalIndexStream;
struct DrawSection;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;

struct Transform {
    u8 unknown_0[0x34];
    Ref<Transform> firstChild;
    u8 unknown_38[0x4];
    Ref<Transform> nextSibling;
    u8 unknown_40[0x1C];
    u32 flags;
    u8 unknown_60[0xD8];
    u32 derivedFlags;
};
static_assert(sizeof(Transform) == 0x13C);
struct RandomState {
    u32 index;
    u32 words[1];
    u8 unknown_8[0x9BC];
    u8 guardAllowed;
    u8 guardEnabled;
    u8 unknown_9C6[0x2];
};
static_assert(sizeof(RandomState) == 0x9C8);
struct RandomThreads {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomThreads) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Camera {
    u8 unknown_0[0x5C];
    u32 flags;
    Matrix inverseWorld;
    u8 unknown_64[0x8C];
    u32 world;
};
static_assert(sizeof(Camera) == 0xF4);
struct GunPlatform {
    u8 unknown_0[0x3C];
    Ref<Object_7> field_3C;
    s32 field_40;
};
static_assert(sizeof(GunPlatform) == 0x44);
struct Object_7 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct D3D9Renderer {
    u8 unknown_0[0x40];
    u8 items_40[1];
    u8 unknown_41[0xD3];
    s32 items_114[1];
    u8 unknown_118[0x18F8];
    Ref<Object_9> field_1A10;
    u8 unknown_1A14[0x18C];
    s32 field_1BA0;
    u8 unknown_1BA4[0x34];
    s32 field_1BD8;
    s32 field_1BDC;
    s32 field_1BE0;
    s32 field_1BE4;
};
static_assert(sizeof(D3D9Renderer) == 0x1BE8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Random {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Random) == 0x4);
struct Object_11 {
    u8 unknown_0[0x10];
    Ref<Object_12> field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    Ref<Ref<Object_13>> field_0;
    u32 field_4;
    s32 field_8;
    u8 unknown_C[0x8];
    u8 field_14;
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_16 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_16) == 0x2);
struct Object_15 {
    u8 field_0;
    Object_16 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 unknown_7[0x1];
    u32 field_8;
    u32 field_C;
    Object_14 field_10;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_19 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_19) == 0x2);
struct Object_18 {
    u8 field_0;
    Object_19 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_17 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Plane {
    float vtable;
    float field_4;
    float unit;
    float distance;
};
static_assert(sizeof(Plane) == 0x10);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4f) == 0x10);
struct Object_23 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    u32 field_FC;
};
static_assert(sizeof(EntityPose) == 0x100);
struct RenderCommandQueue {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(RenderCommandQueue) == 0x34);
struct LogicalIndexStream {
    u8 unknown_0[0x20];
    s32 baseIndex;
};
static_assert(sizeof(LogicalIndexStream) == 0x24);
struct DrawSection {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(DrawSection) == 0x20);
struct Object_28 {
    u8 unknown_0[0x7];
    u8 field_7;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
};
static_assert(sizeof(Object_28) == 0x20);
struct Object_29 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x10];
    double field_10;
    s32 field_18;
    Ref<Object_30> field_1C;
};
static_assert(sizeof(Object_30) == 0x20);
struct Object_31 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    Ref<Object_34> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    double field_0;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
#pragma pack(pop)
}
