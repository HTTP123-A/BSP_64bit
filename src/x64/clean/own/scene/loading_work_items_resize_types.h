#pragma once
#include "../auto/auto_support.h"

namespace game::scene_loading_work_items_resize {
#pragma pack(push, 1)
struct LoadingWorkItems;

struct LoadingWorkItem {
    String name;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(LoadingWorkItem) == 0x10);

struct LoadingWorkItems {
    Ref<LoadingWorkItem> items;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(LoadingWorkItems) == 0xC);
#pragma pack(pop)
}
