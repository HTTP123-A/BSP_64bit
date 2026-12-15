// xrenderb5b880_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb5b880 {
#pragma pack(push, 1)
struct ShaderConstant;
struct VertexShader;
struct Object_3;
struct D3D9Query;
struct HardwareVertexLayoutPool;
struct VertexDeclarationCache;
struct Object_7;
struct VertexDeclaration;
struct Object_9;
struct LuaStateOwner;
struct PostprocessPairs;
struct Object_12;

struct ShaderConstant {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ShaderConstant) == 0x8);
struct VertexShader {
    u8 unknown_0[0x8];
    Ref<Object_3> field_8;
    s32 field_C;
};
static_assert(sizeof(VertexShader) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct D3D9Query {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(D3D9Query) == 0x10);
struct HardwareVertexLayoutPool {
    s32 field_0;
};
static_assert(sizeof(HardwareVertexLayoutPool) == 0x4);
struct VertexDeclarationCache {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(VertexDeclarationCache) == 0x54);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct VertexDeclaration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VertexDeclaration) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_9) == 0x20);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct PostprocessPairs {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessPairs) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
#pragma pack(pop)
}
