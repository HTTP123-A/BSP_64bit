#pragma once
#include "../auto/auto_support.h"

namespace game::render_distortion_owner_render {
#pragma pack(push, 1)
struct DistortionOwner;
struct Camera;
struct Object_3;
struct Material;
struct Object_5;
struct GeneratedModel;
struct MeshObject;
struct Object_8;
struct RenderEntry;
struct Object_10;
struct Object_11;
struct Object_12;
struct SceneNode;
struct RenderTextureSurfaceOwner;
struct ShadowTextureHolder;
struct PostEffect;
struct FrameTargets;
struct Object_18;
struct Object_19;

struct DistortionOwner {
    u8 unknown_0[0x10];
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_10;
    Ref<ShadowTextureHolder> shadowTextureHolder_14;
    u8 unknown_18[0x4];
    Ref<PostEffect> postEffect_1C;
    Ref<PostEffect> postEffect_20;
    u8 unknown_24[0x10];
    Ref<Camera> camera_34;
    Ref<FrameTargets> frameTargets_38;
    Ref<Object_5> field_3C;
    u32 field_40;
    u8 unknown_44[0xFC];
    u32 field_140;
    u8 unknown_144[0x100];
    float field_244;
    u8 unknown_248[0x8];
    u8 field_250;
    u8 field_251;
    u8 unknown_252[0x2];
    Ref<Object_12> field_254;
    u32 field_258;
    u8 unknown_25C[0x4];
    u8 field_260;
    u8 unknown_261[0x3];
};
static_assert(sizeof(DistortionOwner) == 0x264);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_5 {
    u8 unknown_0[0xC];
    Ref<GeneratedModel> generatedModel_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct GeneratedModel {
    u32 table;
    u8 unknown_4[0x38];
    Ref<GeneratedModel> nextSibling;
};
static_assert(sizeof(GeneratedModel) == 0x40);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_8 {
    u8 unknown_0[0x20];
    Ref<Object_10> field_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct RenderEntry {
    u8 unknown_0[40];
};
static_assert(sizeof(RenderEntry) == 40);
struct FrameObjects {
    u8 unknown_0[0x4];
    struct {
        Ref<RenderEntry> items;
        s32 count;
    } renderEntries;
};
static_assert(sizeof(FrameObjects) == 0xC);
struct Object_10 {
    u8 unknown_0[0x7C];
    Ref<Object_11> field_7C;
};
static_assert(sizeof(Object_10) == 0x80);
struct Object_11 {
    u8 unknown_0[0x9C];
    Ref<Object_18> field_9C;
};
static_assert(sizeof(Object_11) == 0xA0);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct PostEffect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffect) == 0x4);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
#pragma pack(pop)
}
