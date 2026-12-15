// xrenderb5e0c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb5e0c0e {
#pragma pack(push, 1)
struct RendererSurfaceSave;
struct Object_3;
struct Object_4;
struct Object_5;
struct RendererWorkerRecord;
struct Object_7;
struct Object_8;
struct Object_9;
struct RefCounted;
struct LogicalTextureBase;
struct Object_12;
struct SizedStoragePool;
struct CG;
struct VertexShader;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct D3D9Renderer;

struct RendererSurfaceSave {
    s32 items_0[1];
    u8 unknown_4[0x10];
    String items_14[1];
    u8 unknown_1C[0x20];
    s32 field_3C;
    Ref<Object_4> field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    Ref<Object_5> field_48;
    Ref<Object_3> field_4C;
    s32 field_50;
};
static_assert(sizeof(RendererSurfaceSave) == 0x54);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct RendererWorkerRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
    u8 unknown_18[0x24];
    s32 field_3C;
    s32 field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    Ref<Object_7> field_48;
    Ref<Object_7> field_4C;
    s32 field_50;
};
static_assert(sizeof(RendererWorkerRecord) == 0x54);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    Ref<Object_4> field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x14];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_9) == 0x28);
struct RefCounted {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RefCounted) == 0x4);
struct LogicalTextureBase {
    s32 vtable00;
    s32 field_4;
    Ref<Object_12> field_8;
    s32 field_C;
};
static_assert(sizeof(LogicalTextureBase) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct VertexShader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VertexShader) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    Ref<Object_18> field_0;
    Ref<Object_22> field_4;
    Ref<Object_21> field_8;
    s32 field_C;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    String field_30;
};
static_assert(sizeof(Object_17) == 0x38);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
