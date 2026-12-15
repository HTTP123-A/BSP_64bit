// xocean4015a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean4015a0e {
#pragma pack(push, 1)
struct SceneRenderer;
struct Object_2;
struct CharacterString;
struct Logic_error_std;
struct Vector2f;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Matrix;
struct Vector3f;
struct OceanWaveField;
struct Transform;
struct Object_15;
struct Object_16;
struct Object_17;
struct SceneNode;
struct Camera;
struct SystemFogOwner;
struct D3D9Surface;
struct Viewport;
struct RenderCommandQueue;
struct FrameTargets;
struct Material;
struct DrawSection;
struct MeshObject;
struct Object_28;
struct TaggedLeaf;
struct WaterSprayResource;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_40;
struct Object_39;
struct Geometry;
struct SizedStoragePool;
struct Vec3;
struct AmbientLight;
struct OceanHeightGenerator;
struct D3D9Renderer;

struct SceneRenderer {
    u8 unknown_0[0x28C];
    float field_28C;
    float field_290;
    float field_294;
    float field_298;
    float field_29C;
    float field_2A0;
    float field_2A4;
    float field_2A8;
    u8 unknown_2AC[0x37C];
    float field_628;
    float field_62C;
    float field_630;
    float field_634;
    float field_638;
    float field_63C;
    float field_640;
    float field_644;
};
static_assert(sizeof(SceneRenderer) == 0x648);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector3f) == 0x10);
struct OceanWaveField {
    u8 unknown_0[0x14];
    s32 field_14;
    u8 unknown_18[0xA8];
    s32 field_C0;
    u8 unknown_C4[0x4];
    Ref<Camera> camera_C8;
    u8 field_CC;
    u8 unknown_CD[0x3];
    Ref<Camera> camera_D0;
    u8 unknown_D4[0x10];
    s32 field_E4;
    s32 field_E8;
    u8 unknown_EC[0xC];
    u8 field_F8;
    u8 disabled;
    u8 unknown_FA[0x22];
    Ref<SceneNode> sceneNode_11C;
    u8 unknown_120[0xC];
    Ref<Material> material_12C;
    Ref<Material> material_130;
    u8 unknown_134[0xC0];
    Matrix field_1F4;
    u8 unknown_1F8[0x3C];
    Matrix field_234;
    u8 unknown_238[0x54];
    Vector3f field_28C;
    u8 unknown_29C[0x10];
    Ref<AmbientLight> ambientLight_2AC;
    u8 unknown_2B0[0xC];
    Ref<OceanHeightGenerator> oceanHeightGenerator_2BC;
    u8 unknown_2C0[0x1D8];
    s32 field_498;
    Ref<Camera> camera_49C;
    u8 unknown_4A0[0x44];
    s32 field_4E4;
    u8 unknown_4E8[0x11C];
    Ref<FrameTargets> frameTargets_604;
    Ref<FrameTargets> frameTargets_608;
    Ref<FrameTargets> frameTargets_60C;
    u8 unknown_610[0x6C];
    Matrix field_67C;
};
static_assert(sizeof(OceanWaveField) == 0x680);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
    u8 unknown_F4[0x2C];
    float field_120;
    float field_124;
    float field_128;
    u8 unknown_12C[0x48];
    u8 field_174;
    u8 unknown_175[0xF];
    Ref<AmbientLight> ambientLight_184;
    u8 unknown_188[0x3C];
    float field_1C4;
    float field_1C8;
    u8 unknown_1CC[0x8];
    float field_1D4;
    float field_1D8;
};
static_assert(sizeof(Transform) == 0x1DC);
struct Object_15 {
    s32 field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    s32 field_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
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
    s32 field_40;
    float field_44;
    float field_48;
    float field_4C;
    u32 field_50;
};
static_assert(sizeof(Object_17) == 0x54);
struct SceneNode {
    u8 unknown_0[0xAC];
    float scale;
};
static_assert(sizeof(SceneNode) == 0xB0);
struct Camera {
    u8 unknown_0[0x4C];
    float screenScale;
    u8 unknown_50[0x134];
    Ref<SystemFogOwner> systemFogOwner_184;
};
static_assert(sizeof(Camera) == 0x188);
struct SystemFogOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SystemFogOwner) == 0x4);
struct D3D9Surface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Surface) == 0x4);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DrawSection) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct TaggedLeaf {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(TaggedLeaf) == 0x48);
struct WaterSprayResource {
    s32 field_0;
    s32 field_4;
    Ref<Geometry> geometry_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(WaterSprayResource) == 0x2C);
struct Object_31 {
    Ref<Object_35> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 unknown_10[0x8];
    Ref<float> field_18;
    u8 unknown_1C[0x8];
    Ref<float> field_24;
    u8 unknown_28[0x8];
    Ref<float> field_30;
    u8 unknown_34[0x8];
    Ref<s32> field_3C;
    u32 field_40;
};
static_assert(sizeof(Object_31) == 0x44);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    float field_0;
    u8 unknown_4[0xBC];
    u32 field_C0;
};
static_assert(sizeof(Object_34) == 0xC4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_40 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_39 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u8 items_6[6];
};
static_assert(sizeof(Object_39) == 0xC);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Vec3 {
    float x;
    float y;
    float z;
};
static_assert(sizeof(Vec3) == 0xC);
struct AmbientLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AmbientLight) == 0x4);
struct OceanHeightGenerator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanHeightGenerator) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
