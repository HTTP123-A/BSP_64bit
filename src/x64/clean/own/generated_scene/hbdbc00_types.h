#pragma once
#include "../auto/auto_support.h"

namespace game::hbdbc00 {
#pragma pack(push, 1)
struct VFS;
struct Object_3;
struct Object_4;

struct VFS {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    String field_8;
};
static_assert(sizeof(VFS) == 0x10);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
