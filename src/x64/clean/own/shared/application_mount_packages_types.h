#pragma once
#include "../auto/auto_support.h"

namespace game::shared_application_mount_packages {
#pragma pack(push, 1)
struct PooledStringList {
    u8 unknown_0[0x4];
    u32 head;
    s32 count;
};
static_assert(sizeof(PooledStringList) == 0xC);
#pragma pack(pop)
}
