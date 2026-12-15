// xrenderb417e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb417e0e {
#pragma pack(push, 1)
struct DrawSection;
struct Object_2;
struct PointerArray;
struct ShaderDescriptor;
struct LuaObject;
struct Object_7;
struct Object_9;
struct MaterialSection;
struct Object_10;
struct Object_11;
struct MaterialPass;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct LogicalVertexStream;
struct Object_18;
struct RenderTextureSurfaceOwner;
struct Object_20;
struct Object_21;
struct Object_22;
struct D3D9Renderer;
struct RendererLua;
struct ShaderStateDefinitions;

struct DrawSection {
    u8 unknown_0[0x5C];
    Ref<Object_2> field_5C;
};
static_assert(sizeof(DrawSection) == 0x60);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct PointerArray {
    Ref<Object_7> block;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(PointerArray) == 0xC);
struct ShaderDescriptor {
    s32 table;
    u8 unknown_4[0x8];
    String strings;
    u8 unknown_14[0x14];
    String field_28;
    u8 unknown_30[0x4];
    String field_34;
    String field_3C;
    u8 unknown_44[0x4];
    u32 field_48;
    u8 unknown_4C[0x6C];
    Ref<Object_16> field_B8;
    s32 field_BC;
    s32 field_C0;
    PointerArray field_C4;
    Ref<Object_14> field_D0;
    s32 field_D4;
    s32 field_D8;
    Ref<Object_15> field_DC;
    s32 field_E0;
    s32 field_E4;
    String field_E8;
    String field_F0;
    String field_F8;
    String field_100;
};
static_assert(sizeof(ShaderDescriptor) == 0x108);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_7 {
    s32 items_0[1];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    Ref<Object_10> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct MaterialSection {
    u8 unknown_0[0x5C];
    Object_9 field_5C;
    u8 unknown_64[0x8];
    u32 field_6C;
    u8 unknown_70[0x10];
    u8 field_80;
    u8 unknown_81[0x3];
};
static_assert(sizeof(MaterialSection) == 0x84);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct MaterialPass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialPass) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    s32 items_0[1];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    s32 items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct LogicalVertexStream {
    u8 unknown_0[0x70];
    s32 baseVertex;
};
static_assert(sizeof(LogicalVertexStream) == 0x74);
struct Object_18 {
    float field_0;
    u8 unknown_4[0x1C];
    u32 field_20;
};
static_assert(sizeof(Object_18) == 0x24);
struct RenderTextureSurfaceOwner {
    s32 field_0;
    s32 field_4;
    Ref<Object_22> field_8;
    Ref<Object_20> field_C;
    s32 field_10;
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x18);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct RendererLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererLua) == 0x4);
struct ShaderStateDefinitions {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderStateDefinitions) == 0x4);
#pragma pack(pop)
}
