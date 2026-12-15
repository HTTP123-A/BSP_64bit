#pragma once
#include "../auto/auto_support.h"

namespace game::haa06d0 {
#pragma pack(push, 1)
struct Localization;
struct SizedStoragePool;
struct VFS;

struct Localization {
    u8 unknown_0[0x4014];
    s32 field_4014;
    s32 field_4018;
    s32 field_401C;
};
static_assert(sizeof(Localization) == 0x4020);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
