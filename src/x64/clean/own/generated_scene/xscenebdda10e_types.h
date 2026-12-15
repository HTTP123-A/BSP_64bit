// xscenebdda10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebdda10e {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_4;
struct VFS;
struct Object_5;
struct Object_6;
struct Object_7;
struct SizedStoragePool;
struct Object_9;
struct Object_10;
struct VfsMountTree;
struct BSP;
struct Object_13;
struct Path;
struct Object_15;
struct Object_17;
struct Object_16;
struct Object_18;
struct Object_19;
struct Object_21;
struct Object_22;
struct VfsSearchGroupPayload;
struct VfsEnumerationVisitor;
struct Object_24;
struct Object_25;
struct PooledStringList;
struct VFSRequestPayload;
struct Object_28;
struct VfsEnumerationResults;
struct Object_30;

struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct VFS {
    Ref<VfsMountTree> vfsMountTree_0;
    Ref<Object_15> field_4;
    u8 unknown_8[0x4];
    String field_C;
    s32 field_14;
    u8 unknown_18[0x18];
    Length_error_std field_30;
    Ref<Object_9> field_34;
    u8 unknown_38[0x40];
    u8 field_78;
    u8 field_79;
    u8 unknown_7A[0x2];
    u32 field_7C;
    Ref<Object_18> field_80;
    u8 unknown_84[0x4];
    Ref<Object_28> field_88;
    u8 unknown_8C[0x8];
    Object_4 field_94;
};
static_assert(sizeof(VFS) == 0xA0);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_10>> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct VfsMountTree {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(VfsMountTree) == 0x8);
struct BSP {
    u8 unknown_0[0x3C];
    VfsMountTree field_3C;
};
static_assert(sizeof(BSP) == 0x44);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Path {
    s32 at;
    s32 choice;
};
static_assert(sizeof(Path) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
    Ref<Object_16> field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_17 field_8;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_19>> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct VfsSearchGroupPayload {
    s32 field_0;
    s32 field_4;
    Object_21 field_8;
    Object_22 field_14;
};
static_assert(sizeof(VfsSearchGroupPayload) == 0x20);
struct VfsEnumerationVisitor {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x4];
    u8 field_C;
    u8 unknown_D[0x3];
    Ref<VfsEnumerationResults> vfsEnumerationResults_10;
};
static_assert(sizeof(VfsEnumerationVisitor) == 0x14);
struct Object_24 {
    u8 unknown_0[0x8];
    Ref<Object_30> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct VFSRequestPayload {
    u8 unknown_0[0x8];
    PooledStringList field_8;
    u8 unknown_10[0x4];
    PooledStringList field_14;
};
static_assert(sizeof(VFSRequestPayload) == 0x1C);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct VfsEnumerationResults {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VfsEnumerationResults) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
#pragma pack(pop)
}
