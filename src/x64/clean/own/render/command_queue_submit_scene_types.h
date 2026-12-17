#pragma once
#include "../auto/auto_support.h"

namespace game::render_command_queue_submit_scene {
#pragma pack(push, 1)
struct RenderCommandPointers;
struct RenderCommandQueue;
struct Scene;
struct RenderCommand;
struct InstanceGroups;
struct SizedStoragePool;

struct RenderCommandPointers {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RenderCommandPointers) == 0x8);
struct RenderCommandQueue {
    u8 unknown_0[0x14];
    RenderCommandPointers field_14;
    s32 field_1C;
};
static_assert(sizeof(RenderCommandQueue) == 0x20);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct RenderCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommand) == 0x4);
struct InstanceGroups {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(InstanceGroups) == 0x2C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
