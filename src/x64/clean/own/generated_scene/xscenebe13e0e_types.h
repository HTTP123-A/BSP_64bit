// xscenebe13e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe13e0e {
#pragma pack(push, 1)
struct PooledStringList;
struct VfsSearchGroupPayload;
struct Object_5;
struct VfsExtensionPrefixTree;
struct VfsSearchGroupList;
struct Object_8;
struct Object_9;
struct VFS;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Path;
struct Object_16;
struct Object_17;
struct Object_18;
struct VFSRequestList;
struct VFSRequestPayload;
struct Object_20;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct RenderAliasList;
struct Object_27;
struct SizedStoragePool;
struct Object_29;
struct Object_30;
struct Object_31;

struct PooledStringList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledStringList) == 0x4);
struct VfsSearchGroupPayload {
    s32 field_0;
    s32 field_4;
    PooledStringList field_8;
    u8 unknown_C[0x8];
    PooledStringList field_14;
};
static_assert(sizeof(VfsSearchGroupPayload) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct VfsExtensionPrefixTree {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(VfsExtensionPrefixTree) == 0xC);
struct VfsSearchGroupList {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(VfsSearchGroupList) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct VFS {
    u32 table;
    Ref<Object_29> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    Object_5 field_30;
    u8 unknown_3C[0xC];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    VfsExtensionPrefixTree field_54;
    VfsSearchGroupList field_60;
    Object_8 field_6C;
    u8 field_78;
    u8 field_79;
    u8 unknown_7A[0x2];
    Object_9 field_7C;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
};
static_assert(sizeof(VFS) == 0xA0);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    u8 items_0[1];
};
static_assert(sizeof(Object_13) == 0x1);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x8];
    u32 field_14;
    String field_18;
};
static_assert(sizeof(Object_16) == 0x20);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x90];
    s32 field_90;
};
static_assert(sizeof(Object_18) == 0x94);
struct VFSRequestList {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(VFSRequestList) == 0xC);
struct VFSRequestPayload {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFSRequestPayload) == 0x4);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    VFSRequestPayload field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_22 {
    Ref<VfsSearchGroupList> vfsSearchGroupList_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_24> field_4;
    VFSRequestPayload field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u8 unknown_1C[0x8];
    s32 field_24;
};
static_assert(sizeof(Object_23) == 0x28);
struct Object_24 {
    Ref<Object_23> field_0;
    Ref<Ref<Object_24>> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<VfsSearchGroupList> vfsSearchGroupList_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(RenderAliasList) == 0x8);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_31> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_29) == 0x24);
struct Object_30 {
    Ref<Object_30> field_0;
    Ref<Object_30> field_4;
    Ref<Object_30> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_30) == 0x18);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_31>> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
#pragma pack(pop)
}
