// xrenderb33b50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb33b50e {
#pragma pack(push, 1)
struct RendererControlWorker;
struct Object_2;
struct RenderWorker;
struct Object_4;
struct Object_5;
struct CriticalSection;
struct RendererPrimaryBase;
struct LogicalTextureBase;
struct ShaderDescriptor;
struct Object_10;
struct Object_12;
struct Object_11;
struct ShaderBinaryCache;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct D3D9Renderer;
struct Object_21;

struct RendererControlWorker {
    s32 field_0;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    s32 field_8;
    Ref<Object_2> field_C;
    Ref<Object_2> field_10;
    s32 field_14;
};
static_assert(sizeof(RendererControlWorker) == 0x18);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct RenderWorker {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_16> field_C;
    Ref<Object_17> field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(RenderWorker) == 0x24);
struct Object_4 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x6];
    Ref<Object_18> field_C;
    Ref<Object_19> field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    u64 field_0;
    u64 field_8;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct RendererPrimaryBase {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(RendererPrimaryBase) == 0x8);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct ShaderDescriptor {
    u8 unknown_0[0xC4];
    Ref<Ref<Object_11>> field_C4;
    u32 field_C8;
};
static_assert(sizeof(ShaderDescriptor) == 0xCC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Object_12 field_4;
};
static_assert(sizeof(Object_11) == 0xC);
struct ShaderBinaryCache {
    u32 field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(ShaderBinaryCache) == 0x10);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
