// xrenderb61c70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb61c70e {
#pragma pack(push, 1)
struct SingletonLifetimeClient;
struct LogicalVertexStream;
struct AmbientLight;
struct Model;
struct Object_5;
struct Material;
struct MeshObject;
struct SkinModel;
struct Object_9;
struct Object_10;
struct Camera;
struct Sphere;
struct QuadTreeNode;
struct Object_14;
struct PlaneSet;
struct Object_16;
struct StructuredReader;
struct LightingRecord;
struct StructuredNode;
struct MpakProvider;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct RawInflateStream;
struct Stream;
struct ProceduralFactory;
struct TextureSource;

struct SingletonLifetimeClient {
    s32 field_0;
};
static_assert(sizeof(SingletonLifetimeClient) == 0x4);
struct LogicalVertexStream {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(LogicalVertexStream) == 0x54);
struct AmbientLight {
    s32 registry;
    s32 ambientProfile00d62f3c;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0x10];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
};
static_assert(sizeof(AmbientLight) == 0x98);
struct Model {
    s32 client;
    u8 unknown_4[0x30];
    Ref<Model> model_34;
    u8 unknown_38[0x4];
    Ref<Model> model_3C;
};
static_assert(sizeof(Model) == 0x40);
struct Object_5 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_5) == 0x24);
struct Material {
    u8 unknown_0[0x34];
    u16 textureCount;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Material) == 0x38);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct SkinModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SkinModel) == 0x4);
struct Object_9 {
    u8 unknown_0[0xC];
    Ref<Camera> camera_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Camera {
    u8 unknown_0[0x4C];
    float screenScale;
    u8 unknown_50[0x14C];
    u32 shows;
};
static_assert(sizeof(Camera) == 0x1A0);
struct Sphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Sphere) == 0x4);
struct QuadTreeNode {
    u8 unknown_0[0x48];
    u32 tag;
};
static_assert(sizeof(QuadTreeNode) == 0x4C);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<Camera> camera_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct PlaneSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSet) == 0x4);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct StructuredReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredReader) == 0x4);
struct LightingRecord {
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
};
static_assert(sizeof(LightingRecord) == 0x44);
struct StructuredNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredNode) == 0x4);
struct MpakProvider {
    u8 unknown_0[0x14];
    Ref<Stream> stream_14;
    u8 unknown_18[0x8];
    s32 field_20;
    u8 unknown_24[0x1C];
    s32 field_40;
};
static_assert(sizeof(MpakProvider) == 0x44);
struct Object_21 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct RawInflateStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RawInflateStream) == 0x4);
struct Stream {
    u8 unknown_0[0x4];
    s32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct ProceduralFactory {
    s32 field_0;
};
static_assert(sizeof(ProceduralFactory) == 0x4);
struct TextureSource {
    s32 field_0;
};
static_assert(sizeof(TextureSource) == 0x4);
#pragma pack(pop)
}
