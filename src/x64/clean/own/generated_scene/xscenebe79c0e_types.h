// xscenebe79c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe79c0e {
#pragma pack(push, 1)
struct BSP;
struct FileStoreResidentTree;
struct FileStorePendingTree;
struct FileStore;
struct Stream;
struct Object_6;
struct Object_7;
struct FileStoreFactory;
struct StructuredNode;
struct Object_11;
struct StreamWrapper;
struct StructuredNodeHandle;
struct Object_14;
struct Object_15;
struct Object_16;

struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct FileStoreResidentTree {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(FileStoreResidentTree) == 0xC);
struct FileStorePendingTree {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(FileStorePendingTree) == 0xC);
struct FileStore {
    s32 field_0;
    u8 unknown_4[0x10];
    FileStoreResidentTree field_14;
    FileStorePendingTree field_20;
};
static_assert(sizeof(FileStore) == 0x2C);
struct Stream {
    u8 unknown_0[0x4];
    u32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<FileStore> fileStore_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct FileStoreFactory {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(FileStoreFactory) == 0xC);
struct StructuredNode {
    Ref<Object_11> streams;
};
static_assert(sizeof(StructuredNode) == 0x4);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<StreamWrapper> streamWrapper_8;
    Ref<Object_15> field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_11) == 0x24);
struct StreamWrapper {
    u8 unknown_0[0x60];
    s32 field_60;
    s32 field_64;
};
static_assert(sizeof(StreamWrapper) == 0x68);
struct StructuredNodeHandle {
    Ref<Object_14> field_0;
};
static_assert(sizeof(StructuredNodeHandle) == 0x4);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<StreamWrapper> streamWrapper_8;
    u8 unknown_C[0x14];
    s32 field_20;
};
static_assert(sizeof(Object_14) == 0x24);
struct Object_15 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_15) == 0x24);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
