#pragma once
#include "../auto/auto_support.h"

namespace game::scene_vfs_extension_prefix_tree_insert_equal {
#pragma pack(push, 1)
struct VfsExtensionPrefixTree;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct VfsExtensionPrefixTree {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(VfsExtensionPrefixTree) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 field_0;
};
static_assert(sizeof(Object_4) == 0x1);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
