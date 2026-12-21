#pragma once
#include "../auto/auto_support.h"

namespace game::shared_containers_x_live_stat_records_insertion_sort {
#pragma pack(push, 1)
struct XLiveStatRecord {
    s32 key00;
    s32 field_4;
    String name;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 numbers[14];
    s32 rank() const { return numbers[12]; }
};
static_assert(sizeof(XLiveStatRecord) == 0x50);
#pragma pack(pop)
}
