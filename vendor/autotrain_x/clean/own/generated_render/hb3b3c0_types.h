#pragma once
#include "../auto/auto_support.h"

namespace game::hb3b3c0 {
#pragma pack(push, 1)
struct Compiled;
struct ShaderFile;
struct Device;
struct Renderer;
template <class T> struct Array {
    Ref<T> items;
    s32 count;
    s32 capacity;
};
struct VertexElement;
struct Interpolator {                                                      // one number of a vertex element
    u8 element = 255;
    u8 component = 255;
};
struct Sampler {
    u8 unknown_0[0xC];
    u8 isForVertices;
};
struct ShaderDescriptor {
    u8 unknown_0[0x1C];
    u8 hasAlphaTest;
    u8 unknown_1D;
    u8 withoutCoverage;
    u8 unknown_1F[0x15];
    String vertexMain;
    String pixelMain;
    u8 unknown_44[0x80];
    Ref<Ref<Sampler>> samplers;
    u32 samplerCount;
};
struct ShaderBuilder {
    u8 unknown_0[0x1C];
    Array<Ref<VertexElement>> allFields;
    Array<Ref<VertexElement>> usedFields;
    u8 unknown_34[0x18];
    String source;
    Array<Interpolator> texCoords;
    Array<Interpolator> colors;
    u8 unknown_6C[0x4];
    Ref<ShaderDescriptor> surface;
    Ref<ShaderDescriptor> light;
    s32 field_78;
    u8 unknown_7C[0x10];
    s32 samplerCounts[3];
    u8 unknown_98[0x4];
    String name;
    u8 unknown_A4[0x6];
    u8 hasSmoothShadows;
};
static_assert(offsetof(ShaderBuilder, hasSmoothShadows) == 0xAA);
struct ShaderConstants {
    u32 table;
    s32 references;
    u8 registers[54];
    u8 unknown_3E[0x36];
    u8 field_74;
    u8 unknown_75[0x3];
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    u32 usedSamplers;                                                      // a bit for each
};
static_assert(sizeof(ShaderConstants) == 0x88);
struct MaterialPass {
    u8 unknown_0[0x70];
    Ref<ShaderConstants> vertexConstants;
    Ref<ShaderConstants> pixelConstants;
    s32 shadowMap;                                                         // the number of its sampler, -1 = none
    s32 shadowTexture;
};
struct CachedShader {
    u8 unknown_0[0x8];
    Ref<void> code;
};
struct ShaderBinaryCache {
    u8 unknown_0[0x4];
    s32 count;
    Ref<ShaderFile> file;
};
struct Capabilities {
    u8 unknown_0[0x3D];
    u8 isNvidia;
};
#pragma pack(pop)
}
