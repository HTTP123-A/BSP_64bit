// xrenderb1d8a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb1d8a0e {
#pragma pack(push, 1)
struct RenderBatchPool;
struct RenderCommand;
struct Object_4;
struct Camera;
struct Object_6;
struct RenderDiagnostics;
struct RenderBatch;
struct Object_9;
struct Object_10;
struct Object_11;
struct RenderQueueRows;
struct Object_13;
struct SizedStoragePool;
struct ShaderConstants;
struct Object_16;
struct SingletonLifetime;
struct Object_18;
struct RenderCommandPointers;
struct ShadowQueue;
struct InstanceGroups;
struct Object_23;
struct RenderCommandQueue;
struct Scene;
struct D3D9Renderer;

struct RenderBatchPool {
    Ref<s32> field_0;
    s32 field_4;
};
static_assert(sizeof(RenderBatchPool) == 0x8);
struct RenderCommand {
    u32 table;
    Ref<ShaderConstants> text;
    u8 unknown_8[0x4];
    Ref<RenderBatch> renderBatch_C;
    Ref<RenderBatch> renderBatch_10;
    String context;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Ref<char> instanceGroup_28;
    Ref<char> grouping;
    Ref<char> instanceGroup_30;
    s32 field_34;
    Ref<char> instanceGroup_38;
    Ref<char> instanceGroup_3C;
    s32 field_40;
};
static_assert(sizeof(RenderCommand) == 0x44);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Camera> camera_4;
    Ref<RenderCommand> renderCommand_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Camera {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Camera) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct RenderDiagnostics {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderDiagnostics) == 0x4);
struct RenderBatch {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderBatch) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct RenderQueueRows {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RenderQueueRows) == 0xC);
struct Object_13 {
    u8 items_0[20];
};
static_assert(sizeof(Object_13) == 0x14);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ShaderConstants {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ShaderConstants) == 0x8);
struct Object_16 {
    s32 field_0;
    RenderBatchPool field_4;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_18> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_18 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct RenderCommandPointers {
    Ref<Ref<RenderCommand>> field_0;
    s32 field_4;
};
static_assert(sizeof(RenderCommandPointers) == 0x8);
struct ShadowQueue {
    u8 unknown_0[0x14];
    RenderCommandPointers field_14;
    s32 field_1C;
};
static_assert(sizeof(ShadowQueue) == 0x20);
struct InstanceGroups {
    u8 unknown_0[0x4];
    Ref<Scene> scene_4;
    u8 unknown_8[0x20];
    s32 field_28;
};
static_assert(sizeof(InstanceGroups) == 0x2C);
struct Object_23 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct RenderCommandQueue {
    s32 commands;
    u8 field_4;
    u8 unknown_5[0x3];
    Object_23 field_8;
    RenderCommandPointers field_14;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    Ref<char> instanceGroup_30;
};
static_assert(sizeof(RenderCommandQueue) == 0x34);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
