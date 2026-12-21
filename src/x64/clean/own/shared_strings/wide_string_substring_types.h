#pragma once
#include "../auto/auto_support.h"

namespace game::shared_strings_wide_string_substring {
#pragma pack(push, 1)
struct WideString;
struct SizedStoragePool;

struct WideString {
    Ref<SizedStoragePool> length;
    s32 text;
};
static_assert(sizeof(WideString) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
