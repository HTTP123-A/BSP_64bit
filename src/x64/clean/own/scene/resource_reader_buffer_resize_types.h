#pragma once
#include "../auto/auto_support.h"

namespace game::scene_resource_reader_buffer_resize {
#pragma pack(push, 1)
struct ResourceReaderItem {
    String name;
    s32 field_8;
};
static_assert(sizeof(ResourceReaderItem) == 0xC);

struct ResourceReaderBuffer {
    Ref<ResourceReaderItem> items;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(ResourceReaderBuffer) == 0xC);
#pragma pack(pop)
}
