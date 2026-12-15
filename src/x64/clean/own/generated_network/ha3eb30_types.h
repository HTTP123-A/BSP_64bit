#pragma once
#include "../auto/auto_support.h"

namespace game::ha3eb30 {
#pragma pack(push, 1)
struct XenonSystemManager;

struct XenonSystemManager {
    u8 unknown_0[0x8C];
    s32 field_8C;
    u8 unknown_90[0x89];
    u8 field_119;
    u8 unknown_11A[0x2];
    s32 field_11C;
};
static_assert(sizeof(XenonSystemManager) == 0x120);
#pragma pack(pop)
}
