#pragma once
#include "../auto/auto_support.h"

namespace game::render_command_queue_draw_world_labels {
#pragma pack(push, 1)
struct WorldLabel {
    String text;
    Vec3 place;
};
static_assert(sizeof(WorldLabel) == 20);
struct WorldLabels {
    Ref<WorldLabel> items;
    s32 count;
    s32 capacity;
};
struct RenderCommandQueue {
    u8 unknown_0[0x24];
    WorldLabels labels;
};
struct Camera;
struct Vec4 {
    float x, y, z, w;
};
#pragma pack(pop)
}
