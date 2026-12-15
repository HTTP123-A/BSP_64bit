// xrenderb4b810_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb4b810 {
#pragma pack(push, 1)
struct D3D9IndexBuffer;
struct D3D9VertexBuffer;
struct Object_3;
struct Object_4;
struct BSP;
struct Object_6;
struct Object_7;
struct LuminanceOwner;
struct Object_9;
struct Object_10;
struct D3D9Renderer;
struct RenderTextureSurfaceOwner;

struct D3D9IndexBuffer {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(D3D9IndexBuffer) == 0x2C);
struct D3D9VertexBuffer {
    u8 unknown_0[0x14];
    u32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Ref<Object_3> field_28;
};
static_assert(sizeof(D3D9VertexBuffer) == 0x2C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    Ref<s32> field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_4) == 0x10);
struct BSP {
    float model;
    float order;
    float field_8;
    float particles;
};
static_assert(sizeof(BSP) == 0x10);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct LuminanceOwner {
    u8 unknown_0[0x238];
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_238;
    u8 unknown_23C[0xC];
    Ref<Object_10> field_248;
};
static_assert(sizeof(LuminanceOwner) == 0x24C);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
#pragma pack(pop)
}
