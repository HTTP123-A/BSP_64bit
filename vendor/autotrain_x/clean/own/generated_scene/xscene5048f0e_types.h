// xscene5048f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene5048f0e {
#pragma pack(push, 1)
struct LoadingWorkVector;
struct LoadingWork;
struct LoadingQueue;
struct Object_6;
struct Object_5;
struct LoadingWorkItems;
struct LoadingJob;
struct BSP;
struct Object_10;
struct Object_11;
struct FileStore;
struct FileStoreFactory;
struct Profile;
struct Object_15;
struct Entity;
struct SizedStoragePool;
struct Object_18;
struct Object_19;
struct VFS;

struct LoadingWorkVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LoadingWorkVector) == 0xC);
struct LoadingWork {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LoadingWork) == 0x4);
struct LoadingQueue {
    u8 unknown_0[0x10];
    Ref<Object_5> jobs;
    s32 field_14;
};
static_assert(sizeof(LoadingQueue) == 0x18);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 items_0[4];
};
static_assert(sizeof(Object_5) == 0x4);
struct LoadingWorkItems {
    s32 field_0;
};
static_assert(sizeof(LoadingWorkItems) == 0x4);
struct LoadingJob {
    u8 unknown_0[0x4];
    u8 cancelled;
    u8 unknown_5[0x3];
    LoadingWorkItems items;
    u8 unknown_C[0x8];
    String fileName;
    u8 unknown_1C[0x4];
    Ref<Object_11> field_20;
};
static_assert(sizeof(LoadingJob) == 0x24);
struct BSP {
    s32 model;
    Ref<char> order;
    s32 field_8;
    s32 particles;
    s32 capacity;
    String count;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(BSP) == 0x24);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct Profile {
    u8 unknown_0[0xA0];
    u32 field_A0;
    s32 field_A4;
};
static_assert(sizeof(Profile) == 0xA8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Entity {
    u8 unknown_0[0x54];
    s32 side;
};
static_assert(sizeof(Entity) == 0x58);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
