// xrenderb3c4c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3c4c0e {
#pragma pack(push, 1)
struct RenderSingleton0108FED8;
struct CockpitHelper;
struct RenderCommandQueue;
struct Object_4;
struct SceneNode;
struct Camera;
struct Viewport;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct DirectionalShadowOwner;
struct Object_15;
struct D3D9Surface;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct D3D9Texture;
struct TextureSurfaceCache;
struct Object_25;
struct Object_24;
struct Scene;
struct Light;
struct Object_28;

struct RenderSingleton0108FED8 {
    s32 field_0;
};
static_assert(sizeof(RenderSingleton0108FED8) == 0x4);
struct CockpitHelper {
    s32 field_0;
    s32 field_4;
    Ref<SceneNode> sceneNode_8;
    Ref<Camera> camera_C;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(CockpitHelper) == 0x1C);
struct RenderCommandQueue {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(RenderCommandQueue) == 0xA8);
struct Object_4 {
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
static_assert(sizeof(Object_4) == 0x40);
struct SceneNode {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x3C];
    u8 field_44;
    u8 unknown_45[0x17];
    u8 field_5C;
    u8 unknown_5D[0x47];
    Ref<Scene> root;
    u8 unknown_A8[0x48];
    u32 worldPlace;
    u8 unknown_F4[0x2C];
    float worldPosition;
    float field_124;
    float field_128;
};
static_assert(sizeof(SceneNode) == 0x12C);
struct Camera {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float position;
    float field_124;
    float field_128;
    u8 unknown_12C[0x58];
    s32 field_184;
    u8 unknown_188[0x3C];
    s32 field_1C4;
    s32 field_1C8;
};
static_assert(sizeof(Camera) == 0x1CC);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u32 field_2C;
    u8 unknown_30[0x2C];
    float field_5C;
    float field_60;
    float field_64;
    u8 unknown_68[0x4];
    u32 field_6C;
    u8 unknown_70[0x2C];
    float field_9C;
    float field_A0;
    float field_A4;
};
static_assert(sizeof(Object_10) == 0xA8);
struct Object_11 {
    u8 unknown_0[0x1C];
    Ref<Ref<Object_13>> field_1C;
};
static_assert(sizeof(Object_11) == 0x20);
struct Object_12 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<Light> light_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct DirectionalShadowOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DirectionalShadowOwner) == 0x4);
struct Object_15 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct D3D9Surface {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    Ref<Object_17> field_2C;
};
static_assert(sizeof(D3D9Surface) == 0x30);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_18) == 0x20);
struct Object_19 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_19) == 0x30);
struct Object_20 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_20) == 0x30);
struct Object_21 {
    Ref<Object_28> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct D3D9Texture {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Texture) == 0x4);
struct TextureSurfaceCache {
    Ref<Object_24> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(TextureSurfaceCache) == 0xC);
struct Object_25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_24 {
    Object_25 items_0[1];
};
static_assert(sizeof(Object_24) == 0x8);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct Light {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Light) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
