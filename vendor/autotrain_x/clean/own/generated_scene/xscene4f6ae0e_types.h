// xscene4f6ae0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4f6ae0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Bad_alloc_std;
struct PointGroup;
struct SingletonLifetime;
struct Object_6;
struct FileStoreFactory;
struct LoadingQueue;
struct Object_9;
struct LoadingWork;
struct SizedStoragePool;
struct Object_12;
struct LoadingWorkItems;
struct BSP;
struct Object_16;
struct LoadingJob;
struct FileBlock;
struct Object_19;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    Ref<Object_1> field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct PointGroup {
    u8 unknown_0[0x48];
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(PointGroup) == 0x50);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_6> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_6 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct LoadingQueue {
    s32 vtable;
    s32 field_4;
    Ref<Object_12> field_8;
    Ref<Object_9> worker;
    s32 jobs;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(LoadingQueue) == 0x20);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct LoadingWork {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(LoadingWork) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct LoadingWorkItems {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(LoadingWorkItems) == 0x8);
struct BSP {
    Ref<Object_16> model;
    s32 order;
    s32 field_8;
};
static_assert(sizeof(BSP) == 0xC);
struct Object_16 {
    u8 items_0[16];
};
static_assert(sizeof(Object_16) == 0x10);
struct LoadingJob {
    u8 unknown_0[0x14];
    String fileName;
    u8 unknown_1C[0x4];
    s32 field_20;
};
static_assert(sizeof(LoadingJob) == 0x24);
struct FileBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlock) == 0x4);
struct Object_19 {
    u8 unknown_0[0x10];
    Ref<Ref<s32>> field_10;
};
static_assert(sizeof(Object_19) == 0x14);
#pragma pack(pop)
}
