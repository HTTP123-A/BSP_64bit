// xrendera8dde0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrendera8dde0e {
#pragma pack(push, 1)
struct ShadowJob;
struct Object_3;
struct DirectionalShadowOwner;
struct Viewport;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Camera;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Transform;
struct Object_15;
struct SystemShadowTarget;
struct RenderCommandQueue;
struct DirectionalShadowBase;
struct Object_19;
struct Object_21;
struct SizedStoragePool;
struct Object_23;
struct Object_24;
struct RenderCommand;
struct Object_26;
struct Object_27;
struct DirectionalLight;
struct ShadowDepthTarget;
struct Object_30;
struct Object_31;
struct D3D9Texture;
struct Object_33;
struct Object_34;

struct ShadowJob {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ShadowJob) == 0x8);
struct Object_3 {
    Ref<Camera> camera_0;
    Ref<Camera> field_4;
    Ref<Camera> camera_8;
    Ref<Camera> camera_C;
    Ref<Transform> transform_10;
    s32 field_14;
    u8 unknown_18[0x4B8];
    s32 field_4D0;
};
static_assert(sizeof(Object_3) == 0x4D4);
struct DirectionalShadowOwner {
    s32 field_0;
    u8 unknown_4[0xC];
    Ref<Object_5> field_10;
    Ref<Object_6> field_14;
    Ref<Object_7> field_18;
    Ref<Object_8> field_1C;
    Object_3 field_20;
    u8 unknown_4F4[0xC];
    Ref<Object_13> field_500;
    Ref<Viewport> viewport_504;
};
static_assert(sizeof(DirectionalShadowOwner) == 0x508);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Transform {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x54];
    u8 flags;
    u8 unknown_5D[0xC7];
    float field_124;
};
static_assert(sizeof(Transform) == 0x128);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct SystemShadowTarget {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(SystemShadowTarget) == 0x10);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct DirectionalShadowBase {
    s32 field_0;
    s32 field_4;
    float field_8;
    Ref<Object_19> field_C;
    Ref<Viewport> viewport_10;
    Ref<Viewport> viewport_14;
    Ref<Viewport> viewport_18;
    Ref<Viewport> viewport_1C;
    Ref<Camera> camera_20;
    Ref<Camera> camera_24;
    Ref<Camera> camera_28;
    Ref<Camera> camera_2C;
    s32 field_30;
    s32 field_34;
    float field_38;
    float field_3C;
    float field_40;
    u8 unknown_44[0x340];
    s32 field_384;
    s32 field_388;
    s32 field_38C;
    float field_390;
    float field_394;
    float field_398;
    float field_39C;
    u8 unknown_3A0[0x150];
    s32 field_4F0;
    s32 field_4F4;
    s32 field_4F8;
    s32 field_4FC;
    s32 field_500;
    Ref<Viewport> viewport_504;
};
static_assert(sizeof(DirectionalShadowBase) == 0x508);
struct Object_19 {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(Object_19) == 0xA8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct RenderCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommand) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct DirectionalLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DirectionalLight) == 0x4);
struct ShadowDepthTarget {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 unknown_F[0x1];
    Ref<D3D9Texture> d3D9Texture_10;
    Ref<Object_33> field_14;
    Ref<D3D9Texture> d3D9Texture_18;
    Ref<Object_34> field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(ShadowDepthTarget) == 0x2C);
struct Object_30 {
    u8 unknown_0[0x28];
    u32 field_28;
};
static_assert(sizeof(Object_30) == 0x2C);
struct Object_31 {
    u8 unknown_0[0x28];
    u32 field_28;
};
static_assert(sizeof(Object_31) == 0x2C);
struct D3D9Texture {
    u8 unknown_0[0x4];
    u32 users;
};
static_assert(sizeof(D3D9Texture) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
#pragma pack(pop)
}
