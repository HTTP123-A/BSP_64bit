#pragma once
#include "../auto/auto_support.h"

namespace game::ha3ff20 {
#pragma pack(push, 1)
struct XLiveUpdateInformation {                                           // XLIVEUPDATE_INFORMATION of xlive.h
    u32 size;
    s32 systemUpdate;
    u32 fromVersion, toVersion;
    u16 downloadPath[260];
};
static_assert(sizeof(XLiveUpdateInformation) == 0x218);
#pragma pack(pop)
}
