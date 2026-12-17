#pragma once
#include "../auto/auto_support.h"

namespace game::scene_file_store_contains_file {
#pragma pack(push, 1)
struct FileStore;
struct Object_2;

struct FileStore {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(FileStore) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
