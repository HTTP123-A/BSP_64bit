// xrenderb13630e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb13630e {
#pragma pack(push, 1)
struct RendererRecord;
struct RendererRecords;
struct Object_3;
struct RendererRecordVector;
struct RenderService;
struct Object_8;
struct RenderResources;
struct FrameTargets;
struct Object_10;
struct Object_11;
struct Object_12;
struct SceneRenderer;
struct LightingRecord;
struct MaterialPassRoot;
struct Object_17;
struct Material;
struct Object_18;
struct Object_19;
struct ShaderOwner;
struct Object_21;
struct ShaderConstants;
struct Object_23;
struct D3D9Renderer;

struct RendererRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererRecord) == 0x4);
struct RendererRecords {
    u8 unknown_0[0x4];
    Ref<RendererRecord> rendererRecord_4;
    Ref<RendererRecord> rendererRecord_8;
};
static_assert(sizeof(RendererRecords) == 0xC);
struct Object_3 {
    Ref<RendererRecords> rendererRecords_0;
    Ref<RendererRecord> rendererRecord_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct RendererRecordVector {
    u8 unknown_0[0x4];
    Ref<RendererRecord> rendererRecord_4;
    Ref<RendererRecord> rendererRecord_8;
    s32 field_C;
};
static_assert(sizeof(RendererRecordVector) == 0x10);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct RenderResources {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_12> field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    Ref<Object_11> field_34;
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
    u8 unknown_70[0x4];
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    u8 field_A8;
    u8 unknown_A9[0x3];
    float field_AC;
    u8 field_B0;
    u8 unknown_B1[0x10F];
    s32 field_1C0;
    u8 field_1C4;
    u8 unknown_1C5[0x3];
    s32 field_1C8;
    s32 field_1CC;
    s32 field_1D0;
    Ref<FrameTargets> frameTargets_1D4;
    u8 unknown_1D8[0x40];
    u8 field_218;
    u8 field_219;
    u8 field_21A;
    u8 field_21B;
    u8 field_21C;
    u8 unknown_21D[0x3];
    s32 field_220;
    float field_224;
    float field_228;
    u8 unknown_22C[0x4];
    float field_230;
    float field_234;
    float field_238;
    float field_23C;
    float field_240;
    float field_244;
    float field_248;
    float field_24C;
    float field_250;
    float field_254;
    float field_258;
    float field_25C;
    float field_260;
    float field_264;
    float field_268;
    u8 unknown_26C[0x20];
    float field_28C;
    float field_290;
    float field_294;
    float field_298;
    float field_29C;
    float field_2A0;
    float field_2A4;
    float field_2A8;
    RenderService field_2AC;
    u8 unknown_2B0[0x64];
    float field_314;
    s32 field_318;
    u8 unknown_31C[0x280];
    float field_59C;
    float field_5A0;
    float field_5A4;
    u8 unknown_5A8[0xA8];
    s32 field_650;
    s32 field_654;
    s32 field_658;
    s32 field_65C;
    s32 field_660;
    s32 field_664;
    Ref<Object_10> field_668;
    s32 field_66C;
    s32 field_670;
    s32 field_674;
    s32 field_678;
    s32 field_67C;
    u8 field_680;
    u8 field_681;
    u8 unknown_682[0x2];
    String field_684;
    RendererRecordVector field_68C;
    Object_8 field_69C;
};
static_assert(sizeof(RenderResources) == 0x6AC);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct SceneRenderer {
    u8 unknown_0[0x4];
    Ref<ShaderConstants> shaderConstants_4;
    u8 unknown_8[0x14];
    u32 field_1C;
};
static_assert(sizeof(SceneRenderer) == 0x20);
struct LightingRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    float field_40;
};
static_assert(sizeof(LightingRecord) == 0x44);
struct MaterialPassRoot {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(MaterialPassRoot) == 0x18);
struct Object_17 {
    Ref<Object_19> field_0;
    u32 field_4;
    u8 unknown_8[0x78];
    s32 field_80;
};
static_assert(sizeof(Object_17) == 0x84);
struct Material {
    u8 unknown_0[0x7C];
    Ref<Object_23> shader;
    Object_17 parameters;
};
static_assert(sizeof(Material) == 0x104);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct ShaderOwner {
    u8 unknown_0[0xC];
    Ref<Object_21> items_C[1];
    u8 unknown_10[0x28];
    u16 field_38;
    u8 unknown_3A[0x2];
};
static_assert(sizeof(ShaderOwner) == 0x3C);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct ShaderConstants {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderConstants) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
