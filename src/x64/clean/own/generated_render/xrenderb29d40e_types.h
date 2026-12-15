// xrenderb29d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb29d40e {
#pragma pack(push, 1)
struct RendererCapabilityHeaders;
struct RendererCapabilityRecords;
struct RendererRecords16;
struct D3D9Renderer;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct D3D9VertexBuffer;
struct Object_11;
struct Object_12;
struct GeneratedModel;
struct Object_15;
struct Geometry;
struct Object_17;
struct RenderEntry;
struct Object_19;
struct Object_20;
struct VertexDeclaration;
struct Object_22;
struct Object_23;
struct Object_24;
struct D3D9VertexLayout;
struct HardwareVertexLayoutTree;
struct Object_27;
struct RendererCapabilityDwords;
struct RendererCapabilities;
struct Object_30;
struct HardwareLayoutPair;
struct Object_32;
struct Object_33;
struct Object_34;

struct RendererCapabilityHeaders {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererCapabilityHeaders) == 0xC);
struct RendererCapabilityRecords {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererCapabilityRecords) == 0xC);
struct RendererRecords16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords16) == 0xC);
struct D3D9Renderer {
    u8 unknown_0[0x196C];
    s32 field_196C;
    u8 unknown_1970[0x4];
    Ref<Object_11> field_1974;
    Ref<Object_12> field_1978;
    u8 unknown_197C[0x14];
    Ref<Object_8> field_1990;
    u8 unknown_1994[0x8];
    Ref<Object_5> field_199C;
    u8 unknown_19A0[0x40];
    Ref<GeneratedModel> generatedModel_19E0;
    u8 unknown_19E4[0x2C];
    Ref<Object_9> field_1A10;
    u8 field_1A14;
    u8 unknown_1A15[0xB];
    s32 field_1A20;
    s32 field_1A24;
    s32 field_1A28;
    s32 field_1A2C;
    s32 field_1A30;
    s32 field_1A34;
    s32 field_1A38;
    s32 field_1A3C;
    s32 field_1A40;
    s32 field_1A44;
    s32 field_1A48;
    s32 field_1A4C;
    s32 field_1A50;
    s32 field_1A54;
    s32 field_1A58;
    s32 field_1A5C;
    u8 unknown_1A60[0x294];
    RendererRecords16 field_1CF4;
    u8 unknown_1D00[0x8A];
    u8 field_1D8A;
    u8 field_1D8B;
    u8 field_1D8C;
    u8 unknown_1D8D[0x3];
    s32 field_1D90;
};
static_assert(sizeof(D3D9Renderer) == 0x1D94);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<Object_32> field_0;
    Ref<D3D9VertexBuffer> d3D9VertexBuffer_4;
    Ref<Object_33> field_8;
    u32 field_C;
    u8 unknown_10[0x18];
    u32 field_28;
    u8 unknown_2C[0xA4];
    u16 field_D0;
    u8 unknown_D2[0x2];
};
static_assert(sizeof(Object_7) == 0xD4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct D3D9VertexBuffer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9VertexBuffer) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_17 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<Object_19> field_20;
};
static_assert(sizeof(Object_17) == 0x24);
struct RenderEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderEntry) == 0x4);
struct Object_19 {
    u8 unknown_0[0x7C];
    Ref<Object_20> field_7C;
};
static_assert(sizeof(Object_19) == 0x80);
struct Object_20 {
    u8 unknown_0[0x9C];
    Ref<Object_34> field_9C;
};
static_assert(sizeof(Object_20) == 0xA0);
struct VertexDeclaration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VertexDeclaration) == 0x4);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct D3D9VertexLayout {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(D3D9VertexLayout) == 0x8);
struct HardwareVertexLayoutTree {
    s32 field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(HardwareVertexLayoutTree) == 0x8);
struct Object_27 {
    Ref<Object_27> field_0;
    u8 unknown_4[0x1C];
    Ref<D3D9VertexLayout> d3D9VertexLayout_20;
};
static_assert(sizeof(Object_27) == 0x24);
struct RendererCapabilityDwords {
    s32 field_0;
};
static_assert(sizeof(RendererCapabilityDwords) == 0x4);
struct RendererCapabilities {
    u8 unknown_0[0x44];
    RendererCapabilityDwords field_44;
    u8 unknown_48[0x8];
    RendererCapabilityHeaders field_50;
};
static_assert(sizeof(RendererCapabilities) == 0x5C);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct HardwareLayoutPair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareLayoutPair) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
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
