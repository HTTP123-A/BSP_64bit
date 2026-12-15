// xscenebdb680e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebdb680e {
#pragma pack(push, 1)
struct VfsDeviceRouteVisitor;
struct VfsEnumerationVisitor;
struct Object_5;
struct VFS;
struct Path;
struct NameList;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct PhysicalDirectory;
struct Object_15;
struct Object_16;
struct Object_17;

struct VfsDeviceRouteVisitor {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(VfsDeviceRouteVisitor) == 0x10);
struct VfsEnumerationVisitor {
    s32 field_0;
    String field_4;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
};
static_assert(sizeof(VfsEnumerationVisitor) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct VFS {
    u32 table;
    String field_4;
    String field_C;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x40];
    Object_5 field_60;
};
static_assert(sizeof(VFS) == 0x68);
struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct NameList {
    s32 words;
    Ref<Object_9> head;
};
static_assert(sizeof(NameList) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<Object_17> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_5> field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<Object_12> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    Ref<VFS> vfs_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct PhysicalDirectory {
    Ref<VFS> vfs_0;
    s32 field_4;
};
static_assert(sizeof(PhysicalDirectory) == 0x8);
struct Object_15 {
    Ref<String> field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
