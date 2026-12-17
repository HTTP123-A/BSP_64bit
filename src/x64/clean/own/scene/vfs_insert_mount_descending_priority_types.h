#pragma once
#include "../auto/auto_support.h"

namespace game::scene_vfs_insert_mount_descending_priority {
#pragma pack(push, 1)
struct VFS;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct VFS {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(VFS) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 field_0;
};
static_assert(sizeof(Object_3) == 0x1);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    s32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
