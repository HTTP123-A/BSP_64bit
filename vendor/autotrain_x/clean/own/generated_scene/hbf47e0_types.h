#pragma once
#include "../auto/auto_support.h"

namespace game::hbf47e0 {
#pragma pack(push, 1)
struct PhysicalDirectory;
struct FindData;

struct PhysicalDirectory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PhysicalDirectory) == 0x4);
struct FindData {   // WIN32_FIND_DATAA
    u32 attributes;
    u32 times[6];
    u32 sizeHigh;
    u32 sizeLow;
    u32 reserved[2];
    char name[260];
    char shortName[14];
    u8 unknown_13E[0x2];
};
static_assert(sizeof(FindData) == 0x140);
#pragma pack(pop)
}
