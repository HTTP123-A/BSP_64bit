#pragma once
#include "../auto/auto_support.h"

namespace game::scene_dialog_channel_records_resize {
#pragma pack(push, 1)
struct DialogChannelRecord {
    String name;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(DialogChannelRecord) == 0x14);

struct DialogChannelRecords {
    Ref<DialogChannelRecord> items;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(DialogChannelRecords) == 0xC);
#pragma pack(pop)
}
