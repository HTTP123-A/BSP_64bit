// xrenderb1f330e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb1f330e {
#pragma pack(push, 1)
struct RenderCommandPointers;
struct RenderQueueRows;
struct RenderCommandQueue;
struct Object_4;
struct Object_5;
struct RenderCommand;
struct InstanceGroups;
struct Viewport;
struct Object_9;
struct Object_10;
struct Object_12;
struct FrameTargets;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct D3D9Renderer;
struct Platform;
struct Renderer;
struct RendererRecordGuard;
struct RendererRecords20;
struct Object_23;
struct Object_24;
struct RenderWorker;
struct Object_26;

struct RenderCommandPointers {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RenderCommandPointers) == 0x8);
struct RenderQueueRows {
    s32 field_0;
};
static_assert(sizeof(RenderQueueRows) == 0x4);
struct RenderCommandQueue {
    s32 commands;
    u8 unknown_4[0x10];
    RenderCommandPointers field_14;
    s32 field_1C;
    u8 unknown_20[0x4];
    RenderQueueRows field_24;
};
static_assert(sizeof(RenderCommandQueue) == 0x28);
struct Object_4 {
    u8 unknown_0[0x19C];
    u32 field_19C;
};
static_assert(sizeof(Object_4) == 0x1A0);
struct Object_5 {
    u8 unknown_0[0x48];
    u32 field_48;
};
static_assert(sizeof(Object_5) == 0x4C);
struct RenderCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommand) == 0x4);
struct InstanceGroups {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(InstanceGroups) == 0x2C);
struct Viewport {
    s32 table;
    s32 users;
    s32 field_8;
    s32 field_C;
    s32 width;
    s32 height;
    float field_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Viewport) == 0x24);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_12 {
    Ref<Object_15> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct FrameTargets {
    s32 table;
    s32 users;
    s32 actualGroupProfile00d5e600;
    u8 unknown_C[0xC];
    Ref<Object_16> field_18;
    u8 unknown_1C[0xC];
    Object_12 field_28;
    u8 unknown_30[0x8];
    Ref<Object_17> field_38;
};
static_assert(sizeof(FrameTargets) == 0x3C);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x196C];
    float field_196C;
    Ref<RenderWorker> renderWorker_1970;
};
static_assert(sizeof(D3D9Renderer) == 0x1974);
struct Platform {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0xD];
    u8 field_41;
    u8 unknown_42[0x2];
};
static_assert(sizeof(Platform) == 0x44);
struct Renderer {
    u8 table;
    u8 unknown_1[0x3];
    Ref<Renderer> renderer_4;
};
static_assert(sizeof(Renderer) == 0x8);
struct RendererRecordGuard {
    s32 field_0;
};
static_assert(sizeof(RendererRecordGuard) == 0x4);
struct RendererRecords20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords20) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct RenderWorker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderWorker) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
