#pragma once
#include "../auto/auto_support.h"

namespace game::render_queue_rows_resize {
#pragma pack(push, 1)
struct RenderQueueRow {
    String name;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(RenderQueueRow) == 0x14);
struct RenderQueueRows {
    Ref<RenderQueueRow> items;
    s32 count;
    s32 capacity;
};
#pragma pack(pop)
}
