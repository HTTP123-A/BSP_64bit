// xrenderb28a90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb28a90e {
#pragma pack(push, 1)
struct RendererRecords16;
struct RendererRecords20;
struct RendererRecords24;
struct RendererRecords40;
struct D3D9Renderer;
struct RenderWorker;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Viewport;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct HardwareVertexLayoutTree;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct LogicalVertexBuffer;
struct LogicalIndexBuffer;
struct VertexShader;
struct PixelShader;
struct HardwareLayout;
struct Object_36;

struct RendererRecords16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords16) == 0xC);
struct RendererRecords20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords20) == 0xC);
struct RendererRecords24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords24) == 0xC);
struct RendererRecords40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords40) == 0xC);
struct D3D9Renderer {
    u8 unknown_0[0x196C];
    s32 field_196C;
    Ref<RenderWorker> renderWorker_1970;
    Ref<Object_29> field_1974;
    Ref<Object_30> field_1978;
    u8 unknown_197C[0x14];
    Ref<Object_28> field_1990;
    u8 unknown_1994[0x8];
    Ref<Object_25> field_199C;
    u8 unknown_19A0[0x70];
    Ref<Object_16> field_1A10;
    u8 unknown_1A14[0x14];
    u32 field_1A28;
    u8 unknown_1A2C[0xC];
    s32 field_1A38;
    u8 unknown_1A3C[0x8];
    s32 field_1A44;
    u8 unknown_1A48[0x30];
    Ref<Object_27> field_1A78;
    s32 field_1A7C;
    u8 unknown_1A80[0x2C];
    Ref<Ref<LogicalVertexBuffer>> field_1AAC;
    u32 field_1AB0;
    u8 unknown_1AB4[0x4];
    Ref<Ref<LogicalIndexBuffer>> field_1AB8;
    u32 field_1ABC;
    u8 unknown_1AC0[0x4];
    Ref<Ref<VertexShader>> field_1AC4;
    u32 field_1AC8;
    u8 unknown_1ACC[0x4];
    Ref<Ref<PixelShader>> field_1AD0;
    u32 field_1AD4;
    u8 unknown_1AD8[0x21C];
    RendererRecords16 field_1CF4;
    RendererRecords20 field_1D00;
    RendererRecords24 field_1D0C;
    RendererRecords40 field_1D18;
    u8 unknown_1D24[0x64];
    u8 field_1D88;
    u8 unknown_1D89[0x1];
    u8 field_1D8A;
    u8 unknown_1D8B[0x1];
    u8 field_1D8C;
    u8 unknown_1D8D[0x3];
    s32 field_1D90;
};
static_assert(sizeof(D3D9Renderer) == 0x1D94);
struct RenderWorker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderWorker) == 0x4);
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
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_14 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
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
static_assert(sizeof(Object_15) == 0x40);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_21> field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_22) == 0x28);
struct HardwareVertexLayoutTree {
    s32 field_0;
    Ref<Object_26> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
    Ref<D3D9Renderer> d3D9Renderer_C;
};
static_assert(sizeof(HardwareVertexLayoutTree) == 0x10);
struct Object_24 {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u8 unknown_20[0xA4];
    u16 field_C4;
    u8 unknown_C6[0x2];
};
static_assert(sizeof(Object_24) == 0xC8);
struct Object_25 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x1C];
    Ref<HardwareLayout> hardwareLayout_20;
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_27 {
    u8 unknown_0[0x28];
    Ref<Object_36> field_28;
    u32 field_2C;
};
static_assert(sizeof(Object_27) == 0x30);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct LogicalVertexBuffer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalVertexBuffer) == 0x4);
struct LogicalIndexBuffer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalIndexBuffer) == 0x4);
struct VertexShader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VertexShader) == 0x4);
struct PixelShader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PixelShader) == 0x4);
struct HardwareLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareLayout) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
#pragma pack(pop)
}
